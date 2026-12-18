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
    bool avec_tenu = false;
    bool sans_tenu = false;
    bool sans_tombe = false;

    int prises_avec = 0;
    int prises_sans = 0;
    int chutes_sans = 0;
    int coinces_avec = 0;
    int differences = 0;

    for (int t = 1; t <= T; ++t) {
        char c = signes[static_cast<std::size_t>(t - 1)];

        int active = (c == 'x') ? 0 : 1;
        int current = (c == '1') ? 1 : 0;
        int changed = (current != prev_current) ? 1 : 0;

        // Version AVEC (teste active)
        if (active == 1) {
            if (current == 1 && changed == 1) {
                avec_tenu = true;
                prises_avec++;
            } else if (current == 0 && changed == 1) {
                avec_tenu = false;
            }
        }

        // Version SANS (ne teste pas active)
        if (current == 1 && changed == 1) {
            if (!sans_tombe) {
                sans_tenu = true;
                prises_sans++;
            }
        } else if (current == 0 && changed == 1) {
            if (sans_tenu) {
                sans_tenu = false;
                if (active == 0) {
                    chutes_sans++;
                    sans_tombe = true;
                }
            }
        }

        if (c == '0' && avec_tenu) {
            coinces_avec++;
        }
        if (avec_tenu != sans_tenu) {
            differences++;
        }

        std::cout << t << " "
                  << (avec_tenu ? "TENU" : "LIBRE") << " "
                  << (sans_tenu ? "TENU" : "LIBRE") << "\n";

        prev_current = current;
    }

    std::cout << "PRISES AVEC " << prises_avec << "\n";
    std::cout << "PRISES SANS " << prises_sans << "\n";
    std::cout << "CHUTES SANS " << chutes_sans << "\n";
    std::cout << "COINCES AVEC " << coinces_avec << "\n";
    std::cout << "DIFFERENCES " << differences << "\n";

    return 0;
}
