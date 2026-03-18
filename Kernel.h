#ifndef IMAGEMANIPULATIONAR_KERNEL_H
#define IMAGEMANIPULATIONAR_KERNEL_H
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>

#include "Image.h"

class Kernel {
    std::vector<int> effectMatrix;
    int filterHeight = 0;
    int filterWidth = 0;
    int normSum = 1;
    bool normalized = false;

    public:
    Kernel();
    explicit Kernel(const std::string& path): Kernel(std::ifstream(path)){};

    [[nodiscard]] Image apply(const Image& image) const;

    private:
    explicit Kernel(std::ifstream&& file);
};


#endif //IMAGEMANIPULATIONAR_KERNEL_H