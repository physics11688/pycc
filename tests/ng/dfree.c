#include <stdio.h>
#include <stdlib.h>
int main(void) {
    int *p = malloc(4);
    free(p);
    free(p);
    return 0;
}
// 期待: 2 回 free
