#include <stdio.h>
int main(void) {
    char *s = "abc";
    s[0] = 'X';
    return 0;
}
// 期待: char s[] = "abc"
