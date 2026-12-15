#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

struct Config {
    std::string modele;
    double min_d;
    double max_d;
    double r;
};

double clamp01(double val) {
    if (val < 0.0) return 0.0;
    if (val > 1.0) return 1.0;
    return val;
}

int main() {
    int K;
    if (!(std::cin >> K)) return 0;

    std::vector<Config> configs(K);
    for (int i = 0; i < K; ++i) {
        std::cin >> configs[i].modele >> configs[i].min_d >> configs[i].max_d >> configs[i].r;
    }

    int N;
    std::cin >> N;

    std::vector<long long> distances(N);
    for (int j = 0; j < N; ++j) {
        std::cin >> distances[j];
    }

    std::cout << std::fixed << std::setprecision(3);

    for (int i = 0; i < K; ++i) {
        const Config& cfg = configs[i];
        double c = cfg.r / 100.0;

        double min_gain_aff = 1.0;
        double max_gain_aff = 0.0;

        for (int j = 0; j < N; ++j) {
            double dist = static_cast<double>(distances[j]);
            double gain = 1.0;

            if (cfg.modele == "INVERSE") {
                if (dist < cfg.min_d) {
                    gain = 1.0;
                } else if (dist > cfg.max_d) {
                    gain = 0.0;
                } else {
                    gain = cfg.min_d / (cfg.min_d + c * (dist - cfg.min_d));
                }
            } else if (cfg.modele == "LINEAIRE") {
                double brut = 1.0 - c * (dist - cfg.min_d) / (cfg.max_d - cfg.min_d);
                gain = clamp01(brut);
            } else if (cfg.modele == "EXPONENTIEL") {
                if (dist < cfg.min_d) {
                    gain = 1.0;
                } else {
                    double brut = std::pow(dist / cfg.min_d, -c);
                    gain = clamp01(brut);
                }
            } else { // AUCUN
                gain = 1.0;
            }

            // Arrondi au millième le plus proche avant calcul de l'écart
            long long gain_millieme = std::llround(gain * 1000.0);
            double gain_aff = gain_millieme / 1000.0;

            if (j == 0) {
                min_gain_aff = gain_aff;
                max_gain_aff = gain_aff;
            } else {
                min_gain_aff = std::min(min_gain_aff, gain_aff);
                max_gain_aff = std::max(max_gain_aff, gain_aff);
            }

            std::cout << (i + 1) << " " << distances[j] << " " << gain_aff << "\n";
        }

        double ecart = (N == 0) ? 0.0 : (max_gain_aff - min_gain_aff);
        std::cout << (i + 1) << " ECART " << ecart << "\n";
    }

    return 0;
}