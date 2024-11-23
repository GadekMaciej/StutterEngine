#include "../Public/StutterShader.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <tuple>
// Reads a text file and outputs a string with everything in the text file
std::string StutterShader::GetFileContents(const char* filename)
{
    std::ifstream in(filename, std::ios::binary);
    if (in)
    {
        std::string contents;
        in.seekg(0, std::ios::end);
        contents.resize(in.tellg());
        in.seekg(0, std::ios::beg);
        in.read(&contents[0], contents.size());
        in.close();
        return(contents);
    }
    throw(errno);
}

std::tuple<std::string, std::string> StutterShader::ParseShaderFile(const std::string& InFilename)
{
    enum class EShaderType : uint8_t
    {
        NONE = 0,
        VERTEX = 1,
        FRAGMENT = 2
    };
    EShaderType ShaderType = EShaderType::NONE;
    
    std::ifstream Stream(InFilename);
    std::string Line;
    std::stringstream StringStreamArray [2];
    
    while (std::getline(Stream, Line))
    {
        if (Line.find("#shader") != std::string::npos)
        {
            if (Line.find("vertex") != std::string::npos)
            {
                ShaderType = EShaderType::VERTEX;
            }
            else if (Line.find("fragment") != std::string::npos)
            {
                ShaderType = EShaderType::FRAGMENT;
            }
        }
        else
        {
            uint8_t StringStreamIndex = static_cast<uint8_t>(ShaderType) - 1;
            StringStreamArray[StringStreamIndex] << Line << '\n';
        }
    }
    return {StringStreamArray[0].str(), StringStreamArray[1].str()};
}

StutterShader::StutterShader(const char* InVertexFile, const char* InFragmentFile)
{
    std::string VertexShaderCode = GetFileContents(InVertexFile);
    std::string FragmentShaderCode = GetFileContents(InFragmentFile);
    CreateShaderProgram(VertexShaderCode, FragmentShaderCode);
}

StutterShader::StutterShader(const char* InShaderFile)
{
    auto Shaders = ParseShaderFile(InShaderFile);
    std::string VertexSource= std::get<0>(Shaders);
    std::string FragmentSource= std::get<1>(Shaders);
    CreateShaderProgram(VertexSource, FragmentSource);


    // std::tuple<int, int> TupleInt{1, 2};
    // const auto& [One, Two] = TupleInt;

    // C++ version
    std::cout << "IN FILE C++ version: " << _MSVC_LANG << '\n';
}

void StutterShader::Activate()
{
    glUseProgram(ID);
}

void StutterShader::Delete()
{
    glDeleteProgram(ID);
}

void StutterShader::CreateShaderProgram(const std::string& InVertexShaderSource,
    const std::string& InFragmentShaderSource)
{
    const char* VertexSource = InVertexShaderSource.c_str();
    const char* FragmentSource = InFragmentShaderSource.c_str();

    // Create Vertex Shader Object and get its reference.
    GLuint VertexShader = glCreateShader(GL_VERTEX_SHADER);
    // Attach Vertex Shader source to the Vertex Shader Object
    glShaderSource(VertexShader, 1, &VertexSource, nullptr);
    // Compile the Vertex Shader into machine code
    glCompileShader(VertexShader);

    int Result;
    glGetShaderiv(VertexShader, GL_COMPILE_STATUS, &Result);
    if (Result == GL_FALSE)
    {
        int Length;
        glGetShaderiv(VertexShader, GL_INFO_LOG_LENGTH, &Length);
        char* Message = new char[Length];
        glGetShaderInfoLog(VertexShader, Length, &Length, Message);
        std::cout << "Failed to compile vertex shader!" << std::endl;
        std::cout << Message << '\n';
        glDeleteShader(VertexShader);
        delete[] Message;
    }
    
    GLuint FragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(FragmentShader, 1, &FragmentSource, nullptr);
    glCompileShader(FragmentShader);
    
    glGetShaderiv(FragmentShader, GL_COMPILE_STATUS, &Result);
    if (Result == GL_FALSE)
    {
        int Length;
        glGetShaderiv(FragmentShader, GL_INFO_LOG_LENGTH, &Length);
        char* Message = new char[Length];
        glGetShaderInfoLog(VertexShader, Length, &Length, Message);
        std::cout << "Failed to compile fragment shader!" << std::endl;
        std::cout << Message << '\n';
        glDeleteShader(FragmentShader); 
        delete[] Message;
    }

    // Create Shader Program Object and get its reference
    ID = glCreateProgram();
    // Attach the Vertex and Fragment Shaders to the Shader Program
    glAttachShader(ID, VertexShader);
    glAttachShader(ID, FragmentShader);
    // Wrap-up/Link all the shaders together into the Shader Program
    glLinkProgram(ID);

    // Delete the now useless Vertex and Fragment Shader objects
    glDeleteShader(VertexShader);
    glDeleteShader(FragmentShader);
}
