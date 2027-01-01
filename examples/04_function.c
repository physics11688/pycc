// 04: 関数
//
//   Python                        C
//   ------                        -
//   def add(a, b):                int add(int a, int b) {
//       return a + b                  return a + b;
//                                 }
// 引数にも戻り値にも型を書く。戻り値がないときは void。
#include <stdio.h>

int gcd(int a, int b);          // 先に「こんな関数がある」と知らせる (プロトタイプ宣言)

void line(int n) {
    for (int i = 0; i < n; i++) printf("-");
    printf("\n");
}

int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

int main(void) {
    printf("5! = %d\n", factorial(5));
    line(20);
    printf("48 と 36 の最大公約数は %d\n", gcd(48, 36));
    return 0;
}

int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}
