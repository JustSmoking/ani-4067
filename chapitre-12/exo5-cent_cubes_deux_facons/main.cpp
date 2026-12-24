#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

struct Group {
    std::string mesh;
    std::string material;
    long long count;
};

int main() {
    long long E = 0;
    long long M = 0;
    long long c = 0;
    if (!(std::cin >> E >> M >> c)) {
        return 1;
    }

    long long N = 0;
    std::cin >> N;

    std::vector<Group> groups;
    std::unordered_map<std::string, std::size_t> indexMap;

    for (long long i = 0; i < N; ++i) {
        std::string mesh;
        std::string material;
        std::cin >> mesh >> material;
        std::string key = mesh + '\0' + material;

        auto it = indexMap.find(key);
        if (it == indexMap.end()) {
            indexMap[key] = groups.size();
            groups.push_back({mesh, material, 1});
        } else {
            ++groups[it->second].count;
        }
    }

    long long totalGroupDraws = 0;
    if (groups.empty()) {
        std::cout << "AUCUN GROUPE\n";
    } else {
        for (const Group& g : groups) {
            long long draws = (g.count + M - 1) / M;
            totalGroupDraws += draws;
            std::cout << "GROUPE " << g.mesh << ' ' << g.material << ' '
                      << g.count << " ORDRES " << draws << '\n';
        }
    }

    long long o1 = E * N;
    long long o2 = E * totalGroupDraws;
    long long x1 = o1 * c;
    long long x2 = o2 * c;
    long long gain = x1 - x2;

    std::cout << "UN_PAR_UN " << o1 << " CPU " << x1 << '\n';
    std::cout << "INSTANCIE " << o2 << " CPU " << x2 << '\n';
    std::cout << "GAIN " << gain << '\n';

    return 0;
}
