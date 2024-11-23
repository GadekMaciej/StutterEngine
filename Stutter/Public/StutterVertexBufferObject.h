#pragma once
#include <glad/glad.h>

class StutterVertexBufferObject
{
public:
    StutterVertexBufferObject(GLfloat* InVertices, GLsizeiptr InSize);
    
    void Bind();
    void Unbind();
    void Delete();

    GLuint ID;
};
