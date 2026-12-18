#include <iostream>
#include <string>
#include <vector>

struct Cible {
    long long w;
    long long h;
};

int main() {
    long long L = 0;
    long long H = 0;
    int F = 0;
    int N = 0;
    if (!(std::cin >> L >> H >> F >> N)) return 0;

    bool offscreen_allume = false;
    std::vector<Cible> cibles;
    int cible_courante = 0; // 0 = fenêtre, sinon index 1-based de la cible
    long long zone_w = L;
    long long zone_h = H;

    std::vector<bool> tampon_bloque(static_cast<std::size_t>(F), false);
    int images_dessinees = 0;
    bool bloque = false;

    for (int i = 0; i < N; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "allume") {
            std::string nom;
            std::cin >> nom;
            if (!bloque && nom == "OFFSCREEN") {
                offscreen_allume = true;
            }
        } else if (ordre == "cible") {
            long long w = 0;
            long long h = 0;
            std::cin >> w >> h;
            if (!bloque) {
                if (!offscreen_allume) {
                    std::cout << "CIBLE NULLE\n";
                } else {
                    cibles.push_back({w, h});
                    std::cout << "CIBLE " << cibles.size() << " " << w << " " << h << "\n";
                }
            }
        } else if (ordre == "vers") {
            long long k = 0;
            std::cin >> k;
            if (!bloque) {
                if (k == 0 || (k >= 1 && k <= static_cast<long long>(cibles.size()))) {
                    cible_courante = static_cast<int>(k);
                } else {
                    std::cout << "VERS REFUSE\n";
                }
            }
        } else if (ordre == "taille") {
            long long w = 0;
            long long h = 0;
            std::cin >> w >> h;
            if (!bloque) {
                zone_w = w;
                zone_h = h;
            }
        } else if (ordre == "image") {
            if (!bloque) {
                int num_image = images_dessinees + 1;
                std::size_t idx_tampon = static_cast<std::size_t>((num_image - 1) % F);

                if (tampon_bloque[idx_tampon]) {
                    std::cout << "BLOQUE " << num_image << "\n";
                    bloque = true;
                } else {
                    images_dessinees++;
                    if (cible_courante == 0) {
                        std::cout << "IMAGE " << num_image << " FENETRE\n";
                    } else {
                        std::cout << "IMAGE " << num_image << " CIBLE " << cible_courante << "\n";
                        const Cible& c = cibles[static_cast<std::size_t>(cible_courante - 1)];
                        if (zone_w > c.w || zone_h > c.h) {
                            tampon_bloque[idx_tampon] = true;
                        }
                    }
                }
            }
        }
    }

    std::cout << "IMAGES " << images_dessinees << "\n";
    std::cout << "ETAT " << (bloque ? "BLOQUE" : "LIBRE") << "\n";

    return 0;
}
