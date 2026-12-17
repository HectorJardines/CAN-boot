#ifndef _BOOTLOADER_H
#define _BOOTLOADER_H

#include "stdint.h"

/******************
 * MACROS
 *******************/


/***********************
 * STRUCTS
 **********************/
struct flash_layout {
    uint32_t bootloader_base; /* Bootloader flash address */
    uint32_t bootloader_len;

    uint32_t app_part1_base;  /* Application partition 1 flash address */
    uint32_t app_part1_len;

    uint32_t app_part2_base; /* Application partition 2 flash address */
    uint32_t app_part2_len;
};


struct flash_operations {
    int32_t (*read)(uint32_t addr, uint8_t *dst, uint32_t len);
    int32_t (*write)(uint32_t addr, uint8_t *src, uint32_t len);
    int32_t (*erase)(uint32_t addr, uint32_t len);
};


struct flash_handle {
    struct flash_layout mem_layout;
    struct flash_operations ops;
};

struct image {
    uint8_t *buffer;
    uint32_t img_len;
    uint32_t checksum;
};

/**
 * We swap pages by sliding the first partition up 
 * into the second partition space. I.e. part0 has 
 * N + 1 sectors (1KB) and part1 has N sectors, the 
 * extra sector at the end of part0 is used to create 
 * a free space for swapping the images. I.e. slide 
 * sectors in part0 from [0-N] to [1-N+1], this will 
 * leave sector 0 empty. Now loop from K = 0 to N
 * swapping sector k of part1 with sector k of part0
 * and sector k + 1 with sector k of part1. 
 * 
 * This is thus a four step process we must ensure is 
 * power-loss safe:
 * 
 * 1. Erase sector k of part0 (intially junk)
 * 2. Copy sector k of part 1 to k of part0
 * 3. Erase k of part1
 * 4. Copy k+1 of part0 to k of part0
 * 
 * Need a trailer where we can store the status of 
 * each sector swap. 
 */
struct image_swap {
    uint32_t curr_addr;

}

/***********************
 * USER APIs
 **********************/

/**
 * @brief Swap image in partition 1 with image in partition 2
 * 
 * This function is called when the bootloader is entered. If a
 * new image is found, the image CRC is verified and the image is 
 * swapped from partition 2 into partition 1.
 * 
 * @param h_flash pointer to memory layout and operations handle
 * @param new_img pointer to new image buffer, len, and checksum
 * 
 */
int32_t bootloader_load_image(struct flash_handle *h_flash, struct image *new_img);


#endif