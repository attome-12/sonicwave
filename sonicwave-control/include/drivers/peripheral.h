/* --- Peripheral.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef PERIPHERAL_H
#define PERIPHERAL_H

class Peripheral {
public:
    Peripheral(const char* peripheralName);
    ~Peripheral();
    void init();
    const char* getName();
    bool isReady();

protected:
    const char* name_;
    bool ready_;

};

#endif // PERIPHERAL_H
