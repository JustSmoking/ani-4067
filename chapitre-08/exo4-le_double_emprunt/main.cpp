#include <array>
#include <cstdint>
#include <iostream>
#include <string>

int main() {
    int n = 0;
    uint32_t v = 0;
    int N = 0;
    if (!(std::cin >> n >> v >> N)) return 0;

    std::array<uint32_t, 26> vars;
    vars.fill(v);

    int prochaine = 0;
    bool empruntee = false;

    for (int i = 0; i < N; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "acquire") {
            char x = 'a';
            std::cin >> x;
            std::size_t idx = static_cast<std::size_t>(x - 'a');

            if (empruntee) {
                std::cout << "ACQUIRE FAUX " << x << " " << vars[idx] << "\n";
            } else {
                vars[idx] = static_cast<uint32_t>(prochaine);
                empruntee = true;
                std::cout << "ACQUIRE VRAI " << x << " " << vars[idx] << "\n";
            }
        } else if (ordre == "release") {
            if (!empruntee) {
                std::cout << "RELEASE FAUX\n";
            } else {
                prochaine = (prochaine + 1) % n;
                empruntee = false;
                std::cout << "RELEASE VRAI\n";
            }
        } else if (ordre == "last") {
            int j = (prochaine + n - 1) % n;
            std::cout << "LAST " << j << "\n";
        }
    }

    std::cout << "EMPRUNTEE " << (empruntee ? "OUI" : "NON") << "\n";
    std::cout << "PROCHAINE " << prochaine << "\n";

    return 0;
}
