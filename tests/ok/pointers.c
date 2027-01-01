#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct { int x, y; } P;
typedef struct { char name[16]; P pos; int hp[2]; } Mon;
typedef struct Node { int v; struct Node *next; } Node;
void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }
P add(P a, P b) { P r = {a.x + b.x, a.y + b.y}; a.x = 999; return r; }
Node *push(Node *h, int v) { Node *n = malloc(sizeof(Node)); n->v = v; n->next = h; return n; }
int sum(int a[], int n) { int s = 0; for (int i = 0; i < n; i++) s += a[i]; return s; }
int sum2(int a[][3], int n) { int s = 0; for (int i = 0; i < n; i++) for (int j = 0; j < 3; j++) s += a[i][j]; return s; }
int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
int cmps(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }
int dbl(int x) { return x * 2; } int neg(int x) { return -x; }
int apply(int (*f)(int), int v) { return f(v); }
typedef int (*Fn)(int);
int main(void) {
    int a = 1, b = 2; swap(&a, &b); printf("%d %d\n", a, b);
    int ar[5] = {5, 3, 1}; int *p = ar; *p++ = 9; *p = 8; p[1] = 7; printf("%d %d %d %ld\n", ar[0], ar[1], *(ar + 2), p - ar);
    printf("%d %zu\n", sum(ar, 5), sizeof(ar) / sizeof(ar[0]));
    int g[2][3] = {1, 2, 3, 4, 5, 6}; printf("%d %d %d\n", sum2(g, 2), g[1][0], *(*(g + 1) + 2));
    P q = add((P){1, 2}, (P){.y = 3, .x = 4}); printf("%d %d\n", q.x, q.y);
    printf("%d\n", add(q, q).x);
    Mon m = {"slime", {1, 2}, {10, 20}}, m2 = m; m2.pos.x = 50; strcpy(m2.name, "dragon"); printf("%s %d %s %d %d\n", m.name, m.pos.x, m2.name, m2.pos.x, m2.hp[1]);
    Mon *mp = &m2; mp->hp[0]--; --mp->hp[1]; mp->pos.y *= 7; printf("%d %d %d\n", mp->hp[0]++, (*mp).hp[1], mp->pos.y); printf("%d\n", mp->hp[0]);
    Node *h = NULL; for (int i = 0; i < 5; i++) h = push(h, i * i); for (Node *n = h; n; n = n->next) printf("%d ", n->v); puts("");
    while (h) { Node *t = h->next; free(h); h = t; }
    int s[] = {5, 2, 9, 1, 7}; qsort(s, 5, sizeof(int), cmp); for (int i = 0; i < 5; i++) printf("%d ", s[i]); puts("");
    int key = 7; int *r = bsearch(&key, s, 5, sizeof(int), cmp); printf("%ld\n", r - s);
    char *w[] = {"pear", "apple", "fig"}; qsort(w, 3, sizeof(char *), cmps); printf("%s %s %s\n", w[0], w[1], w[2]);
    Fn fs[] = {dbl, neg}; printf("%d %d %d\n", fs[0](4), fs[1](4), apply(&neg, 3) + (*fs[0])(1));
    char str[] = "hello"; for (char *c = str; *c; c++) *c -= 32; printf("%s %zu %zu\n", str, sizeof(str), strlen(str));
    int i = 0; int z[4] = {0}; z[i++] = i; z[i++] += 5; z[i]++; printf("%d %d %d %d\n", i, z[1], z[2], z[3]);
    int *d = calloc(3, sizeof(int)); d[1] = 5; d = realloc(d, 6 * sizeof *d); d[5] = 1; printf("%d %d\n", d[0] + d[1], d[5]); free(d);
    int **grid = malloc(3 * sizeof(int *)); for (int y = 0; y < 3; y++) { grid[y] = malloc(3 * sizeof(int)); for (int x = 0; x < 3; x++) grid[y][x] = x * y; } printf("%d\n", grid[2][2]);
    int n = 4; int v[n]; for (int i = 0; i < n; i++) v[i] = i * i; printf("%d %zu\n", v[3], sizeof v);
    for (int k = 1; k < 4; k++) { int t[k]; for (int i = 0; i < k; i++) t[i] = k; if (k == 2) continue; printf("%d ", sum(t, k)); } puts("");
    char (*pa)[4] = malloc(8); strcpy(pa[1], "abc"); printf("%s %zu\n", pa[1], sizeof *pa);
    void *vp = &a; printf("%d\n", *(int *)vp); unsigned char *by = (unsigned char *)&n; printf("%d %d\n", by[0], by[1]);
    int des[6] = {[2] = 5, 6, [0] = 1}; for (int i = 0; i < 6; i++) printf("%d", des[i]); puts("");
    const char *cs = "xyz"; printf("%c%c %s\n", cs[1], *(cs + 2), cs + 1); printf("%d\n", "abc"[1]);
    struct { int id; union { int i; float f; }; } an = {.id = 3, .i = 8}; printf("%d %d\n", an.id, an.i);
    return 0;
}
