#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

// =====================================================
// SHADERS
// =====================================================

const char* vertexShaderSource = R"(
#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 vColor;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    vColor = aColor;
}



)";

const char* fragmentShaderSource = R"(
#version 330 core
in vec3 vColor;
out vec4 FragColor;

void main()
{
    FragColor = vec4(vColor, 1.0);
}


)";

unsigned int compile(unsigned int type, const char* src)
{
    unsigned int s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    return s;
}

unsigned int createProgram()
{
    unsigned int vs = compile(GL_VERTEX_SHADER, vertexShaderSource);
    unsigned int fs = compile(GL_FRAGMENT_SHADER, fragmentShaderSource);

    unsigned int p = glCreateProgram();
    glAttachShader(p, vs);
    glAttachShader(p, fs);
    glLinkProgram(p);

    glDeleteShader(vs);
    glDeleteShader(fs);
    return p;
}

void drawCube(
    unsigned int shader,
    unsigned int VAO,
    float* model,
    float* view,
    float* projection
)
{
    glUseProgram(shader);
    glBindVertexArray(VAO);

    glUniformMatrix4fv(
        glGetUniformLocation(shader, "model"),
        1, GL_FALSE, model
    );

    glUniformMatrix4fv(
        glGetUniformLocation(shader, "view"),
        1, GL_FALSE, view
    );

    glUniformMatrix4fv(
        glGetUniformLocation(shader, "projection"),
        1, GL_FALSE, projection
    );

    glDrawArrays(GL_TRIANGLES, 0, 36);
}

