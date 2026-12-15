#include <cmath>
#include <iostream>

const double PI = 3.14159265358979323846;

int main() {
    double v;
    long long dz;
    int N;

    if (!(std::cin >> v >> dz)) return 0;
    std::cin >> N;

    if (N == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    double x = 0.0;
    double z = 0.0;
    double distance_totale = 0.0;
    double m = dz / 1000.0;

    for (int i = 1; i <= N; ++i) {
        double lacet, tangage;
        long long sx, sy;
        double dt;
        std::cin >> lacet >> tangage >> sx >> sy >> dt;

        long long s_carre = sx * sx + sy * sy;
        long long dz_carre = dz * dz;

        if (s_carre < dz_carre) {
            std::cout << i << " " << std::llround(x) << " " << std::llround(z) << " ZONE_MORTE\n";
            continue;
        }

        double lacet_rad = lacet * PI / 180.0;
        double tangage_rad = tangage * PI / 180.0;

        double fx = -std::sin(lacet_rad) * std::cos(tangage_rad);
        double fz = -std::cos(lacet_rad) * std::cos(tangage_rad);

        double L = std::sqrt(fx * fx + fz * fz);
        if (L <= 0.0001) {
            std::cout << i << " " << std::llround(x) << " " << std::llround(z) << " VERTICAL\n";
            continue;
        }

        // Renormalisation et vecteur droite dans le plan du sol
        fx /= L;
        fz /= L;
        double rx = -fz;
        double rz = fx;

        double a = std::sqrt(static_cast<double>(s_carre)) / 1000.0;
        double u = (a - m) / (1.0 - m);
        double d = v * u * dt / 1000.0;

        double nx = sx / (1000.0 * a);
        double ny = sy / (1000.0 * a);

        double px = (fx * ny + rx * nx) * d;
        double pz = (fz * ny + rz * nx) * d;

        x += px;
        z += pz;
        distance_totale += std::sqrt(px * px + pz * pz);

        std::cout << i << " " << std::llround(x) << " " << std::llround(z) << " MARCHE\n";
    }

    std::cout << "DISTANCE " << std::llround(distance_totale) << "\n";
    return 0;
}