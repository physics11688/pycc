#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define BOARD 8
int col[BOARD], cnt; unsigned seed = 1;
unsigned next_rand(void) { seed = seed * 1103515245u + 12345u; return (seed >> 16) & 0x7fff; }
int ok(int r, int c) { for (int i = 0; i < r; i++) if (col[i] == c || abs(col[i] - c) == r - i) return 0; return 1; }
void solve(int r) { if (r == BOARD) { cnt++; return; } for (int c = 0; c < BOARD; c++) if (ok(r, c)) { col[r] = c; solve(r + 1); } }
void hanoi(int n, char a, char b, char c, int *m) { if (!n) return; hanoi(n - 1, a, c, b, m); ++*m; hanoi(n - 1, c, b, a, m); }
unsigned long hash(const char *s) { unsigned long h = 5381; int c; while ((c = *s++)) h = ((h << 5) + h) + c; return h; }
struct Mat { double a[2][2]; };
struct Mat mul(struct Mat x, struct Mat y) { struct Mat r; for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) { r.a[i][j] = 0; for (int k = 0; k < 2; k++) r.a[i][j] += x.a[i][k] * y.a[k][j]; } return r; }
static void rev(char *s) { for (int i = 0, j = (int)strlen(s) - 1; i < j; i++, j--) { char t = s[i]; s[i] = s[j]; s[j] = t; } }
int depth(int n) { return n ? 1 + depth(n - 1) : 0; }
struct Emp { char *name; int age; } emps[] = {{"Ann", 30}, {"Bob", 25}};
int main() {
    solve(0); printf("%d\n", cnt); int m = 0; hanoi(8, 'A', 'B', 'C', &m); printf("%d\n", m); printf("%lu\n", hash("hello"));
    struct Mat f = {{{1, 1}, {1, 0}}}, r = f; for (int i = 0; i < 20; i++) r = mul(r, f); printf("%.0f\n", r.a[0][1]);
    char s[] = "stressed"; rev(s); puts(s); printf("%d\n", depth(1500)); for (int i = 0; i < 3; i++) printf("%u ", next_rand()); puts("");
    char sieve[100]; memset(sieve, 1, sizeof sieve); for (int i = 2; i * i < 100; i++) if (sieve[i]) for (int j = i * i; j < 100; j += i) sieve[j] = 0; for (int i = 2; i < 100; i++) if (sieve[i]) printf("%d ", i); puts("");
    for (size_t i = 0; i < sizeof emps / sizeof *emps; i++) printf("%s:%d ", emps[i].name, emps[i].age); puts("");
    float fs = 0; for (int i = 0; i < 10; i++) fs += 0.1f; printf("%.8f %d\n", fs, fs == 1.0f);
    int bits = 0; for (unsigned x = 0xF0F0; x; x &= x - 1) bits++; printf("%d\n", bits);
    long double ld = 1.5; printf("%.2Lf\n", ld); int arr[2][2][2] = {{{1,2},{3,4}},{{5,6},{7,8}}}; printf("%d\n", arr[1][0][1]);
    int i = 10; i = i++ > 5 ? i : 0; printf("%d\n", i); char c = 'x'; printf("%zu %zu\n", sizeof c, sizeof 'x'); printf("a" "b" "\x41\102\n");
    short sh = 32767; sh++; printf("%d\n", sh); unsigned short us = 0; us--; printf("%d\n", us); double dd = 5; dd /= 2; dd++; printf("%.2f\n", dd); int q = 7; q /= 2.0; q <<= 2; q |= 1; q ^= 3; q %= 8; printf("%d\n", q);
    return 0;
}
