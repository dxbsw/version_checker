#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define VERSION_CHECKER_PARTS_MAX_COUNT 4

#define VERSION_CHECKER_GET_PARTS_MACRO(_1, _2, _3, _4, _5, _6, _7, _8, NAME, ...) NAME

#define version_is_greater_parts(...) \
    VERSION_CHECKER_GET_PARTS_MACRO(__VA_ARGS__, \
                                    version_is_greater_parts4, \
                                    version_is_greater_parts_invalid, \
                                    version_is_greater_parts3)(__VA_ARGS__)

#define version_is_equal_parts(...) \
    VERSION_CHECKER_GET_PARTS_MACRO(__VA_ARGS__, \
                                    version_is_equal_parts4, \
                                    version_is_equal_parts_invalid, \
                                    version_is_equal_parts3)(__VA_ARGS__)

bool version_is_greater_parts3(uint32_t current_major,
                               uint32_t current_minor,
                               uint32_t current_patch,
                               uint32_t compare_major,
                               uint32_t compare_minor,
                               uint32_t compare_patch);

bool version_is_greater_parts4(uint32_t current_major,
                               uint32_t current_minor,
                               uint32_t current_patch,
                               uint32_t current_build,
                               uint32_t compare_major,
                               uint32_t compare_minor,
                               uint32_t compare_patch,
                               uint32_t compare_build);

bool version_is_greater_parts_invalid(void);

bool version_is_equal_parts3(uint32_t current_major,
                             uint32_t current_minor,
                             uint32_t current_patch,
                             uint32_t compare_major,
                             uint32_t compare_minor,
                             uint32_t compare_patch);

bool version_is_equal_parts4(uint32_t current_major,
                             uint32_t current_minor,
                             uint32_t current_patch,
                             uint32_t current_build,
                             uint32_t compare_major,
                             uint32_t compare_minor,
                             uint32_t compare_patch,
                             uint32_t compare_build);

bool version_is_equal_parts_invalid(void);

bool version_is_greater_string(const char *current_version, const char *compare_version);

bool version_is_equal_string(const char *current_version, const char *compare_version);

#ifdef __cplusplus
}
#endif
