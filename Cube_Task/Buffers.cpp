#include "Buffers.h"

Buffers::Buffers(UploadCommand& cmd) : command(cmd)
{
    glCreateVertexArrays(1, &VAO);
    glCreateBuffers(1, &VBO);
    glCreateBuffers(1, &IBO);

    glNamedBufferData(VBO,
        sizeof(Vertex) * this->command.vertices.size(),
        this->command.vertices.data(),
        GL_STATIC_DRAW);

    glNamedBufferData(IBO,
        sizeof(uint32_t) * this->command.indices.size(),
        this->command.indices.data(),
        GL_STATIC_DRAW);

    glVertexArrayVertexBuffer(VAO, 0, VBO, 0, sizeof(Vertex));
    glVertexArrayElementBuffer(VAO, IBO);

    glEnableVertexArrayAttrib(VAO, 0);
    glVertexArrayAttribFormat(VAO, 0, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, position));
    glVertexArrayAttribBinding(VAO, 0, 0);

    glEnableVertexArrayAttrib(VAO, 1);
    glVertexArrayAttribFormat(VAO, 1, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, texCoord));
    glVertexArrayAttribBinding(VAO, 1, 0);

    glEnableVertexArrayAttrib(VAO, 2);
    glVertexArrayAttribFormat(VAO, 2, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, normal));
    glVertexArrayAttribBinding(VAO, 2, 0);

    glVertexArrayBindingDivisor(VAO, 0, 0);
}


void Buffers::bind() const
{
    glBindVertexArray(VAO);
}

GLuint Buffers::getID() const
{
    return VAO;
}

void Buffers::draw() const
{
    bind();

    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(command.indices.size()),
        GL_UNSIGNED_INT, 0);
}

Buffers::~Buffers()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &IBO);
}