#include <iostream>
#include <string>
#include <vector>

int main() {
    int N = 0;
    if (!(std::cin >> N)) {
        return 1;
    }

    long long sumU = 0;
    long long sumV = 0;
    std::vector<std::string> viewTasks;

    for (int i = 0; i < N; ++i) {
        std::string name;
        long long cost = 0;
        std::string kind;
        std::cin >> name >> cost >> kind;

        if (kind == "V") {
            sumV += cost;
            viewTasks.push_back(name);
        } else {
            sumU += cost;
        }
    }

    long long mono = sumU + sumV;
    long long stereo = sumU + 2 * sumV;
    long long naive = 2 * mono;
    long long saving = naive - stereo;

    std::cout << "MONO " << mono << '\n';
    std::cout << "STEREO " << stereo << '\n';
    if (mono == 0) {
        std::cout << "RAPPORT AUCUN\n";
    } else {
        std::cout << "RAPPORT " << (stereo * 100 / mono) << '\n';
    }
    std::cout << "NAIF " << naive << '\n';
    std::cout << "ECONOMIE " << saving << '\n';
    std::cout << "DOUBLENT";
    if (viewTasks.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& name : viewTasks) {
            std::cout << ' ' << name;
        }
    }
    std::cout << '\n';

    return 0;
}
