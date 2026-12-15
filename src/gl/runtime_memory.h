#ifndef GL4ES_RUNTIME_MEMORY_H
#define GL4ES_RUNTIME_MEMORY_H

#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Use subtraction after validating the offset to avoid signed overflow. */
static inline int gl4es_valid_buffer_range(intmax_t capacity, intmax_t offset, intmax_t length)
{
    return capacity >= 0 && offset >= 0 && length >= 0 &&
           offset <= capacity && length <= capacity - offset;
}

enum gl4es_source_result {
    GL4ES_SOURCE_OK,
    GL4ES_SOURCE_INVALID,
    GL4ES_SOURCE_OOM
};

/* The conversion pipeline uses int-sized lengths. Keep room for the NUL. */
static inline enum gl4es_source_result gl4es_join_shader_source(
    int count, const char *const *strings, const int *lengths, char **result)
{
    size_t total = 0, pos = 0;
    char *joined;
    if (count < 0 || (count && !strings))
        return GL4ES_SOURCE_INVALID;
    for (int i = 0; i < count; ++i) {
        size_t n;
        if (!strings[i])
            return GL4ES_SOURCE_INVALID;
        n = lengths && lengths[i] >= 0 ? (size_t)lengths[i] : strlen(strings[i]);
        if (n > (size_t)INT_MAX - 1 - total)
            return GL4ES_SOURCE_OOM;
        total += n;
    }
    joined = (char *)malloc(total + 1);
    if (!joined)
        return GL4ES_SOURCE_OOM;
    for (int i = 0; i < count; ++i) {
        size_t n = lengths && lengths[i] >= 0 ? (size_t)lengths[i] : strlen(strings[i]);
        memcpy(joined + pos, strings[i], n);
        pos += n;
    }
    joined[pos] = '\0';
    *result = joined;
    return GL4ES_SOURCE_OK;
}

#endif
