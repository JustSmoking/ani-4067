#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    long long B = 0;
    long long L = 0;
    std::size_t N = 0;
    if (!(std::cin >> B >> L >> N)) {
        return 1;
    }

    if (N == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    std::vector<long long> times(N);
    long long sum = 0;
    long long overBudget = 0;

    long long curRun = 0;
    std::size_t curStart = 0;
    long long bestRun = 0;
    std::size_t bestStart = 0;

    for (std::size_t i = 0; i < N; ++i) {
        std::cin >> times[i];
        sum += times[i];

        if (times[i] > B) {
            ++overBudget;
            if (curRun == 0) {
                curStart = i + 1;
            }
            ++curRun;
            if (curRun > bestRun) {
                bestRun = curRun;
                bestStart = curStart;
            }
        } else {
            curRun = 0;
        }
    }

    std::vector<long long> sorted = times;
    std::sort(sorted.begin(), sorted.end());

    long long mean = sum / static_cast<long long>(N);
    long long median = sorted[(N - 1) / 2];
    long long minVal = sorted.front();
    long long maxVal = sorted.back();
    long long perMille = (overBudget * 1000) / static_cast<long long>(N);

    std::cout << "MOYENNE " << mean << '\n';
    std::cout << "MEDIANE " << median << '\n';
    std::cout << "MAX " << maxVal << '\n';
    std::cout << "HORS_BUDGET " << overBudget << '\n';
    std::cout << "POUR_MILLE " << perMille << '\n';

    long long firstBin = (minVal >= 0)
        ? (minVal / L) * L
        : ((minVal - L + 1) / L) * L;
    long long lastBin = (maxVal >= 0)
        ? (maxVal / L) * L
        : ((maxVal - L + 1) / L) * L;

    for (long long bin = firstBin; bin <= lastBin; bin += L) {
        long long count = 0;
        for (long long t : times) {
            if (t >= bin && t < bin + L) {
                ++count;
            }
        }
        std::cout << "HISTO " << bin << ' ' << count << '\n';
    }

    if (overBudget == 0) {
        std::cout << "SERIE 0\n";
    } else {
        std::cout << "SERIE " << bestRun << " DEBUT " << bestStart << '\n';
    }

    return 0;
}
