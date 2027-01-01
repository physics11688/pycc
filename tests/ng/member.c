#include <stdio.h>
struct P { int x; int y; };
int main(void) { struct P p = {1, 2}; return p.z; }
// 期待: メンバー: x, y
