#include <cstdlib>
#include <iostream>

int main() {
    long long w = 0;
    int T = 0;
    if (!(std::cin >> w >> T)) return 0;

    int fausses = 0;
    long long pire_casque = 0;
    long long pire_simulateur = 0;

    for (int t = 1; t <= T; ++t) {
        long long P = 0;
        long long S = 0;
        long long A = 0;
        char M = 'R';
        std::cin >> P >> S >> A >> M;

        long long lacet_rendu = w * P;
        long long pose_soumise = (M == 'R') ? (w * P) : (w * S);

        long long casque = pose_soumise - lacet_rendu;
        long long simulateur = w * A - lacet_rendu;

        if (casque != 0) {
            fausses++;
        }

        long long abs_casque = (casque < 0) ? -casque : casque;
        long long abs_simulateur = (simulateur < 0) ? -simulateur : simulateur;

        if (abs_casque > pire_casque) {
            pire_casque = abs_casque;
        }
        if (abs_simulateur > pire_simulateur) {
            pire_simulateur = abs_simulateur;
        }

        std::cout << t << " CASQUE " << casque << " SIMULATEUR " << simulateur << "\n";
    }

    std::cout << "FAUSSES " << fausses << "\n";
    std::cout << "PIRE CASQUE " << pire_casque << "\n";
    std::cout << "PIRE SIMULATEUR " << pire_simulateur << "\n";

    return 0;
}
