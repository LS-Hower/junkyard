// 2025-11-28  fib_rec.cpp

#include <stdio.h>

int f(int a, int b, int p, int q, int count)
{
    if (count == 0) {
        return b % 101;
    } else if ((count & 1) == 0) {
        return f(a, b, (p * p + q * q) % 101, (q * q + 2 * p * q) % 101, count / 2) % 101;
    } else {
        return f((b * q + a * q + a * p) % 101, (b * p + a * q) % 101, p, q, count - 1) % 101;
    }
}

int fib(int n)
{
    return f(1, 0, 0, 1, n);
}

int main(void)
{
    int n;
    scanf("%d", &n);
    printf("%d\n", fib(n));
    return 0;
}
