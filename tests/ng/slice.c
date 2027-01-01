#include <stdio.h>
int main(void) {
    int a[3] = {1,2,3};
    int b = a[0:2];
    return 0;
}
// 期待: スライス
