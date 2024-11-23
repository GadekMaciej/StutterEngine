#pragma once

#include <iostream>
#include <glad/glad.h>

#define STUTTER_ASSERT(InParam)\
    if (!(InParam))\
    {\
     __debugbreak();\
    }

#define STUTTER_GL_CALL(InFunction)\
    GLClearError();\
    InFunction;\
    STUTTER_ASSERT(GLLogCall(#InFunction, __FILE__, __LINE__))
    

static void GLClearError()
{
    while (glGetError() != GL_NO_ERROR)
    {}
}

static bool GLLogCall(const char* InFunction, const char* InFile, int InLine)
{
    while (GLenum Error = glGetError())
    {
        std::cout << "[OpenGL Error] (" << Error << "): " << InFunction << ' ' << InFile << ':' << InLine << '\n';
        return false;
    }
    return true;
}
