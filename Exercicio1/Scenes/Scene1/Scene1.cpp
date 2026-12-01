#include "Scene1.h"
#include "ThirdParty/GLAUX/glaux.h"
#include <cmath>
#include <numbers>
#include <glm/gtc/type_ptr.hpp>

namespace
{
void Esfera() { auxSolidSphere(1.0); }
void Caixa() { auxSolidBox(1.0, 1.0, 1.0); }

void Tampa(float altura)
{
    glPushMatrix();
    glTranslatef(0.0f, altura, 0.0f);
    glScalef(1.0f, 0.015f, 1.0f);
    Esfera();
    glPopMatrix();
}

void Cilindro()
{
    // O cilindro de altura 2 da GLAUX vai de -1 a +1 no eixo Y.
    glPushMatrix();
    glScalef(1.0f, 0.5f, 1.0f);
    auxSolidCylinder(1.0, 2.0);
    glPopMatrix();
    Tampa(-0.5f);
    Tampa(0.5f);
}

void Cone()
{
    // O cone da GLAUX nasce no eixo Z. Centraliza e orienta para cima.
    glPushMatrix();
    glTranslatef(0.0f, -0.5f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    auxSolidCone(1.0, 1.0);
    glPopMatrix();
    Tampa(-0.5f);
}

void DrawPrimitive(void (*desenhar)(), const glm::mat4& model, const glm::vec3& color)
{
    glPushMatrix();
    glMultMatrixf(glm::value_ptr(model));
    glColor3f(color.r, color.g, color.b);
    desenhar();
    glPopMatrix();
}
}

Scene1::Scene1()
{
    pCamera = new CCamera();
    ResetCamera();
    pTimer = new CTimer();
    pTimer->Init();
    pText = new CText();
    pText->InitTextManager();
    pShader = new CShader();
    pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");
}

Scene1::~Scene1()
{
    delete pCamera;
    delete pShader;
    delete pTimer;
    delete pText;

}

// Os dois vetores fornecem exatamente posicao (x,y,z) e escala (x,y,z).
void Scene1::DesenharArvore(const glm::vec3& posicao, const glm::vec3& escala)
{
    glm::mat4 model = glm::translate(glm::mat4(1.0f), posicao);
    model = glm::scale(model, escala);
    glm::mat4 tronco = glm::translate(model, glm::vec3(0, 0.9f, 0));
    tronco = glm::scale(tronco, glm::vec3(0.23f, 1.8f, 0.23f));
    DrawPrimitive(Cilindro, tronco, glm::vec3(0.65f, 0.28f, 0.06f));
    for (int i = 0; i < 3; i++)
    {
        float raio = 1.5f - i * 0.28f;
        glm::mat4 copa = glm::translate(model, glm::vec3(0, 2.0f + i * 0.9f, 0));
        copa = glm::scale(copa, glm::vec3(raio, 2.4f, raio));
        DrawPrimitive(Cone, copa, glm::vec3(0.02f, 0.50f + i * 0.12f, 0.025f));
    }
}

void Scene1::DesenharBoneco(float angulo)
{
    // Todas as partes usam a mesma matriz-pai. O pivo fica no centro da bola inferior.
    glm::mat4 pai = glm::translate(glm::mat4(1.0f), glm::vec3(1.0f, 1.0f, 1.5f));
    pai = glm::rotate(pai, glm::radians(angulo), glm::vec3(0, 0, 1));
    auto parte = [&](void (*prim)(), glm::vec3 pos, glm::vec3 escala, glm::vec3 cor)
    {
        glm::mat4 model = glm::scale(glm::translate(pai, pos), escala);
        DrawPrimitive(prim, model, cor);
    };
    parte(Esfera, {0,0,0}, {1,1,1}, {0.94f,0.96f,1.0f});
    parte(Esfera, {0,1.35f,0}, {0.72f,0.72f,0.72f}, {0.94f,0.96f,1.0f});
    parte(Esfera, {0,2.38f,0}, {0.52f,0.52f,0.52f}, {0.98f,0.98f,1.0f});
    parte(Esfera, {-0.19f,2.50f,0.46f}, {0.08f,0.08f,0.08f}, {0.01f,0.01f,0.01f});
    parte(Esfera, {0.19f,2.50f,0.46f}, {0.08f,0.08f,0.08f}, {0.01f,0.01f,0.01f});
    parte(Esfera, {0,1.60f,0.67f}, {0.10f,0.10f,0.10f}, {1,0.02f,0.02f});
    parte(Esfera, {0,1.22f,0.71f}, {0.10f,0.10f,0.10f}, {1,0.02f,0.02f});
    parte(Cilindro, {0,2.89f,0}, {0.70f,0.10f,0.70f}, {0.05f,0.08f,0.85f});
    parte(Cilindro, {0,3.16f,0}, {0.42f,0.50f,0.42f}, {0.05f,0.08f,0.85f});
    glm::mat4 nariz = glm::translate(pai, glm::vec3(0,2.35f,0.65f));
    nariz = glm::rotate(nariz, glm::radians(90.0f), glm::vec3(1,0,0));
    nariz = glm::scale(nariz, glm::vec3(0.12f,0.42f,0.12f));
    DrawPrimitive(Cone, nariz, glm::vec3(1.0f,0.36f,0.02f));
}

void Scene1::DrawScene(float deltaTime)
{
    tempo = std::fmod(tempo + deltaTime, 4.0f);
    BeginScene();
    const auto chao = glm::translate(glm::mat4(1.0f), glm::vec3(0, -0.05f, 0));
    DrawPrimitive(Caixa, glm::scale(chao, glm::vec3(32, 0.1f, 26)), glm::vec3(0.96f, 0.96f, 1));
    DesenharArvore({-5,0,3}, {1.1f,1.1f,1.1f});
    DesenharArvore({-6,0,-3}, {1.4f,1.4f,1.4f});
    DesenharArvore({-2,0,-5}, {1.3f,1.3f,1.3f});
    DesenharArvore({3,0,-6}, {1.5f,1.5f,1.5f});
    DesenharArvore({7,0,-2}, {1.3f,1.3f,1.3f});
    // Pequenas esferas representam os flocos presentes na imagem do enunciado.
    for (int i = 0; i < 36; i++)
    {
        glm::vec3 pos(-9.0f + (i * 37 % 180) / 10.0f,
                      0.8f + (i * 19 % 70) / 10.0f,
                     -8.0f + (i * 29 % 150) / 10.0f);
        glm::mat4 floco = glm::scale(glm::translate(glm::mat4(1), pos), glm::vec3(0.035f));
        DrawPrimitive(Esfera, floco, glm::vec3(1));
    }
    // Variacao total de 45 graus: de -22,5 a +22,5; periodo de quatro segundos.
    float angulo = 22.5f * std::sin(tempo * 2.0f * std::numbers::pi_v<float> / 4.0f);
    DesenharBoneco(angulo);
    glDisable(GL_LIGHTING);
    glDisable(GL_COLOR_MATERIAL);
    glDisable(GL_NORMALIZE);
    DrawInformation(std::format("Arvores com posicao e escala | Balanco: {0:.1f} graus (-22.5 a +22.5)", angulo));
}

void Scene1::ResetCamera()
{
    *pCamera = CCamera(glm::vec3(0.0f, 6.5f, 20.0f), glm::vec3(0, 1, 0), -90.0f, -12.0f);
}

void Scene1::BeginScene()
{
    pTimer->Update();
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glUseProgram(0);
    int width, height;
    glfwGetFramebufferSize(glfwGetCurrentContext(), &width, &height);
    float aspect = height > 0 ? (float)width / height : ASPECT_RATIO;
    const auto projection = glm::perspective(glm::radians(pCamera->Zoom), aspect, Z_NEAR, Z_FAR);
    const auto view = pCamera->GetViewMatrix();
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(projection));
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(view));

    constexpr GLfloat luzAmbiente[] = {0.5f, 0.5f, 0.5f, 1.0f};
    constexpr GLfloat luzDifusa[] = {0.5f, 0.5f, 0.5f, 1.0f};
    constexpr GLfloat direcaoLuz[] = {-0.4f, 0.9f, 0.6f, 0.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, luzAmbiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luzDifusa);
    glLightfv(GL_LIGHT0, GL_POSITION, direcaoLuz);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_COLOR_MATERIAL);
}

