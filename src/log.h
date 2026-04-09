#pragma once

#include <stdio.h>

#define LOG_INFO(fmt, ...)                                                                                                                                     \
    do                                                                                                                                                         \
    {                                                                                                                                                          \
        fprintf(stdout, "[INFO] " fmt "\n", ##__VA_ARGS__);                                                                                                    \
    }                                                                                                                                                          \
    while (0)

#define LOG_ERROR(fmt, ...)                                                                                                                                    \
    do                                                                                                                                                         \
    {                                                                                                                                                          \
        fprintf(stderr, "[ERROR] %s:%d: " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__);                                                                        \
    }                                                                                                                                                          \
    while (0)

#ifdef ENABLE_DEBUG_LOGGING
#define LOG_DEBUG(fmt, ...)                                                                                                                                    \
    do                                                                                                                                                         \
    {                                                                                                                                                          \
        fprintf(stderr, "[DEBUG] %s:%d (%s): " fmt "\n", __FILE__, __LINE__, __func__, ##__VA_ARGS__);                                                         \
    }                                                                                                                                                          \
    while (0)
#else
#define LOG_DEBUG(fmt, ...)                                                                                                                                    \
    do                                                                                                                                                         \
    {                                                                                                                                                          \
    }                                                                                                                                                          \
    while (0)
#endif
