#include <cctype>
#include <iostream>
#include <string>
#include <vector>

bool estCarIdent(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
}

bool contientNom(const std::string& texte, const std::string& nom) {
    if (nom.empty()) return false;
    std::size_t pos = texte.find(nom);
    while (pos != std::string::npos) {
        bool debut_ok = (pos == 0) || !estCarIdent(texte[pos - 1]);
        std::size_t fin = pos + nom.size();
        bool fin_ok = (fin == texte.size()) || !estCarIdent(texte[fin]);
        if (debut_ok && fin_ok) {
            return true;
        }
        pos = texte.find(nom, pos + 1);
    }
    return false;
}

bool contientUnDesNoms(const std::string& texte, const std::vector<std::string>& noms) {
    for (const std::string& nom : noms) {
        if (contientNom(texte, nom)) {
            return true;
        }
    }
    return false;
}

int main() {
    std::string label;
    int k = 0;
    if (!(std::cin >> label >> k)) return 0;

    std::vector<std::string> nomsC(k);
    for (int i = 0; i < k; ++i) {
        std::cin >> nomsC[i];
    }

    int m = 0;
    std::cin >> label >> m;
    std::vector<std::string> nomsD(m);
    for (int i = 0; i < m; ++i) {
        std::cin >> nomsD[i];
    }

    int N = 0;
    std::cin >> N;

    std::string dummy;
    std::getline(std::cin, dummy);

    int decisions = 0;
    int fuites = 0;
    int definis = 0;

    for (int l = 1; l <= N; ++l) {
        std::string ligne;
        if (!std::getline(std::cin, ligne)) {
            ligne = "";
        }
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }

        std::size_t sep = ligne.find(' ');
        std::string zone;
        std::string texte;
        if (sep == std::string::npos) {
            zone = ligne;
            texte = "";
        } else {
            zone = ligne.substr(0, sep);
            texte = ligne.substr(sep + 1);
        }

        // Vérifier si le texte est un commentaire //
        std::size_t p = 0;
        while (p < texte.size() && (texte[p] == ' ' || texte[p] == '\t')) {
            ++p;
        }
        if (p + 1 < texte.size() && texte[p] == '/' && texte[p + 1] == '/') {
            continue;
        }

        bool a_C = contientUnDesNoms(texte, nomsC);
        bool a_D = contientUnDesNoms(texte, nomsD);

        if (a_C) {
            if (zone == "INIT") {
                decisions++;
            } else if (zone == "BOUCLE" || zone == "SCENE") {
                std::cout << "FUITE " << l << " " << zone << "\n";
                fuites++;
            }
        }

        if (a_D && zone != "FABRIQUE") {
            std::cout << "DEFINI " << l << " " << zone << "\n";
            definis++;
        }
    }

    std::cout << "DECISIONS " << decisions << "\n";
    std::cout << "FUITES " << fuites << "\n";
    std::cout << "DEFINIS " << definis << "\n";
    std::cout << ((fuites == 0 && definis == 0) ? "ABSTRACTION TENUE\n" : "ABSTRACTION FUIT\n");

    return 0;
}
