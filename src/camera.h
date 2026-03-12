#pragma once

#include "vector2.h"
#include "timer.h"

class Camera
{
public:
    Camera(){
        timer_shake.set_one_shot(true);
        timer_shake.set_callback([&](){
            is_shaking = false;
            shaking_strength = 0;
            reset_position();
        });
    }

    ~Camera() = default;

    const Vector2& GetPosition() const {
        return position;
    }

    void reset_position() {
        position = Vector2(0, 0);
    }

    void on_update(int delta){
        timer_shake.on_update(delta);

        if(is_shaking){
            do{
                position.x = (-50 + (float)SDL_rand(100)) / 50.0f * shaking_strength;
                position.y = (-50 + (float)SDL_rand(100)) / 50.0f * shaking_strength;
            } while (position.x*position.x + position.y*position.y > shaking_strength * shaking_strength);
        } else {
            position = Vector2(0, 0);
        }
    }

    void shake(float strength, int duration_ms){
        is_shaking = true;
        shaking_strength = strength;

        timer_shake.set_wait_time(duration_ms);
        timer_shake.restart();
    }

private:
    Vector2 position = {0, 0};
    Timer timer_shake;
    bool is_shaking = false;
    float shaking_strength = 0;
};