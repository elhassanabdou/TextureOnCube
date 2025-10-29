#include "Framebuffer.h"

Framebuffer::Framebuffer(int width, int height)
{
    create(width, height);
}

Framebuffer::~Framebuffer()
{
    destroy();
}

void Framebuffer::create(int width, int height)
{
    this->width = width;
    this->height = height;

    glCreateFramebuffers(1, &ID);
}

void Framebuffer::destroy()
{
    for (auto& tex : colorBuffers)
        glDeleteTextures(1, &tex);
    colorBuffers.clear();

    if (depthBuffer)
        glDeleteTextures(1, &depthBuffer);

    if (ID)
        glDeleteFramebuffers(1, &ID);

    ID = 0;
    depthBuffer = 0;
}

void Framebuffer::attachColorTexture()
{
    GLuint colorTex;
    glCreateTextures(GL_TEXTURE_2D, 1, &colorTex);
    glTextureStorage2D(colorTex, 1, GL_RGBA8, width, height);
    glTextureParameteri(colorTex, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(colorTex, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(colorTex, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(colorTex, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    GLenum attachment = GL_COLOR_ATTACHMENT0 + static_cast<GLenum>(colorBuffers.size());
    glNamedFramebufferTexture(ID, attachment, colorTex, 0);

    colorBuffers.push_back(colorTex);
}

void Framebuffer::attachDepthTexture()
{
    glCreateTextures(GL_TEXTURE_2D, 1, &depthBuffer);
    glTextureStorage2D(depthBuffer, 1, GL_DEPTH_COMPONENT24, width, height);
    glTextureParameteri(depthBuffer, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(depthBuffer, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTextureParameteri(depthBuffer, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(depthBuffer, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glNamedFramebufferTexture(ID, GL_DEPTH_ATTACHMENT, depthBuffer, 0);
}

void Framebuffer::bind() const
{
    glBindFramebuffer(GL_FRAMEBUFFER, ID);
    glViewport(0, 0, width, height);
}

void Framebuffer::unbind() const
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

const std::vector<GLuint>& Framebuffer::getColorBuffers() const
{
    return colorBuffers;
}

GLuint Framebuffer::getDepthBuffer() const
{
    return depthBuffer;
}
