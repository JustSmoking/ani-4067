#include <algorithm>
#include <iostream>
#include <string>

int main() {
    std::string mode;
    long long wIn = 0;
    long long hIn = 0;
    if (!(std::cin >> mode >> wIn >> hIn)) {
        return 1;
    }

    long long recW = (mode == "SIM") ? (wIn / 2) : wIn;
    long long recH = hIn;

    long long a = 0;
    long long b = 0;
    long long T = 0;
    std::cin >> a >> b >> T;

    int N = 0;
    std::cin >> N;

    std::cout << "RECOMMANDE " << recW << ' ' << recH << '\n';

    long long bestScale = -1;
    for (int i = 0; i < N; ++i) {
        long long s = 0;
        std::cin >> s;
        if (s < 20) {
            s = 20;
        }
        if (s > 200) {
            s = 200;
        }

        long long w = std::max(64LL, (recW * s) / 100);
        long long h = std::max(64LL, (recH * s) / 100);
        long long p = w * h;
        long long gpu = a + (b * p) / 1000000LL;
        bool ok = (gpu <= T);

        if (ok && s > bestScale) {
            bestScale = s;
        }

        std::cout << s << ' ' << w << ' ' << h << ' ' << p << ' ' << gpu
                  << ' ' << (ok ? "OK" : "TROP") << '\n';
    }

    if (bestScale == -1) {
        std::cout << "MEILLEURE AUCUNE\n";
    } else {
        std::cout << "MEILLEURE " << bestScale << '\n';
    }

    return 0;
}
