#include <iostream>
#include <fstream>
#include "Image.h"

int main() {
    Image* image = new Image("cat.bmp");
    image->save("cat_out.bmp");
    return 0;
}