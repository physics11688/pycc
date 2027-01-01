#include <stdio.h>
void f(int *p, int i) { int b[5] = {0}; b[i] = *p; }
int main(void) { int x = 3; f(&x, 5); return 0; }
// 期待: i = 5
