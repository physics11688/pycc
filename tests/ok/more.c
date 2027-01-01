#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
struct T; typedef struct T T; struct T { int v; T *l, *r; };
static T *ins(T *t, int v) { if (!t) { t = calloc(1, sizeof *t); t->v = v; return t; } if (v < t->v) t->l = ins(t->l, v); else t->r = ins(t->r, v); return t; }
static void walk(const T *t, void (*f)(int)) { if (t) { walk(t->l, f); f(t->v); walk(t->r, f); } }
static void pr(int v) { printf("%d ", v); }
const char *const days[] = {"Mon", "Tue"}; int *pp[2]; char grid[3][5] = {"ab", "cdef", {'x', 'y'}}; double gd = -1.5e1; int gneg = -3 + 2 * 5;
struct In { int a[3]; struct { char c; short s; } n; } gin = {{1, 2}, {'q', 7}}; struct In gar[2] = {{{1, 2, 3}, {'a', 4}}, {{5}}};
int (*ops[2])(int, int); int add(int a, int b) { return a + b; } int sub(int a, int b) { return a - b; }
int (*pick(int i))(int, int) { return ops[i]; }
void fill(char g[][5], int n) { for (int i = 0; i < n; i++) g[i][0] = '0' + i; }
int st(int reset) { static int buf[4], n; if (reset) n = 0; buf[n % 4] += n; n++; int s = 0; for (int i = 0; i < 4; i++) s += buf[i]; return s; }
struct Big { int a[20]; }; struct Big mk(int k) { struct Big b = {{0}}; for (int i = 0; i < 20; i++) b.a[i] = i * k; return b; }
int vl(int n) { int t = 0; for (int i = 1; i <= n; i++) { int a[i]; for (int j = 0; j < i; j++) { switch (j) { case 2: continue; case 9: break; } a[j] = j; } if (i % 4 == 0) continue; if (i > 12) break; t += a[0] + (int)sizeof a; } return t; }
#define SWAP(t, a, b) do { t tmp = a; a = b; b = tmp; } while (0)
#define LOG(fmt, ...) printf("[" fmt "]\n", __VA_ARGS__)
#define FOREACH(i, n) for (int i = 0; i < (n); i++)
enum { W = 4, H = W * 2 }; int area[W][H];
int main(void) {
    T *t = NULL; int xs[] = {5, 2, 8, 1, 9, 3}; for (size_t i = 0; i < sizeof xs / sizeof xs[0]; i++) t = ins(t, xs[i]); walk(t, pr); puts("");
    printf("%s %s %c %s %d %.1f %d\n", days[1], grid[1], grid[2][1], grid[0], pp[0] == NULL, gd, gneg);
    printf("%d %c %d %d %d\n", gin.a[2], gin.n.c, gin.n.s, gar[0].n.s, gar[1].a[0] + gar[1].n.s);
    ops[0] = add; ops[1] = sub; printf("%d %d\n", pick(0)(3, 4), (*pick(1))(3, 4)); fill(grid, 3); puts(grid[1]);
    for (int i = 0; i < 9; i++) printf("%d ", st(i == 5)); puts("");
    printf("%d\n", mk(3).a[5]); struct Big b = mk(2); b = mk(b.a[1]); printf("%d\n", b.a[19]);
    int a = 1, c = 2; SWAP(int, a, c); LOG("%d,%d", a, c); FOREACH(i, 3) { FOREACH(j, 2) printf("%d", i * j); } puts("");
    area[3][7] = 6; int *flat = &area[0][0]; printf("%d %zu\n", flat[31], sizeof area / sizeof area[0]);
    int *p = xs, *e = xs + 6; int mx = *p; while (++p < e) mx = *p > mx ? *p : mx; printf("%d\n", mx); p = xs; printf("%d ", *p++); printf("%d\n", (*p)++); printf("%d\n", xs[1]);
    char buf[20] = ""; for (char ch = 'a'; ch <= 'e'; ch++) { size_t n = strlen(buf); buf[n] = ch; buf[n + 1] = '\0'; } puts(buf);
    bool done = false; int it = 0; while (!done) { it++; if (it == 4) done = true; } printf("%d\n", it);
    char **lines = malloc(2 * sizeof *lines); lines[0] = strdup("first"); lines[1] = strdup("second"); printf("%s %c\n", lines[1], *lines[0]); char ***q = &lines; printf("%s\n", (*q)[0] + 1);
    unsigned char img[2][2] = {{255, 128}, {1}}; int sum = 0; for (int i = 0; i < 4; i++) sum += *(&img[0][0] + i); printf("%d\n", sum);
    int neg = -5; unsigned un = neg; printf("%u %d\n", un, un > 100); long l = neg; l *= 3; printf("%ld\n", l); printf("%d\n", (char)0x1ff); printf("%d %d\n", neg >> 1, neg / 2);
    int n = 0; n += 2; n++; int z = (n > 1, n * 2); printf("%d\n", z); double dv = 7; dv -= 0.5; int iv = dv; printf("%d %.2f\n", iv, dv / iv); int w = !0 + !5 + -!0; printf("%d\n", w);
    struct { int k; char nm[8]; } recs[] = {{3, "c"}, {1, "a"}, [3] = {.nm = "z"}}; printf("%zu %s %d\n", sizeof recs / sizeof *recs, recs[3].nm, recs[2].k); printf("%d\n", vl(20));
    printf("\x41\t|\\|\"|\'|%c|\101\n", '\''); printf("%s\n", 1 ? "yes" : "no"); int arr[3] = {0}; arr[1]++; ++arr[1]; arr[1] <<= 3; printf("%d %d\n", arr[1]--, arr[2]); printf("%d\n", arr[1]);
    return n;
}
