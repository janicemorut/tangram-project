
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

#define GLEW_STATIC
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "shader.h"

using namespace std;

const float PI = 3.14159265359f;
const float DEPTH = 0.12f;

float cameraX = 0.0f;
float cameraY = 0.0f;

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

// ADD A 3D VERTEX

void add3DVertex(vector<GLfloat>& data,
    GLfloat x, GLfloat y, GLfloat z,
    GLfloat r, GLfloat g, GLfloat b)
{
    data.push_back(x);
    data.push_back(y);
    data.push_back(z);
    data.push_back(r);
    data.push_back(g);
    data.push_back(b);
}

// EXTRUDE 2D TRIANGLES INTO 3D SOLID PIECES

vector<GLfloat> extrudeShape(
    const vector<GLfloat>& shape)
{
    vector<GLfloat> output;

    for (size_t i = 0; i < shape.size(); i += 18)
    {
        GLfloat x[3], y[3];

        GLfloat r = shape[i + 3];
        GLfloat g = shape[i + 4];
        GLfloat b = shape[i + 5];

        for (int j = 0; j < 3; j++)
        {
            x[j] = shape[i + j * 6];
            y[j] = shape[i + j * 6 + 1];
        }

        // FRONT FACE

        add3DVertex(output, x[0], y[0], DEPTH, r, g, b);
        add3DVertex(output, x[1], y[1], DEPTH, r, g, b);
        add3DVertex(output, x[2], y[2], DEPTH, r, g, b);

        // BACK FACE

        add3DVertex(output, x[2], y[2], -DEPTH, r, g, b);
        add3DVertex(output, x[1], y[1], -DEPTH, r, g, b);
        add3DVertex(output, x[0], y[0], -DEPTH, r, g, b);

        // SIDE FACES

        for (int j = 0; j < 3; j++)
        {
            int next = (j + 1) % 3;

            add3DVertex(output,
                x[j], y[j], DEPTH, r, g, b);

            add3DVertex(output,
                x[j], y[j], -DEPTH, r, g, b);

            add3DVertex(output,
                x[next], y[next], -DEPTH, r, g, b);

            add3DVertex(output,
                x[j], y[j], DEPTH, r, g, b);

            add3DVertex(output,
                x[next], y[next], -DEPTH, r, g, b);

            add3DVertex(output,
                x[next], y[next], DEPTH, r, g, b);
        }
    }

    return output;
}

// MATRIX FUNCTIONS

void identity(float m[16])
{
    for (int i = 0; i < 16; i++)
        m[i] = 0.0f;

    m[0] = 1.0f;
    m[5] = 1.0f;
    m[10] = 1.0f;
    m[15] = 1.0f;
}

void multiply(float result[16],
    const float a[16],
    const float b[16])
{
    float temp[16];

    for (int col = 0; col < 4; col++)
    {
        for (int row = 0; row < 4; row++)
        {
            temp[col * 4 + row] = 0.0f;

            for (int k = 0; k < 4; k++)
            {
                temp[col * 4 + row] +=
                    a[k * 4 + row] * b[col * 4 + k];
            }
        }
    }

    for (int i = 0; i < 16; i++)
        result[i] = temp[i];
}

void perspective(float m[16],
    float fov, float aspect,
    float nearPlane, float farPlane)
{
    for (int i = 0; i < 16; i++)
        m[i] = 0.0f;

    float f = 1.0f / tanf(fov / 2.0f);

    m[0] = f / aspect;
    m[5] = f;
    m[10] = (farPlane + nearPlane) /
        (nearPlane - farPlane);
    m[11] = -1.0f;
    m[14] = (2.0f * farPlane * nearPlane) /
        (nearPlane - farPlane);
}

void rotationX(float m[16], float angle)
{
    identity(m);

    float c = cosf(angle);
    float s = sinf(angle);

    m[5] = c;
    m[6] = s;
    m[9] = -s;
    m[10] = c;
}

void rotationY(float m[16], float angle)
{
    identity(m);

    float c = cosf(angle);
    float s = sinf(angle);

    m[0] = c;
    m[2] = -s;
    m[8] = s;
    m[10] = c;
}

void translation(float m[16],
    float x, float y, float z)
{
    identity(m);

    m[12] = x;
    m[13] = y;
    m[14] = z;
}

// MAIN PROGRAM

