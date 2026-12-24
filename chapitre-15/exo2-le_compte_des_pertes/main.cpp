#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    int64_t I = 0;
    int64_t B = 0;
    if (!(std::cin >> I >> B)) {
        return 0;
    }

    int64_t N = 0;
    if (!(std::cin >> N)) {
        return 0;
    }

    if (N == 0) {
        std::cout << "RECUS 0\n"
                  << "DOUBLONS 0\n"
                  << "ATTENDUS 0\n"
                  << "PERDUS 0\n"
                  << "TAUX 0.00\n"
                  << "RAFALE 0\n"
                  << "SILENCE 0\n"
                  << "VERDICT FLUIDE\n";
        return 0;
    }

    std::vector<int64_t> paquets(static_cast<std::size_t>(N));
    for (int64_t i = 0; i < N; ++i) {
        std::cin >> paquets[static_cast<std::size_t>(i)];
    }

    std::sort(paquets.begin(), paquets.end());
    auto finUniques = std::unique(paquets.begin(), paquets.end());
    paquets.erase(finUniques, paquets.end());

    const int64_t r = static_cast<int64_t>(paquets.size());
    const int64_t d = N - r;
    const int64_t minNum = paquets.front();
    const int64_t maxNum = paquets.back();
    const int64_t a = maxNum - minNum + 1;
    const int64_t p = a - r;

    // Calcul du taux en entiers, arrondi au centième le plus proche (moitié vers le haut)
    // Taux en centièmes de pour cent : p * 10000 / a
    const int64_t numerateur = p * 10000;
    const int64_t tauxCentiemes = (numerateur + a / 2) / a;
    const int64_t partieEntiere = tauxCentiemes / 100;
    const int64_t partieDecimale = tauxCentiemes % 100;

    int64_t maxRafale = 0;
    for (std::size_t i = 1; i < paquets.size(); ++i) {
        const int64_t ecart = paquets[i] - paquets[i - 1] - 1;
        if (ecart > maxRafale) {
            maxRafale = ecart;
        }
    }

    const int64_t silence = (maxRafale + 1) * I;
    const char* verdict = (silence > B) ? "FIGE" : "FLUIDE";

    std::cout << "RECUS " << r << "\n"
              << "DOUBLONS " << d << "\n"
              << "ATTENDUS " << a << "\n"
              << "PERDUS " << p << "\n"
              << "TAUX " << partieEntiere << "."
              << (partieDecimale < 10 ? "0" : "") << partieDecimale << "\n"
              << "RAFALE " << maxRafale << "\n"
              << "SILENCE " << silence << "\n"
              << "VERDICT " << verdict << "\n";

    return 0;
}
