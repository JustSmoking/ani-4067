#include <iostream>
#include <string>

struct Chaine {
    int index = 0;
    bool empruntee = false;
};

int main() {
    int K = 0;
    int N = 0;
    if (!(std::cin >> K >> N)) return 0;

    bool trame_ouverte = false;
    Chaine gauche;
    Chaine droite;

    int journal = 0;
    int avertissements = 0;
    int silencieux = 0;

    for (int num = 1; num <= N; ++num) {
        std::string cmd;
        std::cin >> cmd;

        if (cmd == "wait") {
            if (trame_ouverte) {
                journal++;
                std::cout << num << " wait REFUSE\n";
            } else {
                std::cout << num << " wait OK\n";
            }
        } else if (cmd == "begin") {
            if (trame_ouverte) {
                journal++;
                std::cout << num << " begin REFUSE\n";
            } else {
                trame_ouverte = true;
                std::cout << num << " begin OK\n";
            }
        } else if (cmd == "acquire") {
            std::string oeil;
            std::cin >> oeil;
            Chaine& c = (oeil == "G") ? gauche : droite;

            if (c.empruntee) {
                silencieux++;
                std::cout << num << " acquire REFUSE\n";
            } else {
                int idx = c.index;
                c.empruntee = true;
                std::cout << num << " acquire OK " << idx << "\n";
            }
        } else if (cmd == "release") {
            std::string oeil;
            std::cin >> oeil;
            Chaine& c = (oeil == "G") ? gauche : droite;

            if (!c.empruntee) {
                silencieux++;
                std::cout << num << " release REFUSE\n";
            } else {
                c.empruntee = false;
                c.index = (c.index + 1) % K;
                std::cout << num << " release OK\n";
            }
        } else if (cmd == "end") {
            std::string arg1;
            std::cin >> arg1;

            if (arg1 == "-") {
                if (!trame_ouverte) {
                    journal++;
                    std::cout << num << " end REFUSE AUCUNE\n";
                } else {
                    trame_ouverte = false;
                    std::cout << num << " end OK\n";
                }
            } else {
                int g = (arg1 == "1") ? 1 : 0;
                int d = 0;
                std::cin >> d;

                if (!trame_ouverte) {
                    journal++;
                    std::cout << num << " end REFUSE AUCUNE\n";
                } else {
                    trame_ouverte = false; // La trame se ferme dans tous les cas

                    if (g == 1 && gauche.empruntee) {
                        journal++;
                        std::cout << num << " end REFUSE ACQUISE G\n";
                    } else if (d == 1 && droite.empruntee) {
                        journal++;
                        std::cout << num << " end REFUSE ACQUISE D\n";
                    } else {
                        std::cout << num << " end OK";
                        bool avert_g = (g == 0);
                        bool avert_d = (d == 0);
                        if (avert_g || avert_d) {
                            std::cout << " AVERT";
                            if (avert_g) {
                                avertissements++;
                                std::cout << " G";
                            }
                            if (avert_d) {
                                avertissements++;
                                std::cout << " D";
                            }
                        }
                        std::cout << "\n";
                    }
                }
            }
        }
    }

    std::cout << "JOURNAL " << journal << "\n";
    std::cout << "AVERTISSEMENTS " << avertissements << "\n";
    std::cout << "SILENCIEUX " << silencieux << "\n";

    return 0;
}
