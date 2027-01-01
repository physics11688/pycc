#include <stdio.h>
#include <stdlib.h>
int main(void) {
    int *p = malloc(3 * sizeof(int));
    p[3] = 1;
    return 0;
}
// 期待: 4行目で確保した 12 バイト
