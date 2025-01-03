#pragma once
#include <glad/glad.h>

#include "StutterVertexBufferLayout.h"
#include "StutterVertexBufferObject.h"


class StutterVertexArrayObject
{
public:
    StutterVertexArrayObject();

    void LinkVertexBufferObject(StutterVertexBufferObject& InVBO, const StutterVertexBufferLayout& InLayout);
    void Bind() const;
    void Unbind() const;
    void Delete() const;

    GLuint ID;
};
