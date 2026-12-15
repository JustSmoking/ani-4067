#include <iostream>

int main() {
    long long L;
    long long px, pz;
    int N;

    if (!(std::cin >> L)) return 0;
    std::cin >> px >> pz;
    std::cin >> N;

    bool gachette_tenue_prec = false;
    bool derniere_visee_valide = false;
    long long dernier_x = 0;
    long long dernier_z = 0;
    int nb_sauts = 0;

    for (int i = 1; i <= N; ++i) {
        int g;
        long long ox, oy, oz, dx, dy, dz;
        std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;

        if (g == 1) {
            if (dy >= 0) {
                derniere_visee_valide = false;
                std::cout << i << " VISE HORS\n";
            } else {
                long long x = ox + (dx * oy) / (-dy);
                long long z = oz + (dz * oy) / (-dy);

                if (x >= -L && x <= L && z >= -L && z <= L) {
                    derniere_visee_valide = true;
                    dernier_x = x;
                    dernier_z = z;
                    std::cout << i << " VISE " << x << " " << z << "\n";
                } else {
                    derniere_visee_valide = false;
                    std::cout << i << " VISE HORS\n";
                }
            }
            gachette_tenue_prec = true;
        } else {
            if (gachette_tenue_prec) {
                if (derniere_visee_valide) {
                    px = dernier_x;
                    pz = dernier_z;
                    nb_sauts++;
                    std::cout << i << " SAUT " << px << " " << pz << "\n";
                } else {
                    std::cout << i << " ANNULE\n";
                }
            }
            gachette_tenue_prec = false;
        }
    }

    std::cout << "POSITION " << px << " " << pz << "\n";
    std::cout << "SAUTS " << nb_sauts << "\n";

    return 0;
}