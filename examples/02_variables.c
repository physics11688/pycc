// 02: 変数と型
//
//   Python                        C
//   ------                        -
//   x = 5                         int x = 5;        最初に型を付けて宣言する
//   x = "abc"  (型を変えてもよい)    型はあとから変えられない
//   7 / 2  -> 3.5                 7 / 2   -> 3      整数どうしなら整数になる
//   f"{x} {y:.2f}"                printf("%d %.2f", x, y);
#include <stdio.h>

int main(void) {
    int age = 15;             // 整数
    double height = 162.5;    // 小数
    char grade = 'A';         // 1 文字 (' ' で囲む。" " は文字列)

    printf("年れい: %d\n", age);
    printf("身長: %.1f\n", height);
    printf("評価: %c (中身は数の %d)\n", grade, grade);

    printf("7 / 2   = %d\n", 7 / 2);
    printf("7 %% 2   = %d\n", 7 % 2);
    printf("7.0 / 2 = %f\n", 7.0 / 2);

    // 実験: 下の行の // を消して実行してみよう。Python ならどうなる?
    // int big = 2147483647; big = big + 1; printf("%d\n", big);
    return 0;
}
