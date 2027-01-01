#include <stdio.h>
int main(void) {
    int x = 2147483647;
    x++;
    printf("%d\n", x);
    return 0;
}
// 期待: オーバーフロー
