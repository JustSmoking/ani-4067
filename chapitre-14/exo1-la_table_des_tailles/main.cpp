#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

const double PI = 3.14159265358979323846;
typedef struct info
{
    unsigned int h;
    unsigned int d;
    std::string verdict;
    double m;
    double p;
}info;


int main()
{
    std::vector<info> stock;
    unsigned int L, C, N;
    int c = 0;
    std::cin >> L >> C;
    std::cin >> N;
    double D = (1.0f * L)/ C;
    info temp;
    if (N == 0)
    {
        std::cout << "LISIBLE " << c << " SUR " << N << std::endl;
    }else
    {
        for(int i = 0; i < N ; i++)
        {
            std::cin >> temp.h >> temp.d;
            double p = ((180 * 2 * atan(temp.h / (1.0f * 2 * temp.d)))/PI) * D;
            if (p < 12)
            {
                temp.verdict = "ILLISIBLE";
            }
            else if(p >= 12 && p < 20)
            {
                temp.verdict = "PENIBLE";
            }else
            {
                temp.verdict = "LISIBLE";
                c++;
            }
            temp.p = p;
            temp.m = 2.0 * temp.d * std::tan(((20.0 / D) * PI / 180.0) / 2.0);
            stock.push_back(temp);
        }

        for (info _i : stock)
        {
            std::cout << _i.h << " " << _i.d << " " << std::fixed << std::setprecision(1) << _i.p << " " << _i.verdict << " " << static_cast<unsigned int>(std::ceil(_i.m)) << std::endl;
        }
        
        std::cout << "LISIBLES " << c << " SUR " << N;
    }
}