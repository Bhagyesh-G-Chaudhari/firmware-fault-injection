#include "platform/plat_time.h"
#include <windows.h>

uint64_t plat_time_ms(void) {
    static LARGE_INTEGER freq = {0};
    static int inited = 0;

    LARGE_INTEGER counter;
    if (!inited) {
        QueryPerformanceFrequency(&freq);
        inited = 1;
    }
    QueryPerformanceCounter(&counter);

    // Convert ticks to ms
    return (uint64_t)((counter.QuadPart * 1000ULL) / (uint64_t)freq.QuadPart);
}
