#include <stdio.h>
int main(void) {
    int x = 1;
    if (x) { x = 2; }
    elif (x == 3) { x = 4; }
    return 0;
}
// 期待: else if
