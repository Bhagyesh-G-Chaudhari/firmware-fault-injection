#define _POSIX_C_SOURCE 200809L
#include "platform/plat_time.h"
#include <time.h>

uint64_t plat_time_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000ULL + (uint64_t)(ts.tv_nsec / 1000000ULL);
}
