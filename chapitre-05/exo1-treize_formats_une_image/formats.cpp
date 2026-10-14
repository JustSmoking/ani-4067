#include "NKImage/Core/NkImage.h"

int main() 
{
    nkentseu::NkImage Photo;
    if(!Photo.Load("C:/Users/SANGKwa/Desktop/projet/ma_salle_proto/test_img/src/1.jpeg"))
        std::cerr << "Planta 1" << std::endl;
    
    Photo.SavePNG("1.png");
    Photo.SaveBMP("1.bmp");
    Photo.SaveTGA("1.tga");
    Photo.SaveQOI("1.qoi");
    Photo.SaveEXR("1.exr");
    Photo.SaveHDR("1.HDR");
    Photo.SavePPM("1.ppm");
    Photo.SaveGIF("1.gif");
    Photo.SaveJPEG("11.jpeg");
    
    nkentseu::NkImage Photo1, Photo2, Photo3, Photo4, Photo5;
    if(Photo1.Load("C:/Users/SANGKwa/Desktop/projet/ma_salle_proto/1.ppm"))
        std::cout << Photo1.Width() << "x" << Photo1.Height() << std::endl;

    if(Photo2.Load("C:/Users/SANGKwa/Desktop/projet/ma_salle_proto/1.exr"))
        std::cout << Photo2.Width() << "x" << Photo2.Height() << std::endl;

    if(Photo3.Load("C:/Users/SANGKwa/Desktop/projet/ma_salle_proto/1.png"))
        std::cout << Photo3.Width() << "x" << Photo3.Height() << std::endl;

    if(Photo4.Load("C:/Users/SANGKwa/Desktop/projet/ma_salle_proto/1.qoi"))
        std::cout << Photo4.Width() << "x" << Photo4.Height() << std::endl;

    if(Photo5.Load("C:/Users/SANGKwa/Desktop/projet/ma_salle_proto/1.gif"))
        std::cout << Photo5.Width() << "x" << Photo5.Height() << std::endl;

}
