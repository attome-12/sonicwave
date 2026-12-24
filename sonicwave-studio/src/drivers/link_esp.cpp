/* --- LinkESP.cpp --- */

/* ------------------------------------------
author: Matt
date: 06/12/2026
------------------------------------------ */

#include "drivers/link_esp.h"

#include <iostream>
#include <cstdio>
#include <cstring>
#include <chrono>

LinkESP::LinkESP()
{
    connected_.store(false, std::memory_order_release);
    synced_.store(false, std::memory_order_release);
    pendingStep_.store(-1, std::memory_order_release);
}

LinkESP::~LinkESP()
{
    shutdown();
}

bool LinkESP::begin()
{
    if (connected_.load(std::memory_order_acquire))
    {
        return true; // Déjà connecté
    }

    try
    {
        serial_.setPort(portPath_);
        serial_.setBaudrate(static_cast<uint32_t>(baudrate_));
        // Timeout court pour lecture non-bloquante dans poll()
        serial_.setTimeout(100, 0, 100, 0, 0);
        serial_.open();

        if (serial_.isOpen())
        {
            connected_.store(true, std::memory_order_release);
            rxBuffer_.clear();
            pendingStep_.store(-1, std::memory_order_release);

            std::cout << "[LinkESP] Connected to " << portPath_.c_str() << " @ " << baudrate_ << " baud" << std::endl;

            waitForSync();

            return true;
        }
    }
    catch (const std::exception &e)
    {
        std::cout << "[LinkESP] Failed to open " << portPath_.c_str() << ": " << e.what() << std::endl;
    }

    connected_.store(false, std::memory_order_release);
    return false;
}

void LinkESP::shutdown()
{
    if (connected_.load(std::memory_order_acquire))
    {
        try
        {
            serial_.close();
        }
        catch (const std::exception &e)
        {
            std::cout << "[LinkESP] Error closing port: " << e.what() << std::endl;
        }
        connected_.store(false, std::memory_order_release);
        std::cout << "[LinkESP] Disconnected" << std::endl;
    }
}

bool LinkESP::waitForSync(uint32_t timeout)
{
    if (!connected_.load(std::memory_order_acquire))
    {
        std::cout << "[LinkESP] Warning: not connected, cannot wait for sync" << std::endl;
        return false;
    }

    serial_.write("SYN\n");

    auto start = std::chrono::steady_clock::now();
    while (
        synced_.load(std::memory_order_acquire) == false &&
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count() < timeout)
    {
        poll(); // Vérifie les messages du périphérique ESP
    }

    return synced_.load(std::memory_order_acquire); // Timeout
}

void LinkESP::notifyStep(int stepInBar)
{
    if (!connected_.load(std::memory_order_acquire))
    {
        std::cout << "[LinkESP] Warning: not connected, dropping step " << stepInBar << std::endl;
        return; // Silencieusement drop si pas connecté
    }

    pendingStep_.store(stepInBar, std::memory_order_release);
}

void LinkESP::syncDrumPattern()
{
    try
    {
        std::string txData = "DRUM_SYNC\n"; // TODO
        serial_.write(txData);
    }
    catch (const std::exception &e)
    {
        std::cout << "[LinkESP] Write error (DRUM): " << e.what() << std::endl;
        connected_.store(false, std::memory_order_release);
        return;
    }
}

void LinkESP::syncSynthPattern()
{
    try
    {
        std::string txData = "SYNTH\n"; // TODO
        serial_.write(txData);
    }
    catch (const std::exception &e)
    {
        std::cout << "[LinkESP] Write error (SYNTH): " << e.what() << std::endl;
        connected_.store(false, std::memory_order_release);
        return;
    }
}

void LinkESP::poll()
{
    // 1. Tentative de reconnexion si nécessaire
    if (!connected_.load(std::memory_order_acquire))
    {
        std::cout << "[LinkESP] Warning: Not connected, attempting reconnect..." << std::endl;
        tryReconnect();
        if (!connected_.load(std::memory_order_acquire))
        {
            std::cout << "[LinkESP] Warning : Failed to reconnect" << std::endl;
            return; // Toujours pas connecté
        }
    }

    // 2. Envoyer le BPM en real time (TX)

    // STEP - exchange atomique pour récupérer et reset en une opération
    int step = pendingStep_.exchange(-1, std::memory_order_acq_rel);
    if (step >= 0)
    {
        try
        {
            std::string txData = "STEP " + std::to_string(step) + "\n";
            serial_.write(txData);
            std::cout << "[LinkESP] Sent STEP " << step << std::endl;
        }
        catch (const std::exception &e)
        {
            std::cout << "[LinkESP] Write error (STEP): " << e.what() << std::endl;
            connected_.store(false, std::memory_order_release);
            return;
        }
    }

    serial_.flush();

    // 3. Lire les données disponibles (RX) - non-bloquant grâce au timeout
    try
    {
        size_t bytesWaiting = serial_.available();
        if (bytesWaiting > 0)
        {
            std::string data = serial_.read(bytesWaiting);
            rxBuffer_ += data;
            processRxBuffer();
        }
    }
    catch (const std::exception &e)
    {
        std::cout << "[LinkESP] Read error: " << e.what() << std::endl;
        connected_.store(false, std::memory_order_release);
    }
}

void LinkESP::processRxBuffer()
{
    // Parser lignes complètes terminées par \n
    size_t pos;
    while ((pos = rxBuffer_.find('\n')) != std::string::npos)
    {
        std::string line = rxBuffer_.substr(0, pos);
        rxBuffer_.erase(0, pos + 1);

        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back(); // Gérer \r\n
        }

        if (line == "SYNACK")
        {
            std::cout << "[LinkESP] SYN acknowledged by ESP" << std::endl;
            serial_.write("ACK\n");

            synced_.store(true, std::memory_order_release);
        }
        else
        {
            std::cout << "[LinkESP] RX: " << line.c_str() << std::endl;
        }
    }
}

void LinkESP::tryReconnect()
{
    static auto lastAttempt = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();

    // Limiter les tentatives (ex: 1 fois par 2 secondes)
    if (std::chrono::duration_cast<std::chrono::seconds>(now - lastAttempt).count() < 2)
    {
        return;
    }
    lastAttempt = now;

    std::cout << "[LinkESP] Attempting reconnect to " << portPath_.c_str() << "..." << std::endl;
    (void)begin();
}