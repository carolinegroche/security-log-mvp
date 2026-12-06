#define _POSIX_C_SOURCE 200809L
#include "scan.h"
#include <stdlib.h>

void scan_list(const Node *node, uint64_t *counts)
{
    for (; node; node = node->next)
        if (node->record.failed)
            ++counts[node->record.user];
}

void free_list(Node *node)
{
    while (node) {
        Node *next = node->next;
        free(node);
        node = next;
    }
}

Node *build_list(const Record *source, size_t n)
{
    Node *head = NULL;
    Node **tail = &head;
    for (size_t i = 0; i < n; ++i) {
        Node *node = malloc(sizeof *node);
        if (!node) {
            free_list(head);
            return NULL;
        }
        *node = (Node){source[i], NULL};
        *tail = node;
        tail = &node->next;
    }
    return head;
}

#ifndef PAIRED
#define USE_LIST
#include "standalone.h"
#endif
