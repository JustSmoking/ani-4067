#include <iostream>
#include <string>

int main() {
    int T;
    if (!(std::cin >> T)) return 0;

    int justes = 0;
    int fautives = 0;

    for (int t = 1; t <= T; ++t) {
        int n = 0;
        std::cin >> n;

        bool a_wait = false;
        bool a_begin = false;
        bool a_vues = false;
        bool a_end = false;
        bool pris_g = false;
        bool pris_d = false;

        int faute_pos = 0;
        std::string faute_code;

        for (int p = 1; p <= n; ++p) {
            std::string appel;
            std::cin >> appel;

            if (faute_pos != 0) {
                continue; // On consomme la suite de la ligne en l'ignorant
            }

            if (a_end) {
                faute_pos = p;
                faute_code = "APRES_END";
            } else if (appel == "WAIT") {
                if (a_begin) {
                    faute_pos = p;
                    faute_code = "WAIT_APRES_BEGIN";
                } else {
                    a_wait = true;
                }
            } else if (appel == "BEGIN") {
                if (!a_wait) {
                    faute_pos = p;
                    faute_code = "BEGIN_SANS_WAIT";
                } else if (a_begin) {
                    faute_pos = p;
                    faute_code = "DOUBLE_BEGIN";
                } else {
                    a_begin = true;
                }
            } else if (appel == "VUES") {
                if (!a_wait) {
                    faute_pos = p;
                    faute_code = "VUES_SANS_WAIT";
                } else {
                    a_vues = true;
                }
            } else if (appel == "PREND_G") {
                if (!a_begin) {
                    faute_pos = p;
                    faute_code = "PREND_SANS_BEGIN";
                } else if (!a_vues) {
                    faute_pos = p;
                    faute_code = "PREND_SANS_VUES";
                } else if (pris_g) {
                    faute_pos = p;
                    faute_code = "DOUBLE_PREND";
                } else {
                    pris_g = true;
                }
            } else if (appel == "PREND_D") {
                if (!a_begin) {
                    faute_pos = p;
                    faute_code = "PREND_SANS_BEGIN";
                } else if (!a_vues) {
                    faute_pos = p;
                    faute_code = "PREND_SANS_VUES";
                } else if (pris_d) {
                    faute_pos = p;
                    faute_code = "DOUBLE_PREND";
                } else {
                    pris_d = true;
                }
            } else if (appel == "LACHE_G") {
                if (!pris_g) {
                    faute_pos = p;
                    faute_code = "LACHE_SANS_PREND";
                } else {
                    pris_g = false;
                }
            } else if (appel == "LACHE_D") {
                if (!pris_d) {
                    faute_pos = p;
                    faute_code = "LACHE_SANS_PREND";
                } else {
                    pris_d = false;
                }
            } else if (appel == "END") {
                if (!a_begin) {
                    faute_pos = p;
                    faute_code = "END_SANS_BEGIN";
                } else if (pris_g || pris_d) {
                    faute_pos = p;
                    faute_code = "END_IMAGE_PRISE";
                } else {
                    a_end = true;
                }
            }
        }

        if (faute_pos == 0 && !a_end) {
            faute_pos = n + 1;
            faute_code = "SANS_END";
        }

        if (faute_pos == 0) {
            justes++;
            std::cout << t << " OK\n";
        } else {
            fautives++;
            std::cout << t << " FAUTE " << faute_pos << " " << faute_code << "\n";
        }
    }

    std::cout << "JUSTES " << justes << "\n";
    std::cout << "FAUTIVES " << fautives << "\n";

    return 0;
}
