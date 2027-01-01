// 07: 構造体と malloc (必要なときにメモリをもらう)
//     python3 pycc.py --leak examples/07_struct_malloc.c で free し忘れも調べられる
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;      // 次の箱の場所
} Node;

Node *push(Node *head, int value) {
    Node *n = malloc(sizeof(Node));
    if (n == NULL) exit(1);
    n->value = value;       // (*n).value と同じ
    n->next = head;
    return n;
}

int main(void) {
    Node *list = NULL;
    for (int i = 1; i <= 5; i++) list = push(list, i * i);

    for (Node *n = list; n != NULL; n = n->next) printf("%d -> ", n->value);
    printf("おしまい\n");

    while (list != NULL) {  // もらったメモリは自分で返す (Python は自動)
        Node *next = list->next;
        free(list);
        list = next;
    }
    return 0;
}
