#include <algorithm>
#include <iostream>

int main() {
    long long vmax, F, Pf, Po, hz;
    int N;

    if (!(std::cin >> vmax >> F >> Pf >> Po >> hz >> N)) return 0;

    long long c = 0;
    long long max_c = 0;
    int images_assombries = 0;

    for (int i = 1; i <= N; ++i) {
        long long vitesse;
        std::cin >> vitesse;

        long long v_eff = std::min(vitesse, vmax);
        long long cible = (F * v_eff) / vmax;

        if (cible > c) {
            c = std::min(cible, c + Pf);
        } else if (cible < c) {
            c = std::max(cible, c - Po);
        }

        if (c > max_c) {
            max_c = c;
        }
        if (c > 0) {
            images_assombries++;
        }

        std::cout << i << " " << cible << " " << c << "\n";
    }

    long long n_fermeture = (F + Pf - 1) / Pf;
    long long t_fermeture = (n_fermeture * 1000) / hz;

    long long n_ouverture = (F + Po - 1) / Po;
    long long t_ouverture = (n_ouverture * 1000) / hz;

    std::cout << "FERMETURE " << n_fermeture << " IMAGES " << t_fermeture << " MS\n";
    std::cout << "OUVERTURE " << n_ouverture << " IMAGES " << t_ouverture << " MS\n";
    std::cout << "MAX " << max_c << " IMAGES_ASSOMBRIES " << images_assombries << "\n";

    return 0;
}