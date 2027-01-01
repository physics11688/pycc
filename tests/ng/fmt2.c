#include <stdio.h>
int main(void) {
    printf("%d %% %.2f|%.2f\n", 1, 2.0, 3);
    return 0;
}
// 期待: %.2f は小数用
