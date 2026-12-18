#ifndef _BOOTLOADER_H
#define _BOOTLOADER_H

#include "stdint.h"
#include "bootloader_cnf.h"

/********************
 * FIXED MACROS
 *******************/
// flags will toggle between 0xFFFF (reset) and 0xBEEF (set)
#define MAGIC_NUMBER        (0xBEEF)

#define MOVE_PROG_ARR_LEN   (MAX_PARTITION_LEN)
#define SWAP_PROG_ARR_LEN   (MAX_PARTITION_LEN * 2U)

/***********************
 * STRUCTS
 **********************/
struct image {
    uint32_t checksum;
    uint32_t img_len;
    uint8_t *buffer;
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
struct partition_trailer {
    uint16_t new_img;                               /* 0xFFFF = no new image, 0xBEEF = new image */
    uint16_t swap_complete;                         /* 0xFFFF = swap in progrress, 0xBEEF = swap complete; only valid if new_img = 0xBEEF */
    uint16_t img_confirmed;                         /* Image has loaded and is valid when = 0xBEEF */
    uint16_t reboot_counter[MAX_REBOOT_CNT];        /* One entry set to 0xBEEF on each set on each reboot, when all set, revert image */

    uint16_t move_progress[MOVE_PROG_ARR_LEN];      /* Entry set to 0xBEEF on completion of each part0 move step */
    uint16_t swap_progress[SWAP_PROG_ARR_LEN];      /* Entry set to 0xBEEF on completion of each part1 swap step */
};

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
int32_t bootloader_load_image(struct image *new_img);

#endif