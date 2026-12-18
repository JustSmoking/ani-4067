#include <iostream>
#include <string>

int main() {
    int T = 0;
    if (!(std::cin >> T)) return 0;

    std::string signes;
    if (T > 0) {
        std::cin >> signes;
    }

    int prev_current = 0;
    int appuis = 0;
    int relaches = 0;
    int faux_relaches = 0;
    int tenues = 0;

    for (int t = 1; t <= T; ++t) {
        char c = signes[static_cast<std::size_t>(t - 1)];

        int active = (c == 'x') ? 0 : 1;
        int current = (c == '1') ? 1 : 0;
        int changed = (current != prev_current) ? 1 : 0;

        if (current == 1) {
            tenues++;
            if (changed == 1) {
                appuis++;
            }
        } else if (changed == 1) {
            relaches++;
            if (active == 0) {
                faux_relaches++;
            }
        }

        std::cout << t << " " << current << " " << changed << " " << active << "\n";
        prev_current = current;
    }

    std::cout << "APPUIS " << appuis << "\n";
    std::cout << "RELACHES " << relaches << "\n";
    std::cout << "FAUX RELACHES " << faux_relaches << "\n";
    std::cout << "TENUES " << tenues << "\n";

    return 0;
}
