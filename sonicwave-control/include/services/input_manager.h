/* --- InputManager.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include "core/io_manager.h"
#include "drivers/sensors/button.h"
#include "drivers/sensors/pot.h"

class InputManager : public IOManager
{
public:
    InputManager();
    ~InputManager();

    bool begin() override;
    void update() override;
    void stop() override;

    // Accès aux capteurs
    Button &button(uint8_t index);
    Pot &pot(uint8_t index);
    void addButton(const char *name, int pin);
    void addPot(const char *name, int pin);

    // Callbacks événements (avec contexte pour supporter lambdas)
    using ButtonCallback = void (*)(uint8_t index, bool pressed, void *context);
    using PotCallback = void (*)(uint8_t index, int value, void *context);
    void onButtonChange(ButtonCallback cb, void *context = nullptr);
    void onPotChange(PotCallback cb, void *context = nullptr);

private:
    Button *_buttons[8]; // Max 8 boutons
    Pot *_pots[8];       // Max 8 potentiomètres
    uint8_t _buttonCount;
    uint8_t _potCount;
    ButtonCallback _buttonCallback;
    PotCallback _potCallback;
    void *_buttonContext;
    void *_potContext;
};

#endif // INPUT_MANAGER_H