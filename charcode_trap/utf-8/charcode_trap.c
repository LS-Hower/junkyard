// 2025 & 2026  charcode_trap.c

#include <stdio.h>

// 主函數
int main(void)
{
    int a = 10;  // 希望不會有 bug，祈禱
    a = 20;      // 修改變量值。晚上吃什麽？
    // 輸出 a 現在的值，它應當是 20
    printf("%d\n", a);

    return 0;
}
