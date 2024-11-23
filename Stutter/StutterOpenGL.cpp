#include<iostream>

#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include "Public/StutterElementBufferObject.h"
#include "Public/StutterMacros.h"
#include "Public/StutterShader.h"
#include "Public/StutterVertexArrayObject.h"
#include "Public/StutterVertexBufferObject.h"

// Vertices coordinates
GLfloat Vertices[] =
{
    -0.5f, -0.5f * float(sqrt(3)) / 3, 0.0f, // Lower left corner
    0.5f, -0.5f * float(sqrt(3)) / 3, 0.0f, // Lower right corner
    0.0f, 0.5f * float(sqrt(3)) * 2 / 3, 0.0f, // Upper corner
    -0.5f / 2, 0.5f * float(sqrt(3)) / 6, 0.0f, // Inner left
    0.5f / 2, 0.5f * float(sqrt(3)) / 6, 0.0f, // Inner right
    0.0f, -0.5f * float(sqrt(3)) / 3, 0.0f // Inner down
};

// Indices for vertices order
GLuint Indices[] =
{
    0, 3, 5, // Lower left triangle
    3, 2, 4, // Upper triangle
    5, 4, 1 // Lower right triangle
};

// Callback function for resizing GLFW window.
void FramebufferSizeCallback(GLFWwindow* InWindow, int InWidth, int InHight)
{
    STUTTER_GL_CALL(glViewport(0, 0, InWidth, InHight))
}

// Input bindings
void ProcessInput(GLFWwindow* Inwindow)
{
    if(glfwGetKey(Inwindow, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(Inwindow, true);
    }
}

int main(int argc, char* argv[])
{
    // Initialize GLFW
    glfwInit();

    // Tell GLFW what version of OpenGL we are using.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    // Tell GLFW we are using CORE profile.
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* Window = glfwCreateWindow(800, 600, "StutterOpenGL", nullptr, nullptr);

    if (Window == nullptr)
    {
        std::cout << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    // Introduce the window into the current context.
    glfwMakeContextCurrent(Window);

    // C++ version
    std::cout << "C++ version: " << _MSVC_LANG << '\n';
    // Load GLAD so it configures OpenGL.
    gladLoadGL();
    std::cout << glGetString(GL_VERSION) << '\n';
    
    // Specify the viewport of OpenGL in the Window.
    // In this case the viewport goes from x = 0, y = 0, to x = 800, y = 600.
    STUTTER_GL_CALL(glViewport(0, 0, 800, 600))

    // Bind callback for resizing GLFW window.
    glfwSetFramebufferSizeCallback(Window, FramebufferSizeCallback);  

    StutterShader DefaultShaderProgram("Shaders/Shader.shader");
    StutterVertexArrayObject VAO1;
    VAO1.Bind();

    StutterVertexBufferObject VBO1(Vertices, sizeof(Vertices));
    StutterElementBufferObject EBO1(Indices, sizeof(Indices));

    VAO1.LinkVertexBufferObject(VBO1, 0);
    VAO1.Unbind();
    VBO1.Unbind();
    EBO1.Unbind();

    bool IsUniformsSet = false;
    int UniformLocation;
    float R = 0.f;
    float ColorChange = 0.01f;
    // Main loop
    while (!glfwWindowShouldClose(Window))
    {
        ProcessInput(Window);
        // Specify the color of the background
        STUTTER_GL_CALL(glClearColor(0.07f, 0.13f, 0.17f, 1.0f))
        // Clean the back buffer and assign the new color to it
        STUTTER_GL_CALL(glClear(GL_COLOR_BUFFER_BIT))
        // Tell OpenGL which Shader Program we want to use
        DefaultShaderProgram.Activate();

        if (IsUniformsSet == false)
        {
            STUTTER_GL_CALL(UniformLocation = glGetUniformLocation(DefaultShaderProgram.ID, "U_Color"))
            STUTTER_ASSERT(UniformLocation != -1)
            STUTTER_GL_CALL(glUniform4f(UniformLocation, 0.f, 0.5f, 0.2f, 1.f))
            IsUniformsSet = true;
        }
        
        STUTTER_GL_CALL(glUniform4f(UniformLocation, R, 0.5f, 0.2f, 1.f))
        
        if (R > 1.f)
        {
            ColorChange = -0.01f;
        }
        else if (R < 0.f)
        {
            ColorChange = 0.01f;
        }
        R += ColorChange;
        
        // Bind the VAO so OpenGL knows to use it
        VAO1.Bind();
        // Draw the triangle using the GL_TRIANGLES primitive
        STUTTER_GL_CALL(glDrawElements(GL_TRIANGLES, 9, GL_UNSIGNED_INT, 0))
        // Swap the back buffer with the front buffer
        glfwSwapBuffers(Window);
        // Take care of all GLFW events
        glfwPollEvents();
    }

    VAO1.Delete();
    VBO1.Delete();
    EBO1.Delete();
    DefaultShaderProgram.Delete();
    
    glfwDestroyWindow(Window);
    glfwTerminate();
    return 0;
}
