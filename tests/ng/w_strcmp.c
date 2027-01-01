#include <stdio.h>
int main(void) {
    char s[] = "a";
    if (s == "a") printf("a\n");
    return 0;
}
// 期待: strcmp(a, b) ==
