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

    /*
     * 从首结点开始，沿着结点的 next 地址不断向后遍历。
     * head 保存当前结点地址；循环条件 head != -1 表示链表尚未结束。
     * 遍历时只保留关键字绝对值第一次出现的结点，重复结点会被删除。
     */
    while (head != -1) {
        /*
         * 用当前结点地址 head 从映射数组中查找其在 nodes 数组中的下标。
         * 例如 head 为 1001，则 index_by_address[1001] 保存结点的实际下标。
         */
        int index = index_by_address[head];
        int key;

        /*
         * index 等于 -1，说明 head 指向的地址不存在于输入结点中。
         * 这可能是结点缺失或链表提前断链，此时无法继续遍历。
         */
        if (index == -1) {
            break;
        }

        /*
         * 取出当前结点的关键字。正数和负数使用相同的绝对值判断重复，
         * 例如 21 和 -21 都代表相同的关键字 21。
         */
        key = nodes[index].key;
        if (key < 0) {
            key = -key;
        }

        /*
         * seen[key] == 0 表示这个绝对值之前没有出现过。
         * 先标记为已出现，再把当前结点下标存入 kept 数组，
         * kept_count 同时增加，表示保留结点数量加一。
         */
        if (!seen[key]) {
            seen[key] = 1;
            kept[kept_count++] = index;
        }

        /*
         * 当前结点处理完毕后，head 更新为当前结点的 next 地址。
         * 下一次循环会查找并处理这个地址对应的结点；
         * 如果 next 为 -1，则下次循环结束。
         */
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