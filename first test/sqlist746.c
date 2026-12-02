#include <stdio.h>

#define MAXNUM 100

int main(void)
{
    int a, b;
    int L1[MAXNUM], L2[MAXNUM], L3[MAXNUM * 2];

    if (scanf("%d %d", &a, &b) != 2) {
        return 0;
    }

    /* 读入第一个有序线性表。 */
    for (int i = 0; i < a; i++) {
        scanf("%d", &L1[i]);
    }

    /* 读入第二个有序线性表。 */
    for (int i = 0; i < b; i++) {
        scanf("%d", &L2[i]);
    }

    int i = 0;
    int j = 0;
    int count = 0;

    /*
     * 同时遍历两个有序表。
     * 每次取较小元素，重复元素则只保留一次。
     */
    while (i < a && j < b) {
        int value;

        if (L1[i] <= L2[j]) {
            value = L1[i];
            i++;
        } else {
            value = L2[j];
            j++;
        }

        if (count == 0 || L3[count - 1] != value) {
            L3[count++] = value;
        }
    }

    /* L1 有剩余元素时依次合并。 */
    while (i < a) {
        if (count == 0 || L3[count - 1] != L1[i]) {
            L3[count++] = L1[i];
        }
        i++;
    }

    /* L2 有剩余元素时依次合并。 */
    while (j < b) {
        if (count == 0 || L3[count - 1] != L2[j]) {
            L3[count++] = L2[j];
        }
        j++;
    }

    /* 输出合并去重后的结果，不在末尾添加多余空格。 */
    for (int k = 0; k < count; k++) {
        if (k > 0) {
            printf(" ");
        }
        printf("%d", L3[k]);
    }

    printf("\n");
    return 0;
}
