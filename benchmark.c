#define _POSIX_C_SOURCE 200809L
#include "common.h"
#include <string.h>

enum { TRIALS = 10 };

int main(int argc, char **argv)
{
    size_t n = argc == 2 ? input_size(argv[1]) : 0;
    if (!n) {
        fprintf(stderr, "Usage: %s RECORD_COUNT (positive integer)\n", argv[0]);
        return EXIT_FAILURE;
    }
    uint64_t expected[USERS] = {0};
    uint64_t counts[USERS];
    Record *source = generate(n, expected);
    if (!source) {
        fputs("Could not allocate input\n", stderr);
        return EXIT_FAILURE;
    }
    double start = now_ms();
    Node *list = build_list(source, n);
    double list_build = now_ms() - start;
    start = now_ms();
    Record *array = build_array(source, n);
    double array_build = now_ms() - start;
    free(source);
    int ok = list && array;
    if (!ok)
        fputs("Could not build record storage\n", stderr);
    if (ok) {
        fprintf(stderr, "n=%zu node_bytes=%zu record_bytes=%zu list_allocations=%zu array_allocations=1 list_build_ms=%.6f array_build_ms=%.6f\n",
                n, sizeof(Node), sizeof(Record), n, list_build, array_build);
        puts("records,trial,version,scan_ms,checksum");
    }
    /* Trial zero warms each representation. Reverse order on alternating pairs. */
    for (int trial = 0; ok && trial <= TRIALS; ++trial) {
        for (int position = 0; position < 2; ++position) {
            int use_array = (trial + position) % 2;
            memset(counts, 0, sizeof counts);
            start = now_ms();
            if (use_array)
                scan_array(array, n, counts);
            else
                scan_list(list, counts);
            double elapsed = now_ms() - start;
            if (memcmp(counts, expected, sizeof counts) != 0) {
                fputs("Incorrect results\n", stderr);
                ok = 0;
                break;
            }
            if (trial)
                printf("%zu,%d,%s,%.6f,%" PRIu64 "\n", n, trial,
                       use_array ? "array" : "list", elapsed, checksum(counts));
        }
    }
    free_list(list);
    free(array);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
