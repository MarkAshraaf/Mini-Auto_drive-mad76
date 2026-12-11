/**
 * Copyright (c) 2018, Frank Traenkle, www.modbas.de
 *
 * @brief CRC8 computation
 * @see http://www.sunshine2k.de/articles/coding/crc/understanding_crc.html 
 */
 
#include "mb_crc8.h"
 
#define CRC_TABLE_LEN 256
static uint8_t _crctable[CRC_TABLE_LEN];

void mb_crc8_init(const uint8_t generator)
{
	for (uint32_t idx = 0U; idx < CRC_TABLE_LEN; ++idx) {
		uint8_t byt = (uint8_t)(idx);
    for (uint8_t bit = 0U; bit < 8U; ++bit) {
			if ((byt & 0x80) != 0U) {
				byt = (byt << 1U) ^ generator;
			} else {
				byt <<= 1U;
			}
		}
		_crctable[idx] = byt;
	}
}

uint8_t mb_crc8_calc(const uint8_t* const bytes, const uint32_t len)
{
	uint8_t crc = 0U;
	for (uint32_t idx = 0U; idx < len; ++idx) {
		crc = _crctable[bytes[idx] ^ crc];
	}
	return crc;
}
