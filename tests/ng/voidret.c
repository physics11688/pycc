#include <stdio.h>
void f(void) { return 1; }
int main(void) { f(); return 0; }
// 期待: void の関数は値を
