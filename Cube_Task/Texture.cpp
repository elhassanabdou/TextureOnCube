#include "Texture.h"

Texture::~Texture()
{
    if (ID)
        glDeleteTextures(1, &ID);
}

Texture::Texture(Texture&& other) noexcept
    : ID(other.ID), width(other.width), height(other.height), channels(other.channels)
{
    other.ID = 0;
}

Texture& Texture::operator=(Texture&& other) noexcept
{
    if (this != &other)
    {
        if (ID)
            glDeleteTextures(1, &ID);
        ID = other.ID;
        width = other.width;
        height = other.height;
        channels = other.channels;
        other.ID = 0;
    }
    return *this;
}

void Texture::upload(const unsigned char* data, int w, int h, int c)
{
    width = w;
    height = h;
    channels = c;

    GLenum internalFormat = (c == 4) ? GL_RGBA8 : (c == 3) ? GL_RGB8 : GL_R8;
    GLenum format = (c == 4) ? GL_RGBA : (c == 3) ? GL_RGB : GL_RED;

    glCreateTextures(GL_TEXTURE_2D, 1, &ID);
    glTextureStorage2D(ID, 1, internalFormat, width, height);
    glTextureSubImage2D(ID, 0, 0, 0, width, height, format, GL_UNSIGNED_BYTE, data);
    glGenerateTextureMipmap(ID);

    glTextureParameteri(ID, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(ID, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTextureParameteri(ID, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTextureParameteri(ID, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    std::cout << "Uploaded texture to GPU (" << width << "x" << height
        << ", channels=" << channels << ")\n";
}

void Texture::bind(GLenum textureUnit) const
{
    glBindTextureUnit(textureUnit - GL_TEXTURE0, ID);
}

