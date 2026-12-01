#include "Scene3.h"

Scene3::Scene3()
{
    pCamera = new CCamera();
    ResetCamera();
    pTimer = new CTimer();
    pTimer->Init();
    pText = new CText();
    pText->InitTextManager();
    pShader = new CShader();
    pShader->LoadShader("Objects", "Scenes/Scene3/Objects.vert", "Scenes/Scene3/Objects.frag");
    pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");
    pTextures = new CTextures();

    // IDs em ordem de carregamento, conforme CTextures da base.
    pTextures->LoadTextureClamp(0, "Scenes/Scene3/Dados/CasaAtlas.jpg");
    pTextures->LoadTextureMipMap(1, "Scenes/Scene3/Dados/CRATE.BMP");
    pTextures->LoadTextureMipMap(2, "Scenes/Scene3/Dados/grama.bmp");
    cubo.generateCube(1.0f); cubo.setupBuffers();
    plano.generatePlane(1.0f,1.0f); plano.setupBuffers();
    CriarCasa();
    casa.CriarBuffers();
}

Scene3::~Scene3()
{
    delete pCamera;
    delete pShader;
    delete pTextures;
    delete pTimer;
    delete pText;

}

void Scene3::CriarCasa()
{
    // Atlas original: superior esquerdo=porta; superior direito=telhado;
    // inferior esquerdo=madeira; inferior direito=janela. V cresce de baixo para cima.
    // Frente: janela na metade esquerda e porta na metade direita, como na referencia.
    casa.Quad({-5,0,2.5f},{-1,0,2.5f},{-1,3.6f,2.5f},{-5,3.6f,2.5f}, {0.502f,0.002f},{0.998f,0.498f});
    casa.Quad({-1,0,2.5f},{3,0,2.5f},{3,3.6f,2.5f},{-1,3.6f,2.5f}, {0.002f,0.502f},{0.498f,0.998f});
    casa.Quad({-5,0,-2.5f},{-5,0,2.5f},{-5,3.6f,2.5f},{-5,3.6f,-2.5f}, {0.502f,0.002f},{0.998f,0.498f});
    casa.Quad({3,0,2.5f},{3,0,-2.5f},{3,3.6f,-2.5f},{3,3.6f,2.5f}, {0.002f,0.002f},{0.498f,0.498f});
    casa.Quad({3,0,-2.5f},{-5,0,-2.5f},{-5,3.6f,-2.5f},{3,3.6f,-2.5f}, {0.002f,0.002f},{0.498f,0.498f});
    casa.Triangulo({-5,3.6f,-2.5f},{-5,3.6f,2.5f},{-5,5.0f,0}, {0.002f,0.002f},{0.498f,0.002f},{0.25f,0.498f});
    casa.Triangulo({3,3.6f,2.5f},{3,3.6f,-2.5f},{3,5.0f,0}, {0.002f,0.002f},{0.498f,0.002f},{0.25f,0.498f});
    // Duas aguas com beiral; somente a regiao de telhas do atlas.
    casa.Quad({-5.4f,3.4f,2.9f},{3.4f,3.4f,2.9f},{3.4f,5.0f,0},{-5.4f,5.0f,0}, {0.502f,0.502f},{0.998f,0.998f});
    casa.Quad({3.4f,3.4f,-2.9f},{-5.4f,3.4f,-2.9f},{-5.4f,5.0f,0},{3.4f,5.0f,0}, {0.502f,0.502f},{0.998f,0.998f});
}

void Scene3::DrawScene(float deltaTime)
{
    BeginScene();
    DrawPrimitive(plano, glm::scale(glm::mat4(1), glm::vec3(45,1,35)), glm::vec3(1), 2, glm::vec2(18,14));
    pShader->SetMat4("model", glm::mat4(1));
    pShader->SetVec2("uvScale", glm::vec2(1));
    pShader->SetVec3("objectColor", glm::vec3(1));
    pShader->SetBool("useTexture", true);
    pTextures->ApplyTexture(0);
    casa.Desenhar();
    // Tres caixas de tamanhos diferentes, alinhadas no chao ao lado da casa.
    for (int i=0; i<3; i++)
    {
        float tamanho = 1.0f + i * 0.65f;
        glm::vec3 pos(5.5f + i*1.35f, tamanho/2.0f, 2.0f-i*0.85f);
        glm::mat4 model = glm::scale(glm::translate(glm::mat4(1),pos),glm::vec3(tamanho));
        DrawPrimitive(cubo,model,glm::vec3(1),1);
    }
    DrawInformation("CasaAtlas.jpg: paredes e telhado | CRATE.BMP: caixas | grama.bmp: terreno");
}

void Scene3::ResetCamera()
{
    *pCamera = CCamera(glm::vec3(-6.0f, 4.5f, 13.0f), glm::vec3(0, 1, 0), -60.0f, -8.0f);
}

void Scene3::BeginScene()
{
    pTimer->Update();
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    int width, height;
    glfwGetFramebufferSize(glfwGetCurrentContext(), &width, &height);
    float aspect = height > 0 ? (float)width / height : ASPECT_RATIO;
    pShader->Use("Objects");
    pShader->SetMat4("projection", glm::perspective(glm::radians(pCamera->Zoom), aspect, Z_NEAR, Z_FAR));
    pShader->SetMat4("view", pCamera->GetViewMatrix());
    pShader->SetInt("texture1", 0);
    glActiveTexture(GL_TEXTURE0);
}

void Scene3::DrawPrimitive(CPrimitives& primitive, const glm::mat4& model,
                         const glm::vec3& color, int texture, const glm::vec2& uvScale)
{
    pShader->SetMat4("model", model);
    pShader->SetVec3("objectColor", color);
    pShader->SetVec2("uvScale", uvScale);
    pShader->SetBool("useTexture", texture >= 0);
    if (texture >= 0) pTextures->ApplyTexture(texture);
    primitive.render();
}

void Scene3::DrawInformation(const std::string& information)
{
    GLint polygonMode[2];
    glGetIntegerv(GL_POLYGON_MODE, polygonMode);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_DEPTH_TEST);
    pShader->Use("Text2D");
    pShader->SetMat4("projection", glm::ortho(0.0f, (float)SCR_WIDTH, 0.0f, (float)SCR_HEIGHT));
    pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);
    pText->RenderText("TDE1 - Exercicio 3", 15.0f, 690.0f, 0.45f);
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

void Scene3::ProcessSceneInput(GLFWwindow* window, float deltaTime)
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
        
    }
    
}
