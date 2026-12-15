#include <cstdlib>
#include <iostream>

int main() {
    long long v, B, D;
    long long t0;
    int N;

    if (!(std::cin >> v >> B >> D)) return 0;
    std::cin >> t0 >> N;

    if (N == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    long long t_prec = t0;

    long long dist_sans = 0;
    long long max_saut_sans = 0;
    int img_sans = 0;

    long long dist_avec = 0;
    long long max_saut_avec = 0;
    int img_avec = 0;

    int remplaces = 0;

    for (int i = 1; i <= N; ++i) {
        long long t, p;
        std::cin >> t >> p;

        long long pas_sans = t - t_prec;
        t_prec = t;

        long long pas_avec = pas_sans;
        if (pas_sans < 0 || pas_sans > B) {
            pas_avec = D;
            remplaces++;
        }

        long long dep_sans = v * pas_sans * p;
        dist_sans += dep_sans;
        long long abs_sans = std::llabs(dep_sans);
        if (abs_sans > max_saut_sans) {
            max_saut_sans = abs_sans;
            img_sans = i;
        }

        long long dep_avec = v * pas_avec * p;
        dist_avec += dep_avec;
        long long abs_avec = std::llabs(dep_avec);
        if (abs_avec > max_saut_avec) {
            max_saut_avec = abs_avec;
            img_avec = i;
        }
    }

    std::cout << "SANS_BORNE DISTANCE " << dist_sans << " SAUT " << max_saut_sans << " IMAGE ";
    if (max_saut_sans == 0) {
        std::cout << "AUCUNE\n";
    } else {
        std::cout << img_sans << "\n";
    }

    std::cout << "AVEC_BORNE DISTANCE " << dist_avec << " SAUT " << max_saut_avec << " IMAGE ";
    if (max_saut_avec == 0) {
        std::cout << "AUCUNE\n";
    } else {
        std::cout << img_avec << "\n";
    }

    std::cout << "REMPLACES " << remplaces << "\n";

    return 0;
}