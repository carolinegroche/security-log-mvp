# Security Log Scanning in C

This project counts failed logins per user in a reproducible synthetic security log. Both implementations flag users with at least 10 failures. The baseline allocates a linked-list node per record. The optimized version stores the same records in one contiguous array.

## Build and run

Use GCC on Linux or WSL.

```sh
gcc -Wall -Wextra -Werror -O2 baseline.c -o baseline
gcc -Wall -Wextra -Werror -O2 optimized.c -o optimized
./baseline 100000 > baseline-output.csv
./optimized 100000 > optimized-output.csv
diff -u baseline-output.csv optimized-output.csv
```

Pass a positive integer for the number of records. Standard output starts with the record count and checksum, then prints a `user_id,failed_logins` header and one row per flagged user. The scan duration goes to standard error. The generator uses seed 2026, 10,000 user IDs and an approximately 20% failure rate.

The following is the expected standard output for `./optimized 1`. Timing is written separately to standard error.

```text
records=1 checksum=613
user_id,failed_logins
```

## Run the paired benchmark

```sh
./run-benchmarks.sh
```

The script checks the standalone outputs, then writes fresh trial CSVs and construction timings to `benchmark-results/`. To run the paired benchmark manually:

```sh
for level in 0 2 3; do
  gcc -Wall -Wextra -Werror -O"$level" -DPAIRED benchmark.c baseline.c optimized.c -o benchmark
  for n in 100000 1000000 5000000; do
    ./benchmark "$n" > "O${level}-${n}.csv"
  done
done
```

The benchmark runs one warm-up and ten recorded scans per representation, alternating which runs first. It clears counters before each scan and compares all 10,000 counters with reference totals afterward. Its CSV columns are record count, trial, version, scan time in milliseconds, and checksum. Construction times and allocation counts go to standard error. The `evidence/` folder contains captured runs, host information, and local GCC assembly excerpts.

## Inspect assembly

In [Compiler Explorer](https://godbolt.org/), paste the types from `scan.h` and the two scan functions, then choose C, an x86-64 GCC compiler and `-O2`. For the corresponding local assembly, run:

```sh
gcc -O2 -DPAIRED -masm=intel -S baseline.c -o baseline.s
gcc -O2 -DPAIRED -masm=intel -S optimized.c -o optimized.s
```

## Unit 11 results and feedback

The original -O2 runs are retained in `evidence/` and match the MVP analysis report.

| Original records | Linked-list median (ms) | Array median (ms) | Speedup |
| ---: | ---: | ---: | ---: |
| 100,000 | 0.260 | 0.166 | 1.57× |
| 1,000,000 | 2.831 | 2.068 | 1.37× |
| 5,000,000 | 14.430 | 10.566 | 1.37× |

The instructor requested both source files and the README to verify the builds and memory cleanup. `baseline.c` and `optimized.c` build as independent executables using the shared headers. The baseline frees partial lists after allocation failure and releases all nodes after the scan. The array checks the requested size and releases its contiguous buffer. Both free the generated source records after constructing their scan representation.
