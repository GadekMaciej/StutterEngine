#include "StutterElementBufferObject.h"

StutterElementBufferObject::StutterElementBufferObject(GLuint* InElements, GLsizeiptr InSize)
{
    glGenBuffers(1, &ID);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, InSize, InElements, GL_STATIC_DRAW);
    ElementCount = InSize / sizeof(GLuint);
}

void StutterElementBufferObject::Bind() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
}

void StutterElementBufferObject::Unbind() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void StutterElementBufferObject::Delete()
{
    glDeleteBuffers(1, &ID);
}
