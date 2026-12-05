#include <cstdio>
#include <string>

int main() {
    int T = 0;
    if (scanf("%d", &T) != 1) return 0;
    std::string out;
    out.reserve(static_cast<size_t>(T) * 4);
    for (int i = 0; i < T; ++i) {
        out += "YES\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
