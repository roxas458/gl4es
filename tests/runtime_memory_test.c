#include <assert.h>
#include <stdio.h>
#include "../src/gl/runtime_memory.h"

int main(void)
{
    assert(gl4es_valid_buffer_range(8, 0, 8));
    assert(gl4es_valid_buffer_range(8, 8, 0));
    assert(!gl4es_valid_buffer_range(8, 9, 0));
    assert(!gl4es_valid_buffer_range(8, -1, 1));
    assert(!gl4es_valid_buffer_range(8, 1, -1));
    assert(!gl4es_valid_buffer_range(INTMAX_MAX, INTMAX_MAX, 1));
    assert(!gl4es_valid_buffer_range(8, 4, INTMAX_MAX));
    assert(!gl4es_valid_buffer_range(-1, 0, 0));
    const char *parts[] = {"abc", "defgh"};
    int lengths[] = {2, -1};
    char *out = NULL;
    assert(gl4es_join_shader_source(2, parts, lengths, &out) == GL4ES_SOURCE_OK);
    assert(strcmp(out, "abdefgh") == 0);
    free(out);
    const char raw[] = {'x', 'y'};
    const char *rawparts[] = {raw};
    int rawlen[] = {2};
    assert(gl4es_join_shader_source(1, rawparts, rawlen, &out) == GL4ES_SOURCE_OK);
    assert(strcmp(out, "xy") == 0);
    free(out);
    assert(gl4es_join_shader_source(0, NULL, NULL, &out) == GL4ES_SOURCE_OK);
    assert(strcmp(out, "") == 0);
    free(out);
    out = NULL;
    assert(gl4es_join_shader_source(-1, NULL, NULL, &out) == GL4ES_SOURCE_INVALID);
    assert(gl4es_join_shader_source(1, NULL, NULL, &out) == GL4ES_SOURCE_INVALID);
    const char *bad[] = {NULL};
    assert(gl4es_join_shader_source(1, bad, NULL, &out) == GL4ES_SOURCE_INVALID);
    int huge[] = {INT_MAX - 1, 2};
    assert(gl4es_join_shader_source(2, parts, huge, &out) == GL4ES_SOURCE_OOM);
    assert(out == NULL);
    size_t bytes = 0;
    assert(gl4es_checked_rgba_size(3, 2, 4, &bytes) && bytes == 24);
    assert(gl4es_checked_rgba_size(3, 2, 8, &bytes) && bytes == 32);
    assert(gl4es_checked_rgba_size(0, 2, 4, &bytes) && bytes == 0);
    assert(!gl4es_checked_rgba_size(-1, 2, 4, &bytes));
    assert(!gl4es_checked_rgba_size(1, -1, 4, &bytes));
    assert(!gl4es_checked_rgba_size(1, 1, 3, &bytes));
    assert(!gl4es_checked_rgba_size(INT_MAX, 2, 4, &bytes));
    assert(!gl4es_checked_rgba_size(1024, INT_MAX, 8, &bytes));
    puts("23 runtime memory scenarios passed");
    return 0;
}
