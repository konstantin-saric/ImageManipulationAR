#include <complex>
#include <iostream>
#include <fstream>
#include "Image.h"
#include "Kernel.h"

int main(int argc, char **argv) {

    if (argc != 4) {
        std::cout << "Pogresan broj argumenata";
        return 0;
    }

    Image* image = new Image(argv[1]);

    Kernel k = Kernel(argv[3]);
    Image out = k.apply(*image);

    out.save(argv[2]);

    return 0;
}
