
#include <iostream>
#include <vector>
#include <algorithm>

#define GLEW_STATIC
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "shader.h"

using namespace std;


// ADD VERTEX
// X, Y, Z, R, G, B

void addVertex(vector<GLfloat>& data,
    GLfloat x, GLfloat y,
    GLfloat r, GLfloat g, GLfloat b)
{
    data.push_back(x);
    data.push_back(y);
    data.push_back(0.0f);
    data.push_back(r);
    data.push_back(g);
    data.push_back(b);
}


// CREATE TRIANGLE 
vector<GLfloat> makeTriangle(
    GLfloat x1, GLfloat y1,
    GLfloat x2, GLfloat y2,
    GLfloat x3, GLfloat y3,
    GLfloat r, GLfloat g, GLfloat b)
{
    vector<GLfloat> data;

    addVertex(data, x1, y1, r, g, b);
    addVertex(data, x2, y2, r, g, b);
    addVertex(data, x3, y3, r, g, b);

    return data;
}


// CREATE QUADRILATERAL
vector<GLfloat> makeQuad(
    GLfloat x1, GLfloat y1,
    GLfloat x2, GLfloat y2,
    GLfloat x3, GLfloat y3,
    GLfloat x4, GLfloat y4,
    GLfloat r, GLfloat g, GLfloat b)
{
    vector<GLfloat> data;

    addVertex(data, x1, y1, r, g, b);
    addVertex(data, x2, y2, r, g, b);
    addVertex(data, x3, y3, r, g, b);

    addVertex(data, x1, y1, r, g, b);
    addVertex(data, x3, y3, r, g, b);
    addVertex(data, x4, y4, r, g, b);

    return data;
}

// INTERPOLATE BETWEEN TWO SHAPES
vector<GLfloat> interpolateShape(
    const vector<GLfloat>& start,
    const vector<GLfloat>& finish,
    GLfloat t)
{
    vector<GLfloat> result(start.size());

    for (size_t i = 0; i < start.size(); i++)
    {
        result[i] =
            start[i] + (finish[i] - start[i]) * t;
    }

    return result;
}

// FLIP THE PARALLELOGRAM HORIZONTALLY

vector<GLfloat> flipParallelogram(
    const vector<GLfloat>& shape)
{
    vector<GLfloat> flipped = shape;

    GLfloat minX = shape[0];
    GLfloat maxX = shape[0];

    for (size_t i = 0; i < shape.size(); i += 6)
    {
        minX = min(minX, shape[i]);
        maxX = max(maxX, shape[i]);
    }

    GLfloat centreX = (minX + maxX) / 2.0f;

    for (size_t i = 0; i < flipped.size(); i += 6)
    {
        flipped[i] = 2.0f * centreX - flipped[i];
    }

    return flipped;
}

// MAIN PROGRAM

