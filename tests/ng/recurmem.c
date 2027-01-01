#include <stdio.h>
int f(int n) { int a[9]; a[0] = n; return f(a[0] + 1) + 1; }
int main(void) { return f(0); }
// 期待: スタックオーフロー
