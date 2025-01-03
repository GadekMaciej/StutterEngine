#pragma once
#include <GL/gl.h>

namespace MiscIndices
{
    // Vertices coordinates
    inline GLfloat VerticesThreeTriangle[] =
    {
        -0.5f, -0.5f * float(sqrt(3)) / 3, 0.0f, // Lower left corner
        0.5f, -0.5f * float(sqrt(3)) / 3, 0.0f, // Lower right corner
        0.0f, 0.5f * float(sqrt(3)) * 2 / 3, 0.0f, // Upper corner
        -0.5f / 2, 0.5f * float(sqrt(3)) / 6, 0.0f, // Inner left
        0.5f / 2, 0.5f * float(sqrt(3)) / 6, 0.0f, // Inner right
        0.0f, -0.5f * float(sqrt(3)) / 3, 0.0f // Inner down
    };

    // Indices for vertices order
    inline GLuint IndicesThreeTriangle[] =
    {
        0, 3, 5, // Lower left triangle
        3, 2, 4, // Upper triangle
        5, 4, 1 // Lower right triangle
    };

    // Vertices coordinates
    inline GLfloat VerticesSquare[] =
    {
        /*Vertex position*/                         /*Vertex texture coordinates*/
        -0.5f, -0.5f, 0.f,  /*Lower left corner*/   0.f, 0.f,       /*Lower left corner*/
        0.5f, -0.5f, 0.f,   /*Lower right corner*/  1.f, 0.f,       /*Lower right corner*/
        0.5f, 0.5f, 0.f,    /*Upper right corner*/  1.f, 1.f,   /*Upper right corner*/
        -0.5f, 0.5f, 0.f,    /*Upper left corner*/  0.f, 1.f   /*Upper left corner*/
    };

    // Indices for vertices order
    inline GLuint IndicesSquare[] =
    {
        0, 1, 2, // Lower right triangle
        0, 2, 3, // upper left triangle
    };

    inline GLfloat VerticesPyramid[] =
    {
        /*Vertex position*/                         /*Vertex texture coordinates*/
        -0.5f,  0.0f,   0.5f,                       0.f,    0.f,
        -0.5f,  0.0f,   -0.5f,                      5.f,    0.f,
        0.5f,   0.0f,   -0.5f,                      0.f,    0.f,
        0.5f,   0.0f,   0.5f,                       5.f,    0.f,
        0.f,    0.8f,   0.f,                        2.5f,   5.f,
    };

    // Indices for vertices order
    inline GLuint IndicesPyramid[] =
    {
        0, 1, 2,
        0, 2, 3,
        0, 1, 4,
        1, 2, 4,
        2, 3, 4,
        3, 0, 4,
    };
}
