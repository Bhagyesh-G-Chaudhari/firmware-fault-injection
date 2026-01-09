#pragma once

// Central list of fault points (add as you grow the project)
typedef enum {
    FI_FLASH_READ = 0,
    FI_FLASH_WRITE,
    FI_FLASH_ERASE,
    FI_UART_TX,
    FI_WATCHDOG_KICK,
    FI_IMAGE_VALIDATE,
    FI_BOOT_JUMP,
    FI_UPDATE_APPLY,
    FI_POINT_COUNT
} fi_point_t;

const char* fi_point_name(fi_point_t p);
int fi_point_from_name(const char* s); // returns -1 if unknown