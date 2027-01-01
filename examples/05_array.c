// 05: 配列と文字列
//
//   Python                        C
//   ------                        -
//   a = [3, 1, 2]                 int a[3] = {3, 1, 2};   長さは変えられない
//   len(a)                        sizeof(a) / sizeof(a[0])
//   a[-1]                         a[n - 1]                負の番号は使えない
//   s = "abc"                     char s[] = "abc";       文字の配列 + 終わりの '\0'
//   s1 == s2                      strcmp(s1, s2) == 0
#include <stdio.h>
#include <string.h>

int main(void) {
    int a[5] = {5, 3, 8, 1, 4};
    int n = sizeof(a) / sizeof(a[0]);

    for (int i = 0; i < n - 1; i++) {            // 小さい順に並べる (バブルソート)
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                int tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
            }
        }
    }
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
    // 実験: 上の i < n を i <= n に変えると? (本物の C では黙って変な値が出ることも)

    char s[] = "stressed";
    int len = strlen(s);
    for (int i = len - 1; i >= 0; i--) printf("%c", s[i]);
    printf("\n");
    return 0;
}
