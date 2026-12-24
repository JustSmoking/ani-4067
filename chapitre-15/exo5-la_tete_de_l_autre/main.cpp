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

static Vec3 cross(const Vec3& p, const Vec3& q) {
    Vec3 r;
    r.x = p.y * q.z - p.z * q.y;
    r.y = p.z * q.x - p.x * q.z;
    r.z = p.x * q.y - p.y * q.x;
    return r;
}

static Vec3 rotate(const Vec3& v, const Quat& q) {
    Vec3 u;
    u.x = q.x;
    u.y = q.y;
    u.z = q.z;

    Vec3 c1 = cross(u, v);
    Vec3 c2 = cross(u, c1);

    Vec3 res;
    res.x = v.x + 2.0 * q.w * c1.x + 2.0 * c2.x;
    res.y = v.y + 2.0 * q.w * c1.y + 2.0 * c2.y;
    res.z = v.z + 2.0 * q.w * c1.z + 2.0 * c2.z;
    return res;
}

static long long toMilli(double val) {
    double scaled = val * 1000.0;
    if (scaled >= 0.0) {
        return static_cast<long long>(scaled + 0.5);
    }
    return static_cast<long long>(scaled - 0.5);
}

int main() {
    std::string mode;
    if (!(std::cin >> mode)) {
        return 0;
    }

    long long N = 0;
    if (!(std::cin >> N)) {
        return 0;
    }

    const double PI = 3.14159265358979323846;
    const Vec3 avantRepos = {0.0, 0.0, -1.0};
    const Vec3 hautRepos  = {0.0, 1.0, 0.0};
    const bool estWXYZ = (mode == "WXYZ");

    long long erreurs = 0;

    for (long long i = 1; i <= N; ++i) {
        long long aDeg = 0;
        long long bDeg = 0;
        std::cin >> aDeg >> bDeg;

        const double ha = (static_cast<double>(aDeg) * PI / 180.0) * 0.5;
        const double hb = (static_cast<double>(bDeg) * PI / 180.0) * 0.5;

        const double cha = std::cos(ha);
        const double sha = std::sin(ha);
        const double chb = std::cos(hb);
        const double shb = std::sin(hb);

        Quat env;
        env.x = cha * shb;
        env.y = sha * chb;
        env.z = -sha * shb;
        env.w = cha * chb;

        Quat rec;
        if (estWXYZ) {
            rec.w = env.x;
            rec.x = env.y;
            rec.y = env.z;
            rec.z = env.w;
        } else {
            rec = env;
        }

        const Vec3 aEnv = rotate(avantRepos, env);
        const Vec3 hEnv = rotate(hautRepos, env);

        const Vec3 aRec = rotate(avantRepos, rec);
        const Vec3 hRec = rotate(hautRepos, rec);

        const long long eax = toMilli(aEnv.x);
        const long long eay = toMilli(aEnv.y);
        const long long eaz = toMilli(aEnv.z);
        const long long ehx = toMilli(hEnv.x);
        const long long ehy = toMilli(hEnv.y);
        const long long ehz = toMilli(hEnv.z);

        const long long rax = toMilli(aRec.x);
        const long long ray = toMilli(aRec.y);
        const long long raz = toMilli(aRec.z);
        const long long rhx = toMilli(hRec.x);
        const long long rhy = toMilli(hRec.y);
        const long long rhz = toMilli(hRec.z);

        const bool avantEgal = (eax == rax && eay == ray && eaz == raz);
        const bool hautEgal  = (ehx == rhx && ehy == rhy && ehz == rhz);

        const char* verdict = "JUSTE";
        if (!avantEgal) {
            verdict = "FAUX";
            ++erreurs;
        } else if (!hautEgal) {
            verdict = "RENVERSE";
            ++erreurs;
        }

        std::cout << i << " ENVOYE "
                  << eax << " " << eay << " " << eaz << " "
                  << ehx << " " << ehy << " " << ehz << "\n";
        std::cout << i << " RECU "
                  << rax << " " << ray << " " << raz << " "
                  << rhx << " " << rhy << " " << rhz << " "
                  << verdict << "\n";
    }

    std::cout << "ERREURS " << erreurs << " SUR " << N << "\n";
    return 0;
}
