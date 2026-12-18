#include "bootloader_flash.h"

/***************************
 * FLASH ACCESS DEFAULTS
 ***************************/
int32_t _flash_read(uint32_t addr, uint8_t *read_buf, uint32_t len) {
    // DEFAULTS DO NOTHING
}

int32_t _flash_write(uint32_t addr, uint8_t *write_buf, uint32_t len) {
    // DEFAULTS DO NOTHING
}

int32_t _flash_erase_sect(uint32_t addr) {
    // DEFAULTS DO NOTHING
}

