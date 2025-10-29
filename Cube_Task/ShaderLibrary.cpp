#include "ShaderLibrary.h"
#include <fstream>
#include <sstream>
#include <iostream>

static std::string ReadFile(const std::string& path)
{
    std::ifstream file(path);

    if (!file.is_open())
    {
        std::cerr << "Failed to open shader file " << "(" << path << ")";
        return "";
    }

    std::stringstream ss;
    ss << file.rdbuf();

    std::string strFile = ss.str();

    return strFile;
}

ShaderLibrary::ShaderLibrary(ThreadPool& p)
    : pool(p)
{
}

void ShaderLibrary::load(const std::string& name, const std::string& vertexPath, const std::string& fragmentPath)
{
    auto future = pool.enqueue<PendingShader>([=]() {
        PendingShader result;
        result.name = name;
        result.vertexSource = ReadFile(vertexPath);
        result.fragmentSource = ReadFile(fragmentPath);
        std::cout << "Read shader sources: " << name << "\n";
        return result;
        });

    {
        std::lock_guard<std::mutex> lock(mtx);
        pending.push_back(std::move(future));
    }

    std::cout << "Scheduled background shader read: " << name << "\n";
}

void ShaderLibrary::processUploads()
{
    std::vector<std::future<PendingShader>> readyShaders;

    {
        std::lock_guard<std::mutex> lock(mtx);
        for (auto it = pending.begin(); it != pending.end();)
        {
            if (it->wait_for(std::chrono::milliseconds(0)) == std::future_status::ready)
            {
                readyShaders.push_back(std::move(*it));
                it = pending.erase(it);
            }
            else
                ++it;
        }
    }
    
    for (auto& f : readyShaders)
    {
        try
        {
            PendingShader loaded = f.get();
            Shader shader;

            GLuint vert = shader.compileShader(loaded.vertexSource, GL_VERTEX_SHADER);
            GLuint frag = shader.compileShader(loaded.fragmentSource, GL_FRAGMENT_SHADER);
            shader.linkProgram(vert, frag);
            glDeleteShader(vert);
            glDeleteShader(frag);

            {
                std::lock_guard<std::mutex> lock(mtx);
                shaders.emplace(loaded.name, std::move(shader));
            }

            std::cout << "Compiled & linked shader: " << loaded.name << "\n";
        }
        catch (const std::exception& e)
        {
            std::cerr << "Shader compile/link failed: " << e.what() << "\n";
        }
    }
}

Shader& ShaderLibrary::get(const std::string& name)
{
    std::lock_guard<std::mutex> lock(mtx);
    return shaders.at(name);
}

bool ShaderLibrary::has(const std::string& name)
{
    std::lock_guard<std::mutex> lock(mtx);
    return shaders.find(name) != shaders.end();
}
