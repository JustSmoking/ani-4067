#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <string>

const double PI = 3.14159265358979323846;

typedef struct info
{
    int index;
    int etat; // 0 = DOS, 1 = TROP_PRES, 2 = NORMAL
    long long d_aff;
    double p;
    std::string verdict;
} info;

int main()
{
    std::vector<info> stock;
    unsigned int L, C;
    long long px, pz, nx, nz, h;
    unsigned int P;
    int k = 0;

    std::cin >> L >> C;
    std::cin >> px >> pz >> nx >> nz >> h;
    std::cin >> P;

    double D = (1.0 * L) / C;
    double max_d = -1.0;

    if (P == 0)
    {
        std::cout << "LISIBLE 0 SUR 0" << std::endl;
        std::cout << "HAUTEUR_MIN AUCUNE" << std::endl;
        return 0;
    }

    for (unsigned int i = 0; i < P; i++)
    {
        long long x, z;
        std::cin >> x >> z;

        info temp;
        temp.index = i + 1;

        long long vx = x - px;
        long long vz = z - pz;
        long long prod = vx * nx + vz * nz;
        long long dist_carre = vx * vx + vz * vz;

        if (prod <= 0)
        {
            temp.etat = 0; // DOS
        }
        else if (dist_carre < 250000)
        {
            temp.etat = 1; // TROP_PRES
            temp.d_aff = std::llround(std::sqrt(static_cast<double>(dist_carre)));
        }
        else
        {
            temp.etat = 2; // NORMAL
            double d = std::sqrt(static_cast<double>(dist_carre));
            temp.d_aff = std::llround(d);

            if (d > max_d)
            {
                max_d = d;
            }

            double p = ((180.0 * 2.0 * std::atan(h / (2.0 * d))) / PI) * D;
            temp.p = p;

            if (p < 12.0)
            {
                temp.verdict = "ILLISIBLE";
            }
            else if (p < 20.0)
            {
                temp.verdict = "PENIBLE";
            }
            else
            {
                temp.verdict = "LISIBLE";
                k++;
            }
        }

        stock.push_back(temp);
    }

    for (info _i : stock)
    {
        if (_i.etat == 0)
        {
            std::cout << _i.index << " DOS" << std::endl;
        }
        else if (_i.etat == 1)
        {
            std::cout << _i.index << " " << _i.d_aff << " TROP_PRES" << std::endl;
        }
        else
        {
            std::cout << _i.index << " " << _i.d_aff << " "
                      << std::fixed << std::setprecision(1) << _i.p << " "
                      << _i.verdict << std::endl;
        }
    }

    std::cout << "LISIBLE " << k << " SUR " << P << std::endl;

    if (max_d < 0)
    {
        std::cout << "HAUTEUR_MIN AUCUNE" << std::endl;
    }
    else
    {
        double m = 2.0 * max_d * std::tan(((20.0 / D) * PI / 180.0) / 2.0);
        std::cout << "HAUTEUR_MIN " << static_cast<long long>(std::ceil(m)) << std::endl;
    }

    return 0;
}