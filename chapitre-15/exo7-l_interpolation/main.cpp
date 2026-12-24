#include <cstdint>
#include <iomanip>
#include <iostream>
#include <vector>

struct Pose {
    long long t;
    long long x;
    long long l;
};

static double absDouble(double v) {
    return (v < 0.0) ? -v : v;
}

static double roundTenth(double v) {
    double scaled = v * 10.0;
    long long r = (scaled >= 0.0)
        ? static_cast<long long>(scaled + 0.5)
        : static_cast<long long>(scaled - 0.5);
    if (r == 0) {
        return 0.0;
    }
    return static_cast<double>(r) / 10.0;
}

int main() {
    long long N = 0;
    if (!(std::cin >> N) || N <= 0) {
        return 0;
    }

    std::vector<Pose> poses(static_cast<std::size_t>(N));
    for (long long i = 0; i < N; ++i) {
        std::cin >> poses[static_cast<std::size_t>(i)].t
                 >> poses[static_cast<std::size_t>(i)].x
                 >> poses[static_cast<std::size_t>(i)].l;
    }

    long long M = 0;
    if (!(std::cin >> M)) {
        return 0;
    }

    std::vector<long long> instants(static_cast<std::size_t>(M));
    for (long long i = 0; i < M; ++i) {
        std::cin >> instants[static_cast<std::size_t>(i)];
    }

    std::cout << std::fixed << std::setprecision(1);

    double sautMaxBrut = 0.0;
    double sautMaxLisse = 0.0;
    double prevBrutX = 0.0;
    double prevLisseX = 0.0;

    for (long long i = 0; i < M; ++i) {
        const long long u = instants[static_cast<std::size_t>(i)];

        // Pose BRUT : dernière pose reçue avec t <= u, sinon la première
        std::size_t idxBrut = 0;
        for (std::size_t j = 0; j < poses.size(); ++j) {
            if (poses[j].t <= u) {
                idxBrut = j;
            } else {
                break;
            }
        }
        const long long xb = poses[idxBrut].x;
        const long long lb = poses[idxBrut].l;

        // Pose LISSE
        double lx = 0.0;
        double ll = 0.0;

        if (u <= poses.front().t) {
            lx = static_cast<double>(poses.front().x);
            ll = static_cast<double>(poses.front().l);
        } else if (u >= poses.back().t) {
            lx = static_cast<double>(poses.back().x);
            ll = static_cast<double>(poses.back().l);
        } else {
            std::size_t idxA = 0;
            for (std::size_t j = 0; j + 1 < poses.size(); ++j) {
                if (poses[j].t <= u && u < poses[j + 1].t) {
                    idxA = j;
                    break;
                }
            }
            const Pose& A = poses[idxA];
            const Pose& B = poses[idxA + 1];

            const double f = static_cast<double>(u - A.t) / static_cast<double>(B.t - A.t);
            lx = static_cast<double>(A.x) + f * static_cast<double>(B.x - A.x);

            // Chemin le plus court pour le lacet
            const long long e = (((B.l - A.l + 540) % 360) + 360) % 360 - 180;
            ll = static_cast<double>(A.l) + f * static_cast<double>(e);
            while (ll < 0.0) {
                ll += 360.0;
            }
            while (ll >= 360.0) {
                ll -= 360.0;
            }
        }

        // Calcul des sauts avant arrondi
        if (i > 0) {
            const double sb = absDouble(static_cast<double>(xb) - prevBrutX);
            const double sl = absDouble(lx - prevLisseX);
            if (sb > sautMaxBrut) {
                sautMaxBrut = sb;
            }
            if (sl > sautMaxLisse) {
                sautMaxLisse = sl;
            }
        }
        prevBrutX = static_cast<double>(xb);
        prevLisseX = lx;

        std::cout << u << " BRUT " << xb << " " << lb
                  << " LISSE " << roundTenth(lx) << " " << roundTenth(ll) << "\n";
    }

    std::cout << "SAUT_MAX BRUT " << roundTenth(sautMaxBrut)
              << " LISSE " << roundTenth(sautMaxLisse) << "\n";
    return 0;
}
