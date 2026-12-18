#include <iostream>
#include <string>

int main() {
    int N = 0;
    if (!(std::cin >> N)) return 0;

    long long acceptees = 0;
    long long occupes = 0;
    long long gauche = 0;
    long long droit = 0;
    long long sans_nom = 0;

    for (int i = 0; i < N; ++i) {
        long long largeur = 0;
        long long hauteur = 0;
        long long images = 0;
        int oeil = 0;
        std::string nom;
        std::cin >> largeur >> hauteur >> images >> oeil >> nom;

        bool est_sans_nom = (nom == "-");
        std::string nom_affiche = est_sans_nom ? "SANS-NOM" : nom;

        if (largeur == 0 || hauteur == 0) {
            std::cout << "REFUSEE " << nom_affiche << " TAILLE\n";
        } else if (images == 0 || images > 4) {
            std::cout << "REFUSEE " << nom_affiche << " IMAGES\n";
        } else {
            std::string oeil_str = (oeil == 0) ? "GAUCHE" : "DROIT";
            std::cout << "CHAINE " << nom_affiche << " " << largeur << " "
                      << hauteur << " " << images << " " << oeil_str << "\n";

            acceptees++;
            occupes += images;
            if (oeil == 0) {
                gauche++;
            } else {
                droit++;
            }
            if (est_sans_nom) {
                sans_nom++;
            }
        }
    }

    long long emplacements = acceptees * 4;

    std::cout << "ACCEPTEES " << acceptees << "\n";
    std::cout << "EMPLACEMENTS " << emplacements << "\n";
    std::cout << "OCCUPES " << occupes << "\n";
    std::cout << "GAUCHE " << gauche << "\n";
    std::cout << "DROIT " << droit << "\n";
    std::cout << "SANS NOM " << sans_nom << "\n";

    return 0;
}
