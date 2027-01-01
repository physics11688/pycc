#include <stdio.h>
#include <stdlib.h>
int main(void) {
    int *p = malloc(4);
    *p = 1;
    free(p);
    printf("%d\n", *p);
    return 0;
}
// 期待: free したあと
