#pragma once

#include "raylib.h"
#include "../Model/GameModel.hpp"

// View: presents model state without changing gameplay rules.
class GameView {
public:
    void load();
    void unload();
    void draw(const game::Game& model, bool focused, float p95LatencyMs, unsigned samples) const;
    game::Vec2 screenToWorld(Vector2 screen) const;
    Rectangle viewport() const;

private:
    Texture2D explorer_{};
    Texture2D slime_{};
    RenderTexture2D canvas_{};
};
