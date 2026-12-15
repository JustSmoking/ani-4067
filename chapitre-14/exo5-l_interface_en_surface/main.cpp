#include <cmath>
#include <iostream>

int main() {
    double cx, cy, zp, W, H;
    long long PX, PY;
    int R;

    if (!(std::cin >> cx >> cy >> zp >> W >> H)) return 0;
    std::cin >> PX >> PY;
    std::cin >> R;

    int k = 0;

    for (int i = 1; i <= R; ++i) {
        double ox, oy, oz, dx, dy, dz;
        std::cin >> ox >> oy >> oz >> dx >> dy >> dz;

        if (oz <= zp) {
            std::cout << i << " DOS\n";
        } else if (dz == 0.0) {
            std::cout << i << " PARALLELE\n";
        } else if (dz > 0.0) {
            std::cout << i << " OPPOSE\n";
        } else {
            double t = (zp - oz) / dz;
            double x = ox + t * dx;
            double y = oy + t * dy;

            double u = (x - (cx - W / 2.0)) / W;
            double v = ((cy + H / 2.0) - y) / H;

            if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
                std::cout << i << " HORS\n";
            } else {
                long long col = static_cast<long long>(std::floor(u * PX));
                long long lig = static_cast<long long>(std::floor(v * PY));
                std::cout << i << " PIXEL " << col << " " << lig << "\n";
                k++;
            }
        }
    }

    std::cout << "TOUCHES " << k << " SUR " << R << "\n";
    return 0;
}