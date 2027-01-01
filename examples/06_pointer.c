// 06: ポインタ (変数の「場所」を入れる変数)
//
//   &x   x の場所 (アドレス)
//   *p   p が指す場所の中身
//
// C の関数は値のコピーを受け取る。呼び出し元の変数を変えたいときは、場所を渡す。
#include <stdio.h>

void swap_bad(int a, int b)   { int t = a; a = b; b = t; }      // コピーを入れ替えるだけ
void swap(int *a, int *b)     { int t = *a; *a = *b; *b = t; }  // 本物を入れ替える

int main(void) {
    int x = 1, y = 2;
    swap_bad(x, y);
    printf("swap_bad: %d %d\n", x, y);
    swap(&x, &y);
    printf("swap    : %d %d\n", x, y);

    int a[3] = {10, 20, 30};
    int *p = a;                       // 配列の名前は、先頭の要素の場所になる
    printf("%d %d %d\n", *p, *(p + 1), p[2]);
    return 0;
}
