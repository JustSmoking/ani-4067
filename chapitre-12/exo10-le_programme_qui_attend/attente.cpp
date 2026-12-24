#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

static long long medianOf(std::vector<long long>& v) {
    std::sort(v.begin(), v.end());
    return v[(v.size() - 1) / 2];
}

int main() {
    long long B = 0;
    int R = 0;
    if (!(std::cin >> B >> R)) {
        return 1;
    }

    if (R == 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    for (int r = 0; r < R; ++r) {
        std::string name;
        std::size_t n = 0;
        std::cin >> name >> n;

        std::vector<long long> g(n);
        std::vector<long long> c(n);
        std::vector<long long> iv(n);
        for (std::size_t i = 0; i < n; ++i) {
            std::cin >> g[i] >> c[i] >> iv[i];
        }

        long long medG = medianOf(g);
        long long medC = medianOf(c);
        long long medI = medianOf(iv);
        long long fps = 1000000LL / medI;

        bool largeG = (2 * medG > B);
        bool largeC = (2 * medC > B);

        std::string verdict;
        if (largeG && largeC) {
            verdict = "LES_DEUX";
        } else if (largeG) {
            verdict = "CARTE";
        } else if (largeC) {
            verdict = "PROCESSEUR";
        } else if (medI > B) {
            verdict = "ATTENTE";
        } else {
            verdict = "DANS_LE_BUDGET";
        }

        std::cout << name << " GPU " << medG
                  << " CPU " << medC
                  << " INTERVALLE " << medI
                  << " CADENCE " << fps
                  << ' ' << verdict << '\n';
    }

    return 0;
}
