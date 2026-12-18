#include <cmath>
#include <iostream>
#include <string>

struct Pose {
    long long x = 0;
    long long y = 0;
    long long z = 0;
    int k = 0;
};

void tourner(long long x, long long z, int k, long long& rx, long long& rz) {
    if (k == 0) {
        rx = x;
        rz = z;
    } else if (k == 1) {
        rx = z;
        rz = -x;
    } else if (k == 2) {
        rx = -x;
        rz = -z;
    } else {
        rx = -z;
        rz = x;
    }
}

Pose composer(const Pose& A, const Pose& p) {
    long long rx = 0;
    long long rz = 0;
    tourner(p.x, p.z, A.k, rx, rz);

    Pose res;
    res.x = A.x + rx;
    res.y = A.y + p.y;
    res.z = A.z + rz;
    res.k = (A.k + p.k) % 4;
    return res;
}

int main() {
    Pose ancre;
    if (!(std::cin >> ancre.x >> ancre.y >> ancre.z >> ancre.k)) return 0;

    long long ex = 0;
    long long ey = 0;
    long long ez = 0;
    std::cin >> ex >> ey >> ez;

    int N = 0;
    std::cin >> N;

    for (int i = 1; i <= N; ++i) {
        char E = '-';
        Pose p;
        long long w = 0;
        long long h = 0;
        std::cin >> E >> p.x >> p.y >> p.z >> p.k >> w >> h;

        bool est_local = (E == 'L' || E == '-');
        std::string nom_espace = est_local ? "LOCAL" : "STAGE";

        Pose centre = est_local ? composer(ancre, p) : p;

        std::cout << "PANNEAU " << i << " " << nom_espace << "\n";

        long long hw = w / 2;
        long long hh = h / 2;

        long long coins_x[4] = {-hw, hw, hw, -hw};
        long long coins_y[4] = {-hh, -hh, hh, hh};

        for (int c = 0; c < 4; ++c) {
            long long rx = 0;
            long long rz = 0;
            tourner(coins_x[c], 0, centre.k, rx, rz);

            long long cx = centre.x + rx;
            long long cy = centre.y + coins_y[c];
            long long cz = centre.z + rz;

            std::cout << cx << " " << cy << " " << cz << "\n";
        }

        double dx = static_cast<double>(centre.x - ex);
        double dy = static_cast<double>(centre.y - ey);
        double dz = static_cast<double>(centre.z - ez);
        long long dist = std::llround(std::sqrt(dx * dx + dy * dy + dz * dz));

        std::cout << "DISTANCE " << dist << "\n";
    }

    std::cout << "PANNEAUX " << N << "\n";

    return 0;
}
