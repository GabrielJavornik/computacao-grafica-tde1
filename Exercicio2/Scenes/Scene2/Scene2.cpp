#include "Scene2.h"

Scene2::Scene2()
{
    pCamera = new CCamera();
    ResetCamera();
    pTimer = new CTimer();
    pTimer->Init();
    pText = new CText();
    pText->InitTextManager();
    pShader = new CShader();
    pShader->LoadShader("Objects", "Scenes/Scene2/Objects.vert", "Scenes/Scene2/Objects.frag");
    pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");
    pTextures = new CTextures();

    cubo.generateCube(1.0f);
    cubo.setupBuffers();
}

Scene2::~Scene2()
{
    delete pCamera;
    delete pShader;
    delete pTextures;
    delete pTimer;
    delete pText;

}

void Scene2::DrawScene(float deltaTime)
{
    if (!pausado) simulacao.Atualizar(deltaTime);
    BeginScene();
    // Base e laterais delimitam as cinco pilhas.
    glm::mat4 base = glm::translate(glm::mat4(1), glm::vec3(0,-0.15f,0));
    DrawPrimitive(cubo, glm::scale(base, glm::vec3(9.2f,0.3f,1.6f)), glm::vec3(0.4f));
    for (float x : {-4.6f, 4.6f})
    {
        glm::mat4 lateral = glm::translate(glm::mat4(1), glm::vec3(x,5,0));
        DrawPrimitive(cubo, glm::scale(lateral, glm::vec3(0.25f,10,1.6f)), glm::vec3(0.4f));
    }
    for (int p = 0; p < SimulacaoPilhas::NUM_PILHAS; p++)
    {
        for (int nivel = 0; nivel < simulacao.quantidades[p]; nivel++)
        {
            // Cubo unitario centrado: nivel 0 ocupa y=0..1; nivel 1 ocupa y=1..2.
            glm::vec3 posicao((p - 2) * 1.8f, nivel + 0.5f, 0.0f);
            glm::mat4 model = glm::translate(glm::mat4(1), posicao);
            DrawPrimitive(cubo, model, simulacao.cores[p][nivel]);
        }
    }
    DrawInformation(std::format("Cubos: {}/50 | Pilhas: {} {} {} {} {} | Ciclo: {} | Espaco: pausar ({})",
        simulacao.total, simulacao.quantidades[0], simulacao.quantidades[1], simulacao.quantidades[2],
        simulacao.quantidades[3], simulacao.quantidades[4], simulacao.ciclo, pausado ? "pausado" : "executando"));
}

void Scene2::ResetCamera()
{
    *pCamera = CCamera(glm::vec3(7.5f, 7.8f, 17.0f), glm::vec3(0, 1, 0), -114.0f, -10.0f);
}

void Scene2::BeginScene()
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

void Scene2::DrawPrimitive(CPrimitives& primitive, const glm::mat4& model,
                         const glm::vec3& color, int texture, const glm::vec2& uvScale)
{
    pShader->SetMat4("model", model);
    pShader->SetVec3("objectColor", color);
    pShader->SetVec2("uvScale", uvScale);
    pShader->SetBool("useTexture", texture >= 0);
    if (texture >= 0) pTextures->ApplyTexture(texture);
    primitive.render();
}

void Scene2::DrawInformation(const std::string& information)
{
    GLint polygonMode[2];
    glGetIntegerv(GL_POLYGON_MODE, polygonMode);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_DEPTH_TEST);
    pShader->Use("Text2D");
    pShader->SetMat4("projection", glm::ortho(0.0f, (float)SCR_WIDTH, 0.0f, (float)SCR_HEIGHT));
    pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);
    pText->RenderText("TDE1 - Exercicio 2", 15.0f, 690.0f, 0.45f);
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

void Scene2::ProcessSceneInput(GLFWwindow* window, float deltaTime)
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
        simulacao.Reset(); pausado = false;
    }
    if (input.IsKeyJustPressed(GLFW_KEY_SPACE)) pausado = !pausado;
}
