# 2026-02-11  fib_rec.py

# from: SICP  1.2.4  Exponentiation
# https://mitp-content-server.mit.edu/books/content/sectbyfn/books_pres_0/6515/sicp.zip/full-text/book/book-Z-H-4.html#%_toc_%_sec_1.2.4

def fib_iter(a: int, b: int, p: int, q: int, count: int, m: int) -> int:
    if count == 0:
        return b % m
    if (count & 1) == 0:
        return fib_iter(a, b, (p ** 2 + q ** 2) % m, (q ** 2 + 2 * p * q) % m, count // 2, m)
    else:
        return fib_iter((b * q + a * q + a * p) % m, (b * p + a * q) % m, p, q, count - 1, m)

def fib(n: int, m: int) -> int:
    return fib_iter(1 % m, 0, 0, 1 % m, n, m)

