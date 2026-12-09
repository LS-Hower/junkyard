// 2025 & 2026  lvalue_trap.c

#include <stdio.h>

struct data {
    int arr[100];
};

struct data get(void)
{
    struct data d;
    return d;
}

int main(void)
{
    get().arr[0] = 1;
    printf("Hello, world\n");
    return 0;
}
