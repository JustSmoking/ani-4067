#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

int main() {
    int nA = 0;
    if (!(std::cin >> nA)) {
        return 1;
    }

    std::vector<std::string> listA(nA);
    std::unordered_set<std::string> setA;
    for (int i = 0; i < nA; ++i) {
        std::cin >> listA[i];
        setA.insert(listA[i]);
    }

    int nB = 0;
    std::cin >> nB;

    std::vector<std::string> listB(nB);
    std::unordered_set<std::string> setB;
    for (int i = 0; i < nB; ++i) {
        std::cin >> listB[i];
        setB.insert(listB[i]);
    }

    int both = 0;
    std::vector<std::string> onlyA;
    for (const std::string& name : listA) {
        if (setB.find(name) != setB.end()) {
            ++both;
        } else {
            onlyA.push_back(name);
        }
    }

    std::vector<std::string> onlyB;
    for (const std::string& name : listB) {
        if (setA.find(name) == setA.end()) {
            onlyB.push_back(name);
        }
    }

    std::unordered_set<std::string> allDistinct = setA;
    allDistinct.insert(setB.begin(), setB.end());

    std::cout << "DEUX " << both << '\n';
    for (const std::string& name : onlyA) {
        std::cout << "SEUL_A " << name << '\n';
    }
    for (const std::string& name : onlyB) {
        std::cout << "SEUL_B " << name << '\n';
    }

    std::size_t different = onlyA.size() + onlyB.size();
    std::cout << "DIFFERENTES " << different << " SUR " << allDistinct.size() << '\n';

    return 0;
}
