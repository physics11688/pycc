#include <stdio.h>
int main(void) {
    const int x = 1;
    x = 2;
    return 0;
}
// 期待: const が付いている
