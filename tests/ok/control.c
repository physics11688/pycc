#include <stdio.h>
#include <stdlib.h>
int f(int n) { switch (n) { case 1: return 10; case 2: case 3: return 20; default: return -1; } }
static int counter(void) { static int c = 100; return c++; }
int g = 3; int *gp = &g; char *names[] = {"one", "two", "three"}; int tbl[2][3] = {{1,2,3},{4,5}}; 
int fact(int n) { return n <= 1 ? 1 : n * fact(n - 1); }
int is_even(int n); int is_odd(int n) { return n == 0 ? 0 : is_even(n - 1); }
int is_even(int n) { return n == 0 ? 1 : is_odd(n - 1); }
int side(int v) { printf("<%d>", v); return v; }
#define MAX(a,b) ((a)>(b)?(a):(b))
#define SQ(x) ((x)*(x))
#define STR(x) #x
#define CAT(a,b) a##b
#define N 5
#if N > 3 && defined(SQ)
#define MSG "big"
#else
#define MSG "small"
#endif
int main(void) {
    for (int i = 0; i < 5; i++) printf("%d ", f(i));
    puts("");
    for (int i = 0; i < 6; i++) { switch (i) { case 1: continue; case 3: break; default: printf("i%d ", i); } if (i == 4) break; printf("e%d ", i); }
    puts("");
    int n = 0; do { n++; if (n == 2) continue; if (n > 5) break; printf("%d,", n); } while (n < 10);
    puts("");
    int k = 10; while (k --> 0) { if (k % 3) continue; printf("%d ", k); } puts("");
    for (int i = 0, j = 10; i < j; i++, j -= 2) printf("(%d,%d)", i, j);
    puts("");
    printf("%d %d %d\n", counter(), 0, 0); counter(); printf("%d\n", counter());
    printf("%d %d %d\n", fact(10), is_even(50), is_odd(50));
    if (side(0) && side(1)) puts("x"); else puts(" short");
    if (side(1) || side(2)) puts(" short2");
    printf("%d %d %s %s %d\n", MAX(3, 7), SQ(1 + 2), MSG, STR(hello world), CAT(1, 2));
    *gp = 77; printf("%d %s %d %d\n", g, names[2], tbl[1][1], tbl[1][2]);
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) { if (j == 2) break; if (i == 1) continue; printf("%d%d ", i, j); }
    puts("");
    int x = 3; { int x = 4; printf("%d ", x); } printf("%d\n", x);
    for (;;) { if (++x > 8) break; } printf("%d\n", x);
    int a = 1, b = 2, c; c = a = b; a += b -= 1; printf("%d %d %d\n", a, b, c);
    int m = 7; switch (m % 4) { case 3: { int q = 9; while (q > 0) { q -= 4; if (q < 3) break; } printf("q%d\n", q); } }
    if (a) if (!b) puts("no"); else puts("dangling");
    exit(3);
}
