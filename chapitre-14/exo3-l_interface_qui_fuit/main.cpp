#include <cstdlib>
#include <iostream>

long long calculer_pas(long long ecart) {
    if (ecart == 0) return 0;
    long long pas = ecart / 2; // En C++, la division entière tronque déjà vers zéro
    if (pas == 0) {
        return (ecart > 0) ? 1 : -1;
    }
    return pas;
}

int main() {
    long long A, T;
    int K;

    if (!(std::cin >> A >> T >> K)) return 0;

    long long lacetM = 0;
    long long lacetT = 0;
    long long ecartM = A;
    long long ecartT = A;

    int luM = -1;
    int luT = -1;

    for (int t = 0; t <= K; ++t) {
        if (t > 0) {
            // Simulation M (ancré au monde)
            long long pasM = calculer_pas(ecartM);
            lacetM += pasM;
            ecartM = A - lacetM;

            // Simulation T (ancré à la tête)
            long long pasT = calculer_pas(ecartT);
            lacetT += pasT;
            ecartT = A;
        }

        // Enregistrement du premier essai où |ecart| <= T (essai 0 inclus)
        if (luM == -1 && std::llabs(ecartM) <= T) {
            luM = t;
        }
        if (luT == -1 && std::llabs(ecartT) <= T) {
            luT = t;
        }

        std::cout << t << " " << lacetM << " " << ecartM << " " << lacetT << " " << ecartT << "\n";
    }

    if (luM != -1) {
        std::cout << "MONDE LU " << luM << "\n";
    } else {
        std::cout << "MONDE JAMAIS\n";
    }

    if (luT != -1) {
        std::cout << "TETE LU " << luT << "\n";
    } else {
        std::cout << "TETE JAMAIS\n";
    }

    return 0;
}