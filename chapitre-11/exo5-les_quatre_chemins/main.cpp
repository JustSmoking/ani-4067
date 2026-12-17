#include <iostream>
#include <string>

int main() {
    int K;
    if (!(std::cin >> K)) return 0;

    if (K == 0) {
        std::cout << "AUCUNE MACHINE\n";
        return 0;
    }

    for (int i = 1; i <= K; ++i) {
        std::string D, V, L, R, B, G;
        std::cin >> D >> V >> L >> R >> B >> G;

        int chargees = 0;
        int liberees = 0;
        bool openxr_liaison_ok = false;

        if (D == "SIMULATEUR") {
            // Règle 1 : aucun chemin n'est essayé
            std::cout << i << " BACKEND SIMULATEUR DEMANDE\n";
        } else {
            bool lib_chargee = false;
            bool a_entree = false;
            std::string source;
            std::string etat_lib;

            // Règle 2 : la variable d'environnement
            if (V == "-") {
                // Rien
            } else if (V == "ABSENT") {
                std::cout << i << " VARIABLE IGNOREE\n";
            } else {
                // BON ou SANS
                lib_chargee = true;
                chargees++;
                source = "VARIABLE";
                etat_lib = V;
                std::cout << i << " VARIABLE CHARGEE\n";
            }

            // Règle 3 : le loader standard, seulement si rien n'est chargé
            if (!lib_chargee) {
                if (L == "ABSENT") {
                    std::cout << i << " LOADER ABSENT\n";
                } else {
                    // BON ou SANS
                    lib_chargee = true;
                    chargees++;
                    source = "LOADER";
                    etat_lib = L;
                    std::cout << i << " LOADER CHARGE\n";
                }
            }

            // Règle 4 : vérification du point d'entrée de la bibliothèque chargée
            if (lib_chargee) {
                if (etat_lib == "BON") {
                    a_entree = true;
                } else {
                    // SANS : libérée
                    lib_chargee = false;
                    liberees++;
                    std::cout << i << " SANS_ENTREE\n";
                }
            }

            // Règle 5 : découverte directe par le registre si toujours pas de point d'entrée
            if (!a_entree) {
                std::cout << i << " DIRECT " << R << "\n";
                if (R == "NEGO_KO" || R == "BON") {
                    lib_chargee = true;
                    chargees++;
                    source = "DIRECT";
                    if (R == "BON") {
                        a_entree = true;
                    }
                }
            }

            // Règle 6 : résultat du backend et liaison graphique
            if (!a_entree) {
                std::cout << i << " BACKEND INDISPONIBLE\n";
                if (lib_chargee) {
                    lib_chargee = false;
                    liberees++;
                }
            } else {
                std::cout << i << " BACKEND OPENXR " << source << "\n";
                if (B == "NON") {
                    std::cout << i << " LIAISON ECHOUEE\n";
                    if (lib_chargee) {
                        lib_chargee = false;
                        liberees++;
                    }
                } else {
                    openxr_liaison_ok = true;
                }
            }
        }

        // Règle 7 : le niveau
        if (openxr_liaison_ok) {
            std::cout << i << " NIVEAU 1 CASQUE\n";
        } else if (G == "OUI") {
            std::cout << i << " NIVEAU 2 SIMULATEUR CARTE\n";
        } else {
            std::cout << i << " NIVEAU 3 SIMULATEUR LOGICIEL\n";
        }

        // Règle 8 : bilan chargees / liberees
        std::cout << i << " CHARGEES " << chargees << " LIBEREES " << liberees << "\n";
    }

    return 0;
}
