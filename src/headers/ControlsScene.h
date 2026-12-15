#pragma once

#include "Scene.h"      
#include "Background.h" 

class ControlsScene : public Scene {
public:
    ControlsScene();
    ~ControlsScene() override;

    bool Initialize() override;
    void Update(float dt) override;
    void Draw() override;
    void HandleInput() override;

    // Pop-up / pause overlay controls
    void OpenPopup(bool fromGameplay = true);
    void ClosePopup();
    void DrawOverlay();

    bool IsOpen() const { return isOpen; }

private:
    Background background;
    bool isOpen = false;
    bool openedFromGameplay = false;
};