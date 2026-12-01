#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"
#include "Engine/CPrimitives.h"
#include "SimulacaoPilhas.h"

class Scene2 : public CSceneBase
{
public:
    Scene2();
    ~Scene2();
    virtual void DrawScene(float deltaTime);
    virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

private:
    CCamera* pCamera;
    CShader* pShader;
    CTextures* pTextures;
    CTimer* pTimer;
    CText* pText;
    void ResetCamera();
    void BeginScene();
    void DrawInformation(const std::string& information);
    void DrawPrimitive(CPrimitives& primitive, const glm::mat4& model,
                       const glm::vec3& color, int texture = -1,
                       const glm::vec2& uvScale = glm::vec2(1.0f));
    CPrimitives cubo;
    SimulacaoPilhas simulacao;
    bool pausado = false;

};
