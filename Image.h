#ifndef AR_PROJEKAT_2_IMAGEDATA_H
#define AR_PROJEKAT_2_IMAGEDATA_H
#include <cstdint>
#include <string>
#include <cstdlib>
#include <iostream>
#include <fstream>

#include "Util.h"

struct processingPixel;

static_assert(true);
#pragma pack(push, 1)
struct BMPHeader {
    char bitmapSignatureBytes[2] = {'B', 'M'};
    uint32_t sizeOfBitmapFile = 54;
    uint32_t reservedBytes = 0;
    uint32_t pixelDataOffset = 54;
};


struct BMPInfoHeader {
    uint32_t sizeOfThisHeader = 40;
    int32_t width;
    int32_t height;
    uint16_t numberOfColorPlanes = 1;
    uint16_t colorDepth = 24;
    uint32_t compressionMethod = 0;
    uint32_t rawBitmapDataSize = 0;
    int32_t horizontalResolution = 3780;
    int32_t verticalResolution = 3780;
    uint32_t colorTableEntries = 0;
    uint32_t importantColors = 0;
};

struct Pixel {
    uint8_t r = 0, g = 0, b = 0;

    Pixel();
    Pixel(uint8_t r, uint8_t g, uint8_t b);
    Pixel(const Pixel& pixel);
    Pixel(const processingPixel& pixel);
};
#pragma pack(pop)

struct processingPixel {
    int r = 0, g = 0, b = 0;

    processingPixel();
    processingPixel(int r, int g, int b);
    processingPixel(const processingPixel& pixel);
    processingPixel(const Pixel& pixel);

    processingPixel operator * (const int& o) const;
    processingPixel operator / (const int& o) const;
    processingPixel operator + (const processingPixel& o) const;
    processingPixel &operator+=(const processingPixel & processing_pixel);
};

class Image {
    private:
    BMPHeader header;
    BMPInfoHeader infoHeader;
    int32_t height, width;
    Pixel *pixelArray;
    explicit Image(std::ifstream&& bmp);

    public:
    Image();
    explicit Image(const std::string& path) : Image(std::ifstream(path, std::ios::binary)){};
    Image(const Image& image);

    ~Image();

    void save(const std::string& path);

    [[nodiscard]] Pixel* getPixelArray() const;
    [[nodiscard]] int getHeight() const;
    [[nodiscard]] int getWidth() const;
};


#endif //AR_PROJEKAT_2_IMAGEDATA_H