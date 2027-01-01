#include <stdio.h>
int main(void) {
    int a[3];
    a[0] = 1;
    printf("%d\n", a[1]);
    return 0;
}
// 期待: まだ値を入れていない
