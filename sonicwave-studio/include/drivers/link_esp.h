/* --- LinkESP.h --- */

/* ------------------------------------------
Author: Matt
Date: 06/12/2026
------------------------------------------ */

#ifndef LINKESP_H
#define LINKESP_H

#include <atomic>
#include <string>

#include <serial_cpp/serial.h>

#include "core/config.h"

class LinkESP
{
public:
    LinkESP();
    ~LinkESP();

    LinkESP(const LinkESP &) = delete;
    LinkESP &operator=(const LinkESP &) = delete;

    // Initialise et ouvre le port série
    // Retourne true si succès, false sinon
    bool begin();

    // Ferme le port série
    void shutdown();

    // Appelé depuis la boucle principale (non-bloquant, ~1ms max)
    // Lit les données dispo, envoie les commandes en attente
    void poll();

    // Appelé depuis le thread audio (real-time safe, lock-free)
    // Enfile un step pour envoi au prochain poll()
    void notifyStep(int stepInBar);

    // Appelé depuis le thread principal (non real-time)
    void syncDrumPattern();  // TODO: DrumPattern&
    void syncSynthPattern(); // TODO: SynthPattern params

    // État de connexion
    bool isConnected() const { return connected_.load(std::memory_order_acquire); }

private:
    bool waitForSync(uint32_t timeout = 10000);

    // Tente une reconnexion si déconnecté
    void tryReconnect();

    // Traite le buffer RX (parse lignes complètes)
    void processRxBuffer();

    serial_cpp::Serial serial_;
    std::atomic<bool> connected_;
    std::atomic<bool> synced_;
    std::string portPath_ = DEFAULT_SERIAL_PORT;
    int baudrate_ = DEFAULT_BAUDRATE;

    // 3 flags atomiques pour les 3 commandes (pas de queue nécessaire)
    // Dernière valeur gagne - pas de perte d'ordre pour step (atomic exchange)
    std::atomic<int> pendingStep_; // -1 = rien, 0-15 = step à envoyer

    // Buffer réception pour lignes partielles
    std::string rxBuffer_;
};

#endif // LINKESP_H