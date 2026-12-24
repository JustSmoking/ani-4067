#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

struct Vec3 {
    long long x;
    long long y;
    long long z;
};

static Vec3 rotateQuarterTurns(Vec3 v, int k) {
    switch (k % 4) {
        case 0: return {v.x, v.y, v.z};
        case 1: return {v.z, v.y, -v.x};
        case 2: return {-v.x, v.y, -v.z};
        case 3: return {-v.z, v.y, v.x};
        default: return v;
    }
}

static Vec3 toWorld(Vec3 headPos, int k, Vec3 localOffset, bool isLeft) {
    if (isLeft) {
        localOffset.x = -localOffset.x;
    }
    Vec3 rotated = rotateQuarterTurns(localOffset, k);
    return {
        headPos.x + rotated.x,
        headPos.y + rotated.y,
        headPos.z + rotated.z
    };
}

static int findClosestObject(const Vec3& handPos, const std::vector<Vec3>& objects) {
    const long long maxDistSq = 150LL * 150LL; // 22500
    long long bestDistSq = maxDistSq + 1;
    int bestIndex = -1;

    for (std::size_t i = 0; i < objects.size(); ++i) {
        long long dx = objects[i].x - handPos.x;
        long long dy = objects[i].y - handPos.y;
        long long dz = objects[i].z - handPos.z;
        long long distSq = dx * dx + dy * dy + dz * dz;
        if (distSq <= maxDistSq && distSq < bestDistSq) {
            bestDistSq = distSq;
            bestIndex = static_cast<int>(i + 1);
        }
    }
    return bestIndex;
}

int main() {
    int H = 0;
    int M = 0;
    if (!(std::cin >> H >> M)) {
        return 1;
    }

    struct HeadPose {
        Vec3 pos;
        int k;
    };

    std::vector<HeadPose> heads(H);
    for (int i = 0; i < H; ++i) {
        std::cin >> heads[i].pos.x >> heads[i].pos.y >> heads[i].pos.z >> heads[i].k;
    }

    std::vector<Vec3> objects(M);
    for (int i = 0; i < M; ++i) {
        std::cin >> objects[i].x >> objects[i].y >> objects[i].z;
    }

    const Vec3 rightPalmOffset = {180, -300, -250};
    const Vec3 rightAimOffset  = {180, -250, -400};

    for (int i = 0; i < H; ++i) {
        Vec3 palmD = toWorld(heads[i].pos, heads[i].k, rightPalmOffset, false);
        Vec3 aimD  = toWorld(heads[i].pos, heads[i].k, rightAimOffset,  false);
        Vec3 palmG = toWorld(heads[i].pos, heads[i].k, rightPalmOffset, true);
        Vec3 aimG  = toWorld(heads[i].pos, heads[i].k, rightAimOffset,  true);

        std::cout << "TETE " << (i + 1) << '\n';
        std::cout << "PAUME D " << palmD.x << ' ' << palmD.y << ' ' << palmD.z << '\n';
        std::cout << "VISEE D " << aimD.x  << ' ' << aimD.y  << ' ' << aimD.z  << '\n';
        std::cout << "PAUME G " << palmG.x << ' ' << palmG.y << ' ' << palmG.z << '\n';
        std::cout << "VISEE G " << aimG.x  << ' ' << aimG.y  << ' ' << aimG.z  << '\n';

        int grabPalm = findClosestObject(palmD, objects);
        if (grabPalm != -1) {
            std::cout << "SAISIE PAUME " << grabPalm << '\n';
        } else {
            std::cout << "SAISIE PAUME AUCUNE\n";
        }

        int grabAim = findClosestObject(aimD, objects);
        if (grabAim != -1) {
            std::cout << "SAISIE VISEE " << grabAim << '\n';
        } else {
            std::cout << "SAISIE VISEE AUCUNE\n";
        }
    }

    double dx = static_cast<double>(rightAimOffset.x - rightPalmOffset.x);
    double dy = static_cast<double>(rightAimOffset.y - rightPalmOffset.y);
    double dz = static_cast<double>(rightAimOffset.z - rightPalmOffset.z);
    long long gap = std::llround(std::sqrt(dx * dx + dy * dy + dz * dz));
    std::cout << "ECART " << gap << '\n';

    return 0;
}
