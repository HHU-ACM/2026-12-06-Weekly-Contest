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

struct Montgomery {
    u64 mod, inv, r2;
    explicit Montgomery(u64 m) : mod(m) {
        inv = m;
        for (int i = 0; i < 5; ++i) inv *= 2 - m * inv;
        r2 = static_cast<u64>((-static_cast<u128>(m)) % m);
    }
    inline u64 reduce(u128 x) const {
        u64 y = static_cast<u64>(x >> 64) -
                static_cast<u64>((static_cast<u128>(static_cast<u64>(x) * inv) * mod) >> 64);
        return static_cast<int64_t>(y) < 0 ? y + mod : y;
    }
    inline u64 mul(u64 a, u64 b) const { return reduce(static_cast<u128>(a) * b); }
    inline u64 init(u64 x) const { return mul(x, r2); }
};

bool is_prime(u64 n) {
    if (n < 2) return false;
    static constexpr u64 sp[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (u64 p : sp) {
        if (n % p == 0) return n == p;
    }
    Montgomery mt(n);
    u64 one = mt.init(1);
    u64 neg_one = mt.init(n - 1);
    u64 d = n - 1;
    int s = __builtin_ctzll(d);
    d >>= s;
    static constexpr u64 bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    for (u64 a : bases) {
        if (a % n == 0) continue;
        u64 b = mt.init(a % n);
        u64 x = one;
        u64 e = d;
        while (e) {
            if (e & 1) x = mt.mul(x, b);
            b = mt.mul(b, b);
            e >>= 1;
        }
        if (x == one || x == neg_one) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mt.mul(x, x);
            if (x == neg_one) {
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
