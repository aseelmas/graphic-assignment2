




#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <Debugger.h>
#include <VertexBuffer.h>
#include <VertexBufferLayout.h>
#include <IndexBuffer.h>
#include <VertexArray.h>
#include <Shader.h>
#include <Texture.h>
#include <Camera.h>
#include "RayTracer.h"

#include <iostream>
#include <vector>
#include <stb/stb_image_write.h>

void renderScene(const std::string& scenePath,const std::string& outputImage){
    Scene scene;
    if (!loadSceneFromFile(scenePath.c_str(), scene)) {
        std::cout << "Failed to load scene: " << scenePath << "\n";
        return;
    }

    const int WIDTH  = 800;
    const int HEIGHT = 800;

    std::vector<glm::vec3> framebuffer(WIDTH * HEIGHT, glm::vec3(0.0f));

    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            Ray ray = generateRayPhase2(scene, i, j, WIDTH, HEIGHT);
            int idx = j * WIDTH + i;
            framebuffer[idx] = traceRay(ray, scene, 0);
        }
    }

    std::vector<unsigned char> img(WIDTH * HEIGHT * 3);
    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            glm::vec3 c = glm::clamp(framebuffer[j * WIDTH + i], 0.0f, 1.0f);
            int idx = 3 * (j * WIDTH + i);
            img[idx + 0] = (unsigned char)(c.r * 255.0f);
            img[idx + 1] = (unsigned char)(c.g * 255.0f);
            img[idx + 2] = (unsigned char)(c.b * 255.0f);
        }
    }

    stbi_write_png(outputImage.c_str(), WIDTH, HEIGHT, 3, img.data(), WIDTH * 3);
    std::cout << "Saved: " << outputImage << "\n";
}


int main()
{
    renderScene("C:/Users/Aseel/Desktop/graphic-assignment2/src/scene1.txt",  "scene1.png");
    renderScene("C:/Users/Aseel/Desktop/graphic-assignment2/src/scene2.txt",  "scene2.png");
    renderScene("C:/Users/Aseel/Desktop/graphic-assignment2/src/scene3.txt",  "scene3.png");
    renderScene("C:/Users/Aseel/Desktop/graphic-assignment2/src/scene4.txt",  "scene4.png");
    renderScene("C:/Users/Aseel/Desktop/graphic-assignment2/src/scene5.txt",  "scene5.png");
    renderScene("C:/Users/Aseel/Desktop/graphic-assignment2/src/scene6.txt",  "scene6.png");
    renderScene("C:/Users/Aseel/Desktop/graphic-assignment2/src/scene21.txt", "scene21.png");
    renderScene("C:/Users/Aseel/Desktop/graphic-assignment2/src/scene41.txt", "scene41.png");
    renderScene("C:/Users/Aseel/Desktop/graphic-assignment2/src/scene51.txt", "scene51.png");

    return 0;
}



// int main(int argc, char* argv[])
// {
//     Scene scene;
//     scene.ambientLight = glm::vec3(0.0f);
    
//     if (!loadSceneFromFile("C:/Users/Aseel/Desktop/graphic-assignment2/src/scene1.txt", scene)) {
//         return -1;
//     }

//     const int IMAGE_WIDTH  = 800;
//     const int IMAGE_HEIGHT = 800;

//     // std::cout << "Scene loaded!" << std::endl;
//     // std::cout << "Ambient light: "
//     //           << scene.ambientLight.r << " "
//     //           << scene.ambientLight.g << " "
//     //           << scene.ambientLight.b << std::endl;
//     // std::cout << "Objects count: " << scene.objects.size() << std::endl;
//     // std::cout << "Lights count: " << scene.lights.size() << std::endl;

//     // //check step2
//     // std::cout << "Eye: " << scene.eye.x << " " << scene.eye.y << " " << scene.eye.z << "\n";
//     // std::cout << "Objects: " << scene.objects.size() << "\n";
//     // std::cout << "Lights: " << scene.lights.size() << "\n";
//     // for (int i = 0; i < scene.objects.size(); i++) {
//     //     std::cout << "Obj " << i << " type=" << scene.objects[i].type     
//     //     << " behavior=" << scene.objects[i].behavior << "\n";
//     // }

//     // //check step3
//     // int ci = IMAGE_WIDTH / 2;
//     // int cj = IMAGE_HEIGHT / 2;

//     // Ray centerRay = generateRayPhase1(scene, ci, cj, IMAGE_WIDTH, IMAGE_HEIGHT);

//     // std::cout << "\nCenter ray direction:\n";
//     // std::cout << centerRay.direction.x << " "
//     //           << centerRay.direction.y << " "
//     //           << centerRay.direction.z << "\n";

//     // // ---------- Test 2: Top-left pixel ----------
//     // Ray tlRay = generateRayPhase1(scene, 0, 0, IMAGE_WIDTH, IMAGE_HEIGHT);

//     // std::cout << "\nTop-left ray direction:\n";
//     // std::cout << tlRay.direction.x << " "
//     //           << tlRay.direction.y << " "
//     //           << tlRay.direction.z << "\n";

//     // // ---------- Test 3: Bottom-right pixel ----------
//     // Ray brRay = generateRayPhase1(scene, IMAGE_WIDTH - 1, IMAGE_HEIGHT - 1, IMAGE_WIDTH, IMAGE_HEIGHT);

//     // std::cout << "\nBottom-right ray direction:\n";
//     // std::cout << brRay.direction.x << " "
//     //           << brRay.direction.y << " "
//     //           << brRay.direction.z << "\n";

//     // // ---------- Test 4: normalization ----------
//     // float len = glm::length(centerRay.direction);
//     // std::cout << "\nCenter ray length: " << len << "\n";



