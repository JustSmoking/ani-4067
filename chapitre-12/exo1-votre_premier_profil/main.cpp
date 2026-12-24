#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

static void printStat(const std::string& label, std::vector<long long>& values, long long& outMed) {
    std::sort(values.begin(), values.end());
    outMed = values[(values.size() - 1) / 2];
    long long maxVal = values.back();
    std::cout << label << " MEDIANE " << outMed << " MAX " << maxVal << '\n';
}

int main() {
    std::size_t N = 0;
    if (!(std::cin >> N)) {
        return 1;
    }

    if (N == 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    std::vector<long long> gpu(N);
    std::vector<long long> cpu(N);
    std::vector<long long> ordres(N);
    std::vector<long long> elimines(N);
    std::vector<long long> lots(N);

    for (std::size_t i = 0; i < N; ++i) {
        std::cin >> gpu[i] >> cpu[i] >> ordres[i] >> elimines[i] >> lots[i];
    }

    long long medGpu = 0;
    long long medCpu = 0;
    long long dummy = 0;

    printStat("GPU", gpu, medGpu);
    printStat("CPU", cpu, medCpu);
    printStat("ORDRES", ordres, dummy);
    printStat("ELIMINES", elimines, dummy);
    printStat("LOTS", lots, dummy);

    if (medGpu > medCpu) {
        std::cout << "LIMITE CARTE\n";
    } else if (medGpu < medCpu) {
        std::cout << "LIMITE PROCESSEUR\n";
    } else {
        std::cout << "LIMITE EGALITE\n";
    }

    return 0;
}
