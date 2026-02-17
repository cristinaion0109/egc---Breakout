#pragma once

#include "components/simple_scene.h"
#include "components/text_renderer.h"
#include "editor.h"
#include "game.h"

//class Editor;

namespace m1
{
    class Tema1 : public gfxc::SimpleScene
    {
     public:
        Tema1();
        ~Tema1();

        void Init() override;
        void DrawMesh(Mesh* mesh, Shader* shader, const glm::mat3& matrix);
        void AddMesh(Mesh* mesh);
        glm::vec2 CopyPallet();

     private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

     protected:
        Editor* editor;
        Game* game;
        gfxc::TextRenderer* text;

        bool stateEditor;
        glm::ivec2 initRes, currentRes;
        glm::mat3 modelMatrix;

        float shakeTime = 0;
        float shakeDuration = 0.25f;
        float shakeIntensity = 20.0f;
    };
}
