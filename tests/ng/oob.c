#include <stdio.h>
int main(void) {
    int a[3] = {1, 2, 3};
    int s = 0;
    for (int i = 0; i <= 3; i++)
        s += a[i];
    printf("%d\n", s);
    return 0;
}
// 期待: 6行目: 配列 a の範囲外です (番号 3
