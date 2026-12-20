/* --- InputManager.cpp --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#include "services/input_manager.h"

InputManager::InputManager()
    : IOManager("InputManager"),
      _buttonCount(0),
      _potCount(0),
      _buttonCallback(nullptr),
      _potCallback(nullptr),
      _buttonContext(nullptr),
      _potContext(nullptr)
{
    for (uint8_t i = 0; i < 8; i++) {
        _buttons[i] = nullptr;
        _pots[i] = nullptr;
    }
}

InputManager::~InputManager()
{
    stop();
}

bool InputManager::begin()
{
    // Initialiser les boutons (pinMode INPUT_PULLUP)
    for (uint8_t i = 0; i < _buttonCount; i++) {
        if (_buttons[i]) {
            // Le constructeur Button configure déjà la pin
        }
    }

    // Initialiser les potentiomètres (pinMode INPUT)
    for (uint8_t i = 0; i < _potCount; i++) {
        if (_pots[i]) {
            // Le constructeur Pot configure déjà la pin
        }
    }

    _initialized = true;
    return true;
}

void InputManager::update()
{
    if (!_initialized) return;

    // Mise à jour boutons (debounce + détection fronts)
    for (uint8_t i = 0; i < _buttonCount; i++) {
        if (_buttons[i]) {
            _buttons[i]->update();

            // Détecter front montant (appui)
            if (_buttons[i]->wasPressed() && _buttonCallback) {
                _buttonCallback(i, true, _buttonContext);
            }
            // Détecter front descendant (relâché)
            if (_buttons[i]->wasReleased() && _buttonCallback) {
                _buttonCallback(i, false, _buttonContext);
            }
        }
    }

    // Mise à jour potentiomètres (détection changement)
    for (uint8_t i = 0; i < _potCount; i++) {
        if (_pots[i]) {
            _pots[i]->update();

            if (_pots[i]->hasChanged() && _potCallback) {
                _potCallback(i, _pots[i]->getValue(), _potContext);
            }
        }
    }
}

void InputManager::stop()
{
    _buttonCallback = nullptr;
    _potCallback = nullptr;
    _buttonContext = nullptr;
    _potContext = nullptr;
    _initialized = false;
}

Button& InputManager::button(uint8_t index)
{
    static Button dummyButton("dummy", -1);
    if (index < _buttonCount && _buttons[index]) {
        return *_buttons[index];
    }
    return dummyButton;
}

Pot& InputManager::pot(uint8_t index)
{
    static Pot dummyPot("dummy", -1);
    if (index < _potCount && _pots[index]) {
        return *_pots[index];
    }
    return dummyPot;
}

void InputManager::addButton(const char* name, int pin)
{
    if (_buttonCount < 8) {
        _buttons[_buttonCount] = new Button(name, pin);
        _buttonCount++;
    }
}

void InputManager::addPot(const char* name, int pin)
{
    if (_potCount < 8) {
        _pots[_potCount] = new Pot(name, pin);
        _potCount++;
    }
}

void InputManager::onButtonChange(ButtonCallback cb)
{
    _buttonCallback = cb;
}

void InputManager::onPotChange(PotCallback cb)
{
    _potCallback = cb;
}