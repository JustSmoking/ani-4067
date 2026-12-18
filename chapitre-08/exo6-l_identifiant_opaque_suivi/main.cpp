#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

int main() {
    uint64_t n = 0;
    int N = 0;
    if (!(std::cin >> n >> N)) return 0;

    std::vector<uint64_t> emplacements(static_cast<std::size_t>(n), 0);
    std::unordered_set<uint64_t> textures_vivantes;

    int mortes = 0;
    int larges = 0;

    for (int k = 0; k < N; ++k) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "cree") {
            uint64_t h = 0;
            std::cin >> h;
            textures_vivantes.insert(h);
        } else if (ordre == "detruit") {
            uint64_t h = 0;
            std::cin >> h;
            textures_vivantes.erase(h);
        } else if (ordre == "set") {
            uint64_t i = 0;
            uint64_t h = 0;
            std::cin >> i >> h;

            if (i >= n) {
                std::cout << "SET IGNORE " << i << "\n";
            } else {
                emplacements[static_cast<std::size_t>(i)] = h;
                if (h > 4294967295ULL) {
                    larges++;
                }
            }
        } else if (ordre == "get") {
            uint64_t i = 0;
            std::cin >> i;

            uint64_t h = (i >= n) ? 0ULL : emplacements[static_cast<std::size_t>(i)];

            if (h == 0) {
                std::cout << "GET " << i << " 0 VIDE\n";
            } else if (textures_vivantes.count(h) > 0) {
                std::cout << "GET " << i << " " << h << " VIVANTE\n";
            } else {
                std::cout << "GET " << i << " " << h << " MORTE\n";
                mortes++;
            }
        }
    }

    std::cout << "MORTES " << mortes << "\n";
    std::cout << "LARGES " << larges << "\n";

    return 0;
}
