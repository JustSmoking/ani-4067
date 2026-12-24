#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <vector>

struct Pose {
    int64_t t;
    int64_t x;
    int64_t l;
};

int main() {
    int64_t N = 0;
    if (!(std::cin >> N) || N <= 0) {
        return 0;
    }

    std::vector<Pose> poses(static_cast<std::size_t>(N));
    for (int64_t i = 0; i < N; ++i) {
        std::cin >> poses[static_cast<std::size_t>(i)].t
                 >> poses[static_cast<std::size_t>(i)].x
                 >> poses[static_cast<std::size_t>(i)].l;
    }

    int64_t M = 0;
    if (!(std::cin >> M)) {
        return 0;
    }

    std::vector<int64_t> instants(static_cast<std::size_t>(M));
    for (int64_t i = 0; i < M; ++i) {
        std::cin >> instants[static_cast<std::size_t>(i)];
    }

    std::cout << std::fixed << std::setprecision(1);

    double sautMaxBrut = 0.0;
    double sautMaxLisse = 0.0;
    double prevBrutX = 0.0;
    double prevLisseX = 0.0;

    for (int64_t i = 0; i < M; ++i) {
        const int64_t u = instants[static_cast<std::size_t>(i)];

        // Pose BRUT : dernière pose reçue avec t <= u, sinon la première
        std::size_t idxBrut = 0;
        for (std::size_t j = 0; j < poses.size(); ++j) {
            if (poses[j].t <= u) {
                idxBrut = j;
            } else {
                break;
            }
        }
        const int64_t xb = poses[idxBrut].x;
        const int64_t lb = poses[idxBrut].l;

        // Pose LISSE
        double lx = 0.0;
        double ll = 0.0;

        if (u <= poses.front().t) {
            lx = static_cast<double>(poses.front().x);
            ll = static_cast<double>(poses.front().l);
        } else if (u >= poses.back().t) {
            lx = static_cast<double>(poses.back().x);
            ll =
