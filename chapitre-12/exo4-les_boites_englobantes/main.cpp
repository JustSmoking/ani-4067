#include <iostream>
#include <vector>

struct Box {
    long long x;
    long long z;
    long long hx;
    long long hz;
};

struct View {
    long long cx;
    long long cz;
    int k;
};

static bool isCulled(const View& view, const Box& box, long long farDist, bool forgetPos) {
    long long bx = forgetPos ? 0 : box.x;
    long long bz = forgetPos ? 0 : box.z;

    long long xs[4] = {bx - box.hx, bx + box.hx, bx - box.hx, bx + box.hx};
    long long zs[4] = {bz - box.hz, bz - box.hz, bz + box.hz, bz + box.hz};

    int outRight = 0;
    int outLeft = 0;
    int outFar = 0;

    for (int i = 0; i < 4; ++i) {
        long long dx = xs[i] - view.cx;
        long long dz = zs[i] - view.cz;

        long long rx = 0;
        long long rz = 0;
        switch (view.k) {
            case 0:
                rx = dx;
                rz = dz;
                break;
            case 1:
                rx = dz;
                rz = -dx;
                break;
            case 2:
                rx = -dx;
                rz = -dz;
                break;
            case 3:
                rx = -dz;
                rz = dx;
                break;
        }

        if (rx + rz > 0) {
            ++outRight;
        }
        if (rz - rx > 0) {
            ++outLeft;
        }
        if (rz < -farDist) {
            ++outFar;
        }
    }

    return (outRight == 4) || (outLeft == 4) || (outFar == 4);
}

int main() {
    long long F = 0;
    int V = 0;
    if (!(std::cin >> F >> V)) {
        return 1;
    }

    if (V == 0) {
        std::cout << "AUCUNE VUE\n";
        return 0;
    }

    std::vector<View> views(V);
    for (int i = 0; i < V; ++i) {
        std::cin >> views[i].cx >> views[i].cz >> views[i].k;
    }

    int N = 0;
    std::cin >> N;

    std::vector<Box> boxes(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> boxes[i].x >> boxes[i].z >> boxes[i].hx >> boxes[i].hz;
    }

    for (int j = 0; j < V; ++j) {
        int culledRight = 0;
        int culledForget = 0;
        for (int i = 0; i < N; ++i) {
            if (isCulled(views[j], boxes[i], F, false)) {
                ++culledRight;
            }
            if (isCulled(views[j], boxes[i], F, true)) {
                ++culledForget;
            }
        }

        std::cout << "VUE " << (j + 1) << " JUSTE ELIMINES " << culledRight
                  << " DESSINES " << (N - culledRight) << '\n';
        std::cout << "VUE " << (j + 1) << " OUBLI ELIMINES " << culledForget
                  << " DESSINES " << (N - culledForget) << '\n';
    }

    return 0;
}
