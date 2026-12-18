#include <iostream>
#include <string>

int main() {
    std::string politique;
    int T = 0;
    if (!(std::cin >> politique >> T)) return 0;

    std::string signes;
    if (T > 0) {
        std::cin >> signes;
    }

    bool trame_ouverte = false;
    int rendues = 0;
    int perdues = 0;
    int erreurs = 0;
    int premier_refus = 0;

    for (int t = 1; t <= T; ++t) {
        char signe = signes[static_cast<std::size_t>(t - 1)];
        bool rendre = false;

        // 1. WaitFrame
        std::string w_res;
        if (trame_ouverte) {
            w_res = "REFUSE";
            erreurs++;
            if (premier_refus == 0) {
                premier_refus = t;
            }
        } else {
            w_res = "OK";
            rendre = (signe == '1');
        }

        // 2. BeginFrame
        std::string b_res;
        if (trame_ouverte) {
            b_res = "REFUSE";
            erreurs++;
        } else {
            b_res = "OK";
            trame_ouverte = true;
        }

        // 3. Rendu
        std::string r_res = rendre ? "OUI" : "NON";
        if (rendre) {
            rendues++;
        } else if (signe == '1') {
            perdues++;
        }

        // 4. EndFrame
        std::string e_res;
        bool appelle_end = (politique == "TOUJOURS") || (politique == "SAUTE" && rendre);
        if (!appelle_end) {
            e_res = "-";
        } else if (!trame_ouverte) {
            e_res = "REFUSE";
            erreurs++;
        } else {
            e_res = "OK";
            trame_ouverte = false;
        }

        std::cout << t << " " << w_res << " " << b_res << " " << r_res << " " << e_res << "\n";
    }

    std::cout << "RENDUES " << rendues << "\n";
    std::cout << "PERDUES " << perdues << "\n";
    std::cout << "ERREURS " << erreurs << "\n";
    if (premier_refus == 0) {
        std::cout << "PREMIER REFUS AUCUN\n";
    } else {
        std::cout << "PREMIER REFUS " << premier_refus << "\n";
    }

    return 0;
}
