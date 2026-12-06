#ifndef SCAN_H
#define SCAN_H
#include <stddef.h>
#include <stdint.h>

enum { USERS = 10000, THRESHOLD = 10 };
typedef struct {
    uint64_t timestamp;
    uint32_t user;
    uint8_t failed;
} Record;
typedef struct Node {
    Record record;
    struct Node *next;
} Node;

void scan_list(const Node *node, uint64_t *counts);
void scan_array(const Record *records, size_t n, uint64_t *counts);
Node *build_list(const Record *source, size_t n);
Record *build_array(const Record *source, size_t n);
void free_list(Node *node);
#endif
