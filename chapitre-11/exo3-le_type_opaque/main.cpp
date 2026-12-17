#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

bool finitParCpp(const std::string& nom) {
    return nom.size() >= 4 && nom.substr(nom.size() - 4) == ".cpp";
}

int main() {
    int E;
    if (!(std::cin >> E)) return 0;

    std::unordered_set<std::string> externes;
    for (int i = 0; i < E; ++i) {
        std::string ext;
        std::cin >> ext;
        externes.insert(ext);
    }

    int F;
    std::cin >> F;

    std::vector<std::string> ordre_fichiers;
    std::unordered_map<std::string, std::vector<std::string>> includes;

    for (int i = 0; i < F; ++i) {
        std::string nom;
        int k;
        std::cin >> nom >> k;
        ordre_fichiers.push_back(nom);

        std::vector<std::string> liste(k);
        for (int j = 0; j < k; ++j) {
            std::cin >> liste[j];
        }
        includes[nom] = liste;
    }

    int touchees = 0;
    int total_unites = 0;

    for (const std::string& unite : ordre_fichiers) {
        if (!finitParCpp(unite)) {
            continue;
        }

        total_unites++;

        std::queue<std::string> file;
        std::unordered_set<std::string> vus;
        std::unordered_map<std::string, std::string> parent;

        file.push(unite);
        vus.insert(unite);

        std::string trouve = "";

        while (!file.empty() && trouve.empty()) {
            std::string courant = file.front();
            file.pop();

            auto it = includes.find(courant);
            if (it == includes.end()) {
                continue;
            }

            for (const std::string& inc : it->second) {
                if (vus.find(inc) != vus.end()) {
                    continue;
                }

                vus.insert(inc);
                parent[inc] = courant;

                if (externes.find(inc) != externes.end()) {
                    trouve = inc;
                    break;
                }

                if (includes.find(inc) != includes.end()) {
                    file.push(inc);
                }
            }
        }

        if (trouve.empty()) {
            std::cout << unite << " NON\n";
        } else {
            touchees++;
            std::vector<std::string> chemin;
            std::string cur = trouve;
            while (true) {
                chemin.push_back(cur);
                if (cur == unite) break;
                cur = parent[cur];
            }
            std::reverse(chemin.begin(), chemin.end());

            std::cout << unite << " OUI ";
            for (std::size_t i = 0; i < chemin.size(); ++i) {
                if (i > 0) std::cout << ">";
                std::cout << chemin[i];
            }
            std::cout << "\n";
        }
    }

    std::cout << "TOUCHEES " << touchees << " SUR " << total_unites << "\n";

    return 0;
}
// 