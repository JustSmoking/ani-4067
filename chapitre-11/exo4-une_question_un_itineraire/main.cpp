#include <iostream>
#include <string>

int main() {
    int K;
    if (!(std::cin >> K)) return 0;

    std::string dummy;
    std::getline(std::cin, dummy);

    const std::string cle = "\"library_path\"";

    for (int i = 1; i <= K; ++i) {
        std::string registre;
        if (!std::getline(std::cin, registre)) {
            registre = "";
        }
        if (!registre.empty() && registre.back() == '\r') {
            registre.pop_back();
        }

        int L = 0;
        std::cin >> L;
        std::getline(std::cin, dummy);

        if (registre == "-") {
            std::cout << i << " REGISTRE AUCUN\n";
            continue;
        }

        std::cout << i << " MANIFESTE " << registre << "\n";

        if (L == -1) {
            std::cout << i << " ECHEC ILLISIBLE\n";
            continue;
        }

        std::string manifeste;
        for (int j = 0; j < L; ++j) {
            std::string ligne;
            if (!std::getline(std::cin, ligne)) {
                ligne = "";
            }
            if (!ligne.empty() && ligne.back() == '\r') {
                ligne.pop_back();
            }
            manifeste += ligne;
            manifeste += '\n';
        }

        std::size_t pos_cle = manifeste.find(cle);
        if (pos_cle == std::string::npos) {
            std::cout << i << " ECHEC CLE\n";
            continue;
        }

        std::size_t pos_colon = manifeste.find(':', pos_cle + cle.size());
        if (pos_colon == std::string::npos) {
            std::cout << i << " ECHEC DEUX_POINTS\n";
            continue;
        }

        std::size_t pos_q1 = manifeste.find('"', pos_colon + 1);
        if (pos_q1 == std::string::npos) {
            std::cout << i << " ECHEC GUILLEMET\n";
            continue;
        }

        std::size_t pos_q2 = manifeste.find('"', pos_q1 + 1);
        if (pos_q2 == std::string::npos) {
            std::cout << i << " ECHEC GUILLEMET\n";
            continue;
        }

        std::string valeur;
        for (std::size_t k = pos_q1 + 1; k < pos_q2; ++k) {
            if (manifeste[k] == '\\' && (k + 1 < pos_q2) && manifeste[k + 1] == '\\') {
                valeur += '\\';
                ++k; // Sauter le deuxième antislash
            } else {
                valeur += manifeste[k];
            }
        }

        if (valeur.empty()) {
            std::cout << i << " ECHEC VIDE\n";
            continue;
        }

        std::cout << i << " VALEUR " << valeur << "\n";

        bool est_absolu = false;
        if (valeur.size() >= 2 && valeur[1] == ':') {
            est_absolu = true;
        } else if (valeur[0] == '\\' || valeur[0] == '/') {
            est_absolu = true;
        }

        if (est_absolu) {
            std::cout << i << " ABSOLU\n";
            std::cout << i << " CHARGE " << valeur << "\n";
        } else {
            std::cout << i << " RELATIF\n";
            std::size_t dernier_sep = registre.find_last_of("\\/");
            std::string dossier = registre.substr(0, dernier_sep + 1);
            std::cout << i << " CHARGE " << dossier << valeur << "\n";
        }
    }

    return 0;
}
