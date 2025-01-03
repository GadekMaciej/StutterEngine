#pragma once
#include <glad/glad.h>

class StutterElementBufferObject
{
public:
    StutterElementBufferObject(GLuint* InElements, GLsizeiptr InSize);
    
    void Bind() const;
    void Unbind() const;
    void Delete();

    GLuint ID;
    GLuint ElementCount;
};
