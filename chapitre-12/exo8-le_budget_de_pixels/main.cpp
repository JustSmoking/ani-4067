#include <iostream>
#include <string>
#include <vector>

struct Config {
    std::string name;
    long long rate;
};

int main() {
    int N = 0;
    if (!(std::cin >> N)) {
        return 1;
    }

    if (N == 0) {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    std::vector<Config> configs(N);
    int maxIdx = 0;
    for (int i = 0; i < N; ++i) {
        long long w = 0;
        long long h = 0;
        long long y = 0;
        long long f = 0;
        std::cin >> configs[i].name >> w >> h >> y >> f;
        configs[i].rate = w * h * y * f;
        if (configs[i].rate > configs[maxIdx].rate) {
            maxIdx = i;
        }
    }

    for (const Config& cfg : configs) {
        std::cout << cfg.name << " DEBIT " << cfg.rate << '\n';
    }

    long long baseRate = configs[0].rate;
    for (const Config& cfg : configs) {
        long long ratio = (cfg.rate * 100) / baseRate;
        std::cout << "RAPPORT " << cfg.name << ' ' << ratio << '\n';
    }

    std::cout << "PLUS_GOURMAND " << configs[maxIdx].name << '\n';

    return 0;
}
