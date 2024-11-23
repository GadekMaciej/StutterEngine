#pragma once
#include <glad/glad.h>

#include "StutterVertexBufferObject.h"

class StutterVertexArrayObject
{
public:
    StutterVertexArrayObject();

    void LinkVertexBufferObject(StutterVertexBufferObject& InVBO, GLuint InLayout);
    void Bind();
    void Unbind();
    void Delete();

    GLuint ID;
};
