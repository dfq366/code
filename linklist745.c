#include <stdio.h>

#define MAX_ADDRESS 100000
#define MAX_NODES 100
#define MAX_KEY 10000

typedef struct {
    int address;
    int key;
    int next;
} Node;

int main(void)
{
    int head, n;
    Node nodes[MAX_NODES];
    int index_by_address[MAX_ADDRESS];
    int kept[MAX_NODES];
    int seen[MAX_KEY + 1] = {0};
    int kept_count = 0;
    int i;

    if (scanf("%d %d", &head, &n) != 2) {
        return 0;
    }

    for (i = 0; i < MAX_ADDRESS; ++i) {
        index_by_address[i] = -1;
    }

    for (i = 0; i < n; ++i) {
        scanf("%d %d %d", &nodes[i].address, &nodes[i].key, &nodes[i].next);
        index_by_address[nodes[i].address] = i;
    }

    while (head != -1) {
        int index = index_by_address[head];
        int key;

        if (index == -1) {
            break;
        }

        key = nodes[index].key;
        if (key < 0) {
            key = -key;
        }

        if (!seen[key]) {
            seen[key] = 1;
            kept[kept_count++] = index;
        }
        head = nodes[index].next;
    }

    printf("%d\n", kept_count);
    for (i = 0; i < kept_count; ++i) {
        Node *node = &nodes[kept[i]];
        int next = (i + 1 < kept_count) ? nodes[kept[i + 1]].address : -1;

        if (next == -1) {
            printf("%05d %d -1\n", node->address, node->key);
        } else {
            printf("%05d %d %05d\n", node->address, node->key, next);
        }
    }

    return 0;
}