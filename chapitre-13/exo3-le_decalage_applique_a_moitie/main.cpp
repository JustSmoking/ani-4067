#include <iostream>
#include <string>
#include <vector>

int main() {
    int N;
    if (!(std::cin >> N)) return 0;

    long long ox = 0;
    long long oz = 0;
    for (int i = 0; i < N; ++i) {
        long long dx, dz;
        std::cin >> dx >> dz;
        ox += dx;
        oz += dz;
    }

    long long tx, ty, tz;
    std::cin >> tx >> ty >> tz;

    int M;
    std::cin >> M;

    std::cout << "DECALAGE " << ox << " " << oz << "\n";

    if (M == 0) {
        std::cout << "AUCUN OBJET\n";
        return 0;
    }

    long long cam_x = tx + ox;
    long long cam_y = ty;
    long long cam_z = tz + oz;

    std::vector<std::string> decroches;

    for (int i = 0; i < M; ++i) {
        std::string nom;
        char type;
        long long x, y, z;
        std::cin >> nom >> type >> x >> y >> z;

        long long monde_juste_x = (type == 'S') ? (x + ox) : x;
        long long monde_juste_y = y;
        long long monde_juste_z = (type == 'S') ? (z + oz) : z;

        long long monde_moitie_x = x;
        long long monde_moitie_y = y;
        long long monde_moitie_z = z;

        long long vue_juste_x = monde_juste_x - cam_x;
        long long vue_juste_y = monde_juste_y - cam_y;
        long long vue_juste_z = monde_juste_z - cam_z;

        long long vue_moitie_x = monde_moitie_x - cam_x;
        long long vue_moitie_y = monde_moitie_y - cam_y;
        long long vue_moitie_z = monde_moitie_z - cam_z;

        std::cout << nom
                  << " JUSTE " << vue_juste_x << " " << vue_juste_y << " " << vue_juste_z
                  << " MOITIE " << vue_moitie_x << " " << vue_moitie_y << " " << vue_moitie_z << "\n";

        if (vue_juste_x != vue_moitie_x || vue_juste_y != vue_moitie_y || vue_juste_z != vue_moitie_z) {
            decroches.push_back(nom);
        }
    }

    std::cout << "DECROCHES";
    if (decroches.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& nom : decroches) {
            std::cout << " " << nom;
        }
    }
    std::cout << "\n";

    return 0;
}