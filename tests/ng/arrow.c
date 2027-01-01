#include <stdio.h>
struct P { int x; };
int main(void) { struct P p = {1}, *q = &p; return q.x; }
// 期待: -> に変えます
