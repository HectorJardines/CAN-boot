#include "bootloader.h"
#include "bootloader_flash.h"

#include "string.h"

/*********************
 * MACROS
 *******************/
#define FLASH_GET_SECTOR_ADDR(base, sector) (base + (sector * FLASH_SECTOR_SIZE))

/************************
 * STATIC DECLARATIONS
 ************************/
static uint8_t swap_in_progress(void);
static uint8_t new_image_detected(void);
static uint8_t image_needs_reverted(void);

static int32_t bootloader_swap_sectors(uint32_t sect1_addr, uint32_t sect2_addr);
static int32_t bootloader_move_partition(void);
static int32_t bootloader_swap_partitions(struct partition_trailer *part_trailer);


static struct partition_trailer part0_trail;
static struct partition_trailer part1_trail;
/*********************
 * USER APIs
 ********************/

/**
 * @brief Initialize the bootloader
 * 
 * Loads the necessary flash metadata into
 * memory. Metadata is stored in the flash 
 * partition sectors, we load both of these 
 * into memory.
 * 
 * @return 0 on successful metadata laod, else -ERR
 */
int32_t bootloader_init(void) {
    uint8_t *metadata_buf = (uint8_t *)&part0_trail;
    uint32_t addr = FLASH_GET_SECTOR_ADDR(APP_PART1_BASE, APP_PART1_TRAIL_SECT);
    _flash_read(addr, metadata_buf, sizeof(struct partition_trailer));

    metadata_buf = (uint8_t *)&part1_trail;
    addr = FLASH_GET_SECTOR_ADDR(APP_PART1_BASE, APP_PART2_TRAIL_SECT);
    _flash_read(addr, metadata_buf, sizeof(struct partition_trailer));

    if (swap_in_progress()) {

    } else if (new_image_detected()) {
        
    } else if (image_needs_reverted()) {

    }
}


/**
 * @brief 
 * 
 * 
 * 
 * 
 * 
 */
int32_t bootloader_load_image(struct image *new_img) {

}



/*************************
 * STATIC DEFINITIONS
 ************************/

/** 
 * @brief Checks if image swap was in progress
 * 
 * 
 * 
 */
static uint8_t swap_in_progress(void) {

}


/** 
 * @brief Checks if new image has been detected
 * 
 * 
 * 
 */
static uint8_t new_image_detected(void) {

}


/** 
 * @brief Checks if loaded image needs to be reverted
 * 
 * 
 * 
 */
static uint8_t image_needs_reverted(void) {

}


/**
 * @brief Moves one sectors flash contents into another sector
 * 
 * This function moves sectors in flash memory by, 
 * in this order, erasing memory at sect2_addr,
 * copying data from sect1_addr into freshly erased
 * sect2_addr, and reading back the content written 
 * to sect2_addr verifying it matches the expected content.
 * 
 * @param sect1_addr address of sector 1
 * @param sect2_addr address of sector 2
 * 
 * @return 0 if sectors swapped successfully, else -ERR
 */
static int32_t bootloader_move_sector(uint32_t sect1_addr, uint32_t sect2_addr) {

}


/**
 * @brief Moves each sector in partition 0 over by 1 sector
 * 
 * This function effectively slides the partition from sectors
 * [0,N] over to sectors [1, N+1]. Leaving an empty sector in which 
 * the contents of partition 2 will begin to be swapped to.
 * 
 * @param h_flash
 * 
  * @return 0 if partition moved successfully, else -ERR
 */
static int32_t bootloader_move_partition(void) {

}


/**
 * @brief Swaps parition 0/1 of flash memory
 * 
 * This function swaps the image in partition 0 with the 
 * image in partition 1. The function utilizes one of the
 * partition trailers to track the progress of the swap. 
 * Each partition trailer holds progress arrays for the move 
 * and swap phases of th bootloader.
 * 
 * @note When we revert an image we use part0's trailer, 
 * otherwise we use th trailer for part1.
 * 
 * @param h_flash
 * @param part_trailer
 * 
 * @return 0 if partition swapped successfully, else -ERR
 */
static int32_t bootloader_swap_partitions(struct partition_trailer *part_trailer) {

}
