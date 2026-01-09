#pragma once
#include <stdint.h>
#include "fi/fi.h"

typedef struct {
    fi_ctx_t fi;
} platform_ctx_t;

platform_ctx_t* platform_get(void);
