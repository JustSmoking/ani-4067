#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

int main() {
    long long B = 0;
    long long D = 0;
    long long W = 0;
    if (!(std::cin >> B >> D >> W)) {
        return 1;
    }

    long long t1 = 0;
    long long x1 = 0;
    long long t2 = 0;
    long long x2 = 0;
    std::cin >> t1 >> x1 >> t2 >> x2;

    double v = static_cast<double>(x2 - x1) / static_cast<double>(t2 - t1);

    int M = 0;
    std::cin >> M;

    int outUnbounded = 0;
    int outBounded = 0;

    for (int i = 0; i < M; ++i) {
        long long u = 0;
        std::cin >> u;

        long long e = u - t2;
        long long xSans = std::llround(static_cast<double>(x2) + v * static_cast<double>(e));
        bool sansOutside = (std::llabs(xSans) > W);
        if (sansOutside) {
            ++outUnbounded;
        }

        std::cout << u << " SANS " << xSans << ' ' << (sansOutside ? "DEHORS" : "DEDANS") << " AVEC ";

        if (e > D) {
            std::cout << "ABSENT\n";
        } else {
            long long eCap = std::min(e, B);
            long long xAvec = std::llround(static_cast<double>(x2) + v * static_cast<double>(eCap));
            bool avecOutside = (std::llabs(xAvec) > W);
            if (avecOutside) {
                ++outBounded;
            }
            std::cout << xAvec << ' ' << (avecOutside ? "DEHORS" : "DEDANS") << '\n';
        }
    }

    std::cout << "DEHORS SANS " << outUnbounded << " AVEC " << outBounded << '\n';

    return 0;
}
