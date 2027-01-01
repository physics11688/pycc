// 01: はじめての C          実行: python3 pycc.py examples/01_hello.c
//
//   Python                        C
//   ------                        -
//   print("Hello")                printf("Hello\n");   改行 \n は自分で書く
//   # コメント                     // コメント
//   (上から順に実行)                main 関数から始まる
#include <stdio.h>      // printf を使うための準備 (Python の import に近い)

int main(void) {        // C のプログラムは必ずここから始まる
    printf("Hello, C!\n");
    printf("こんにちは\n");
    return 0;           // 0 は「無事に終わった」という合図
}
