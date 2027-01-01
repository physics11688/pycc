# pycc

**Python のように、すぐ動かせる C 言語**です。Python の基本を終えた中高生が、次に C を学ぶための教育用インタプリタです。

```
py pycc.py hello.c          (Windows)
python3 pycc.py hello.c     (Mac)
```

- **準備がいらない** — 必要なのは Python 3.8 以上と `pycc.py` だけ。gcc も追加ライブラリも不要です。
- **日本語のメッセージ** — どこが、なぜだめで、Python とどう違うのかを説明します。
- **黙って壊れない** — 本物の C では変な値が出たり急に落ちたりする間違いを、その行で止めて知らせます。

## はじめかた

### Windows

1. [python.org](https://www.python.org/downloads/) から Python を入れます (すでに入っていれば不要)。
2. 好きなフォルダ (例: デスクトップの `c` フォルダ) に `pycc.py` を置き、同じ場所に `hello.c` を作ります。
   メモ帳では「ファイルの種類」を**すべてのファイル**にして保存します。そうしないと `hello.c.txt` になります。
3. エクスプローラーでそのフォルダを開き、上のアドレス欄に `powershell` と打って Enter を押します。
4. `py pycc.py hello.c` と入力します。

`hello.c` を `pycc.py` のアイコンの上にドラッグ&ドロップして実行することもできます。

### Mac

1. 「ターミナル」を開き、`python3 --version` と入力します。数字が出れば準備完了です。
   インストールを求められたら、画面の案内に従うか、[python.org](https://www.python.org/downloads/) から入れます。
2. フォルダに `pycc.py` と `hello.c` を置きます。テキストエディットを使うときは、先に「フォーマット」→「標準テキストにする」を選びます。
3. ターミナルで `cd ` (最後に空白) と打ち、そのフォルダをウィンドウへドラッグして Enter を押します。
4. `python3 pycc.py hello.c` と入力します。

以下の説明は `python3` で書きます。Windows では `py` に読みかえてください。

## 使い方

| 入力するもの | 何が起きるか |
|---|---|
| `python3 pycc.py a.c` | ファイルを実行する |
| `python3 pycc.py` | 対話モード。1 行ずつ試せる (`:help` で説明) |
| `python3 pycc.py -c 'printf("%d\n", 7/2);'` | 短いコードをその場で実行する (Windows では対話モードが便利) |
| `python3 pycc.py --check a.c` | 実行せずに間違いだけ調べる |
| `python3 pycc.py --leak a.c` | 実行後、`free` し忘れたメモリを報告する |
| `python3 pycc.py --py a.c` | 内部で作られた Python コードを見る |

対話モードの例:

```
C> 7 / 2
=> 3  (int)
C> 7 / 2.0
=> 3.5  (double)
C> int a[3] = {1, 2, 3};
C> a[3]
[実行時エラー] 配列 a の範囲外です (番号 3、使えるのは 0〜2)
```

`main` のないファイルは、Python のように上から順に実行します (pycc だけの機能です。本物の C では `main` が必要です)。

## エラーの見方

```
[エラー] hello.c 3行目: scanf に渡す変数に & がありません      ← どこで、何が

      2 |     int x;
 >    3 |     scanf("%d", x);
        |                 ^                                     ← 間違いの場所
      4 |     return 0;

  アドバイス: scanf は、入れる場所を受け取ります。変数の前に & を付けましょう。
  直した例: scanf("%d", &x);
```

実行中に止まったときは、その瞬間の変数の値も出ます。

```
[実行時エラー] sum.c 6行目: 配列 a の範囲外です (番号 3、使えるのは 0〜2)

      5 |     for (int i = 0; i <= 3; i++)
 >    6 |         s += a[i];

  このときの値: s = 6, a = {1, 2, 3}, i = 3
  アドバイス: 要素数が 3 なら、最後の番号は 2 です。for の条件が <= になっていませんか?
```

- `[エラー]` は直すまで実行できません。`[注意]` は実行できますが、間違いの可能性が高いところです。
- 「直した例」は、決まった直し方があるときだけ出ます。その行だけの例なので、自分のやりたいことに合うか考えて使いましょう。

## 見つけてくれる間違い

| 書く前に気づきたいこと | 実行中に止まること |
|---|---|
| `;` や `}` の忘れ、全角文字の混入 | 配列の範囲外 |
| `print`, `elif`, `and`, `**`, `if x > 0:` など Python の書き方 | 値を入れていない変数の使用 |
| `printf` / `scanf` の書式と型の不一致、`&` の忘れ | NULL ポインタ、`free` 後の使用、二重 `free` |
| `if (x = 5)`、`s == "abc"`、`0 < x < 3` | 0 での割り算、止まらない再帰 |
| `double x = 1 / 2;` (小数が消える) | 整数のオーバーフロー (注意を出して続行) |

## 学ぶ順番

`examples/` を番号順に実行して、書きかえてみてください。先頭に Python との対応表があります。

1. `01_hello.c` 表示 → 2. `02_variables.c` 型 → 3. `03_control.c` 分岐と繰り返し → 4. `04_function.c` 関数
5. `05_array.c` 配列と文字列 → 6. `06_pointer.c` ポインタ → 7. `07_struct_malloc.c` 構造体とメモリ → 8. `08_guess.c` ゲーム

`09_script.c` は `main` なしで実行する例です。

## 対応範囲

C99 の主な機能: すべての整数型と `float` / `double`、ポインタ、多次元配列、`struct` / `union` / `enum` / `typedef`、関数ポインタ、
`switch`、可変長配列 (1 次元目のみ)、可変個引数、指示付き初期化子、`#define` / `#if`、
および `stdio` `stdlib` `string` `ctype` `math` `time` `assert` `stdarg` `stdbool` `stdint` `limits` `float` の主な関数。

**対応していないもの**: 複数ファイル (`#include "自作.h"`)、`goto`、ビットフィールド、`setjmp`、`localtime` など一部の関数。

**本物の C と違うところ**

- 速度は遅めです (単純な繰り返しで 1 秒に数百万回くらい)。
- `long` は 8 バイト (Linux / macOS と同じ。Windows の一般的なコンパイラでは 4 バイト)、`long double` は `double` と同じです。
- 符号つき整数のオーバーフローは、注意を出したうえで下の桁だけを残します。本物の C では結果が決まっていません。
- 使えるメモリは、全体で 64 MB、うちローカル変数は 8 MB です。
- メモリの検査は万能ではありません。たとえば 1 つの `struct` の中で、ポインタを使って隣のメンバーにはみ出した場合は見つかりません。
- 実行する C プログラムは、普通のプログラムと同じくファイルの読み書きや削除ができます。知らない人のコードは読んでから実行してください。

## エディタから使う

```
python3 pycc.py --json a.c                  # 実行せずに検査し、結果を JSON で出す
python3 pycc.py --live --report r.json a.c  # 実行し、エラーや注意を r.json にも書く (--live は 1 行ごとに表示)
python3 pycc.py --trace t.jsonl a.c         # 実行し、1 行ごとの変数の値を t.jsonl に書く
```

JSON は `line` `column` `length` `severity` `message` `advice` `values` (止まったときの変数の値) `flow` (呼び出しの流れ) `words` (言葉の意味) の一覧です。
直し方があるときは `fix` が付きます。`{"line": 4, "code": "..."}` はその行の置きかえ、`{"insert": "#include <...>"}` は先頭への追加です。

`--trace` は 1 行に 1 つの JSON を書きます。`kind` は `start` `line` `call` (関数に入った) `return` `end` `error` `exit` `limit` (多すぎるので記録をやめた)、
`line` は実行した行、`next` は次の行、`frames` は `[関数名, [[変数, 値, 型], ...]]` の一覧 (関数名が空ならグローバル変数)、`out` はその間の表示です。2000 回分まで記録します。

[書き捨て.app](https://github.com/physics11688/KakisuteApp) は、この仕組みで pycc を内蔵しています。

## しくみ

字句解析 → 構文解析と型検査 → **C の関数 1 つを Python の関数 1 つに変換** → `exec` で実行、という流れです。
`&` で場所を取られない変数は Python の変数になり、それ以外は 64 MB の `bytearray` を「メモリ」に見立てて置きます。
1 バイトごとに「使える / 未初期化 / free 済み / すき間」などの状態を記録して、間違ったアクセスを見つけます。

## テスト

```
python3 tests/run.py          # 正解の出力との比較と、エラーメッセージ・直した例の確認
python3 tests/run.py --update # 正解 (tests/out) を gcc で作り直す。Linux 用
python3 tests/fuzz.py 1 300   # ランダムな式 300 個ほどを gcc と比較。Linux 用
```

GitHub に push すると、Windows・macOS・Linux で `tests/run.py` が自動で動きます (`.github/workflows/test.yml`)。
