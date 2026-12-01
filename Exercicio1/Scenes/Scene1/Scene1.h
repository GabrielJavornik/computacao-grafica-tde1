#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CShader.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"


class Scene1 : public CSceneBase
{
public:
    Scene1();
    ~Scene1();
    virtual void DrawScene(float deltaTime);
    virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

private:
    CCamera* pCamera;
    CShader* pShader;
    CTimer* pTimer;
    CText* pText;
    void ResetCamera();
    void BeginScene();
    void DrawInformation(const std::string& information);
    float tempo = 0.0f;
    void DesenharArvore(const glm::vec3& posicao, const glm::vec3& escala);
    void DesenharBoneco(float angulo);

};
