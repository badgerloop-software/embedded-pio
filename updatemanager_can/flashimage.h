#ifndef FLASHIMAGE_H
#define FLASHIMAGE_H

#include <zephyr/dfu/flash_img.h>
#include <zephyr/dfu/mcuboot.h>
#include <zephyr/storage/flash_map.h>

#include <stdint.h>
#include <stddef.h>

int initSwappingCan();
int writeToBackupCan(uint8_t * new_data,size_t	len, bool flush);
int setWriteToBackupDoneCan();

#endif
