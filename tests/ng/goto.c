#include <stdio.h>
int main(void) {
    goto end;
end:
    return 0;
}
// 期待: goto には対応
