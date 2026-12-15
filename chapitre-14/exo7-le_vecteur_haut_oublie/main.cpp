#include <iostream>
#include <string>

int main() {
    int N;
    if (!(std::cin >> N)) return 0;

    int k = 0;

    for (int i = 1; i <= N; ++i) {
        long long fx, fy, fz;
        long long ux, uy, uz;
        long long sx, sy, sz;
        std::cin >> fx >> fy >> fz >> ux >> uy >> uz >> sx >> sy >> sz;

        // Produit vectoriel r = f x u
        long long rx = fy * uz - fz * uy;
        long long ry = fz * ux - fx * uz;
        long long rz = fx * uy - fy * ux;

        bool r_nul = (rx == 0 && ry == 0 && rz == 0);
        bool u_nul = (ux == 0 && uy == 0 && uz == 0);

        if (r_nul || u_nul) {
            k++;
        }

        // 1. Détermination de COTE
        std::string cote;
        if (r_nul) {
            cote = "SANS_DROITE";
        } else {
            long long R = sx * rx + sy * ry + sz * rz;
            if (R > 0) {
                cote = "DROITE";
            } else if (R < 0) {
                cote = "GAUCHE";
            } else {
                cote = "MILIEU";
            }
        }

        // 2. Détermination de HAUT
        std::string haut;
        if (u_nul) {
            haut = "INCONNU";
        } else {
            long long U = sx * ux + sy * uy + sz * uz;
            if (U > 0) {
                haut = "DESSUS";
            } else if (U < 0) {
                haut = "DESSOUS";
            } else {
                haut = "NIVEAU";
            }
        }

        // 3. Détermination de AVANT
        long long F = sx * fx + sy * fy + sz * fz;
        std::string avant;
        if (F > 0) {
            avant = "DEVANT";
        } else if (F < 0) {
            avant = "DERRIERE";
        } else {
            avant = "TRAVERS";
        }

        std::cout << i << " " << cote << " " << haut << " " << avant << "\n";
    }

    std::cout << "INCOMPLETS " << k << " SUR " << N << "\n";
    return 0;
}