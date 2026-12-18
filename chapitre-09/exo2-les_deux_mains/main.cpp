#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Binding {
    std::string main;
    std::string commande;
};

struct Action {
    std::string nom;
    std::string main;
    std::string commande;
};

int main() {
    int A = 0;
    int T = 0;
    if (!(std::cin >> A >> T)) return 0;

    const std::unordered_map<std::string, Binding> table = {
        {"SELECT",         {"DROITE", "SOURIS_G"}},
        {"GRAB",           {"DROITE", "SOURIS_D"}},
        {"MENU",           {"GAUCHE", "TAB"}},
        {"MOVE",           {"GAUCHE", "FLECHES"}},
        {"AIM_POSE",       {"DROITE", "AUCUNE"}},
        {"GRIP_POSE",      {"DROITE", "AUCUNE"}},
        {"HAPTIC",         {"DROITE", "AUCUNE"}},
        {"SELECT_LEFT",    {"GAUCHE", "SOURIS_M"}},
        {"GRAB_LEFT",      {"GAUCHE", "MAJ_G"}},
        {"AIM_POSE_LEFT",  {"GAUCHE", "AUCUNE"}},
        {"GRIP_POSE_LEFT", {"GAUCHE", "AUCUNE"}},
        {"HAPTIC_LEFT",    {"GAUCHE", "AUCUNE"}},
        {"MOVE_RIGHT",     {"DROITE", "IJKL"}}
    };

    std::vector<Action> actions(A);
    int nb_droite = 0;
    int nb_gauche = 0;

    for (int i = 0; i < A; ++i) {
        std::string nom;
        std::string usage;
        std::cin >> nom >> usage;

        const Binding& b = table.at(usage);
        actions[i] = {nom, b.main, b.commande};

        if (b.main == "DROITE") {
            nb_droite++;
        } else {
            nb_gauche++;
        }

        std::cout << nom << " " << b.main << " " << b.commande << "\n";
    }

    int nb_tete = 0;

    for (int t = 1; t <= T; ++t) {
        int k = 0;
        std::cin >> k;

        std::unordered_set<std::string> tenues;
        bool tete_bouge = false;

        for (int j = 0; j < k; ++j) {
            std::string cmd;
            std::cin >> cmd;
            tenues.insert(cmd);

            if (cmd == "Z" || cmd == "Q" || cmd == "S" || cmd == "D" || cmd == "W" || cmd == "A") {
                tete_bouge = true;
            }
        }

        if (tete_bouge) {
            nb_tete++;
        }

        std::cout << t;
        for (int i = 0; i < A; ++i) {
            const std::string& c = actions[i].commande;
            std::cout << " ";

            if (c == "AUCUNE") {
                std::cout << "-";
            } else if (c == "FLECHES") {
                int x = (tenues.count("F_DROITE") ? 1 : 0) - (tenues.count("F_GAUCHE") ? 1 : 0);
                int y = (tenues.count("F_HAUT") ? 1 : 0) - (tenues.count("F_BAS") ? 1 : 0);
                std::cout << x << "," << y;
            } else if (c == "IJKL") {
                int x = (tenues.count("L") ? 1 : 0) - (tenues.count("J") ? 1 : 0);
                int y = (tenues.count("I") ? 1 : 0) - (tenues.count("K") ? 1 : 0);
                std::cout << x << "," << y;
            } else {
                std::cout << (tenues.count(c) ? "1" : "0");
            }
        }
        std::cout << "\n";
    }

    std::cout << "DROITE " << nb_droite << "\n";
    std::cout << "GAUCHE " << nb_gauche << "\n";
    std::cout << "TETE " << nb_tete << "\n";

    return 0;
}
