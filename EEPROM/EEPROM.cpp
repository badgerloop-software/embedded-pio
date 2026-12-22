#include "EEPROM.h"
#include <zephyr/kernel.h>
#include <zephyr/drivers/flash.h>
#include <zephyr/storage/flash_map.h>
#include <zephyr/fs/nvs.h>

EEPROMClass EEPROM;
static struct nvs_fs fs;

#define NVS_PARTITION        storage_partition
#define NVS_PARTITION_DEVICE FIXED_PARTITION_DEVICE(NVS_PARTITION)
#define NVS_PARTITION_OFFSET FIXED_PARTITION_OFFSET(NVS_PARTITION)

//NVS stores everything as a key value pair rather than on a specific byte address
#define EEPROM_ADDR_TO_NVS_ID(addr) ((uint16_t)((addr) + 1U))

EEPROMClass::EEPROMClass() {
	struct flash_pages_info info;
	int rc;
	_EEPROMStatus = EEPROM_OK; 

	fs.flash_device = NVS_PARTITION_DEVICE;
	if (!device_is_ready(fs.flash_device)) {
		_EEPROMStatus = EEPROM_DEVICE_NOT_FOUND;
	}

	fs.offset = NVS_PARTITION_OFFSET; 
	rc = flash_get_page_info_by_offs(fs.flash_device, fs.offset, &info);
	if (rc) {
		_EEPROMStatus = EEPROM_INIT_FAILED;
	}

	fs.sector_size = info.size; 
	fs.sector_count = 8U;

	if (nvs_mount(&fs) < 0) {
		_EEPROMStatus = EEPROM_INIT_FAILED;
	}
}

uint8_t EEPROMClass::read(int idx) {
    uint16_t addr = EEPROM_ADDR_TO_NVS_ID(idx);
    uint8_t val = 0xFF; /* Match erased physical EEPROM default (0xFF) */
    nvs_read(&fs, addr, &val, sizeof(val));
	return val;
}

void EEPROMClass::write(int idx, uint8_t val) {
    uint16_t addr = EEPROM_ADDR_TO_NVS_ID(idx);
    nvs_write(&fs, addr, &val, sizeof(val));
}

void EEPROMClass::update(int idx, uint8_t val) {
    write(idx, val);
}

EEPROMStatus EEPROMClass::getEEPROMStatus() {
	return _EEPROMStatus;
}
