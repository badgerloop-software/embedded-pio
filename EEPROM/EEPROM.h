#ifndef __EEPROM_H__
#define __EEPROM_H__

#include <stdint.h>

typedef enum {
    EEPROM_OK,
    EEPROM_DEVICE_NOT_FOUND,
    EEPROM_INIT_FAILED,
} EEPROMStatus;

class EEPROMClass {
    private:
        EEPROMStatus _EEPROMStatus;

    public:
        EEPROMClass();
        uint8_t read(int idx);
        void write(int idx, uint8_t val);
        void update(int idx, uint8_t val);
        EEPROMStatus getEEPROMStatus();        
};

extern EEPROMClass EEPROM;

#endif
