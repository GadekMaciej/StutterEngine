#include "StutterVertexArrayObject.h"

#include "StutterMacros.h"


StutterVertexArrayObject::StutterVertexArrayObject()
{
    glGenVertexArrays(1, &ID);
}

void StutterVertexArrayObject::LinkVertexBufferObject(StutterVertexBufferObject& InVBO, const StutterVertexBufferLayout& InLayout)
{
    InVBO.Bind();
    const std::vector<StutterVertexBufferLayoutElement>& LayoutElements = InLayout.GetElements();
    unsigned int Offset = 0;
    for (size_t i = 0; i < LayoutElements.size(); ++i)
    {
        const StutterVertexBufferLayoutElement& LayoutElement = LayoutElements[i];
        STUTTER_GL_CALL(glVertexAttribPointer(static_cast<GLuint>(i), LayoutElement.count, LayoutElement.type, LayoutElement.normalized, InLayout.GetStride(), (void*)Offset))
    	STUTTER_GL_CALL(glEnableVertexAttribArray(i))
        Offset += LayoutElement.count * StutterVertexBufferLayoutElement::GLTypeToSize(LayoutElement.type);
    }
    InVBO.Unbind();
}

void StutterVertexArrayObject::Bind() const
{
    glBindVertexArray(ID);
}

void StutterVertexArrayObject::Unbind() const
{
    glBindVertexArray(0);
}

void StutterVertexArrayObject::Delete() const
{
    glDeleteVertexArrays(1, &ID);

}
