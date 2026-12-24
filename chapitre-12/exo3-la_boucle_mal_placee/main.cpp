#include <iostream>
#include <string>

int main() {
    long long v = 0;
    long long dt = 0;
    long long T = 0;
    if (!(std::cin >> v >> dt >> T)) {
        return 1;
    }

    int N = 0;
    std::cin >> N;

    long long expected = T * v * dt;
    std::cout << "ATTENDUE " << expected << '\n';

    int wrong = 0;
    for (int i = 1; i <= N; ++i) {
        long long E = 0;
        std::string place;
        long long K = 0;
        std::cin >> E >> place >> K;

        long long u = (place == "DEHORS") ? 1 : E;
        long long pos = (T * u * v * dt) / K;

        std::string verdict;
        if (u == K) {
            verdict = "JUSTE";
        } else if (u > K) {
            verdict = "TROP_VITE";
            ++wrong;
        } else {
            verdict = "TROP_LENT";
            ++wrong;
        }

        std::cout << i << " MAJ " << u << " POSITION " << pos << ' ' << verdict << '\n';
    }

    std::cout << "FAUSSES " << wrong << '\n';

    return 0;
}
