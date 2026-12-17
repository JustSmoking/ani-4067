#include <cctype>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

bool estCarIdent(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
}

bool estCarVar(char c) {
    unsigned char uc = static_cast<unsigned char>(c);
    return (uc >= 'A' && uc <= 'Z') || (uc >= '0' && uc <= '9') || uc == '_';
}

int main() {
    int N;
    if (!(std::cin >> N)) return 0;

    // Consommer le saut de ligne juste après N
    std::string dummy;
    std::getline(std::cin, dummy);

    if (N == 0) {
        std::cout << "ENTETE 0\n";
        std::cout << "IGNOREES 0\n";
        std::cout << "VARIABLE AUCUNE\n";
        std::cout << "PART 0\n";
        return 0;
    }

    int entete = 0;
    bool dans_entete = true;
    std::vector<std::string> variables;
    std::unordered_set<std::string> vues;

    for (int i = 0; i < N; ++i) {
        std::string ligne;
        if (!std::getline(std::cin, ligne)) {
            ligne = "";
        }
        // Retirer un éventuel '\r' de fin de ligne Windows
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }

        if (!dans_entete) {
            continue;
        }

        std::size_t pos = 0;
        while (pos < ligne.size() && (ligne[pos] == ' ' || ligne[pos] == '\t')) {
            ++pos;
        }

        if (pos + 1 < ligne.size() && ligne[pos] == '/' && ligne[pos + 1] == '/') {
            entete++;

            // Recherche des variables NK_...= dans la ligne d'en-tête
            std::size_t idx = ligne.find("NK_", pos + 2);
            while (idx != std::string::npos) {
                bool debut_valide = (idx == 0) || !estCarIdent(ligne[idx - 1]);
                if (debut_valide) {
                    std::size_t fin = idx + 3;
                    while (fin < ligne.size() && estCarVar(ligne[fin])) {
                        ++fin;
                    }
                    // Au moins un caractère après NK_ et suivi immédiatement de '='
                    if (fin > idx + 3 && fin < ligne.size() && ligne[fin] == '=') {
                        std::string nom = ligne.substr(idx, fin - idx);
                        if (vues.find(nom) == vues.end()) {
                            vues.insert(nom);
                            variables.push_back(nom);
                        }
                    }
                }
                idx = ligne.find("NK_", idx + 1);
            }
        } else {
            dans_entete = false;
        }
    }

    int ignorees = N - entete;
    int part = (100 * entete) / N;

    std::cout << "ENTETE " << entete << "\n";
    std::cout << "IGNOREES " << ignorees << "\n";

    if (variables.empty()) {
        std::cout << "VARIABLE AUCUNE\n";
    } else {
        for (const std::string& v : variables) {
            std::cout << "VARIABLE " << v << "\n";
        }
    }

    std::cout << "PART " << part << "\n";

    return 0;
}
