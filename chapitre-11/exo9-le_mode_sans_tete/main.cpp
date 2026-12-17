#include <iostream>
#include <string>
#include <vector>

int main() {
    long long hz;
    if (!(std::cin >> hz)) return 0;

    if (hz <= 1) {
        hz = 72;
    }
    long long periode = 1000000000LL / hz;

    std::string mode_pose;
    std::cin >> mode_pose;

    long long pose[5] = {0, 0, 0, 1700, 0};
    if (mode_pose == "FIXE") {
        for (int i = 0; i < 5; ++i) {
            std::cin >> pose[i];
        }
    }

    int T = 0;
    std::cin >> T;

    std::cout << "PERIODE " << periode << "\n";
    std::cout << "POSE "
              << pose[0] << " " << pose[1] << " " << pose[2] << " "
              << pose[3] << " " << pose[4] << "\n";

    if (T == 0) {
        std::cout << "BRUT IDENTIQUE\n";
        std::cout << "RELATIF IDENTIQUE\n";
        return 0;
    }

    std::vector<long long> A(T);
    std::vector<long long> B(T);

    for (int i = 0; i < T; ++i) {
        std::cin >> A[i];
    }
    for (int i = 0; i < T; ++i) {
        std::cin >> B[i];
    }

    long long preditA1 = A[0] + periode;
    long long preditB1 = B[0] + periode;

    int premier_brut_diff = 0;
    int premier_relatif_diff = 0;

    for (int i = 0; i < T; ++i) {
        long long t = i + 1;
        long long preditA = A[i] + periode;
        long long preditB = B[i] + periode;

        long long brut = preditB - preditA;
        long long relatif = (preditB - preditB1) - (preditA - preditA1);
        long long scripte = t * periode;

        if (brut != 0 && premier_brut_diff == 0) {
            premier_brut_diff = static_cast<int>(t);
        }
        if (relatif != 0 && premier_relatif_diff == 0) {
            premier_relatif_diff = static_cast<int>(t);
        }

        std::cout << t
                  << " BRUT " << brut
                  << " RELATIF " << relatif
                  << " SCRIPTE " << scripte << "\n";
    }

    if (premier_brut_diff == 0) {
        std::cout << "BRUT IDENTIQUE\n";
    } else {
        std::cout << "BRUT DIFFERENT " << premier_brut_diff << "\n";
    }

    if (premier_relatif_diff == 0) {
        std::cout << "RELATIF IDENTIQUE\n";
    } else {
        std::cout << "RELATIF DIFFERENT " << premier_relatif_diff << "\n";
    }

    return 0;
}
