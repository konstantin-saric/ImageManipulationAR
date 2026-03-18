#include "Image.h"

Pixel::Pixel() {
    this->r = 0;
    this->g = 0;
    this->b = 0;
}

Pixel::Pixel(uint8_t r, uint8_t g, uint8_t b) {
    this->r = r;
    this->g = g;
    this->b = b;
}

Pixel::Pixel(const Pixel &pixel) {
    this->r = pixel.r;
    this->g = pixel.g;
    this->b = pixel.b;
}

Pixel::Pixel(const processingPixel &pixel) {
    this->r = util::clampByte(pixel.r);
    this->g = util::clampByte(pixel.g);
    this->b = util::clampByte(pixel.b);
}

processingPixel::processingPixel() {
    this->r = 0;
    this->g = 0;
    this->b = 0;
}

processingPixel::processingPixel(int r, int g, int b) {
    this->r = r;
    this->g = g;
    this->b = b;
}

processingPixel::processingPixel(const processingPixel &pixel) {
    this->r = pixel.r;
    this->g = pixel.g;
    this->b = pixel.b;
}

processingPixel::processingPixel(const Pixel& pixel) {
    this->r = pixel.r;
    this->g = pixel.g;
    this->b = pixel.b;
}

processingPixel processingPixel::operator*(const int &o) const {
    int r = this->r * o;
    int g = this->g * o;
    int b = this->b * o;
    return processingPixel(this->r * o, this->g * o, this->b * o);
}

processingPixel processingPixel::operator/(const int &o) const {
    int r = this->r / o;
    int g = this->g / o;
    int b = this->b / o;
    return processingPixel(this->r / o, this->g / o, this->b / o);
}

processingPixel processingPixel::operator+(const processingPixel &o) const {
    return processingPixel(this-> r + o.r, this-> g + o.g, this-> b + o.b);
}

processingPixel & processingPixel::operator+=(const processingPixel &processing_pixel) {
    this->r += processing_pixel.r;
    this->g += processing_pixel.g;
    this->b += processing_pixel.b;

    return *this;
}

Image::Image() {
    this->height = 0;
    this->width = 0;
    this->pixelArray = nullptr;
}

Image::Image(std::ifstream&& bmp) {

    bmp.seekg(10, std::ios::beg);
    int32_t pixelArrayOffset;
    int32_t t_width, t_height;
    bmp.read(reinterpret_cast<char *>(&pixelArrayOffset), sizeof(pixelArrayOffset));
    bmp.seekg(18, std::ios::beg);
    bmp.read(reinterpret_cast<char *>(&t_width), sizeof(t_width));
    bmp.read(reinterpret_cast<char *>(&t_height), sizeof(t_height));

    this->width = t_width;
    this->height = t_height;

    this->pixelArray = new Pixel[this->height * this->width];

    bmp.seekg(pixelArrayOffset, std::ios::beg);


    int padding = (4 - (this->width * 3) % 4) % 4;

    for (int y = 0; y < this->height; y++) {
        for (int x = 0; x < this->width; x++) {
            uint8_t r = 0, g = 0, b = 0;
            bmp.read(reinterpret_cast<char *>(&r), sizeof(r));
            bmp.read(reinterpret_cast<char *>(&g), sizeof(g));
            bmp.read(reinterpret_cast<char *>(&b), sizeof(b));
            this->pixelArray[y * this->width + x] = Pixel(r, g, b);
        }
        bmp.seekg(padding, std::ios::cur);
    }

    this->infoHeader.width = this->width;
    this->infoHeader.height = this->height;
    this->header.sizeOfBitmapFile += this->width * this->height * 3;

}

Image::Image(const Image &image) {
    this->header = image.header;
    this->infoHeader = image.infoHeader;
    this->width = image.width;
    this->height = image.height;
    this->pixelArray = new Pixel[this->height * this->width];
    for (int i = 0; i < this->height * this->width; i++) {
        this->pixelArray[i] = Pixel(image.pixelArray[i]);
    }
}

Image::~Image() {
    delete[] this->pixelArray;
}

Pixel* Image::getPixelArray() const {
    return this->pixelArray;
}

int Image::getHeight() const {
    return this->height;
}

int Image::getWidth() const {
    return this->width;
}

void Image::save(const std::string& path) {
    std::ofstream out(path, std::ios::out | std::ios::binary);
    out.write(reinterpret_cast<char *>(&this->header), 14);
    out.write(reinterpret_cast<char *>(&this->infoHeader), 40);

    int padding = (4 - (this->width * 3) % 4) % 4;

    for (int y = 0; y < this->height; y++) {
        for (int x = 0; x < this->width; x++) {
            out.write(reinterpret_cast<char *>(&this->pixelArray[y * this->width + x].r), 1);
            out.write(reinterpret_cast<char *>(&this->pixelArray[y * this->width + x].g), 1);
            out.write(reinterpret_cast<char *>(&this->pixelArray[y * this->width + x].b), 1);
        }
        uint8_t padByte = 0;
        for (int p = 0; p < padding; p++) {
            out.write(reinterpret_cast<char *>(&padByte), 1);
        }
    }
    out.close();
}
