#pragma once

#include <memory>
#include <string>

class Texture
{
public:
    static std::unique_ptr<Texture> fromFile(const std::string& fullPath);
    static std::unique_ptr<Texture> fromMemory(const unsigned char* fileBytes, int byteCount);
    static std::unique_ptr<Texture> fromColor(unsigned char red, unsigned char green, unsigned char blue);

    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    void bind(int textureUnit) const;

private:
    explicit Texture(unsigned int id) : textureId(id) {}

    static std::unique_ptr<Texture> fromPixels(const unsigned char* pixels, int width, int height, int channels);

    unsigned int textureId = 0;
};
