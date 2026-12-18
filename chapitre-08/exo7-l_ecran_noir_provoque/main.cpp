#include <iostream>
#include <string>

int main() {
    int N = 0;
    if (!(std::cin >> N)) return 0;

    int prochaine_poignee = 101;
    int cible_courante = 0;
    int chaine_index0 = 0;
    int num_image = 0;

    int affichees = 0;
    int noires = 0;
    int perimees = 0;

    for (int i = 0; i < N; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "cible") {
            long long w = 0;
            long long h = 0;
            std::cin >> w >> h;

            cible_courante = prochaine_poignee++;
            std::cout << "CIBLE " << cible_courante << " " << w << " " << h << "\n";
        } else if (ordre == "chaine") {
            chaine_index0 = 0;
        } else if (ordre == "enregistre") {
            chaine_index0 = cible_courante;
        } else if (ordre == "image") {
            num_image++;
            if (chaine_index0 == 0) {
                std::cout << "IMAGE " << num_image << " NOIR\n";
                noires++;
            } else if (chaine_index0 == cible_courante) {
                std::cout << "IMAGE " << num_image << " AFFICHE " << chaine_index0 << "\n";
                affichees++;
            } else {
                std::cout << "IMAGE " << num_image << " PERIMEE " << chaine_index0 << "\n";
                perimees++;
            }
        }
    }

    std::cout << "AFFICHEES " << affichees << "\n";
    std::cout << "NOIRES " << noires << "\n";
    std::cout << "PERIMEES " << perimees << "\n";

    return 0;
}
