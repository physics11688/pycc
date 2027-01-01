// 09: main を書かずに、Python のように上から順に実行する (pycc だけの機能)
//     ちょっと試すとき用。本物の C では main が必要なので、慣れたら 01 の形で書こう。
#include <stdio.h>

int total = 0;
for (int i = 1; i <= 10; i++) total += i;
printf("1 から 10 の合計は %d\n", total);

int square(int n) { return n * n; }
printf("12 の 2 乗は %d\n", square(12));
