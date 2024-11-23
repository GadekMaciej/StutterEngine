#pragma once
#include <glad/glad.h>

class StutterElementBufferObject
{
public:
    StutterElementBufferObject(GLuint* InElements, GLsizeiptr InSize);
    
    void Bind();
    void Unbind();
    void Delete();

    GLuint ID;
};
