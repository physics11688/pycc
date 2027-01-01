#include <stdio.h>
int main(void) {
    printf("[%+5d][% d][%+5x][% o][%+u]\n", 3, 4, 122, 8, 5u);
    printf("[%05x][%-6X][%#x][%#o]\n", 255, 255, 255, 8);
    printf("[%#06o][%#02o][%-#6o][%#.5o][%#.1o][%#o][%#8o]\n", 8, 8, 8, 8, 8, 0, 8);
    return 0;
}
