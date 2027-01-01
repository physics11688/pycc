#include <stdio.h>
#include <stdlib.h>
int cmp(const void *a, const void *b) { *(const int *)a; }
int main(void) {
    int a[2] = {2, 1};
    qsort(a, 2, sizeof(int), cmp);
    return 0;
}
// 期待: return しないまま終わった
