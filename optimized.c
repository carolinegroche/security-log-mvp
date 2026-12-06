#define _POSIX_C_SOURCE 200809L
#include "scan.h"
#include <stdlib.h>
#include <string.h>

void scan_array(const Record *records, size_t n, uint64_t *counts)
{
    for (size_t i = 0; i < n; ++i)
        if (records[i].failed)
            ++counts[records[i].user];
}

Record *build_array(const Record *source, size_t n)
{
    if (n > SIZE_MAX / sizeof *source)
        return NULL;
    Record *records = malloc(n * sizeof *records);
    if (records)
        memcpy(records, source, n * sizeof *records);
    return records;
}

#ifndef PAIRED
#include "standalone.h"
#endif
