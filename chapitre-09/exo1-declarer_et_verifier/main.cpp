#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

int main() {
    int N = 0;
    if (!(std::cin >> N)) return 0;

    const std::unordered_map<std::string, int> usages = {
        {"SELECT", 0},
        {"GRAB", 1},
        {"MENU", 2},
        {"MOVE", 3},
        {"AIM_POSE", 4},
        {"GRIP_POSE", 5},
        {"HAPTIC", 6},
        {"SELECT_LEFT", 7},
        {"GRAB_LEFT", 8},
        {"AIM_POSE_LEFT", 9},
        {"GRIP_POSE_LEFT", 10},
        {"HAPTIC_LEFT", 11},
        {"MOVE_RIGHT", 12}
    };

    std::vector<std::string> actions;
    std::unordered_set<std::string> noms_vus;
    bool est_attache = false;
    std::size_t attachees = 0;
    int doublons = 0;

    for (int i = 0; i < N; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "cree") {
            std::string nom;
            std::string type;
            std::string usage;
            std::cin >> nom >> type >> usage;

            if (noms_vus.find(nom) != noms_vus.end()) {
                doublons++;
            } else {
                noms_vus.insert(nom);
            }

            actions.push_back(nom);
            std::size_t h = actions.size();
            int u = usages.at(usage);

            std::cout << "ACTION " << h << " " << nom << " " << type << " " << u << "\n";
        } else if (ordre == "attache") {
            if (!est_attache) {
                est_attache = true;
                attachees = actions.size();
                std::cout << "ATTACHE " << attachees << "\n";
            } else {
                std::cout << "ATTACHE REFUSE\n";
            }
        } else if (ordre == "lit") {
            unsigned long long h = 0;
            std::cin >> h;

            if (h == 0 || h > static_cast<unsigned long long>(actions.size())) {
                std::cout << "LIT " << h << " INVALIDE\n";
            } else if (!est_attache || h > static_cast<unsigned long long>(attachees)) {
                std::cout << "LIT " << h << " INCONNUE\n";
            } else {
                std::cout << "LIT " << h << " " << actions[static_cast<std::size_t>(h - 1)] << "\n";
            }
        }
    }

    std::cout << "ACTIONS " << actions.size() << "\n";
    std::cout << "ATTACHEES " << attachees << "\n";
    std::cout << "NOMS EN DOUBLE " << doublons << "\n";

    return 0;
}
