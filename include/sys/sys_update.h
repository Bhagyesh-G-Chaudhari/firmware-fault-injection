#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "sys_boot.h"

// Simulated "apply update" to inactive slot (writes image, updates CRC/size, activates it)
bool update_apply_to_inactive(const uint8_t* new_img, uint32_t size, boot_meta_t* m);
