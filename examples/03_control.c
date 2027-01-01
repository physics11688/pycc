// 03: if, for, while
//
//   Python                        C
//   ------                        -
//   if x > 0:                     if (x > 0) {
//       ...                           ...
//   elif x == 0:                  } else if (x == 0) {
//   and / or / not                && / || / !
//   for i in range(10):           for (int i = 0; i < 10; i++) {
// 字下げ (インデント) は見やすさのためだけ。まとまりは { } で決まる。
#include <stdio.h>

int main(void) {
    for (int i = 1; i <= 15; i++) {
        if (i % 3 == 0 && i % 5 == 0) {
            printf("FizzBuzz ");
        } else if (i % 3 == 0) {
            printf("Fizz ");
        } else if (i % 5 == 0) {
            printf("Buzz ");
        } else {
            printf("%d ", i);
        }
    }
    printf("\n");

    int n = 27, steps = 0;
    while (n != 1) {
        n = (n % 2 == 0) ? n / 2 : 3 * n + 1;   // Python の  A if 条件 else B
        steps++;                                // steps += 1 と同じ
    }
    printf("27 は %d 回で 1 になる\n", steps);
    return 0;
}
