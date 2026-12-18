#include <cstdint>
#include <iostream>

int main() {
    int N = 0;
    if (!(std::cin >> N)) return 0;

    int refusees = 0;
    int faux_signe = 0;
    int faux_non_signe = 0;

    for (int i = 0; i < N; ++i) {
        unsigned long long n = 0;
        unsigned long long r = 0;
        std::cin >> n >> r;

        if (n == 0 || n > 4) {
            std::cout << n << " " << r << " REFUSEE\n";
            refusees++;
        } else {
            unsigned long long prochaine = r % n;

            int p_int = static_cast<int>(prochaine);
            int n_int = static_cast<int>(n);
            int juste = (p_int + n_int - 1) % n_int;
            int signe = (p_int - 1) % n_int;

            uint32_t p_u32 = static_cast<uint32_t>(prochaine);
            uint32_t n_u32 = static_cast<uint32_t>(n);
            uint32_t nonsigne = (p_u32 - 1u) % n_u32;

            if (signe != juste) {
                faux_signe++;
            }
            if (static_cast<int>(nonsigne) != juste) {
                faux_non_signe++;
            }

            std::cout << n << " " << r << " " << prochaine << " "
                      << juste << " " << signe << " " << nonsigne << "\n";
        }
    }

    std::cout << "REFUSEES " << refusees << "\n";
    std::cout << "FAUX SIGNE " << faux_signe << "\n";
    std::cout << "FAUX NON SIGNE " << faux_non_signe << "\n";

    return 0;
}
