#include "common.h"
#include <string.h>

int main(int argc, char **argv)
{
    size_t n = argc == 2 ? input_size(argv[1]) : 0;
    if (!n) {
        fprintf(stderr, "Usage: %s RECORD_COUNT (positive integer)\n", argv[0]);
        return EXIT_FAILURE;
    }
    uint64_t expected[USERS] = {0};
    uint64_t counts[USERS] = {0};
    Record *source = generate(n, expected);
    if (!source) {
        fputs("Could not allocate input\n", stderr);
        return EXIT_FAILURE;
    }
#ifdef USE_LIST
    Node *data = build_list(source, n);
#else
    Record *data = build_array(source, n);
#endif
    free(source);
    if (!data) {
        fputs("Could not build record storage\n", stderr);
        return EXIT_FAILURE;
    }

    double start = now_ms();
#ifdef USE_LIST
    scan_list(data, counts);
#else
    scan_array(data, n, counts);
#endif
    double elapsed = now_ms() - start;
#ifdef USE_LIST
    free_list(data);
#else
    free(data);
#endif
    if (memcmp(counts, expected, sizeof counts) != 0) {
        fputs("Incorrect results\n", stderr);
        return EXIT_FAILURE;
    }
    fprintf(stderr, "scan_ms=%.6f\n", elapsed);
    printf("records=%zu checksum=%" PRIu64 "\nuser_id,failed_logins\n",
           n, checksum(counts));
    for (size_t i = 0; i < USERS; ++i)
        if (counts[i] >= THRESHOLD)
            printf("%zu,%" PRIu64 "\n", i, counts[i]);
    return EXIT_SUCCESS;
}
