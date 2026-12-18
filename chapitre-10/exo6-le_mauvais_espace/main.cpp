#include <iostream>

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

    int N = 0;
    std::cin >> N;

    int justes = 0;
    int fausses = 0;

    for (int i = 1; i <= N; ++i) {
        char D = 'S';
        char C = 'S';
        Pose p;
        std::cin >> D >> C >> p.x >> p.y >> p.z >> p.k;

        Pose vraie = (D == 'S') ? p : composer(ancre, p);
        Pose crue = (C == 'S') ? p : composer(ancre, p);

        long long dx = crue.x - vraie.x;
        long long dy = crue.y - vraie.y;
        long long dz = crue.z - vraie.z;
        int dk = (crue.k - vraie.k + 4) % 4;

        if (dx == 0 && dy == 0 && dz == 0 && dk == 0) {
            justes++;
        } else {
            fausses++;
        }

        std::cout << i << " CRU " << crue.x << " " << crue.y << " " << crue.z << " " << crue.k << "\n";
        std::cout << i << " ECART " << dx << " " << dy << " " << dz << " " << dk << "\n";
    }

    std::cout << "JUSTES " << justes << "\n";
    std::cout << "FAUSSES " << fausses << "\n";

    return 0;
}
