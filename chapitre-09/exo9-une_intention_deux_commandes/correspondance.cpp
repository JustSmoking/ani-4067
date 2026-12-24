#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Action {
    std::string name;
    std::string usage;
};

int main() {
    int A = 0;
    if (!(std::cin >> A)) {
        return 1;
    }

    std::vector<Action> actions(A);
    for (int i = 0; i < A; ++i) {
        std::cin >> actions[i].name >> actions[i].usage;
    }

    std::vector<std::vector<std::string>> tableOutputs(2);

    for (int tableIdx = 0; tableIdx < 2; ++tableIdx) {
        int U = 0;
        std::cin >> U;

        std::unordered_map<std::string, std::string> usageToControl;
        for (int u = 0; u < U; ++u) {
            std::string usage;
            std::string control;
            std::cin >> usage >> control;
            usageToControl[usage] = control;
        }

        int T = 0;
        std::cin >> T;

        std::cout << "TABLE " << (tableIdx + 1) << '\n';

        for (int a = 0; a < A; ++a) {
            if (usageToControl.find(actions[a].usage) == usageToControl.end()) {
                std::cout << "INACTIVE " << actions[a].name << '\n';
            }
        }

        std::vector<bool> prevPressed(A, false);
        for (int t = 1; t <= T; ++t) {
            int k = 0;
            std::cin >> k;

            std::unordered_set<std::string> heldControls;
            for (int c = 0; c < k; ++c) {
                std::string control;
                std::cin >> control;
                heldControls.insert(control);
            }

            std::ostringstream line;
            line << t;
            bool anyPressed = false;

            for (int a = 0; a < A; ++a) {
                bool pressed = false;
                auto it = usageToControl.find(actions[a].usage);
                if (it != usageToControl.end()) {
                    pressed = (heldControls.find(it->second) != heldControls.end());
                }

                if (pressed && !prevPressed[a]) {
                    line << ' ' << actions[a].name;
                    anyPressed = true;
                }
                prevPressed[a] = pressed;
            }

            if (!anyPressed) {
                line << " -";
            }

            std::string frameLine = line.str();
            std::cout << frameLine << '\n';
            tableOutputs[tableIdx].push_back(frameLine);
        }
    }

    if (tableOutputs[0] == tableOutputs[1]) {
        std::cout << "IDENTIQUES OUI\n";
    } else {
        std::cout << "IDENTIQUES NON\n";
    }

    return 0;
}
