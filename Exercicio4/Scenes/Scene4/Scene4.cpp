#include "Scene4.h"

Scene4::Scene4()
{
    pCamera = new CCamera();
    ResetCamera();
    pTimer = new CTimer();
    pTimer->Init();
    pText = new CText();
    pText->InitTextManager();
    pShader = new CShader();
    pShader->LoadShader("Objects", "Scenes/Scene4/Objects.vert", "Scenes/Scene4/Objects.frag");
    pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");
    pTextures = new CTextures();

    pTextures->LoadTextureClamp(0, "Scenes/Scene4/Dados/CasaTex.jpg");
    pTextures->LoadTextureMipMap(1, "Scenes/Scene4/Dados/grama.bmp");
    plano.generatePlane(1.0f,1.0f); plano.setupBuffers();
    try
    {
        // A geometria vem integralmente do arquivo original, sem vertices fixos no codigo.
        casa.vertices = CarregarCasa("Scenes/Scene4/Dados/Casa.txt");
        casa.CriarBuffers();
        std::cout << "Casa carregada: " << casa.vertices.size() << " vertices; "
                  << casa.vertices.size()/3 << " triangulos." << std::endl;
    }
    catch (const std::exception& e)
    {
        erro = e.what();
        std::cerr << erro << std::endl;
    }
}

Scene4::~Scene4()
{
    delete pCamera;
    delete pShader;
    delete pTextures;
    delete pTimer;
    delete pText;

}

void Scene4::DrawScene(float deltaTime)
{
    BeginScene();
    glm::mat4 terreno = glm::translate(glm::mat4(1),glm::vec3(0,-0.03f,0));
    DrawPrimitive(plano,glm::scale(terreno,glm::vec3(65,1,55)),glm::vec3(1),1,glm::vec2(18,16));
    if (erro.empty())
    {
        pShader->SetMat4("model",glm::mat4(1));
        pShader->SetVec2("uvScale",glm::vec2(1));
        pShader->SetVec3("objectColor",glm::vec3(1));
        pShader->SetBool("useTexture",true);
        pTextures->ApplyTexture(0);
        casa.Desenhar();
        DrawInformation(std::format("Casa.txt: {} vertices | {} triangulos | Textura original: CasaTex.jpg",casa.vertices.size(),casa.vertices.size()/3));
    }
    else DrawInformation(erro);
}

void Scene4::ResetCamera()
{
    *pCamera = CCamera(glm::vec3(-22.0f, 13.0f, 29.0f), glm::vec3(0, 1, 0), -55.0f, -15.0f);
}

void Scene4::BeginScene()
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

void Scene4::DrawPrimitive(CPrimitives& primitive, const glm::mat4& model,
                         const glm::vec3& color, int texture, const glm::vec2& uvScale)
{
    pShader->SetMat4("model", model);
    pShader->SetVec3("objectColor", color);
    pShader->SetVec2("uvScale", uvScale);
    pShader->SetBool("useTexture", texture >= 0);
    if (texture >= 0) pTextures->ApplyTexture(texture);
    primitive.render();
}

void Scene4::DrawInformation(const std::string& information)
{
    GLint polygonMode[2];
    glGetIntegerv(GL_POLYGON_MODE, polygonMode);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_DEPTH_TEST);
    pShader->Use("Text2D");
    pShader->SetMat4("projection", glm::ortho(0.0f, (float)SCR_WIDTH, 0.0f, (float)SCR_HEIGHT));
    pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);
    pText->RenderText("TDE1 - Exercicio 4", 15.0f, 690.0f, 0.45f);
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

void Scene4::ProcessSceneInput(GLFWwindow* window, float deltaTime)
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
