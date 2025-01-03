// dear imgui includes
#include "Public/StutterGUI.h"
// glad includes
#include "glad/glad.h"
// glfw includes
#include "GLFW/glfw3.h"
// std:: includes
#include<iostream>
// GLM
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"


#include "StutterElementBufferObject.h"
#include "StutterMacros.h"
#include "StutterRenderer.h"
#include "StutterShader.h"
#include "StutterTexture.h"
#include "StutterVertexArrayObject.h"
#include "StutterVertexBufferLayout.h"
#include "StutterVertexBufferObject.h"
#include "StutterConstants.h"
#include "Resources/Indices/Indices.h"
#include "Tests/StutterTest.h"
#include "Tests/StutterTestMenu.h"
#include "Tests/TestClearColor.h"
#include "Tests/TestTexture2D.h"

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
    STUTTER_GL_CALL(glViewport(0, 0, StutterConstants::Window::Width, StutterConstants::Window::Height))

    // Bind callback for resizing GLFW window.
    glfwSetFramebufferSizeCallback(Window, FramebufferSizeCallback);  

    StutterShader DefaultShaderProgram("Shaders/Shader.shader");
    StutterVertexArrayObject VAO1;
    VAO1.Bind();

    StutterVertexBufferObject VBO1(MiscIndices::VerticesPyramid, sizeof(MiscIndices::VerticesPyramid));
    StutterElementBufferObject EBO1(MiscIndices::IndicesPyramid, sizeof(MiscIndices::IndicesPyramid));

    StutterVertexBufferLayout VertexBufferLayout;
    VertexBufferLayout.Push<float>(3);
    VertexBufferLayout.Push<float>(2);

    VAO1.LinkVertexBufferObject(VBO1, VertexBufferLayout);
    VAO1.Unbind();
    VBO1.Unbind();
    EBO1.Unbind();

    StutterRenderer Renderer;
    StutterTexture CatTexture("Resources/Textures/brick.png");
    CatTexture.Bind(0);

    StutterGUI::DearIMGUIInitFunc(Window);

    // enable gl depth test
    STUTTER_GL_CALL(glEnable(GL_DEPTH_TEST))

    // creating camera
    //StutterCamera MainCamera(StutterConstants::Window::Width, StutterConstants::Window::Height, StutterConstants::Window::StartingCameraPosition);


    // Test Menu
    StutterTest::Test* CurrentTest = nullptr;
    StutterTest::StutterTestMenu* TestMenu = new StutterTest::StutterTestMenu(CurrentTest);
    CurrentTest = TestMenu;

    TestMenu->RegisterTest<StutterTest::TestClearColor>("Clear Color");
    TestMenu->RegisterTest<StutterTest::TestTexture2D>("Texture 2D");


    // Clear Color Test
    //StutterTest::TestClearColor TestClearColor;

    // Main loop
    while (!glfwWindowShouldClose(Window))
    {
        ProcessInput(Window);
        Renderer.Clear();

        //TestClearColor.OnUpdate(0.f);
        //TestClearColor.OnRender();

        //MainCamera.ProcessInput(Window);

        StutterGUI::DearIMGUINewFrameFunc();
        if (CurrentTest)
        {
            CurrentTest->OnUpdate(0.f, Window);
            CurrentTest->OnRender();
            ImGui::Begin("Test");
            if (CurrentTest != TestMenu && ImGui::Button("<--"))
            {
                delete CurrentTest;
                CurrentTest = TestMenu;
            }
            CurrentTest->OnImGuiRender();
            ImGui::End();

        }
        //TestClearColor.OnImGuiRender();
        StutterGUI::DearIMGUIRenderUIFunc();

     //   DefaultShaderProgram.Activate();
     //   DefaultShaderProgram.SetUniform1I("U_Texture", 0);

     //   //// going 3d
     //   MainCamera.Matrix(45.f, 0.1f, 100.0f, DefaultShaderProgram, "CameraMatrix");
     //   Renderer.Draw(VAO1, EBO1, DefaultShaderProgram);

        // Swap the back buffer with the front buffer
        glfwSwapBuffers(Window);
        // Take care of all GLFW events
        glfwPollEvents();
    }

    // delete tests
    delete CurrentTest;
    if (CurrentTest != TestMenu)
    {
        delete TestMenu;
    }

    // imgui shutdown
    StutterGUI::DearIMGUIShutdown();

    // Opengl and glfw shutdown
    VAO1.Delete();
    VBO1.Delete();
    EBO1.Delete();
    DefaultShaderProgram.Delete();
    
    glfwDestroyWindow(Window);
    glfwTerminate();
    return 0;
}
