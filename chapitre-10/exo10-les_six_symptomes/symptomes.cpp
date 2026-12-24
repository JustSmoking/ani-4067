#include <iostream>
#include <string>
#include <vector>

int main() {
    int N = 0;
    if (!(std::cin >> N)) {
        return 1;
    }

    int silentCount = 0;

    for (int i = 1; i <= N; ++i) {
        std::string fin;
        int g = 0;
        int d = 0;
        std::string instant;
        std::string pose;
        std::string espace;
        std::cin >> fin >> g >> d >> instant >> pose >> espace;

        std::vector<std::string> symptoms;
        if (fin == "JAMAIS") {
            symptoms.push_back("FIGE");
        }
        if (fin == "SI_RENDU") {
            symptoms.push_back("NE_REPART_PAS");
        }
        if (g == 0) {
            symptoms.push_back("OEIL_NOIR_G");
        }
        if (d == 0) {
            symptoms.push_back("OEIL_NOIR_D");
        }
        if (instant == "N") {
            symptoms.push_back("TREMBLE");
        }
        if (pose == "F") {
            symptoms.push_back("DE_TRAVERS");
        }
        if (espace == "L") {
            symptoms.push_back("DECALE");
        }

        std::cout << i << " CASQUE";
        if (symptoms.empty()) {
            std::cout << " AUCUN";
        } else {
            for (const std::string& s : symptoms) {
                std::cout << ' ' << s;
            }
        }
        std::cout << '\n';

        bool simulatorSpeaks = (fin != "TOUJOURS" || g == 0 || d == 0);
        std::cout << i << " SIMULATEUR " << (simulatorSpeaks ? "DIT" : "MUET") << '\n';

        if (!symptoms.empty() && !simulatorSpeaks) {
            ++silentCount;
        }
    }

    std::cout << "MUETTES " << silentCount << '\n';

    return 0;
}
