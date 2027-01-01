#include <stdio.h>
#include <limits.h>
#include <stdint.h>
#include <stdbool.h>
#include <float.h>
#include <stddef.h>
struct S { char c; int i; short s; double d; char t[3]; };
union U { int i; float f; unsigned char b[4]; };
typedef struct Node { int v; struct Node *next; } Node;
enum Color { RED, GREEN = 5, BLUE };
typedef enum { A, B2, C } E;
int main(void) {
    printf("%zu %zu %zu %zu %zu %zu\n", sizeof(char), sizeof(short), sizeof(int), sizeof(long), sizeof(float), sizeof(double));
    printf("%zu %zu %zu %zu\n", sizeof(struct S), sizeof(union U), sizeof(Node), sizeof(int[3][4]));
    unsigned int u = 0; u--; printf("%u\n", u);
    unsigned char uc = 250; uc += 10; printf("%d\n", uc);
    signed char sc = (signed char)200; printf("%d\n", sc);
    short sh = (short)70000; printf("%d\n", sh);
    long long big = 1LL << 40; printf("%lld %lld\n", big, big * 1000);
    printf("%d %d %d %d\n", 7 / 2, -7 / 2, -7 % 3, 7 % -3);
    int m = -7, n = 2; printf("%d %d %d %d\n", m / n, m % n, m / 2, m % 2);
    printf("%d %u %ld\n", INT_MAX, UINT_MAX, LONG_MIN);
    printf("%d %d %d\n", RED, GREEN, BLUE);
    union U x; x.f = 1.0f; printf("%x %02x %02x\n", (unsigned)x.i, x.b[3], x.b[2]);
    bool b = 42; printf("%d %d\n", b, !b);
    printf("%d %d\n", (int)3.99, (int)-3.99);
    float f = 0.1f; double d = 0.1; printf("%.10f %.10f %d\n", f, d, f == d);
    printf("%d\n", -1 < 1u);
    printf("%d\n", sizeof(int) > 3);
    int64_t i64 = INT64_MAX; uint8_t u8 = 255; u8++; printf("%ld %d\n", i64, u8);
    printf("%d %d %d\n", 0xff, 017, 'A');
    printf("%d %d %d %d %d\n", 5 & 3, 5 | 3, 5 ^ 3, ~5, 1 << 4);
    printf("%d %u\n", -16 >> 2, 0xfffffff0u >> 4);
    unsigned long long h = 14695981039346656037ULL; h ^= 97; h *= 1099511628211ULL; printf("%llu\n", h);
    char c = 'a'; c++; c += 2; printf("%c %d\n", c, c);
    int i = 5; int j = i++ + 2; int k = ++i * 2; printf("%d %d %d\n", i, j, k);
    i += 3.7; printf("%d\n", i);
    double avg = (double)(1 + 2) / 2; printf("%f\n", avg);
    printf("%d %d\n", 3 > 2 ? 10 : 20, (1, 2, 3));
    E e = C; switch (e) { case A: puts("A"); break; case B2: puts("B"); case C: puts("C"); default: puts("fall"); }
    printf("%g %e %G %.3g\n", 1234567.0, 0.00012345, 1e-10, 3.14159);
    printf("[%5d][%-5d][%05d][%+d][% d][%x][%X][%#x][%o]\n", 42, 42, 42, 42, 42, 255, 255, 255, 8);
    printf("[%10s][%-10s][%.2s][%c][%%][%*d]\n", "abc", "abc", "abc", 'z', 6, 42);
    printf("[%10.3f][%-10.3f][%010.3f][%.0f]\n", 3.14159, 3.14159, -3.14159, 2.5);
    printf("%f %f\n", 1.0 / 0.0 > DBL_MAX ? 1.0 : 0.0, FLT_MAX);
    printf("%hhd %hd %.3d\n", (char)300, (short)70000, 7);
    return 0;
}
