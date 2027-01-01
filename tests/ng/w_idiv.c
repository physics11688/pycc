#include <stdio.h>
int main(void) {
    int a = 7, b = 2;
    double x = a / b;
    printf("%f\n", x);
    return 0;
}
// 期待: 小数は切り捨て
