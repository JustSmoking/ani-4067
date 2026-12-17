#include <cctype>
#include <iostream>
#include <string>

long long lireEntierDepuis(const std::string& s, std::size_t& pos, bool& a_chiffre) {
    while (pos < s.size() && (s[pos] == ' ' || s[pos] == '\t')) {
        ++pos;
    }

    int signe = 1;
    if (pos < s.size() && (s[pos] == '+' || s[pos] == '-')) {
        if (s[pos] == '-') signe = -1;
        ++pos;
    }

    long long val = 0;
    a_chiffre = false;
    while (pos < s.size() && std::isdigit(static_cast<unsigned char>(s[pos]))) {
        a_chiffre = true;
        val = val * 10 + (s[pos] - '0');
        ++pos;
    }

    return a_chiffre ? (signe * val) : 0;
}

std::string lireInterrupteur(const std::string& val) {
    if (val[0] == '0' || val == "false") {
        return "NON";
    }
    return "OUI";
}

int main() {
    std::string backend, demi, profondeur, liste;
    long long hz = 0, latence = 0;

    if (!(std::cin >> backend >> hz >> demi >> profondeur >> liste >> latence)) return 0;

    std::string dummy;
    std::getline(std::cin, dummy);

    std::string loader;
    std::getline(std::cin, loader);
    if (!loader.empty() && loader.back() == '\r') {
        loader.pop_back();
    }

    std::string mode_pose;
    std::cin >> mode_pose;
    bool pose_fixe = (mode_pose == "FIXE");
    long long pose[5] = {0, 0, 0, 0, 0};
    if (pose_fixe) {
        for (int i = 0; i < 5; ++i) {
            std::cin >> pose[i];
        }
    }

    int M = 0;
    std::cin >> M;
    std::getline(std::cin, dummy);

    int appliquees = 0;
    int ignorees = 0;

    for (int i = 0; i < M; ++i) {
        std::string ligne;
        if (!std::getline(std::cin, ligne)) {
            ligne = "";
        }
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }

        std::size_t eq = ligne.find('=');
        if (eq == std::string::npos) {
            ignorees++;
            continue;
        }

        std::string nom = ligne.substr(0, eq);
        std::string val = ligne.substr(eq + 1);

        if (val.empty()) {
            ignorees++;
            continue;
        }

        if (nom == "NK_XR_BACKEND") {
            if (val == "openxr") {
                backend = "OPENXR";
                appliquees++;
            } else {
                ignorees++;
            }
        } else if (nom == "NK_XR_HZ") {
            std::size_t pos = 0;
            bool ok = false;
            hz = lireEntierDepuis(val, pos, ok);
            appliquees++;
        } else if (nom == "NK_XR_SIM_LATENCY_MS") {
            std::size_t pos = 0;
            bool ok = false;
            latence = lireEntierDepuis(val, pos, ok);
            appliquees++;
        } else if (nom == "NK_XR_HALF_RATE") {
            demi = lireInterrupteur(val);
            appliquees++;
        } else if (nom == "NK_XR_DEPTH_LAYER") {
            profondeur = lireInterrupteur(val);
            appliquees++;
        } else if (nom == "NK_XR_LIST_EXT") {
            liste = lireInterrupteur(val);
            appliquees++;
        } else if (nom == "NK_XR_OPENXR_LOADER") {
            loader = val;
            appliquees++;
        } else if (nom == "NK_XR_SIM_POSE") {
            std::size_t pos = 0;
            long long tmp[5] = {0, 0, 0, 0, 0};
            int lus = 0;

            while (lus < 5) {
                bool ok = false;
                long long v = lireEntierDepuis(val, pos, ok);
                if (!ok) {
                    break;
                }
                tmp[lus++] = v;

                while (pos < val.size() && (val[pos] == ',' || val[pos] == ' ' || val[pos] == '\t')) {
                    ++pos;
                }
            }

            if (lus == 5) {
                pose_fixe = true;
                for (int k = 0; k < 5; ++k) {
                    pose[k] = tmp[k];
                }
                appliquees++;
            } else {
                ignorees++;
            }
        } else {
            ignorees++;
        }
    }

    std::cout << "BACKEND " << backend << "\n";
    std::cout << "HZ " << hz << "\n";
    std::cout << "DEMI " << demi << "\n";
    std::cout << "PROFONDEUR " << profondeur << "\n";
    std::cout << "LISTE " << liste << "\n";
    std::cout << "LOADER " << loader << "\n";
    std::cout << "LATENCE " << latence << "\n";

    if (!pose_fixe) {
        std::cout << "POSE LIBRE\n";
    } else {
        std::cout << "POSE FIXE "
                  << pose[0] << " " << pose[1] << " " << pose[2] << " "
                  << pose[3] << " " << pose[4] << "\n";
    }

    std::cout << "APPLIQUEES " << appliquees << "\n";
    std::cout << "IGNOREES " << ignorees << "\n";

    return 0;
}
