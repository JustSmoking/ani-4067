#include <cmath>
#include <iostream>
#include <string>
#include <vector>

const double PI = 3.14159265358979323846;

int main() {
    long long v;
    int N;

    if (!(std::cin >> v >> N)) return 0;

    if (N == 0) {
        std::cout << "AUCUNE POSE\n";
        return 0;
    }

    int count_plonge = 0;
    int count_monte = 0;
    int count_lent = 0;
    int count_roule = 0;
    int count_garde = 0;

    for (int i = 1; i <= N; ++i) {
        double lacet_deg, tangage_deg, roulis_deg;
        std::cin >> lacet_deg >> tangage_deg >> roulis_deg;

        double lacet = lacet_deg * PI / 180.0;
        double tangage = tangage_deg * PI / 180.0;
        double roulis = roulis_deg * PI / 180.0;

        double Fx = -std::cos(tangage) * std::sin(lacet);
        double Fy = std::sin(tangage);
        double Fz = -std::cos(tangage) * std::cos(lacet);
        double Ry = std::sin(roulis) * std::cos(tangage);

        double horiz_norm = std::sqrt(Fx * Fx + Fz * Fz);
        bool garde = (horiz_norm <= 0.0001);

        long long vy = std::llround(v * Fy);
        long long h = std::llround(v * horiz_norm);
        long long ly = std::llround(v * Ry);

        std::vector<std::string> symptomes;

        if (vy < 0) {
            symptomes.push_back("PLONGE");
            count_plonge++;
        }
        if (vy > 0) {
            symptomes.push_back("MONTE");
            count_monte++;
        }
        if (h < v) {
            symptomes.push_back("LENT");
            count_lent++;
        }
        if (ly != 0) {
            symptomes.push_back("ROULE");
            count_roule++;
        }
        if (garde) {
            symptomes.push_back("GARDE");
            count_garde++;
        }

        std::cout << i << " " << vy << " " << h << " " << ly;

        if (symptomes.empty()) {
            std::cout << " AUCUNE";
        } else {
            for (const std::string& s : symptomes) {
                std::cout << " " << s;
            }
        }
        std::cout << "\n";
    }

    std::cout << "PLONGE " << count_plonge
              << " MONTE " << count_monte
              << " LENT " << count_lent
              << " ROULE " << count_roule
              << " GARDE " << count_garde << "\n";

    return 0;
}