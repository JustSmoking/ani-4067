#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

int main()
{
    int k = 0, i = 0, LOGICIEL = 0;
    std::cin >> k;
    std::cin.ignore();
    const int g = k;
    std::vector <std::string> t(k);
    std::vector <std::string> api(5);
    std::string nom;
    std::string OS;
    std::string _apis;
    int n;

    for (int j = 0; j < k; j++)
    {
        std::getline(std::cin, t[j]);
    }
    
    while (i < k)
    {
        std::istringstream flux(t[i]);
        
        flux >> nom;
        flux >> OS;
        flux >> n;
        for (int l = 0; l < 4; l++)
        {
            flux >> api[i];
        }
           
       // nomMac[i] = nom;
        if (OS == "WINDOWS")
        {
            
                if (api[0] == "VULKAN")
                {
                    std::cout << nom << " vulkan" << std::endl;
                    break;
                }
                else if (_apis == "DX12")
                {
                    std::cout << nom << " DirectX 12" << std::endl;
                    break;
                }
                else if (_apis == "DX11")
                {
                    std::cout << nom << " DirectX 11" << std::endl;
                    break;
                }
                else if (_apis == "OPENGL")
                {
                    std::cout << nom << " OpenGL" << std::endl;
                    break;
                }
                else
                {
                    std::cout << nom << " Software" << std::endl;
                    break;
                    LOGICIEL++;
                }   
        }
        else if (OS == "MACOS")
        {
            std::string _apis;
            while (flux >> _apis)
            {
                if (_apis == "METAL")
                {
                    std::cout << nom << " Metal" << std::endl;
                    break;
                }
                else if (_apis == "OPENGL")
                {
                    std::cout << nom << " OpenGL" << std::endl;
                    break;
                }
                else
                {
                    std::cout << nom << " Software" << std::endl;
                    break;
                    LOGICIEL;
                }
                
            }      
        }

        else if (OS == "ANDROID")
        {
            while (flux >> _apis)
            {
                if (_apis == "VULKAN")
                {
                    std::cout << nom << " Vulkan" << std::endl;
                    break;
                }
                else if (_apis == "OPENGL")
                {
                    std::cout << nom << " OpenGL" << std::endl;
                    break;
                }
                else
                {
                    std::cout << nom << " Software" << std::endl;
                    break;
                    LOGICIEL++;
                }
                
            }      
        }
        else
        {
            while (flux >> _apis)
            {
                if (_apis == "VULKAN")
                {
                    std::cout << nom << " Vulkan" << std::endl;
                    break;
                }
                else if (_apis == "OPENGL")
                {
                    std::cout << nom << " OpenGL" << std::endl;
                    break;
                }
                else
                {
                    std::cout << nom << " Software" << std::endl;
                    break;
                    LOGICIEL++;
                }
            }        
        }
    }
    std::cout << "LOGICIEL " << LOGICIEL << std::endl;
}