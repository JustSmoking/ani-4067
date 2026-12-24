#include <cstdlib>
#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    int64_t M = 0;
    std::string mode;
    if (!(std::cin >> M >> mode)) {
        return 0;
    }

    int64_t ex = 0, ey = 0, ez = 0;
    std::cin >> ex >> ey >> ez;

    int64_t C = 0;
    std::cin >> C;
    std::vector<std::string> couleurs(static_cast<std::size_t>(C));
    for (int64_t i = 0; i < C; ++i) {
        std::cin >> couleurs[static_cast<std::size_t>(i)];
    }

    int64_t N = 0;
    std::cin >> N;

    const bool filtre = (mode == "FILTRE");
    std::unordered_map<int64_t, std::size_t> rangParId;

    // Direction avant (fx, fz) et droite (dx, dz) pour k = 0, 1, 2, 3
    const int64_t avantX[4]  = { 0, -1, 0, 1 };
    const int64_t avantZ[4]  = { -1, 0, 1, 0 };
    const int64_t droiteX[4] = { 1, 0, -1, 0 };
    const int64_t droiteZ[4] = { 0, -1, 0, 1 };

    int64_t dessines = 0;
    bool ecranUni = false;

    for (int64_t i = 0; i < N; ++i) {
        int64_t id = 0, hx = 0, hy = 0, hz = 0, k = 0;
        std::cin >> id >> hx >> hy >> hz >> k;

        if (filtre && id == M) {
            std::cout << id << " SOI IGNORE\n";
            continue;
        }

        // Attribution ou récupération du rang de couleur
        auto it = rangParId.find(id);
        std::size_t rang = 0;
        if (it == rangParId.end()) {
            rang = rangParId.size();
            rangParId[id] = rang;
        } else {
            rang = it->second;
        }
        const std::string& couleur = couleurs[rang % static_cast<std::size_t>(C)];

        // Reste positif modulo 4 même si k est négatif
        const int64_t rot = ((k % 4) + 4) % 4;

        // Repère de regard : tête + 100 * avant en (x, z), hauteur hy
        const int64_t rx = hx + 100 * avantX[rot];
        const int64_t ry = hy;
        const int64_t rz = hz + 100 * avantZ[rot];

        std::cout << id << " COULEUR " << couleur << " REGARD " << rx << " " << ry << " " << rz << "\n";
        ++dessines;

        // Vecteur de la tête aux yeux
        const int64_t vx = ex - hx;
        const int64_t vy = ey - hy;
        const int64_t vz = ez - hz;

        // Produits scalaires avec la droite (G) et l'avant (F) en (x, z)
        const int64_t G = vx * droiteX[rot] + vz * droiteZ[rot];
        const int64_t F = vx * avantX[rot]  + vz * avantZ[rot];

        // Test strict : |G| < 90, |vy| < 110, |F| < 100
        if (std::llabs(G) < 90 && std::llabs(vy) < 110 && std::llabs(F) < 100) {
            ecranUni = true;
        }
    }

    std::cout << "DESSINES " << dessines << " CUBES " << (dessines * 3) << "\n";
    std::cout << "ECRAN " << (ecranUni ? "UNI" : "NORMAL") << "\n";
    return 0;
}