int main()
{
    // INITIALISE GLFW

    if (!glfwInit())
    {
        cout << "Failed to initialise GLFW" << endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE);

    // CREATE WINDOW

    GLFWwindow* window = glfwCreateWindow(
        800, 800,
        "3D Tangram Square to Fish",
        NULL, NULL);

    if (!window)
    {
        cout << "Failed to create GLFW window" << endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // INITIALISE GLEW

    if (glewInit() != GLEW_OK)
    {
        cout << "Failed to initialise GLEW" << endl;
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, 800, 800);

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    // LOAD 3D SHADERS

    GLuint shaderProgram =
        initShader("vert2.glsl", "frag2.glsl");

    if (shaderProgram == 0)
    {
        cout << "Failed to load 3D shaders" << endl;
        glfwTerminate();
        return -1;
    }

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

        // Each input triangle creates 144 output floats.
        // Each input triangle contains 18 floats.

        GLsizeiptr capacity =
            (GLsizeiptr)(start[i].size() * 8 *
                sizeof(GLfloat));

        glBufferData(
            GL_ARRAY_BUFFER,
            capacity,
            NULL,
            GL_DYNAMIC_DRAW);

        // POSITION ATTRIBUTE

        glVertexAttribPointer(
            0, 3, GL_FLOAT, GL_FALSE,
            6 * sizeof(GLfloat), (void*)0);

        glEnableVertexAttribArray(0);

        // COLOUR ATTRIBUTE

        glVertexAttribPointer(
            1, 3, GL_FLOAT, GL_FALSE,
            6 * sizeof(GLfloat),
            (void*)(3 * sizeof(GLfloat)));

        glEnableVertexAttribArray(1);
    }

    glBindVertexArray(0);

    // PARALLELOGRAM FLIP

    vector<GLfloat> flippedBlue =
        flipParallelogram(start[6]);

    // CAMERA UNIFORM

    GLint mvpLocation =
        glGetUniformLocation(shaderProgram, "mvp");

    if (mvpLocation == -1)
    {
        cout << "Could not find mvp uniform" << endl;
        glfwTerminate();
        return -1;
    }

    // ANIMATION SETTINGS

    const float holdTime = 2.0f;
    const float animationDuration = 5.0f;

    double startTime = glfwGetTime();
    double previousTime = startTime;

    // RENDERING LOOP

    while (!glfwWindowShouldClose(window))
    {
        double currentTime = glfwGetTime();

        float deltaTime =
            (float)(currentTime - previousTime);

        previousTime = currentTime;

        // CAMERA ROTATION CONTROLS

        float cameraSpeed = 1.5f * deltaTime;

        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
            cameraY -= cameraSpeed;

        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
            cameraY += cameraSpeed;

        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
            cameraX -= cameraSpeed;

        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
            cameraX += cameraSpeed;

        cameraX = max(-1.2f, min(1.2f, cameraX));

        double elapsedTime = currentTime - startTime;

        // CLEAR SCREEN

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);

        // CREATE CAMERA MATRICES

        float projection[16];
        float view[16];
        float rotX[16];
        float rotY[16];
        float rotation[16];
        float mvp[16];
        float temp[16];

        perspective(
            projection,
            45.0f * PI / 180.0f,
            1.0f,
            0.1f,
            100.0f);

        translation(view, 0.0f, 0.0f, -3.0f);

        rotationX(rotX, cameraX);
        rotationY(rotY, cameraY);

        multiply(rotation, rotY, rotX);

        multiply(temp, view, rotation);
        multiply(mvp, projection, temp);

        glUniformMatrix4fv(
            mvpLocation,
            1,
            GL_FALSE,
            mvp);

        // ANIMATION TIMING

        float t = 0.0f;

        if (elapsedTime > holdTime)
        {
            t = (float)(
                (elapsedTime - holdTime) /
                animationDuration);

            t = min(t, 1.0f);

            // SMOOTH MOVEMENT

            t = t * t * (3.0f - 2.0f * t);
        }

        // DRAW ALL SEVEN PIECES

        for (int i = 0; i < 7; i++)
        {
            vector<GLfloat> currentShape;

            if (i == 6)
            {
                // FIRST HALF: FLIP PARALLELOGRAM

                if (t < 0.5f)
                {
                    float flipT = t * 2.0f;

                    currentShape = interpolateShape(
                        start[6],
                        flippedBlue,
                        flipT);
                }

                // SECOND HALF: MOVE INTO FISH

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

            // CONVERT CURRENT SHAPE TO 3D

            vector<GLfloat> threeDShape =
                extrudeShape(currentShape);

            // UPDATE VBO

            glBindBuffer(GL_ARRAY_BUFFER, VBOs[i]);

            glBufferSubData(
                GL_ARRAY_BUFFER,
                0,
                threeDShape.size() * sizeof(GLfloat),
                threeDShape.data());

            // DRAW PIECE

            glBindVertexArray(VAOs[i]);

            glDrawArrays(
                GL_TRIANGLES,
                0,
                (GLsizei)(threeDShape.size() / 6));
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
