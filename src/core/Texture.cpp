#include "core/Texture.h"

#include <glad/glad.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

static bool hasSeeThroughPixels(const unsigned char* pixels, int width, int height, int channels)
{
    if (channels != 4)
        return false;
    for (int i = 0; i < width * height; i++)
        if (pixels[i * 4 + 3] < 250)
            return true;
    return false;
}

std::unique_ptr<Texture> Texture::fromPixels(const unsigned char* pixels, int width, int height, int channels)
{
    GLenum format = GL_RED;
    if (channels == 4)
        format = GL_RGBA;
    else if (channels == 3)
        format = GL_RGB;

    unsigned int id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    return std::unique_ptr<Texture>(new Texture(id, hasSeeThroughPixels(pixels, width, height, channels)));
}

std::unique_ptr<Texture> Texture::fromFile(const std::string& fullPath)
{
    stbi_set_flip_vertically_on_load(true);
    int width, height, channels;
    unsigned char* pixels = stbi_load(fullPath.c_str(), &width, &height, &channels, 0);
    if (!pixels)
        return nullptr;

    std::unique_ptr<Texture> texture = fromPixels(pixels, width, height, channels);
    stbi_image_free(pixels);
    return texture;
}

std::unique_ptr<Texture> Texture::fromMemory(const unsigned char* fileBytes, int byteCount)
{
    stbi_set_flip_vertically_on_load(true);
    int width, height, channels;
    unsigned char* pixels = stbi_load_from_memory(fileBytes, byteCount, &width, &height, &channels, 0);
    if (!pixels)
        return nullptr;

    std::unique_ptr<Texture> texture = fromPixels(pixels, width, height, channels);
    stbi_image_free(pixels);
    return texture;
}

std::unique_ptr<Texture> Texture::fromColor(unsigned char red, unsigned char green, unsigned char blue)
{
    unsigned char pixel[3] = {red, green, blue};
    return fromPixels(pixel, 1, 1, 3);
}

Texture::~Texture()
{
    glDeleteTextures(1, &textureId);
}

void Texture::bind(int textureUnit) const
{
    glActiveTexture(GL_TEXTURE0 + textureUnit);
    glBindTexture(GL_TEXTURE_2D, textureId);
}
