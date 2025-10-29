#pragma once
#include "ThreadPool.h"
#include "Shader.h"
#include <unordered_map>
#include <mutex>
#include <future>
#include <vector>
#include <string>
#include <iostream>

struct PendingShader {
    std::string name;
    std::string vertexSource;
    std::string fragmentSource;
};

class ShaderLibrary {
private:
    ThreadPool& pool;
    std::unordered_map<std::string, Shader> shaders;
    std::vector<std::future<PendingShader>> pending;
    std::mutex mtx;

public:
    explicit ShaderLibrary(ThreadPool& p);
    void load(const std::string& name, const std::string& vertexPath, const std::string& fragmentPath);
    void processUploads();
    Shader& get(const std::string& name);
    bool has(const std::string& name);
};
