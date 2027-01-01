// 08: 数当てゲーム (入力と乱数)
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand(time(NULL));
    int answer = rand() % 100 + 1, guess, count = 0;
    printf("1〜100 の数を当ててください\n");
    while (1) {
        printf("いくつ? ");
        if (scanf("%d", &guess) != 1) {     // & を付けて、入れてほしい場所を渡す
            printf("\n終わります\n");
            return 1;
        }
        count++;
        if (guess < answer) printf("もっと大きい\n");
        else if (guess > answer) printf("もっと小さい\n");
        else break;
    }
    printf("正解! %d 回で当たりました\n", count);
    return 0;
}
