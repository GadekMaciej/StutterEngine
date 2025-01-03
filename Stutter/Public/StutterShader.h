#pragma once
#include <string>
#include <unordered_map>
#include <glad/glad.h>

#include "glm/fwd.hpp"

class StutterShader
{
public:
    static std::string GetFileContents(const char* InFilename);
    static std::tuple<std::string, std::string> ParseShaderFile(const std::string& InFilename);


    StutterShader(const char* InVertexFile, const char* InFragmentFile);
    StutterShader(const char* InShaderFile);

    void Activate() const;
    void Delete();

    void SetUniform1I(const std::string& InName, int InInt1);
    void SetUniform4F(const std::string& InName, float InFloat1, float InFloat2, float InFloat3, float InFloat4);
    void SetUniformMat4(const std::string& InName, const glm::mat4& InMat);
    int GetUniformLocation(const std::string& InName);
    
    GLuint ID;
    std::unordered_map<std::string, int> UniformLocationsMap;
    
private:
    void CreateShaderProgram(const std::string& InVertexShaderSource, const std::string& InFragmentShaderSource);
};
