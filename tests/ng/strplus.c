#include <stdio.h>
int main(void) {
    char a[] = "x", b[] = "y";
    char *c = a + b;
    return 0;
}
// 期待: strcat
