#include <cstdlib>
#include <iostream>

int main() {
    long long S, C;
    int N;

    if (!(std::cin >> S >> C)) return 0;
    std::cin >> N;

    if (N == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    bool arme = false;
    long long cumul = 0;
    int crans = 0;
    int sans_armement = 0;

    for (int i = 1; i <= N; ++i) {
        long long a;
        std::cin >> a;

        long long abs_a = std::llabs(a);

        if (abs_a > S) {
            sans_armement++;
        }

        long long pivot = 0;
        if (!arme && abs_a > S) {
            pivot = (a > 0) ? C : -C;
            arme = true;
            crans++;
        } else if (arme && 2 * abs_a < S) {
            arme = false;
        }

        cumul += pivot;
        long long lacet = ((cumul % 360) + 360) % 360;

        std::cout << i << " " << pivot << " " << lacet << "\n";
    }

    std::cout << "CRANS " << crans << " SANS_ARMEMENT " << sans_armement << "\n";

    return 0;
}