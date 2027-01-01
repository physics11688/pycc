#include <stdio.h>
int *f(void) { int x = 1; int *p = &x; return p; }
int main(void) { int *p = f(); printf("%d\n", *p); return 0; }
// 期待: 終わった関数のローカル変数