void Scene1::DrawInformation(const std::string& information)
{
    GLint polygonMode[2];
    glGetIntegerv(GL_POLYGON_MODE, polygonMode);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_DEPTH_TEST);
    pShader->Use("Text2D");
    pShader->SetMat4("projection", glm::ortho(0.0f, (float)SCR_WIDTH, 0.0f, (float)SCR_HEIGHT));
    pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);
    pText->RenderText("TDE1 - Exercicio 1", 15.0f, 690.0f, 0.45f);
    pText->RenderText(information, 15.0f, 663.0f, 0.32f);
    glEnable(GL_SCISSOR_TEST);
    int framebufferWidth, framebufferHeight;
    glfwGetFramebufferSize(glfwGetCurrentContext(), &framebufferWidth, &framebufferHeight);
    glScissor(0, 0, framebufferWidth, framebufferHeight * 42 / SCR_HEIGHT);
    glClearColor(0.04f, 0.04f, 0.04f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glDisable(GL_SCISSOR_TEST);
    pText->RenderText("WASD: mover | Q/E: descer/subir | Mouse: olhar | Scroll: zoom | R: reiniciar | Esc: sair", 15.0f, 15.0f, 0.3f);
    glEnable(GL_DEPTH_TEST);
    glPolygonMode(GL_FRONT_AND_BACK, polygonMode[0]);
}

void Scene1::ProcessSceneInput(GLFWwindow* window, float deltaTime)
{
    InputManager& input = InputManager::GetInstance();
    if (input.IsKeyPressed(GLFW_KEY_W)) pCamera->ProcessKeyboard(FORWARD, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_S)) pCamera->ProcessKeyboard(BACKWARD, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_A)) pCamera->ProcessKeyboard(LEFT, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_D)) pCamera->ProcessKeyboard(RIGHT, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_E)) pCamera->ProcessKeyboard(UP, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_Q)) pCamera->ProcessKeyboard(DOWN, deltaTime);
    pCamera->MovementSpeed = input.IsKeyPressed(GLFW_KEY_LEFT_SHIFT) ? SPEED_MULTIPLIER : SPEED;
    glm::vec2 mouseDelta = input.GetMouseDelta();
    pCamera->ProcessMouseMovement(mouseDelta.x, mouseDelta.y);
    pCamera->ProcessMouseScroll(input.GetScrollOffset());
    if (input.IsKeyJustPressed(GLFW_KEY_R))
    {
        ResetCamera();
        tempo = 0.0f;
    }

}
