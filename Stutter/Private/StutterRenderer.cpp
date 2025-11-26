#include "StutterRenderer.h"

#include <glad/glad.h>
#include "StutterMacros.h"

void StutterRenderer::Clear()
{
    // Specify the color of the background
    STUTTER_GL_CALL(glClearColor(0.07f, 0.13f, 0.17f, 1.0f))
        // Clean the back buffer and assign the new color to it
	STUTTER_GL_CALL(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT))
}

void StutterRenderer::Draw(const StutterVertexArrayObject& InVertexArrayObject, const StutterElementBufferObject& InElementBufferObject, const StutterShader& InShader)
{
    // Tell OpenGL which Shader Program we want to use
    InShader.Activate();
    InVertexArrayObject.Bind();
    //InElementBufferObject.Bind();
    STUTTER_GL_CALL(glDrawElements(GL_TRIANGLES, InElementBufferObject.ElementCount, GL_UNSIGNED_INT, 0))
}
