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
    bool isTransparent() const { return transparent; }

private:
    Texture(unsigned int id, bool transparent) : textureId(id), transparent(transparent) {}

    static std::unique_ptr<Texture> fromPixels(const unsigned char* pixels, int width, int height, int channels);

    unsigned int textureId = 0;
    bool transparent = false;
};
