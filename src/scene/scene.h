#pragma once

#include <SDL3/SDL.h>
#include "../src/camera.h"

class Scene
{
public:

    Scene() = default;

    ~Scene() = default;

    virtual void on_enter(){}
    virtual void on_update(int delta){}
    virtual void on_draw(const Camera& camera){}
    virtual void on_input(const SDL_Event& event){}
    virtual void on_exit(){}

private:

};