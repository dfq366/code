#include <stdio.h>

/* 地址、节点数和结点关键字的最大取值范围。 */
#define MAX_ADDRESS 100000
#define MAX_NODES 100
#define MAX_KEY 10000

/* 静态链表中的一个结点。 */
typedef struct {
    int address; /* 结点地址 */
    int key;     /* 结点关键字 */
    int next;    /* 下一结点的地址，-1 表示链表结束 */
} Node;

int main(void)
{
    int head, n;                              /* 首结点地址和结点总数 */
    Node nodes[MAX_NODES];                    /* 保存输入的所有结点 */
    int index_by_address[MAX_ADDRESS];        /* 地址到结点下标的映射 */
    int kept[MAX_NODES];                      /* 保留结点在 nodes 中的下标 */
    int seen[MAX_KEY + 1] = {0};              /* 标记关键字的绝对值是否已出现 */
    int kept_count = 0;                       /* 保留结点的数量 */
    int i;

    /* 读入首结点地址和结点总数；输入无效时直接退出。 */
    if (scanf("%d %d", &head, &n) != 2) {
        return 0;
    }

    /* 初始化地址映射，-1 表示该地址不存在。 */
    for (i = 0; i < MAX_ADDRESS; ++i) {
        index_by_address[i] = -1;
    }

    /* 读入结点，并建立地址到数组下标的快速映射。 */
    for (i = 0; i < n; ++i) {
        scanf("%d %d %d", &nodes[i].address, &nodes[i].key, &nodes[i].next);
        index_by_address[nodes[i].address] = i;
    }

    /* 按 next 指针遍历链表，只保留首次出现的关键字绝对值。 */
    while (head != -1) {
        int index = index_by_address[head];
        int key;

        /* 链表中存在但未在输入结点中出现的地址视为结束。 */
        if (index == -1) {
            break;
        }

        key = nodes[index].key;
        /* 重复判断使用关键字的绝对值。 */
        if (key < 0) {
            key = -key;
        }

        if (!seen[key]) {
            seen[key] = 1;
            kept[kept_count++] = index;
        }
        /* 移动到下一结点。 */
        head = nodes[index].next;
    }

    /* 输出保留结点的数量及去重后的链表。 */
    printf("%d\n", kept_count);
    for (i = 0; i < kept_count; ++i) {
        Node *node = &nodes[kept[i]];
        /* 末尾结点的 next 为 -1，否则指向下一个保留结点。 */
        int next = (i + 1 < kept_count) ? nodes[kept[i + 1]].address : -1;

        if (next == -1) {
            printf("%05d %d -1\n", node->address, node->key);
        } else {
            printf("%05d %d %05d\n", node->address, node->key, next);
        }
    }

    return 0;
}