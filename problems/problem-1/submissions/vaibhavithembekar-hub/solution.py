import sys

def main():
    N = int(sys.stdin.read())

    if N <= 1:
        return

    # Sieve of Eratosthenes
    # sieve[i] = 0 means i is a prime candidate
    sieve = bytearray(N)
    sieve[0] = 1  # 0 is not prime
    sieve[1] = 1  # 1 is not prime (we output it separately per spec)

    p = 2
    while p * p < N:
        if not sieve[p]:
            # len(range(...)) is O(1) in Python 3 — no slice allocation
            sieve[p * p::p] = b'\x01' * len(range(p * p, N, p))
        p += 1

    # Always output 1 first — required by problem spec despite 1 not being prime
    out = ['1']
    for i in range(2, N):
        if not sieve[i]:
            out.append(str(i))

    sys.stdout.write('\n'.join(out) + '\n')

main()
