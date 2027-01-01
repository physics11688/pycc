#include <stdio.h>
#include <stdlib.h>
struct M { int n; int hp[]; };
int main(void) {
    struct M m = {1, {2, 3}};
    return 0;
}
// 期待: 初期値は書けません
