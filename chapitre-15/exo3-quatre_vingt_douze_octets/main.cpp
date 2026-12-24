#include <cstdint>
#include <iostream>
#include <string>

struct TypeInfo {
    int64_t size;
    int64_t align;
};

TypeInfo getTypeInfo(const std::string& type) {
    if (type == "U8" || type == "BOOL") return {1, 1};
    if (type == "U16") return {2, 2};
    if (type == "U32" || type == "F32") return {4, 4};
    if (type == "F64") return {8, 8};
    if (type == "VEC3") return {12, 4};
    if (type == "QUAT") return {16, 4};
    if (type == "POSE") return {28, 4};
    return {0, 1};
}

int64_t alignUp(int64_t value, int64_t align) {
    if (align <= 1) return value;
    const int64_t rem = value % align;
    return (rem == 0) ? value : (value + (align - rem));
}

int main() {
    int64_t K = 0;
    if (!(std::cin >> K)) {
        return 0;
    }

    int64_t offset = 0;
    int64_t brut = 0;
    int64_t maxAlign = 1;

    for (int64_t i = 1; i <= K; ++i) {
        std::string type;
        std::cin >> type;

        const TypeInfo info = getTypeInfo(type);
        offset = alignUp(offset, info.align);

        std::cout << i << " " << type << " " << offset << "\n";

        offset += info.size;
        brut += info.size;
        if (info.align > maxAlign) {
            maxAlign = info.align;
        }
    }

    const int64_t structure = (K == 0) ? 0 : alignUp(offset, maxAlign);
    const int64_t datagramme = structure + 28;

    std::cout << "BRUT " << brut << "\n";
    std::cout << "STRUCTURE " << structure << "\n";
    std::cout << "DATAGRAMME " << datagramme << "\n";

    int64_t L = 0;
    if (!(std::cin >> L)) {
        return 0;
    }

    for (int64_t i = 0; i < L; ++i) {
        int64_t P = 0;
        int64_t H = 0;
        std::cin >> P >> H;

        const int64_t o = structure * P * H;
        const int64_t dixiemes = (o * 10 + 512) / 1024;
        const int64_t entiere = dixiemes / 10;
        const int64_t decimale = dixiemes % 10;

        std::cout << P << " " << H << " " << o << " "
                  << entiere << "." << decimale << "\n";
    }

    return 0;
}
