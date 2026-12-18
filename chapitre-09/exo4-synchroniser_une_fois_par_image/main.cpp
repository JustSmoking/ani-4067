#include <iostream>

int main() {
    int T = 0;
    if (!(std::cin >> T)) return 0;

    int current = 0;
    int changed = 0;
    int active = 0;
    int prev_p = 0;

    int appuis_reels = 0;
    int saisies = 0;
    int sync_refusees = 0;

    for (int t = 1; t <= T; ++t) {
        int p = 0;
        int s = 0;
        int f = 0;
        std::cin >> p >> s >> f;

        if (p == 1 && prev_p == 0) {
            appuis_reels++;
        }
        prev_p = p;

        for (int i = 0; i < s; ++i) {
            if (f == 0) {
                sync_refusees++;
            } else {
                changed = (p != current) ? 1 : 0;
                current = p;
                active = 1;
            }
        }

        bool saisit = (current == 1 && changed == 1);
        if (saisit) {
            saisies++;
        }

        std::cout << t << " " << current << " " << changed << " " << active << " "
                  << (saisit ? "SAISIT" : "-") << "\n";
    }

    std::cout << "APPUIS REELS " << appuis_reels << "\n";
    std::cout << "SAISIES " << saisies << "\n";
    std::cout << "SYNC REFUSEES " << sync_refusees << "\n";

    return 0;
}
