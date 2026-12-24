#include <iostream>
#include <string>
#include <vector>

struct Host {
    std::string ip;
    std::string code;
    long long lastSeen;
};

int main() {
    long long T = 0;
    int N = 0;
    if (!(std::cin >> T >> N)) {
        return 1;
    }

    std::vector<Host> hosts;
    int arrivals = 0;
    int departures = 0;

    for (int i = 0; i < N; ++i) {
        long long t = 0;
        std::string event;
        std::cin >> t >> event;

        std::vector<Host> kept;
        for (const Host& h : hosts) {
            if (t - h.lastSeen > T) {
                std::cout << t << " PARTI " << h.ip << ' ' << h.code << '\n';
                ++departures;
            } else {
                kept.push_back(h);
            }
        }
        hosts.swap(kept);

        if (event == "BALISE") {
            std::string ip;
            std::string code;
            std::cin >> ip >> code;

            bool found = false;
            for (Host& h : hosts) {
                if (h.ip == ip && h.code == code) {
                    h.lastSeen = t;
                    found = true;
                    break;
                }
            }
            if (!found) {
                hosts.push_back({ip, code, t});
                ++arrivals;
            }
        } else if (event == "LISTE") {
            if (hosts.empty()) {
                std::cout << t << " VIDE\n";
            } else {
                for (const Host& h : hosts) {
                    long long age = t - h.lastSeen;
                    std::cout << t << " HOTE " << h.ip << ' ' << h.code << ' ' << age << '\n';
                }
            }
        }
    }

    std::cout << "ARRIVEES " << arrivals << " PARTIS " << departures << '\n';

    return 0;
}
