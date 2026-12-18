#include <iostream>
#include <vector>

struct Pose {
    long long x;
    long long y;
    int k;
};

static inline void tourner(long long u, long long v, int k, long long& rx, long long& ry) {
    int angle = ((k % 4) + 4) % 4;
    if (angle == 0) {
        rx = u;
        ry = v;
    } else if (angle == 1) {
        rx = -v;
        ry = u;
    } else if (angle == 2) {
        rx = -u;
        ry = -v;
    } else {
        rx = v;
        ry = -u;
    }
}

static Pose composer(const Pose& a, const Pose& b) {
    long long rx = 0;
    long long ry = 0;
    tourner(b.x, b.y, a.k, rx, ry);
    return {a.x + rx, a.y + ry, (a.k + b.k) % 4};
}

static Pose inverser(const Pose& a) {
    int kp = (4 - (a.k % 4)) % 4;
    long long rx = 0;
    long long ry = 0;
    tourner(-a.x, -a.y, kp, rx, ry);
    return {rx, ry, kp};
}

int main() {
    int M = 0;
    int T = 0;
    if (!(std::cin >> M >> T)) return 0;

    std::vector<Pose> objets(static_cast<std::size_t>(M));
    for (int j = 0; j < M; ++j) {
        std::cin >> objets[static_cast<std::size_t>(j)].x
                 >> objets[static_cast<std::size_t>(j)].y
                 >> objets[static_cast<std::size_t>(j)].k;
        objets[static_cast<std::size_t>(j)].k = ((objets[static_cast<std::size_t>(j)].k % 4) + 4) % 4;
    }

    int prev_b = 0;
    int tenu = -1; // index 0-based de l'objet tenu, -1 si aucun
    Pose attache{0, 0, 0};
    int saisies = 0;
    int ratees = 0;

    for (int t = 1; t <= T; ++t) {
        Pose paume{0, 0, 0};
        int b = 0;
        std::cin >> paume.x >> paume.y >> paume.k >> b;
        paume.k = ((paume.k % 4) + 4) % 4;

        bool rate_ce_tour = false;

        if (b == 1 && prev_b == 0) {
            int meilleur = -1;
            long long dist_min = 22500 + 1;

            for (int j = 0; j < M; ++j) {
                long long dx = objets[static_cast<std::size_t>(j)].x - paume.x;
                long long dy = objets[static_cast<std::size_t>(j)].y - paume.y;
                long long d2 = dx * dx + dy * dy;

                if (d2 <= 22500 && d2 < dist_min) {
                    dist_min = d2;
                    meilleur = j;
                }
            }

            if (meilleur != -1) {
                tenu = meilleur;
                attache = composer(inverser(paume), objets[static_cast<std::size_t>(tenu)]);
                saisies++;
            } else {
                ratees++;
                rate_ce_tour = true;
            }
        } else if (b == 0 && prev_b == 1) {
            tenu = -1;
        }

        prev_b = b;

        if (rate_ce_tour) {
            std::cout << t << " RATE\n";
        } else if (tenu != -1) {
            objets[static_cast<std::size_t>(tenu)] = composer(paume, attache);
            const Pose& p = objets[static_cast<std::size_t>(tenu)];
            std::cout << t << " TIENT " << (tenu + 1) << " " << p.x << " " << p.y << " " << p.k << "\n";
        } else {
            std::cout << t << " LIBRE\n";
        }
    }

    std::cout << "SAISIES " << saisies << "\n";
    std::cout << "RATEES " << ratees << "\n";

    for (int j = 0; j < M; ++j) {
        const Pose& p = objets[static_cast<std::size_t>(j)];
        std::cout << "OBJET " << (j + 1) << " " << p.x << " " << p.y << " " << p.k << "\n";
    }

    return 0;
}
