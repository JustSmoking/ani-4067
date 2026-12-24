#include <iostream>
#include <string>

int main() {
    long long v = 0;
    int T = 0;
    if (!(std::cin >> v >> T)) {
        return 1;
    }

    long long offsetX = 0;
    long long offsetZ = 0;
    int diagonals = 0;

    for (int t = 1; t <= T; ++t) {
        int k = 0;
        int n = 0;
        std::cin >> k >> n;

        int x = 0;
        int y = 0;
        for (int i = 0; i < n; ++i) {
            std::string key;
            std::cin >> key;
            if (key == "F_DROITE") {
                x += 1;
            } else if (key == "F_GAUCHE") {
                x -= 1;
            } else if (key == "F_HAUT") {
                y += 1;
            } else if (key == "F_BAS") {
                y -= 1;
            }
        }

        long long ax = 0, az = 0;
        long long dx = 0, dz = 0;
        switch (k % 4) {
            case 0:
                ax = 0; az = -1;
                dx = 1; dz = 0;
                break;
            case 1:
                ax = -1; az = 0;
                dx = 0; dz = -1;
                break;
            case 2:
                ax = 0; az = 1;
                dx = -1; dz = 0;
                break;
            case 3:
                ax = 1; az = 0;
                dx = 0; dz = 1;
                break;
        }

        offsetX += v * (y * ax + x * dx);
        offsetZ += v * (y * az + x * dz);

        if (x != 0 && y != 0) {
            ++diagonals;
        }

        std::cout << t << ' ' << x << ',' << y << ' ' << offsetX << ' ' << offsetZ << '\n';
    }

    std::cout << "DECALAGE " << offsetX << ' ' << offsetZ << '\n';
    std::cout << "DIAGONALES " << diagonals << '\n';

    return 0;
}
