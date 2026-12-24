#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

struct SettingInfo {
    bool hasRead = false;
    bool hasWrite = false;
    bool hasEnv = false;
    bool hasGetenv = false;
};

int main() {
    int R = 0;
    if (!(std::cin >> R)) {
        return 1;
    }

    std::vector<std::string> order;
    std::unordered_map<std::string, SettingInfo> settings;

    for (int i = 0; i < R; ++i) {
        std::string name;
        std::string action;
        std::cin >> name >> action;

        if (settings.find(name) == settings.end()) {
            order.push_back(name);
            settings[name] = SettingInfo{};
        }

        SettingInfo& info = settings[name];
        if (action == "LIT") {
            info.hasRead = true;
        } else if (action == "ECRIT") {
            info.hasWrite = true;
        } else if (action == "ENV") {
            info.hasEnv = true;
        } else if (action == "GETENV") {
            info.hasGetenv = true;
        }
    }

    int menuCount = 0;
    for (const std::string& name : order) {
        const SettingInfo& info = settings[name];
        std::string cls;
        if (info.hasGetenv) {
            cls = "CACHE";
        } else if (!info.hasRead) {
            cls = "FANTOME";
        } else if (!info.hasWrite && !info.hasEnv) {
            cls = "CONSTANTE";
        } else {
            cls = "MENU";
            ++menuCount;
        }
        std::cout << name << ' ' << cls << '\n';
    }

    std::cout << "MENU " << menuCount << " SUR " << order.size() << '\n';

    return 0;
}