int main()
{
    // Initialise GLFW
    if (!glfwInit())
    {
        cout << "Failed to initialise GLFW" << endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE);

    // Create window
    GLFWwindow* window = glfwCreateWindow(
        800, 800,
        "2D Tangram Square to Fish",
        NULL, NULL);

    if (!window)
    {
        cout << "Failed to create GLFW window" << endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Initialise GLEW
    if (glewInit() != GLEW_OK)
    {
        cout << "Failed to initialise GLEW" << endl;
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, 800, 800);

    // Load shaders
    GLuint shaderProgram =
        initShader("vert.glsl", "frag.glsl");

   
    // STARTING PIECES
    

    vector<GLfloat> start[7];

    // 1. GREEN LARGE TRIANGLE
    start[0] = makeTriangle(
        -0.7f, -0.7f,
        -0.7f, 0.7f,
        0.0f, 0.0f,
        0.0f, 1.0f, 0.0f);

    // 2. ORANGE LARGE TRIANGLE
    start[1] = makeTriangle(
        -0.7f, 0.7f,
        0.7f, 0.7f,
        0.0f, 0.0f,
        1.0f, 0.5f, 0.0f);

    // 3. RED MEDIUM TRIANGLE
    start[2] = makeTriangle(
        0.0f, -0.7f,
        0.7f, -0.7f,
        0.7f, 0.0f,
        1.0f, 0.0f, 0.0f);

    // 4. PURPLE SMALL TRIANGLE
    start[3] = makeTriangle(
        -0.35f, -0.35f,
        0.35f, -0.35f,
        0.0f, 0.0f,
        0.6f, 0.0f, 0.8f);

    // 5. BROWN SMALL TRIANGLE
    start[4] = makeTriangle(
        0.7f, 0.0f,
        0.7f, 0.7f,
        0.35f, 0.35f,
        0.35f, 0.08f, 0.05f);

    // 6. YELLOW SQUARE
    start[5] = makeQuad(
        0.0f, 0.0f,
        0.35f, -0.35f,
        0.7f, 0.0f,
        0.35f, 0.35f,
        1.0f, 1.0f, 0.0f);

    // 7. BLUE PARALLELOGRAM
    start[6] = makeQuad(
        -0.7f, -0.7f,
        0.0f, -0.7f,
        0.35f, -0.35f,
        -0.35f, -0.35f,
        0.0f, 0.2f, 1.0f);

    
    // FINAL FISH
    
    // FISH FACES LEFT
   

    vector<GLfloat> finish[7];

    // 1. GREEN - LARGE UPPER TRIANGLE
    finish[0] = makeTriangle(
        -0.70f, 0.00f,
        0.00f, 0.70f,
        0.00f, 0.00f,
        0.0f, 1.0f, 0.0f);

    // 2. ORANGE - LARGE LOWER TRIANGLE
    finish[1] = makeTriangle(
        -0.70f, 0.00f,
        0.00f, 0.00f,
        0.00f, -0.70f,
        1.0f, 0.5f, 0.0f);

    // 3. RED - MEDIUM TRIANGLE
    finish[2] = makeTriangle(
        0.00f, 0.525f,
        0.35f, 0.175f,
        0.00f, -0.175f,
        1.0f, 0.0f, 0.0f);

    // 4. PURPLE - SMALL UPPER TRIANGLE
    finish[3] = makeTriangle(
        0.35f, 0.175f,
        0.70f, 0.175f,
        0.70f, 0.525f,
        0.6f, 0.0f, 0.8f);

    // 5. BROWN - SMALL LOWER TRIANGLE
    finish[4] = makeTriangle(
        0.35f, -0.175f,
        0.70f, -0.175f,
        0.70f, -0.525f,
        0.35f, 0.08f, 0.05f);

    // 6. YELLOW - SQUARE
    finish[5] = makeQuad(
        0.35f, 0.175f,
        0.70f, 0.175f,
        0.70f, -0.175f,
        0.35f, -0.175f,
        1.0f, 1.0f, 0.0f);

    // 7. BLUE - PARALLELOGRAM
    finish[6] = makeQuad(
        0.35f, 0.175f,
        0.00f, -0.175f,
        0.00f, -0.525f,
        0.35f, -0.175f,
        0.0f, 0.2f, 1.0f);

  
    // CREATE VAOs AND VBOs

    GLuint VAOs[7];
    GLuint VBOs[7];

    glGenVertexArrays(7, VAOs);
    glGenBuffers(7, VBOs);

    for (int i = 0; i < 7; i++)
    {
        glBindVertexArray(VAOs[i]);

        glBindBuffer(GL_ARRAY_BUFFER, VBOs[i]);

        glBufferData(
            GL_ARRAY_BUFFER,
            start[i].size() * sizeof(GLfloat),
            start[i].data(),
            GL_DYNAMIC_DRAW);

        // Position attribute
        glVertexAttribPointer(
            0, 3, GL_FLOAT, GL_FALSE,
            6 * sizeof(GLfloat), (void*)0);

        glEnableVertexAttribArray(0);

        // Colour attribute
        glVertexAttribPointer(
            1, 3, GL_FLOAT, GL_FALSE,
            6 * sizeof(GLfloat),
            (void*)(3 * sizeof(GLfloat)));

        glEnableVertexAttribArray(1);
    }

    
    // PARALLELOGRAM FLIP
  

    vector<GLfloat> flippedBlue =
        flipParallelogram(start[6]);

    // ANIMATION SETTINGS
   

    const float holdTime = 2.0f;
    const float animationDuration = 5.0f;

    double startTime = glfwGetTime();

   
    // RENDERING LOOP


    while (!glfwWindowShouldClose(window))
    {
        double currentTime = glfwGetTime();
        double elapsedTime = currentTime - startTime;

        float t = 0.0f;

        // Wait for 2 seconds before moving
        if (elapsedTime > holdTime)
        {
            t = (float)(
                (elapsedTime - holdTime) /
                animationDuration);

            t = min(t, 1.0f);

            // Smooth movement
            t = t * t * (3.0f - 2.0f * t);
        }

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);

        for (int i = 0; i < 7; i++)
        {
            vector<GLfloat> currentShape;

            if (i == 6)
            {
                // First half: flip the parallelogram
                if (t < 0.5f)
                {
                    float flipT = t * 2.0f;

                    currentShape = interpolateShape(
                        start[6],
                        flippedBlue,
                        flipT);
                }
                // Second half: move it into the fish
                else
                {
                    float moveT = (t - 0.5f) * 2.0f;

                    currentShape = interpolateShape(
                        flippedBlue,
                        finish[6],
                        moveT);
                }
            }
            else
            {
                currentShape = interpolateShape(
                    start[i],
                    finish[i],
                    t);
            }

            // Update VBO
            glBindBuffer(GL_ARRAY_BUFFER, VBOs[i]);

            glBufferSubData(
                GL_ARRAY_BUFFER,
                0,
                currentShape.size() * sizeof(GLfloat),
                currentShape.data());

            // Draw piece   
            glBindVertexArray(VAOs[i]);

            glDrawArrays(
                GL_TRIANGLES,
                0,
                (GLsizei)(currentShape.size() / 6));
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

   
    // CLEAN UP


    glDeleteVertexArrays(7, VAOs);
    glDeleteBuffers(7, VBOs);
    glDeleteProgram(shaderProgram);

    glfwTerminate();

    return 0;
}
