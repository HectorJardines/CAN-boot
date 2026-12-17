#include "bootlioader.h"

/************************
 * STATIC DECLARATIONS
 ************************/
static int32_t bootloader_verify_image(struct image *new_image);
static int32_t bootloader_slide_page(void);


/*********************
 * USER APIs
 ********************/
int32_t bootloader_load_image(struct flash_handle *h_flash, struct image *new_img) {

}



/*************************
 * STATIC DEFINITIONS
 ************************/