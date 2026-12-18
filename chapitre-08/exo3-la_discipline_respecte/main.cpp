#include <iostream>
#include <string>

int main() {
    int n = 0;
    int N = 0;
    if (!(std::cin >> n >> N)) return 0;

    int prochaine = 0;
    bool empruntee = false;
    int image_empruntee = -1;
    bool dessinee_courante = false;

    bool prete_a_soumettre = false;
    bool derniere_dessinee = false;

    int soumises = 0;
    int refus = 0;
    int hors_emprunt = 0;

    for (int i = 0; i < N; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "acquire") {
            if (empruntee) {
                std::cout << "ACQUIRE REFUSE\n";
                refus++;
            } else {
                empruntee = true;
                image_empruntee = prochaine;
                dessinee_courante = false;
                std::cout << "ACQUIRE " << image_empruntee << "\n";
            }
        } else if (ordre == "draw") {
            if (empruntee) {
                dessinee_courante = true;
                std::cout << "DRAW " << image_empruntee << "\n";
            } else {
                std::cout << "DRAW HORS EMPRUNT\n";
                hors_emprunt++;
            }
        } else if (ordre == "release") {
            if (!empruntee) {
                std::cout << "RELEASE REFUSE\n";
                refus++;
            } else {
                derniere_dessinee = dessinee_courante;
                prete_a_soumettre = true;
                empruntee = false;
                prochaine = (prochaine + 1) % n;
                std::cout << "RELEASE OK\n";
            }
        } else if (ordre == "submit") {
            if (empruntee) {
                std::cout << "SUBMIT REFUSE EMPRUNTEE\n";
                refus++;
            } else if (!prete_a_soumettre) {
                std::cout << "SUBMIT REFUSE RIEN\n";
                refus++;
            } else {
                int j = (prochaine + n - 1) % n;
                if (derniere_dessinee) {
                    std::cout << "SUBMIT " << j << "\n";
                } else {
                    std::cout << "SUBMIT " << j << " VIDE\n";
                }
                prete_a_soumettre = false;
                soumises++;
            }
        }
    }

    std::cout << "SOUMISES " << soumises << "\n";
    std::cout << "REFUS " << refus << "\n";
    std::cout << "HORS EMPRUNT " << hors_emprunt << "\n";

    return 0;
}
