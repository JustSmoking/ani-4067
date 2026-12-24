#include <cstdint>
#include <iostream>
#include <string>

int main() {
    uint32_t M = 0;
    if (!(std::cin >> M)) {
        return 0;
    }

    int64_t N = 0;
    if (!(std::cin >> N)) {
        return 0;
    }

    int64_t recus = 0;
    int64_t soi = 0;
    int64_t invalides = 0;

    for (int64_t i = 1; i <= N; ++i) {
        int64_t n = 0;
        std::cin >> n;

        uint32_t octets[8] = {0};
        for (int64_t j = 0; j < n; ++j) {
            unsigned int valeur = 0;
            std::cin >> std::hex >> valeur;
            if (j < 8) {
                octets[j] = static_cast<uint32_t>(valeur);
            }
        }
        std::cin >> std::dec;

        if (n != 8) {
            std::cout << i << " INVALIDE\n";
            ++invalides;
            continue;
        }

        // Décodage big-endian (octet de poids fort en tête)
        uint32_t id = (octets[0] << 24) |
                      (octets[1] << 16) |
                      (octets[2] << 8)  |
                      octets[3];

        uint32_t compteur = (octets[4] << 24) |
                            (octets[5] << 16) |
                            (octets[6] << 8)  |
                            octets[7];

        if (id == M) {
            std::cout << i << " SOI\n";
            ++soi;
        } else {
            std::cout << i << " " << id << " " << compteur << "\n";
            ++recus;
        }
    }

    std::cout << "RECUS " << recus << " SOI " << soi << " INVALIDES " << invalides << "\n";
    return 0;
}
