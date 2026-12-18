#include <iostream>
#include <string>

int main() {
    int N = 0;
    if (!(std::cin >> N)) return 0;

    int bonnes = 0;
    int longues = 0;
    int muettes = 0;
    long long temps = 0;

    for (int i = 1; i <= N; ++i) {
        long long a = 0;
        long long d = 0;
        long long f = 0;
        std::cin >> a >> d >> f;

        long long A = a;
        if (A < 0) A = 0;
        if (A > 100) A = 100;

        std::string D_str;
        if (d > 0) {
            D_str = std::to_string(d);
            temps += d;
        } else {
            D_str = "MIN";
        }

        std::string F_str = (f > 0) ? std::to_string(f) : "DEFAUT";

        std::string verdict;
        if (A == 0) {
            verdict = "MUETTE";
            muettes++;
        } else if (d < 50) {
            verdict = "BREVE";
        } else if (d <= 200) {
            verdict = "BONNE";
            bonnes++;
        } else {
            verdict = "LONGUE";
            longues++;
        }

        std::cout << i << " " << A << " " << D_str << " " << F_str << " " << verdict << "\n";
    }

    std::cout << "BONNES " << bonnes << "\n";
    std::cout << "LONGUES " << longues << "\n";
    std::cout << "MUETTES " << muettes << "\n";
    std::cout << "TEMPS " << temps << "\n";

    return 0;
}