// =====================================================
// MAIN
// =====================================================

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window =
        glfwCreateWindow(800, 600, "Cubos Adolfo Carranza", nullptr, nullptr);
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    return -1;

    glEnable(GL_DEPTH_TEST);

    // =================================================
    // CUBO (36 vértices)
    // =================================================

    float cube[] = {
        // Cara frontal (verde claro)
        -0.5f,-0.5f, 0.5f,  0.2f,0.9f,0.3f,
         0.5f,-0.5f, 0.5f,  0.2f,0.9f,0.3f,
         0.5f, 0.5f, 0.5f,  0.2f,0.9f,0.3f,
         0.5f, 0.5f, 0.5f,  0.2f,0.9f,0.3f,
        -0.5f, 0.5f, 0.5f,  0.2f,0.9f,0.3f,
        -0.5f,-0.5f, 0.5f,  0.2f,0.9f,0.3f,

        // Cara trasera (verde más oscuro)
        -0.5f,-0.5f,-0.5f,  0.1f,0.6f,0.2f,
        -0.5f, 0.5f,-0.5f,  0.1f,0.6f,0.2f,
         0.5f, 0.5f,-0.5f,  0.1f,0.6f,0.2f,
         0.5f, 0.5f,-0.5f,  0.1f,0.6f,0.2f,
         0.5f,-0.5f,-0.5f,  0.1f,0.6f,0.2f,
        -0.5f,-0.5f,-0.5f,  0.1f,0.6f,0.2f,

        // Cara izquierda
        -0.5f, 0.5f, 0.5f,  0.15f,0.75f,0.25f,
        -0.5f, 0.5f,-0.5f,  0.15f,0.75f,0.25f,
        -0.5f,-0.5f,-0.5f,  0.15f,0.75f,0.25f,
        -0.5f,-0.5f,-0.5f,  0.15f,0.75f,0.25f,
        -0.5f,-0.5f, 0.5f,  0.15f,0.75f,0.25f,
        -0.5f, 0.5f, 0.5f,  0.15f,0.75f,0.25f,

        // Cara derecha
         0.5f, 0.5f, 0.5f,  0.25f,0.85f,0.35f,
         0.5f,-0.5f, 0.5f,  0.25f,0.85f,0.35f,
         0.5f,-0.5f,-0.5f,  0.25f,0.85f,0.35f,
         0.5f,-0.5f,-0.5f,  0.25f,0.85f,0.35f,
         0.5f, 0.5f,-0.5f,  0.25f,0.85f,0.35f,
         0.5f, 0.5f, 0.5f,  0.25f,0.85f,0.35f,

         // Cara superior
         -0.5f, 0.5f,-0.5f,  0.3f,0.95f,0.4f,
         -0.5f, 0.5f, 0.5f,  0.3f,0.95f,0.4f,
          0.5f, 0.5f, 0.5f,  0.3f,0.95f,0.4f,
          0.5f, 0.5f, 0.5f,  0.3f,0.95f,0.4f,
          0.5f, 0.5f,-0.5f,  0.3f,0.95f,0.4f,
         -0.5f, 0.5f,-0.5f,  0.3f,0.95f,0.4f,

         // Cara inferior
         -0.5f,-0.5f,-0.5f,  0.1f,0.5f,0.2f,
          0.5f,-0.5f,-0.5f,  0.1f,0.5f,0.2f,
          0.5f,-0.5f, 0.5f,  0.1f,0.5f,0.2f,
          0.5f,-0.5f, 0.5f,  0.1f,0.5f,0.2f,
         -0.5f,-0.5f, 0.5f,  0.1f,0.5f,0.2f,
         -0.5f,-0.5f,-0.5f,  0.1f,0.5f,0.2f,
    };




    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cube), cube, GL_STATIC_DRAW);

    // Posición
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Color
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
        (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);


    unsigned int shader = createProgram();

    // =================================================
    // LOOP
    // =================================================

    float view[16] = {
    1, 0, 0, 0,
    0, 1, 0, 0,
    0, 0, 1, 0,
    0, 0,-3, 1
    };

    float fov = 45.0f;
    float aspect = 800.0f / 600.0f;
    float near = 0.1f;
    float far = 100.0f;

    float f = 1.0f / tanf(fov * 0.5f * 3.14159f / 180.0f);

    float projection[16] = {
        f / aspect, 0, 0,  0,
        0, f, 0,  0,
        0, 0, (far + near) / (near - far), -1,
        0, 0, (2 * far * near) / (near - far), 0
    };

    float angleY = 0.6f;  // giro lateral
    float angleX = 0.4f;  // giro hacia arriba

    float cy = cos(angleY);
    float sy = sin(angleY);
    float cx = cos(angleX);
    float sx = sin(angleX);

    // Rotación + traslación (column-major)
    float model[16] = {
        cy,        sy * sx,   sy * cx,   0,
        0,         cx,     -sx,      0,
       -sy,        cy * sx,   cy * cx,   0,
        0.7f,      0.3f,    0.0f,    1
    };





    while (!glfwWindowShouldClose(window))
    {
        glfwSwapInterval(1); // activa VSync

       
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        float angleY = 0.6f;
        float angleX = 0.4f;

        float cy = cos(angleY);
        float sy = sin(angleY);
        float cx = cos(angleX);
        float sx = sin(angleX);

        float scaleCenter = 0.6f;

        float modelCentral[16] = {
            scaleCenter * cy,        scaleCenter * sy * sx,   scaleCenter * sy * cx,   0,
            0,                       scaleCenter * cx,       -scaleCenter * sx,        0,
           -scaleCenter * sy,        scaleCenter * cy * sx,   scaleCenter * cy * cx,    0,
            0.0f,                    0.15f,                   0.0f,                    1
        };



        // ===============================
// MATRIZ DEL CUBO IZQUIERDO
// ===============================

// Escala menor
        float scaleLeft = 0.35f;
        float translateLeftX = -0.8f;

        float angleXLeft = 0.35f;
        float cxLeft = cos(angleXLeft);
        float sxLeft = sin(angleXLeft);

        float modelLeft[16] = {
            scaleLeft, 0,                  0,                   0,
            0,         scaleLeft * cxLeft, -scaleLeft * sxLeft,  0,
            0,         scaleLeft * sxLeft,  scaleLeft * cxLeft,  0,
            translateLeftX, 0.1f,          0.0f,                 1
        };



        // ===============================
// MATRIZ DEL CUBO DERECHO
// ===============================

// Escala (igual que el izquierdo)
        float scaleRight = 0.35f;
        float translateRightX = 0.8f;

        float angleXRight = 0.35f;
        float cxRight = cos(angleXRight);
        float sxRight = sin(angleXRight);

        float modelRight[16] = {
            scaleRight, 0,                   0,                   0,
            0,          scaleRight * cxRight, -scaleRight * sxRight, 0,
            0,          scaleRight * sxRight,  scaleRight * cxRight, 0,
            translateRightX, 0.1f,           0.0f,                 1
        };



        // ===============================
// MATRIZ DEL CUBO ROTATORIO
// ===============================

// Tiempo para animación
        // ===============================
// MATRIZ DEL CUBO ROTATORIO
// ===============================

        float timeRot = glfwGetTime();

        // Velocidades angulares distintas
        float rotAx = timeRot * 0.9f;
        float rotAy = timeRot * 1.3f;
        float rotAz = timeRot * 0.7f;

        // Trigonometría (nombres únicos)
        float rotCx = cos(rotAx);
        float rotSx = sin(rotAx);

        float rotCy = cos(rotAy);
        float rotSy = sin(rotAy);

        float rotCz = cos(rotAz);
        float rotSz = sin(rotAz);

        // Escala intermedia
        float rotScale = 0.45f;

        // Traslaciones
        float rotTranslateY = 0.95f;
        float rotTranslateZ = -0.25f;

        // Rotación combinada Z * Y * X
        float modelRotating[16] = {
            rotScale * (rotCy * rotCz),
            rotScale * (rotCz * rotSx * rotSy - rotCx * rotSz),
            rotScale * (rotSx * rotSz + rotCx * rotCz * rotSy),
            0,

            rotScale * (rotCy * rotSz),
            rotScale * (rotCx * rotCz + rotSx * rotSy * rotSz),
            rotScale * (rotCx * rotSy * rotSz - rotCz * rotSx),
            0,

            rotScale * (-rotSy),
            rotScale * (rotCy * rotSx),
            rotScale * (rotCx * rotCy),
            0,

            0.0f,
            rotTranslateY,
            rotTranslateZ,
            1
        };
       

        drawCube(shader, VAO, modelCentral, view, projection);
        drawCube(shader, VAO, modelLeft, view, projection);
        drawCube(shader, VAO, modelRight, view, projection);
        drawCube(shader, VAO, modelRotating, view, projection);



       // glUniform3f(glGetUniformLocation(shader, "color"), 0.2f, 0.8f, 0.4f);
       // glDrawArrays(GL_TRIANGLES, 0, 36);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}


