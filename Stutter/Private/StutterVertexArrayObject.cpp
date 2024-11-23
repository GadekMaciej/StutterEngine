#include "../Public/StutterVertexArrayObject.h"

StutterVertexArrayObject::StutterVertexArrayObject()
{
    glGenVertexArrays(1, &ID);
}

void StutterVertexArrayObject::LinkVertexBufferObject(StutterVertexBufferObject& InVBO, GLuint InLayout)
{
    InVBO.Bind();
    glVertexAttribPointer(InLayout, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(InLayout);
    InVBO.Unbind();
}

void StutterVertexArrayObject::Bind()
{
    glBindVertexArray(ID);
}

void StutterVertexArrayObject::Unbind()
{
    glBindVertexArray(0);
}

void StutterVertexArrayObject::Delete()
{
    glDeleteVertexArrays(1, &ID);

}
