#include <iostream>

int main() {
    long long hz = 0;
    long long ipd = 0;
    int N = 0;
    if (!(std::cin >> hz >> ipd >> N)) {
        return 1;
    }

    long long x = 0;
    long long y = 0;
    long long z = 0;
    long long k0 = 0;
    long long dk = 0;
    long long vx = 0;
    std::cin >> x >> y >> z >> k0 >> dk >> vx;

    if (hz <= 1) {
        hz = 72;
    }

    long long period = 1000000000LL / hz;
    long long halfIpd = ipd / 2;

    std::cout << "PERIODE " << period << '\n';

    for (int t = 1; t <= N; ++t) {
        long long k = (k0 + (t - 1) * dk) % 4;
        long long hx = x + (t - 1) * vx;
        long long hy = y;
        long long hzPos = z;

        long long rx = 0;
        long long rz = 0;
        switch (k) {
            case 0:
                rx = 1; rz = 0;
                break;
            case 1:
                rx = 0; rz = -1;
                break;
            case 2:
                rx = -1; rz = 0;
                break;
            case 3:
                rx = 0; rz = 1;
                break;
        }

        long long gx = hx - halfIpd * rx;
        long long gy = hy;
        long long gz = hzPos - halfIpd * rz;

        long long dx = hx + halfIpd * rx;
        long long dy = hy;
        long long dz = hzPos + halfIpd * rz;

        long long instant = static_cast<long long>(t) * period;

        std::cout << t
                  << " G " << gx << ' ' << gy << ' ' << gz
                  << " D " << dx << ' ' << dy << ' ' << dz
                  << " I " << instant << '\n';
    }

    return 0;
}
