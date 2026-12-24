#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Stage {
    std::string name;
    long long cost;
};

int main() {
    long long allTime = 0;
    int N = 0;
    if (!(std::cin >> allTime >> N)) {
        return 1;
    }

    std::vector<Stage> stages(N);
    long long total = 0;
    for (int i = 0; i < N; ++i) {
        long long t = 0;
        std::cin >> stages[i].name >> t;
        stages[i].cost = allTime - t;
        total += stages[i].cost;
    }

    std::stable_sort(stages.begin(), stages.end(), [](const Stage& a, const Stage& b) {
        return a.cost > b.cost;
    });

    for (int i = 0; i < N; ++i) {
        std::cout << (i + 1) << ' ' << stages[i].name << ' ' << stages[i].cost << '\n';
    }

    std::cout << "TOTAL " << total << '\n';
    std::cout << "RESTE " << (allTime - total) << '\n';

    return 0;
}
