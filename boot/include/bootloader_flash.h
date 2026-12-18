#ifndef _BL_PORT_H
#define _BL_PORT_H

#include "stdint.h"

/*****************
 * FLASH APIs
 ****************/
int32_t _flash_read(uint32_t addr, uint8_t *read_buf, uint32_t len);
int32_t _flash_write(uint32_t addr, uint8_t *write_buf, uint32_t len);
int32_t _flash_erase_sect(uint32_t addr);

#endif