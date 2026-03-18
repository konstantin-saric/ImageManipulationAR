//
// Created by Admin on 02/03/2026.
//

#include "Kernel.h"

#include <cmath>

Kernel::Kernel() {
    this->filterHeight = 0;
    this->filterWidth = 0;
    this->normalized = false;
    this->normSum = 1;
    this->effectMatrix = std::vector<int>(0);
}

Kernel::Kernel(std::ifstream &&file) {
    char check;
    file >> check;
    file.ignore();

    if (check == 'n') {
        this->normalized = true;
    }

    std::string line;
    getline(file, line);
    std::istringstream dataStream(line);
    std::string value;

    while (getline(dataStream, value, ' ')) {
        this->effectMatrix.push_back(std::stoi(value));
    }

    if (normalized) {
        normSum = 0;
        for (int i : this->effectMatrix) {
            normSum += i;
        }
    }

    double size = std::sqrt(effectMatrix.size());
    if (size == floor(size)) {
        this->filterHeight = static_cast<int>(size);
        this->filterWidth = static_cast<int>(size);
    }
    else {
        this->filterHeight = 0;
        this->filterWidth = 0;
    }

}

Image Kernel::apply(const Image& image) const {
    Image out = Image(image);
    int a = this->filterWidth / 2;
    int b = this->filterHeight / 2;

    for (int i = 0 ; i < out.getHeight() * out.getWidth(); i++) {
        processingPixel pixelSum;
        for (int j = -a; j <= a; j++) {
            for (int k = -b; k <= b; k++) {
                int processingIndex = i + a * out.getWidth() + j;
                int matrixIndex = (j + a) * this->filterWidth + (k + b);
                processingPixel tempPx = processingPixel(out.getPixelArray()[processingIndex % (out.getWidth() * out.getHeight())]);
                pixelSum += (tempPx * this->effectMatrix[matrixIndex]);
            }
        }
        out.getPixelArray()[i] = Pixel(this->normalized ? pixelSum/this->normSum : pixelSum);
    }

    return out;
}

