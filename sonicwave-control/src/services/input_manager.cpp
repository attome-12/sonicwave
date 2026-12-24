// /* --- InputManager.cpp --- */

// /* ------------------------------------------
// Author: Matt
// Date: 20/11/2026
// ------------------------------------------ */

// #include "services/input_manager.h"

// InputManager::~InputManager()
// {
//     stop();
// }

// bool InputManager::begin()
// {
//     // Initialiser les boutons (pinMode INPUT_PULLUP)
//     for (uint8_t i = 0; i < buttonCount_; i++) {
//         if (buttons_[i]) {
//             // Le constructeur Button configure déjà la pin
//         }
//     }

//     // Initialiser les potentiomètres (pinMode INPUT)
//     for (uint8_t i = 0; i < potCount_; i++) {
//         if (pots_[i]) {
//             // Le constructeur Pot configure déjà la pin
//         }
//     }

//     initialized_ = true;
//     return true;
// }

// void InputManager::update()
// {
//     if (!initialized_) return;

//     // Mise à jour boutons (debounce + détection fronts)
//     for (uint8_t i = 0; i < buttonCount_; i++) {
//         if (buttons_[i]) {
//             buttons_[i]->update();

//             // Détecter front montant (appui)
//             if (buttons_[i]->wasPressed() && buttonCallback_) {
//                 buttonCallback_(i, true, buttonContext_);
//             }
//             // Détecter front descendant (relâché)
//             if (buttons_[i]->wasReleased() && buttonCallback_) {
//                 buttonCallback_(i, false, buttonContext_);
//             }
//         }
//     }

//     // Mise à jour potentiomètres (détection changement)
//     for (uint8_t i = 0; i < potCount_; i++) {
//         if (pots_[i]) {
//             pots_[i]->update();

//             if (pots_[i]->hasChanged() && potCallback_) {
//                 potCallback_(i, pots_[i]->getValue(), potContext_);
//             }
//         }
//     }
// }

// void InputManager::stop()
// {
//     buttonCallback_ = nullptr;
//     potCallback_ = nullptr;
//     buttonContext_ = nullptr;
//     potContext_ = nullptr;
//     initialized_ = false;
// }

// Button& InputManager::button(uint8_t index)
// {
//     static Button dummyButton("dummy", -1);
//     if (index < buttonCount_ && buttons_[index]) {
//         return *buttons_[index];
//     }
//     return dummyButton;
// }

// Pot& InputManager::pot(uint8_t index)
// {
//     static Pot dummyPot("dummy", -1);
//     if (index < potCount_ && pots_[index]) {
//         return *pots_[index];
//     }
//     return dummyPot;
// }

// void InputManager::addButton(const char* name, int pin)
// {
//     if (buttonCount_ < 8) {
//         buttons_[buttonCount_] = new Button(name, pin);
//         buttonCount_++;
//     }
// }

// void InputManager::addPot(const char* name, int pin)
// {
//     if (potCount_ < 8) {
//         pots_[potCount_] = new Pot(name, pin);
//         potCount_++;
//     }
// }

// void InputManager::onButtonChange(ButtonCallback cb)
// {
//     buttonCallback_ = cb;
// }

// void InputManager::onPotChange(PotCallback cb)
// {
//     potCallback_ = cb;
// }