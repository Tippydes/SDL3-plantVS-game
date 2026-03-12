#pragma once

#include "util.h"

extern bool is_debug;

class Platform
{
public:
    struct CollisionShape
    {
        float y;
        float left, right;
    };

public:
    Platform() = default;
    ~Platform() = default;

    void on_draw(const Camera& camera) const
    {
        RenderTextureCamera(camera, texture, nullptr, &render_position);

        if(is_debug){
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            RenderLineCamera(camera, shape.left, shape.y, shape.right, shape.y);
        }
    }

public:
    CollisionShape shape;
    SDL_Texture* texture = nullptr;
    SDL_FRect render_position = {0, 0, 0, 0};

};