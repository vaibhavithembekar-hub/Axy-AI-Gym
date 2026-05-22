#include <cstdio>
#include <bitset>
#include <cmath>

static const int MAXN = 100000001;
static std::bitset<MAXN> composite;

static char out_buf[1 << 26]; // 64MB output buffer
static int out_pos = 0;

static void flush() {
    fwrite(out_buf, 1, out_pos, stdout);
    out_pos = 0;
}

static void write_int_nl(int x) {
    if (out_pos > (1 << 26) - 32) flush();
    char tmp[12];
    int len = 0;
    if (x == 0) {
        out_buf[out_pos++] = '0';
    } else {
        while (x > 0) { tmp[len++] = '0' + x % 10; x /= 10; }
        for (int i = len - 1; i >= 0; i--) out_buf[out_pos++] = tmp[i];
    }
    out_buf[out_pos++] = '\n';
}

int main() {
    int n;
    scanf("%d", &n);

    if (n <= 1) return 0;

    // Always output 1 (special per problem title)
    write_int_nl(1);

    if (n <= 2) { flush(); return 0; }

    // Sieve of Eratosthenes
    composite[0] = composite[1] = 1;
    for (int i = 2; (long long)i * i < n; i++) {
        if (!composite[i]) {
            for (int j = i * i; j < n; j += i)
                composite[j] = 1;
        }
    }

    for (int i = 2; i < n; i++) {
        if (!composite[i]) write_int_nl(i);
    }

    flush();
    return 0;
}
