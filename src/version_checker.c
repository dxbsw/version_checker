#include "version_checker.h"

#include <ctype.h>
#include <errno.h>
#include <stdlib.h>

#include "esp_log.h"

static const char *TAG = "VERSION_CHECKER";

static bool version_parse_string(const char *version, uint32_t *parts, size_t *part_count)
{
    size_t count = 0;
    const char *cursor = version;

    if (version == NULL || parts == NULL || part_count == NULL || version[0] == 0) {
        return false;
    }

    while (*cursor != 0) {
        char *end_ptr = NULL;
        unsigned long value = 0;

        if (!isdigit((unsigned char)*cursor) || count >= VERSION_CHECKER_PARTS_MAX_COUNT) {
            return false;
        }

        errno = 0;
        value = strtoul(cursor, &end_ptr, 10);
        if (errno != 0 || end_ptr == cursor || value > UINT32_MAX) {
            return false;
        }

        parts[count++] = (uint32_t)value;

        if (*end_ptr == 0) {
            break;
        }

        if (*end_ptr != '.') {
            return false;
        }

        cursor = end_ptr + 1;
        if (*cursor == 0) {
            return false;
        }
    }

    *part_count = count;
    return true;
}

static bool version_is_supported_part_count(size_t part_count)
{
    return part_count == 3 || part_count == 4;
}

static bool version_compare_parts(const uint32_t *current_parts,
                                  const uint32_t *compare_parts,
                                  size_t part_count)
{
    for (size_t index = 0; index < part_count; index++) {
        uint32_t current_value = current_parts[index];
        uint32_t compare_value = compare_parts[index];

        if (current_value != compare_value) {
            return current_value > compare_value;
        }
    }

    return false;
}

static bool version_parts_equal(const uint32_t *current_parts,
                                const uint32_t *compare_parts,
                                size_t part_count)
{
    for (size_t index = 0; index < part_count; index++) {
        if (current_parts[index] != compare_parts[index]) {
            return false;
        }
    }

    return true;
}

static bool version_parse_string_pair(const char *current_version,
                                      const char *compare_version,
                                      uint32_t *current_parts,
                                      uint32_t *compare_parts,
                                      size_t *part_count)
{
    size_t current_count = 0;
    size_t compare_count = 0;

    if (!version_parse_string(current_version, current_parts, &current_count)) {
        return false;
    }

    if (!version_parse_string(compare_version, compare_parts, &compare_count)) {
        return false;
    }

    if (!version_is_supported_part_count(current_count) || !version_is_supported_part_count(compare_count)) {
        ESP_LOGE(TAG, "仅支持 3 位或 4 位版本号");
        return false;
    }

    if (current_count != compare_count) {
        ESP_LOGE(TAG, "版本号位数必须相同");
        return false;
    }

    *part_count = current_count;
    return true;
}

bool version_is_greater_parts3(uint32_t current_major,
                               uint32_t current_minor,
                               uint32_t current_patch,
                               uint32_t compare_major,
                               uint32_t compare_minor,
                               uint32_t compare_patch)
{
    const uint32_t current_parts[3] = {current_major, current_minor, current_patch};
    const uint32_t compare_parts[3] = {compare_major, compare_minor, compare_patch};

    return version_compare_parts(current_parts, compare_parts, 3);
}

bool version_is_greater_parts4(uint32_t current_major,
                               uint32_t current_minor,
                               uint32_t current_patch,
                               uint32_t current_build,
                               uint32_t compare_major,
                               uint32_t compare_minor,
                               uint32_t compare_patch,
                               uint32_t compare_build)
{
    const uint32_t current_parts[4] = {current_major, current_minor, current_patch, current_build};
    const uint32_t compare_parts[4] = {compare_major, compare_minor, compare_patch, compare_build};

    return version_compare_parts(current_parts, compare_parts, 4);
}

bool version_is_greater_parts_invalid(void)
{
    ESP_LOGE(TAG, "版本号位数必须相同");
    return false;
}

bool version_is_equal_parts3(uint32_t current_major,
                             uint32_t current_minor,
                             uint32_t current_patch,
                             uint32_t compare_major,
                             uint32_t compare_minor,
                             uint32_t compare_patch)
{
    const uint32_t current_parts[3] = {current_major, current_minor, current_patch};
    const uint32_t compare_parts[3] = {compare_major, compare_minor, compare_patch};

    return version_parts_equal(current_parts, compare_parts, 3);
}

bool version_is_equal_parts4(uint32_t current_major,
                             uint32_t current_minor,
                             uint32_t current_patch,
                             uint32_t current_build,
                             uint32_t compare_major,
                             uint32_t compare_minor,
                             uint32_t compare_patch,
                             uint32_t compare_build)
{
    const uint32_t current_parts[4] = {current_major, current_minor, current_patch, current_build};
    const uint32_t compare_parts[4] = {compare_major, compare_minor, compare_patch, compare_build};

    return version_parts_equal(current_parts, compare_parts, 4);
}

bool version_is_equal_parts_invalid(void)
{
    ESP_LOGE(TAG, "版本号位数必须相同");
    return false;
}

bool version_is_greater_string(const char *current_version, const char *compare_version)
{
    uint32_t current_parts[VERSION_CHECKER_PARTS_MAX_COUNT] = {0};
    uint32_t compare_parts[VERSION_CHECKER_PARTS_MAX_COUNT] = {0};
    size_t part_count = 0;

    if (!version_parse_string_pair(current_version, compare_version, current_parts, compare_parts, &part_count)) {
        return false;
    }

    return version_compare_parts(current_parts, compare_parts, part_count);
}

bool version_is_equal_string(const char *current_version, const char *compare_version)
{
    uint32_t current_parts[VERSION_CHECKER_PARTS_MAX_COUNT] = {0};
    uint32_t compare_parts[VERSION_CHECKER_PARTS_MAX_COUNT] = {0};
    size_t part_count = 0;

    if (!version_parse_string_pair(current_version, compare_version, current_parts, compare_parts, &part_count)) {
        return false;
    }

    return version_parts_equal(current_parts, compare_parts, part_count);
}
