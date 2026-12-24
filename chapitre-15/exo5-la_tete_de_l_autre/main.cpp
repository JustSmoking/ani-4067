#include <cmath>
#include <cstdint>
#include <iostream>
#include <string>

struct Vec3 {
    double x;
    double y;
    double z;
};

struct Quat {
    double x;
    double y;
    double z;
    double w;
};

Vec3 cross(const Vec3& p, const Vec3& q) {
    return {
        p.y * q.z - p.z * q.y,
        p.z * q.x - p.x * q.z,
        p.x * q.y - p.y * q.x
    };
}

Vec3 rotate(const Vec3& v, const Quat& q) {
    const Vec3 u{q.x, q.y, q.z};
    const Vec3 c1 = cross(u, v);
    const Vec3 c2 = cross(u, c1);
    return {
        v.x + 2.0 * q.w * c1.x + 2.0 * c2.x,
        v.y + 2.0 * q.w * c1.y + 2.0 * c2.y,
        v.z + 2.0 * q.w * c1.z + 2.0 * c2.z
    };
}

int64_t toMilli(double val) {
    return static_cast<int64_t>(std::llround(val * 1000.0));
}

int main() {
    std::string mode;
    if (!(std::cin >> mode)) {
        return 0;
    }

    int64_t N = 0;
    if (!(std::cin >> N)) {
        return 0;
    }

    const double PI = std::acos(-1.0);
    const Vec3 avantRepos{0.0, 0.0, -1.0};
    const Vec3 hautRepos{0.0, 1.0, 0.0};
    const bool estWXYZ = (mode == "WXYZ");

    int64_t erreurs = 0;

    for (int64_t i = 1; i <= N; ++i) {
        int64_t aDeg = 0;
        int64_t bDeg = 0;
        std::cin >> aDeg >> bDeg;

        const double ha = (static_cast<double>(aDeg) * PI / 180.0) / 2.0;
        const double hb = (static_cast<double>(bDeg) * PI / 180.0) / 2.0;

        const double cha = std::cos(ha);
        const double sha = std::sin(ha);
        const double chb = std::cos(hb);
        const double shb
