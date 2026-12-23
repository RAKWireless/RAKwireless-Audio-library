/**
 * @file flash-rp2040.cpp
 * @author Bernd Giesecke (bernd.giesecke@rakwireless.com)
 * @brief Initialize, read and write parameters from/to internal flash memory
 * @version 0.1
 * @date 2021-01-10
 * 
 * @copyright Copyright (c) 2021
 * 
 */
#ifdef ARDUINO_ARCH_RP2040
#include "audio.h"
#ifndef ARDUINO_ARCH_MBED
#include <pico/unique_id.h>
#endif
#ifdef ARDUINO_ARCH_MBED
LittleFS_MBED *myFS;

FILE *license_file;


/**
 * @brief Initialize access to RP2040 internal file system
 * 
 */
void init_flash(void)
{
	// Initialize Internal File System
	myFS = new LittleFS_MBED();
	if (!myFS->init())
	{
		return;
	}
}


void flash_write(char const *filepath, uint32_t *lic, uint32_t length)
{
	license_file = fopen(filepath, "w");
	fwrite((uint8_t *)lic, 1, length, license_file);
	fclose(license_file);
}

void flash_read(char const *filepath, uint32_t *lic, uint32_t length)
{
	license_file = fopen(filepath, "r");
	fread((uint8_t *)lic, 1, length, license_file);
	fclose(license_file);
}

#else // ARDUINO_ARCH_MBED

/**
 * @brief Get the serial number as RAK's Mbed core does: 16 hex digits, each followed by a zero
 *
 * The voice recognition library calls this function to check its license. The ID is
 * printed as two little-endian words. With any other order, existing licenses would
 * stop working.
 */
uint8_t getUniqueSerialNumber(uint8_t *name)
{
	static const char digits[] = "0123456789ABCDEF";
	pico_unique_board_id_t board;

	pico_get_unique_board_id(&board);
	for (int i = 0; i < 8; i++)
	{
		uint8_t value = board.id[i ^ 3];
		name[4 * i] = digits[value >> 4];
		name[4 * i + 1] = '\0';
		name[4 * i + 2] = digits[value & 0x0F];
		name[4 * i + 3] = '\0';
	}
	return 32;
}

/**
 * @brief Initialize access to RP2040 internal file system
 *
 */
void init_flash(void)
{
	LittleFS.begin();
}

void flash_write(char const *filepath, uint32_t *lic, uint32_t length)
{
	File license_file = LittleFS.open(filepath, "w");
	if (license_file)
	{
		license_file.write((uint8_t *)lic, length);
		license_file.close();
	}
}

void flash_read(char const *filepath, uint32_t *lic, uint32_t length)
{
	File license_file = LittleFS.open(filepath, "r");
	if (license_file)
	{
		license_file.read((uint8_t *)lic, length);
		license_file.close();
	}
}

#endif // ARDUINO_ARCH_MBED

#endif