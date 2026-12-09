#lang racket

; 2026-11-30  primes.rkt

(define primes
  (letrec
    ([sieve
      (λ (s)
        (let
          ([head
            (stream-first
              s)])
          (stream-cons
            head
            (sieve
              (stream-filter
                (compose
                  positive?
                  (curryr
                    modulo
                    head))
                (stream-rest
                  s))))))])
    (sieve (in-naturals 2))))

(define (anti s)
  (let f ([n 0] [i 0] [s s])
    (if (= (stream-first s) n)
        (stream-cons (add1 i) (f (add1 n) (add1 i) (stream-rest s)))
        (stream-cons i (f (add1 n) i s)))))

(define prime-pi
  (anti primes))

(require math/base)
(require math/number-theory)

(printf "Generating E...~n")
(define e (random-bits #e7e8))
(printf "Done Generating E.~n")
(printf "E % 998244353 = ~a~n" (modulo e 998244353))

(define n*2 (* 253469355 2))

(for ([p (in-list primes)]

      #:break (> p n*2))
  (if (divides? p e)
      (printf "~a: not~n" p)
      (printf "[ok] ~a: ok~n" p)))
