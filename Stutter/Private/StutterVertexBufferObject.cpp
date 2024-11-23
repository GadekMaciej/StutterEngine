#include "../Public/StutterVertexBufferObject.h"
#include "../Public/StutterMacros.h"

StutterVertexBufferObject::StutterVertexBufferObject(GLfloat* InVertices, GLsizeiptr InSize)
{
    STUTTER_GL_CALL(glGenBuffers(1, &ID))
    STUTTER_GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, ID))
    STUTTER_GL_CALL(glBufferData(GL_ARRAY_BUFFER, InSize, InVertices, GL_STATIC_DRAW))
}

void StutterVertexBufferObject::Bind()
{
    STUTTER_GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, ID))
}

void StutterVertexBufferObject::Unbind()
{
    STUTTER_GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, 0))
}

void StutterVertexBufferObject::Delete()
{
    STUTTER_GL_CALL(glDeleteBuffers(1, &ID))
}
