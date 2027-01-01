#include <stdio.h>
int *f(void) { int a[3] = {1}; return a; }
int main(void) { f(); return 0; }
// 期待: ローカル変数の場所
