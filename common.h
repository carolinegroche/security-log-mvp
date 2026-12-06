#ifndef COMMON_H
#define COMMON_H
#include "scan.h"
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double now_ms(void)
{
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        perror("clock_gettime");
        exit(EXIT_FAILURE);
    }
    return 1000.0 * ts.tv_sec + ts.tv_nsec / 1e6;
}

static size_t input_size(const char *arg)
{
    char *end;
    if (*arg < '0' || *arg > '9')
        return 0;
    errno = 0;
    uintmax_t n = strtoumax(arg, &end, 10);
    return errno || *end || n > SIZE_MAX / sizeof(Record) ? 0 : (size_t)n;
}

static uint32_t next_random(uint32_t *state)
{
    *state ^= *state << 13;
    *state ^= *state >> 17;
    *state ^= *state << 5;
    return *state;
}

static Record *generate(size_t n, uint64_t *expected)
{
    Record *source = malloc(n * sizeof *source);
    if (!source)
        return NULL;
    uint32_t seed = 2026;
    for (size_t i = 0; i < n; ++i) {
        /* Modulo bounds the ID before it can index a counter. */
        uint32_t user = next_random(&seed) % USERS;
        uint8_t failed = next_random(&seed) % 5 == 0;
        source[i] = (Record){UINT64_C(1700000000) + i, user, failed};
        expected[user] += failed;
    }
    return source;
}

static uint64_t checksum(const uint64_t *counts)
{
    uint64_t result = 0;
    for (size_t i = 0; i < USERS; ++i)
        result += (i + 1) * counts[i];
    return result;
}
#endif
