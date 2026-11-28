/* 
 * File:   crc8.h
 * Author: Saulius
 *
 * Created on Penktadienis, 2026, rugs?jis 18, 21.53
 */

#ifndef CRC8_H
#define	CRC8_H

#ifdef	__cplusplus
extern "C" {
#endif

uint8_t crc8_cdma2000_packer(); //calculate and return crc value according to internal data
bool verify_crc8_cdma2000(uint8_t *data, uint8_t length, uint8_t crc);

#ifdef	__cplusplus
}
#endif

#endif	/* CRC8_H */