//     // std::vector<glm::vec3> framebuffer(
//     //     IMAGE_WIDTH * IMAGE_HEIGHT,
//     //     glm::vec3(0.0f)   // background = black
//     // );


//     // // =======================
//     // // DOUBLE FOR LOOP (RAYS)
//     // // =======================
//     // for (int j = 0; j < IMAGE_HEIGHT; j++) {
//     //     for (int i = 0; i < IMAGE_WIDTH; i++) {
//     //         // Step 3: Phase 1 camera ray
//     //         Ray ray = generateRayPhase1(scene, i, j, IMAGE_WIDTH, IMAGE_HEIGHT);

//     //         int idx = j * IMAGE_WIDTH + i;

//     //         // Step 4+5+6+7+8 (depending on object): full shading via traceRay
//     //         framebuffer[idx] = traceRay(ray, scene, 0);
//     //     }
//     // }


//     // std::vector<unsigned char> img(IMAGE_WIDTH * IMAGE_HEIGHT * 3);

//     // for (int j = 0; j < IMAGE_HEIGHT; j++) {
//     //     for (int i = 0; i < IMAGE_WIDTH; i++) {
//     //         glm::vec3 c = framebuffer[j * IMAGE_WIDTH + i];
//     //         int idx = 3 * ((IMAGE_HEIGHT - 1 - j) * IMAGE_WIDTH + i); // flip Y for PNG
            
//     //         img[idx + 0] = (unsigned char)(glm::clamp(c.r, 0.0f, 1.0f) * 255.0f);
//     //         img[idx + 1] = (unsigned char)(glm::clamp(c.g, 0.0f, 1.0f) * 255.0f);
//     //         img[idx + 2] = (unsigned char)(glm::clamp(c.b, 0.0f, 1.0f) * 255.0f);
//     //     }
//     // }


//     // stbi_write_png("final.png", IMAGE_WIDTH, IMAGE_HEIGHT, 3, img.data(), IMAGE_WIDTH * 3);
//     // std::cout << "Saved: final.png\n";



//     GLFWwindow* window;

//     /* Initialize the library */
//     if (!glfwInit())
//     {
//         return -1;
//     }
    
//     /* Set OpenGL to Version 3.3.0 */
//     glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
//     glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
//     glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

//     /* Create a windowed mode window and its OpenGL context */
//     window = glfwCreateWindow(width, height, "OpenGL", NULL, NULL);
//     if (!window)
//     {
//         glfwTerminate();
//         return -1;
//     }

//     /* Make the window's context current */
//     glfwMakeContextCurrent(window);

//     /* Load GLAD so it configures OpenGL */
//     gladLoadGL();

//     /* Control frame rate */
//     glfwSwapInterval(1);

//     /* Print OpenGL version after completing initialization */
//     std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;

//     /* Set scope so that on widow close the destructors will be called automatically */
//     {
//         /* Blend to fix images with transperancy */
//         GLCall(glEnable(GL_BLEND));
//         GLCall(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

//         /* Generate VAO, VBO, EBO and bind them */
//         VertexArray va;
//         VertexBuffer vb(vertices, sizeof(vertices));
//         IndexBuffer ib(indices, sizeof(indices));

//         VertexBufferLayout layout;
//         layout.Push<float>(3);  // positions
//         layout.Push<float>(3);  // colors
//         layout.Push<float>(2);  // texCoords
//         va.AddBuffer(vb, layout);

//         /* Create texture */
//         Texture texture("res/textures/white.png");
//         texture.Bind();
         
//         /* Create shaders */
//         Shader shader("bin/res/shaders/basic.shader");
//         shader.Bind();

//         /* Unbind all to prevent accidentally modifying them */
//         va.Unbind();
//         vb.Unbind();
//         ib.Unbind();
//         shader.Unbind();

//         /* Enables the Depth Buffer */
//     	GLCall(glEnable(GL_DEPTH_TEST));

//         /* Create camera */
//         Camera camera(width, height);
//         camera.SetOrthographic(near, far);
//         camera.EnableInputs(window);

//         /* Loop until the user closes the window */
//         while (!glfwWindowShouldClose(window))
//         {
//             /* Set white background color */
//             GLCall(glClearColor(0.0f, 0.0f, 0.0f, 1.0f));

//             /* Render here */
//             GLCall(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

//             /* Initialize uniform color */
//             glm::vec4 color = glm::vec4(1.0, 1.0f, 1.0f, 1.0f);

//              /* Initialize the model Translate, Rotate and Scale matrices */
//             glm::mat4 trans = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -1.0f));
//             glm::mat4 rot = glm::rotate(glm::mat4(1.0f), 0.0f, glm::vec3(1.0f));
//             glm::mat4 scl = glm::scale(glm::mat4(1.0f), glm::vec3(1.0f));

//             /* Initialize the MVP matrices */ 
//             glm::mat4 model = trans * rot * scl;
//             glm::mat4 view = camera.GetViewMatrix();
//             glm::mat4 proj = camera.GetProjectionMatrix();
//             glm::mat4 mvp = proj * view * model;

//             /* Update shaders paramters and draw to the screen */
//             shader.Bind();
//             shader.SetUniform4f("u_Color", color);
//             shader.SetUniformMat4f("u_MVP", mvp);
//             shader.SetUniform1i("u_Texture", 0);
//             va.Bind();
//             ib.Bind();
//             GLCall(glDrawElements(GL_TRIANGLES, ib.GetCount(), GL_UNSIGNED_INT, nullptr));

//             /* Swap front and back buffers */
//             glfwSwapBuffers(window);

//             /* Poll for and process events */
//             glfwPollEvents();
//         }
//     }

//     glfwTerminate();
//     return 0;
// }