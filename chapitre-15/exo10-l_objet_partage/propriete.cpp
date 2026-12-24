#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Message {
    long long arrival;
    int id;
    std::string action;
};

int main() {
    int N = 0;
    if (!(std::cin >> N)) {
        return 1;
    }

    std::vector<Message> messages(N);
    for (int i = 0; i < N; ++i) {
        long long t = 0;
        int id = 0;
        std::string action;
        long long lat = 0;
        std::cin >> t >> id >> action >> lat;
        messages[i] = {t + lat, id, action};
    }

    std::stable_sort(messages.begin(), messages.end(), [](const Message& a, const Message& b) {
        return a.arrival < b.arrival;
    });

    int owner = 0;
    int granted = 0;
    int refused = 0;
    int ignored = 0;

    for (const Message& m : messages) {
        if (m.action == "PRENDRE") {
            if (owner == 0) {
                owner = m.id;
                ++granted;
                std::cout << m.arrival << ' ' << m.id << " PRENDRE ACCORDE\n";
            } else {
                ++refused;
                std::cout << m.arrival << ' ' << m.id << " PRENDRE REFUSE\n";
            }
        } else if (m.action == "LACHER") {
            if (owner == m.id) {
                owner = 0;
                std::cout << m.arrival << ' ' << m.id << " LACHER RENDU\n";
            } else {
                ++ignored;
                std::cout << m.arrival << ' ' << m.id << " LACHER IGNORE\n";
            }
        }
    }

    std::cout << "ACCORDES " << granted << " REFUSES " << refused << " IGNORES " << ignored << '\n';
    std::cout << "PROPRIETAIRE " << owner << '\n';

    return 0;
}
