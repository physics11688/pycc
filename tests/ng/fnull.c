#include <stdio.h>
int main(void) {
    FILE *fp = fopen("/no/such", "r");
    char b[9];
    fgets(b, 9, fp);
    return 0;
}
// 期待: NULL です
