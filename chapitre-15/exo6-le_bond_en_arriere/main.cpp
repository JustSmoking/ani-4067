#include <cstdint>
#include <iostream>

int main() {
    int64_t N = 0;
    if (!(std::cin >> N)) {
        return 0;
    }

    int64_t bondsSans = 0;
    int64_t bondsAvec = 0;
    int64_t reculMaxSans = 0;
    int64_t reculMaxAvec = 0;
    int64_t desordre = 0;
    int64_t jetes = 0;

    bool hasSans = false;
    int64_t prevNumSans = 0;
    int64_t prevPosSans = 0;

    bool hasAvec = false;
    int64_t prevNumAvec = 0;
    int64_t prevPosAvec = 0;

    bool hasMaxRecu = false;
    int64_t maxNumRecu = 0;

    for (int64_t i = 1; i <= N; ++i) {
        int64_t n = 0;
        int64_t x = 0;
        std::cin >> n >> x;

        // Désordre : numéro strictement inférieur au plus grand numéro reçu avant lui
        if (hasMaxRecu && n < maxNumRecu) {
            ++desordre;
        }
        if (!hasMaxRecu || n > maxNumRecu) {
            maxNumRecu = n;
            hasMaxRecu = true;
        }

        // Récepteur SANS : applique toujours le paquet
        if (hasSans) {
            if (n < prevNumSans) {
                ++bondsSans;
            }
            if (x < prevPosSans) {
                const int64_t recul = prevPosSans - x;
                if (recul > reculMaxSans) {
                    reculMaxSans = recul;
                }
            }
        }
        prevNumSans = n;
        prevPosSans = x;
        hasSans = true;

        // Récepteur AVEC : applique le premier, jette si n < dernier appliqué (un égal s'applique)
        if (!hasAvec || n >= prevNumAvec) {
            if (hasAvec) {
                if (n < prevNumAvec) {
                    ++bondsAvec;
                }
                if (x < prevPosAvec) {
                    const int64_t recul = prevPosAvec - x;
                    if (recul > reculMaxAvec) {
                        reculMaxAvec = recul;
                    }
                }
            }
            prevNumAvec = n;
            prevPosAvec = x;
            hasAvec = true;

            std::cout << i << " " << n << " SANS " << x << " AVEC " << x << "\n";
        } else {
            ++jetes;
            std::cout << i << " " << n << " SANS " << x << " AVEC JETE\n";
        }
    }

    std::cout << "BONDS SANS " << bondsSans << " AVEC " << bondsAvec << "\n";
    std::cout << "RECUL_MAX SANS " << reculMaxSans << " AVEC " << reculMaxAvec << "\n";
    std::cout << "DESORDRE " << desordre << " SUR " << N << "\n";
    std::cout << "JETES " << jetes << "\n";
    return 0;
}
