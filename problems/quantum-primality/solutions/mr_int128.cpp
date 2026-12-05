#include <cstdint>
#include <cstdio>
#include <string>

using u64 = uint64_t;
using u128 = __uint128_t;

namespace FastIO {
static constexpr size_t BUF_SIZE = 1 << 20;
char buf[BUF_SIZE];
size_t idx = 0, len = 0;

inline char next_char() {
    if (idx >= len) {
        len = fread(buf, 1, BUF_SIZE, stdin);
        idx = 0;
        if (len == 0) return 0;
    }
    return buf[idx++];
}

inline u64 read_u64() {
    char c = next_char();
    while (c && (c < '0' || c > '9')) c = next_char();
    u64 x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + static_cast<u64>(c - '0');
        c = next_char();
    }
    return x;
}
}  // namespace FastIO

inline u64 mul_mod(u64 a, u64 b, u64 m) {
    return static_cast<u64>((static_cast<u128>(a) * b) % m);
}

inline u64 pow_mod(u64 a, u64 e, u64 m) {
    u64 r = 1;
    while (e) {
        if (e & 1) r = mul_mod(r, a, m);
        a = mul_mod(a, a, m);
        e >>= 1;
    }
    return r;
}

bool is_prime(u64 n) {
    if (n < 2) return false;
    static constexpr u64 sp[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (u64 p : sp) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1;
    int s = __builtin_ctzll(d);
    d >>= s;
    static constexpr u64 bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    for (u64 a : bases) {
        if (a % n == 0) continue;
        u64 x = pow_mod(a % n, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mul_mod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

int main() {
    int T = static_cast<int>(FastIO::read_u64());
    std::string out;
    out.reserve(static_cast<size_t>(T) * 4);
    for (int i = 0; i < T; ++i) {
        u64 n = FastIO::read_u64();
        out += is_prime(n) ? "YES\n" : "NO\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
