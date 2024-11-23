#pragma once
#include <string>
#include <glad/glad.h>

class StutterShader
{
public:
    static std::string GetFileContents(const char* InFilename);
    static std::tuple<std::string, std::string> ParseShaderFile(const std::string& InFilename);


    StutterShader(const char* InVertexFile, const char* InFragmentFile);
    StutterShader(const char* InShaderFile);

    void Activate();
    void Delete();
    
    GLuint ID = 0;
    
private:
    void CreateShaderProgram(const std::string& InVertexShaderSource, const std::string& InFragmentShaderSource);
};
