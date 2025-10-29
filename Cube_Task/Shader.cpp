#include "Shader.h"
#include <fstream>
#include <sstream>

static const char* DEFAULT_VERTEX_SHADER = R"(
#version 460 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 aTexCoord;

out vec2 TexCoord;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    TexCoord = aTexCoord;
}
)";

static const char* DEFAULT_FRAGMENT_SHADER = R"(
#version 460 core
in vec2 TexCoord;
out vec4 FragColor;
uniform sampler2D texture1;
void main() {
    FragColor = texture(texture1, TexCoord);
}
)";


Shader::Shader()
{
    GLuint vert = compileShader(DEFAULT_VERTEX_SHADER, GL_VERTEX_SHADER);
    GLuint frag = compileShader(DEFAULT_FRAGMENT_SHADER, GL_FRAGMENT_SHADER);
    if (vert && frag) linkProgram(vert, frag);
    glDeleteShader(vert);
    glDeleteShader(frag);
}

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath)
{
    std::ifstream vFile(vertexPath);
    std::ifstream fFile(fragmentPath);
    std::stringstream vss, fss;

    if (!vFile.is_open() || !fFile.is_open()) {
        std::cerr << "Could not open shader files, using default shaders.\n";
        GLuint vert = compileShader(DEFAULT_VERTEX_SHADER, GL_VERTEX_SHADER);
        GLuint frag = compileShader(DEFAULT_FRAGMENT_SHADER, GL_FRAGMENT_SHADER);
        if (vert && frag) linkProgram(vert, frag);
        glDeleteShader(vert);
        glDeleteShader(frag);
        return;
    }

    vss << vFile.rdbuf();
    fss << fFile.rdbuf();
    std::string vertexSource = vss.str();
    std::string fragmentSource = fss.str();

    GLuint vert = compileShader(vertexSource, GL_VERTEX_SHADER);
    GLuint frag = compileShader(fragmentSource, GL_FRAGMENT_SHADER);
    if (vert && frag) linkProgram(vert, frag);
    glDeleteShader(vert);
    glDeleteShader(frag);
}

Shader::~Shader()
{
    if (programID && glIsProgram(programID))
        glDeleteProgram(programID);
}

Shader::Shader(Shader&& other) noexcept
    : programID(other.programID)
{
    other.programID = 0;
}

Shader& Shader::operator=(Shader&& other) noexcept
{
    if (this != &other)
    {
        if (programID)
            glDeleteProgram(programID);
        programID = other.programID;
        other.programID = 0;
    }
    return *this;
}

GLuint Shader::compileShader(const std::string& src, GLenum type)
{
    GLuint shader = glCreateShader(type);
    const char* code = src.c_str();
    glShaderSource(shader, 1, &code, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        GLint len = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
        std::string log(len, '\0');
        glGetShaderInfoLog(shader, len, nullptr, log.data());
        std::cerr << "Shader compile error ("
            << (type == GL_VERTEX_SHADER ? "VERTEX" : "FRAGMENT")
            << "):\n" << log << "\n";
    }
    return shader;
}

void Shader::linkProgram(GLuint vert, GLuint frag)
{
    programID = glCreateProgram();
    glAttachShader(programID, vert);
    glAttachShader(programID, frag);
    glLinkProgram(programID);

    GLint success;
    glGetProgramiv(programID, GL_LINK_STATUS, &success);
    if (!success)
    {
        GLint len = 0;
        glGetProgramiv(programID, GL_INFO_LOG_LENGTH, &len);
        std::string log(len, '\0');
        glGetProgramInfoLog(programID, len, nullptr, log.data());
        std::cerr << "Shader link error:\n" << log << "\n";
        glDeleteProgram(programID);
        programID = 0;
    }
}

void Shader::use() const
{
    if (programID)
        glUseProgram(programID);
}

bool Shader::isValid() const
{
    return programID != 0;
}

void Shader::set(const std::string& name, int value) const
{
    GLint loc = glGetUniformLocation(programID, name.c_str());
    if (loc != -1)
        glUniform1i(loc, value);
}

void Shader::set(const std::string& name, float value) const
{
    GLint loc = glGetUniformLocation(programID, name.c_str());
    if (loc != -1)
        glUniform1f(loc, value);
}

void Shader::set(const std::string& name, const glm::vec2& v) const
{
    GLint loc = glGetUniformLocation(programID, name.c_str());
    if (loc != -1)
        glUniform2fv(loc, 1, glm::value_ptr(v));
}

void Shader::set(const std::string& name, const glm::vec3& v) const
{
    GLint loc = glGetUniformLocation(programID, name.c_str());
    if (loc != -1)
        glUniform3fv(loc, 1, glm::value_ptr(v));
}

void Shader::set(const std::string& name, const glm::vec4& v) const
{
    GLint loc = glGetUniformLocation(programID, name.c_str());
    if (loc != -1)
        glUniform4fv(loc, 1, glm::value_ptr(v));
}

void Shader::set(const std::string& name, const glm::mat3& m) const
{
    GLint loc = glGetUniformLocation(programID, name.c_str());
    if (loc != -1)
        glUniformMatrix3fv(loc, 1, GL_FALSE, glm::value_ptr(m));
}

void Shader::set(const std::string& name, const glm::mat4& m) const
{
    GLint loc = glGetUniformLocation(programID, name.c_str());
    if (loc != -1)
        glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(m));
}
