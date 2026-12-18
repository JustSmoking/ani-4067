#include <iostream>
#include <string>

int main() {
    int N = 0;
    int T = 0;
    if (!(std::cin >> N >> T)) return 0;

    if (N <= 0 || N > 4) {
        std::cout << "CHAINE REFUSEE\n";
        return 0;
    }

    std::string motif;
    if (T > 0) {
        std::cin >> motif;
    }

    int prochaine = 0;
    int rendues = 0;
    int sautees = 0;

    for (int t = 1; t <= T; ++t) {
        char flag = motif[static_cast<std::size_t>(t - 1)];
        int lacet = t - 1;

        if (flag == '1') {
            int idx = prochaine;
            prochaine = (prochaine + 1) % N;
            rendues++;
            std::cout << t << " OUI 1 " << lacet << " " << idx << "\n";
        } else {
            sautees++;
            std::cout << t << " NON 0\n";
        }
    }

    std::cout << "FINS " << T << "\n";
    std::cout << "RENDUES " << rendues << "\n";
    std::cout << "SAUTEES " << sautees << "\n";
    std::cout << "PROCHAINE " << prochaine << "\n";

    return 0;
}
