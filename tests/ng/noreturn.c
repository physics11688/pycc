#include <stdio.h>
int f(int x) { if (x) return 1; }
int main(void) { printf("%d\n", f(0)); return 0; }
// 期待: return しないまま
