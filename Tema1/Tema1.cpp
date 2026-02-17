#include "lab_m1/Tema1/Tema1.h"
#include "lab_m1/Tema1/editor.h"
#include "lab_m1/Tema1/game.h"


#include <vector>
#include <iostream>

#include "lab_m1/Tema1/transform2D.h"
#include "lab_m1/Tema1/object2D.h"

using namespace std;
using namespace m1;


Tema1::Tema1() {
}


Tema1::~Tema1() {
}

void Tema1::DrawMesh(Mesh* mesh, Shader* shader, const glm::mat3& matrix) {
    RenderMesh2D(mesh, shader, matrix);
}

void Tema1::AddMesh(Mesh* mesh) {
    AddMeshToList(mesh);
}

glm::vec2 Tema1::CopyPallet() {
    return editor->dimPallet();
}

void Tema1::Init() {
    glm::ivec2 resolution = window->GetResolution();

    srand(time(NULL));

    std::string projectDir = window->props.selfDir;

    text = new gfxc::TextRenderer(projectDir, resolution.x, resolution.y);
    text->Load("assets/fonts/Hack-Bold.ttf", 32);

    initRes = window->GetResolution();
    currentRes = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    editor = new Editor(this);
    editor->initEditor(resolution);

    game = new Game(this);

    stateEditor = true;
}


void Tema1::FrameStart() {
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    glViewport(0, 0, resolution.x, resolution.y);
}


void Tema1::Update(float deltaTimeSeconds) {
    glm::ivec2 resolution = window->GetResolution();
    if (stateEditor) {
        editor->updateEditor(shaders["VertexColor"]);
    }
    else {
        auto camera = GetSceneCamera();
        if (game->getShake()) {
            shakeTime = shakeDuration;
            game->setShake(false);
        }

        if (shakeTime > 0) {
            shakeTime -= deltaTimeSeconds;

            float random = 60 + rand() % 41;
            float offsetX = (random / 100.0f) * shakeIntensity;
            random = 60 + rand() % 41;
            float offsetY = (random / 100.0f) * shakeIntensity;

            camera->SetPosition(glm::vec3(offsetX, offsetY, 50));
        }
        else {
            camera->SetPosition(glm::vec3(0, 0, 50));
        }

        game->updateGame(shaders["VertexColor"], deltaTimeSeconds);

        text->RenderText("Score: " + std::to_string(game->getScore()), resolution.x * 0.85f, resolution.y * 0.02f, 1.0f, glm::vec3(1, 1, 1));
    }
}

void Tema1::FrameEnd() {
}

void Tema1::OnInputUpdate(float deltaTime, int mods) {
}

void Tema1::OnKeyPress(int key, int mods) {
    if (!stateEditor) {
        game->keyPress(key);
    }
}


void Tema1::OnKeyRelease(int key, int mods) {
    if (!stateEditor) {
        game->keyRelease(key);
    }
}


void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {
    if (stateEditor) {
        editor->mouseMove(mouseX, mouseY, initRes, currentRes);
    }
}


void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {
    if (stateEditor) {
        editor->buttonPress(button, mouseX, mouseY, initRes, currentRes);
    }

    if (editor->startBreakout()) {
        stateEditor = false;
        game->initGame(initRes);
    }
}


void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {
    if (stateEditor) {
        editor->btnRelease(mouseX, mouseY, button, initRes, currentRes);
    }
}


void Tema1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) {
}


void Tema1::OnWindowResize(int width, int height) {
    currentRes = window->GetResolution();
   
    std::string projectDir = window->props.selfDir;

    if (text) {
        delete text;
    }

    text = new gfxc::TextRenderer(projectDir, width, height);
    text->Load("assets/fonts/Hack-Bold.ttf", 32);
}
