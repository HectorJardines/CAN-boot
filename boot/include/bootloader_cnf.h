#ifndef BOOTLOADER_CONFIG_H
#define BOOTLOADER_CONFIG_H

/**
 * @brief Amount of reboots before image swap is reverted
 * 
 * The bootloader utilizes automatic image recovery in the 
 * case that the image has not been confirmed to be 
 * valid after MAX_REBOOT_CNT reboots of the device.
 */
#define MAX_REBOOT_CNT          (5U)

/**
 * @brief The number of sectors in the larger partition
 * 
 * The flash memory on the device should be split into 
 * 3 regions. The bootloader, application, and backup 
 * regions. The application region (partition 1) will be 
 * the largest region as it will include an additional empty
 * sector that will be used as scratch space when performing
 * the swap-using-move partition swap.
 * 
 */
#define MAX_PARTITION_LEN       (29U)

/**
 * @brief Application partition trailer sectors
 * 
 * By default, the bootloader expects the trailer for
 * each partition to be at the last sector of the 
 * partition. Since we do not swap the trailers (for now), 
 * we will only swap sectors [0, APP_PARTITION_TRAILX_SECT - 1]
 * 
 */
#define APP_PART1_TRAIL_SECT   (MAX_PARTITION_LEN)
#define APP_PART2_TRAIL_SECT   (APP_PART1_TRAIL_SECT - 1)

/**
 * @brief The size of each flash sector
 * 
 * For the current implementation of the bootloader,
 * each sector is required to be of the same size. This
 * is because the swap is performed using the swap-using-move
 * algorithm.
 */
#define FLASH_SECTOR_SIZE       (1024U)



/**
 * @brief Partition 1 base address
 * 
 * Flash address where the first partition begins
 */
#define APP_PART1_BASE          (0x08001000U)
#define APP_PART1_LEN           (MAX_PARTITION_LEN * FLASH_SECTOR_SIZE)

/**
 * @brief Partition 2 base address
 * 
 * Flash address where the second partition begins
 */
#define APP_PART2_BASE          (APP_PART1_BASE + APP_PART1_LEN)
#define APP_PART2_LEN           ((MAX_PARTITION_LEN - 1) * FLASH_SECTOR_SIZE)


#endif