#include "settings.h"
#include "crc8Var.h"


uint8_t crc8_cdma2000(uint8_t* buf, uint8_t i){
	uint8_t crc = 0xFF;
	for (uint8_t j = 0; j < i; j++)
	crc = crc8_table[crc ^ buf[j]];

	return crc;
}

uint8_t crc8_cdma2000_packer(){
	uint8_t buf[15];
	uint8_t i = 0;

    
	buf[i++] = fast_atoi_hex(ws_data.Device_ID, 2);

	buf[i++] = sensor_data.EL >> 8;
	buf[i++] = sensor_data.EL & 0xFF;

	buf[i++] = sensor_data.AZ >> 8;
	buf[i++] = sensor_data.AZ & 0xFF;

	// Pack PVU & PVI
	uint32_t pv = (((uint32_t)sensor_data.PVU & 0x0FFF) << 12) |
	((uint16_t)sensor_data.PVI & 0x0FFF);
	buf[i++] = (pv >> 16) & 0xFF;
	buf[i++] = (pv >> 8) & 0xFF;
	buf[i++] = pv & 0xFF;
	
	//EndSwitch full byte not half!
	buf[i++] = tracker.error_code;

	// Stepper Voltage + Current
	uint32_t stepper = (((uint32_t)SU.out & 0x0FFF) << 12) |
	((uint16_t)abs(SI.out) & 0x0FFF);
	buf[i++] = (stepper >> 16) & 0xFF;
	buf[i++] = (stepper >> 8) & 0xFF;
	buf[i++] = stepper & 0xFF;

	// Linear V + I
	uint32_t linear = (((uint32_t)LU.out & 0x0FFF) << 12) |
	((uint16_t)abs(LI.out) & 0x0FFF);
	buf[i++] = (linear >> 16) & 0xFF;
	buf[i++] = (linear >> 8) & 0xFF;
	buf[i++] = linear & 0xFF;
        
    i = crc8_cdma2000(buf, i);    
	return i;
}

bool verify_crc8_cdma2000(uint8_t *data, uint8_t length, uint8_t crc) {
	uint8_t calculatedcrc = 0xFF;
	for (size_t i = 0; i < length; i++) { // length = 8 baitai
		calculatedcrc = crc8_table[calculatedcrc ^ data[i]];
	}   
	return calculatedcrc == crc;
}