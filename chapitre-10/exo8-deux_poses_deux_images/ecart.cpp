#include <cmath>
#include <cstdlib>
#include <iostream>

int main() {
    long long N = 0;
    long long d = 0;
    if (!(std::cin >> N >> d)) {
        return 1;
    }

    long long sumPos = 0;
    long long sumAng = 0;

    for (long long t = 1; t <= N; ++t) {
        long long x1 = 0, z1 = 0, a1 = 0;
        long long x2 = 0, z2 = 0, a2 = 0;
        std::cin >> x1 >> z1 >> a1 >> x2 >> z2 >> a2;

        double dx = static_cast<double>(x2 - x1);
        double dz = static_cast<double>(z2 - z1);
        long long p = std::llround(std::sqrt(dx * dx + dz * dz));
        long long a = std::llabs(a2 - a1);

        sumPos += p;
        sumAng += a;

        std::cout << t << " POSITION " << p << " ANGLE " << a << '\n';
    }

    if (N == 0 || d == 0) {
        std::cout << "AUCUNE\n";
    } else {
        long long avgPos = sumPos / N;
        long long avgAng = sumAng / N;
        long long speed = sumAng / (N * d);

        std::cout << "MOYENNE POSITION " << avgPos << '\n';
        std::cout << "MOYENNE ANGLE " << avgAng << '\n';
        std::cout << "VITESSE " << speed << '\n';
    }

    return 0;
}
