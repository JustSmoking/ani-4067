#include <cmath>
#include <iomanip>
#include <iostream>
#include <set>
#include <string>
#include <utility>

const double PI = 3.14159265358979323846;

int main() {
    long long hx, hy, hz;
    long long sx, sy, sz;
    std::string mode;
    int N;

    if (!(std::cin >> hx >> hy >> hz)) return 0;
    std::cin >> sx >> sy >> sz;
    std::cin >> mode;
    std::cin >> N;

    if (N == 0) {
        std::cout << "DIFFERENTES 0\n";
        return 0;
    }

    double vx = (sx - hx) / 100.0;
    double vy = (sy - hy) / 100.0;
    double vz = (sz - hz) / 100.0;
    double dist = std::sqrt(vx * vx + vy * vy + vz * vz);

    std::set<std::pair<long long, long long>> couples_uniques;
    long long premier_lacet = 0;

    std::cout << std::fixed << std::setprecision(3);

    for (int i = 0; i < N; ++i) {
        long long lacet_lu;
        std::cin >> lacet_lu;

        if (i == 0) {
            premier_lacet = lacet_lu;
        }

        long long L_eff = (mode == "FIGEE") ? premier_lacet : lacet_lu;
        double rad = L_eff * PI / 180.0;

        double g = 1.0;
        double d = 1.0;

        if (dist > 0.0) {
            double c = (vx * std::cos(rad) - vz * std::sin(rad)) / dist;
            double att = (dist > 1.0) ? (1.0 / dist) : 1.0;
            g = att * (1.0 - c) / 2.0;
            d = att * (1.0 + c) / 2.0;
        }

        std::string cote;
        if (d > 1.3 * g) {
            cote = "DROITE";
        } else if (g > 1.3 * d) {
            cote = "GAUCHE";
        } else {
            cote = "INCERTAIN";
        }

        long long g_millieme = std::llround(g * 1000.0);
        long long d_millieme = std::llround(d * 1000.0);
        couples_uniques.insert({g_millieme, d_millieme});

        double g_aff = g_millieme / 1000.0;
        double d_aff = d_millieme / 1000.0;

        std::cout << lacet_lu << " " << g_aff << " " << d_aff << " " << cote << "\n";
    }

    std::cout << "DIFFERENTES " << couples_uniques.size() << "\n";
    return 0;
}