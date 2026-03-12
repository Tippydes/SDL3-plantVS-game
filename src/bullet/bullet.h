#pragma once

#include "../src/vector2.h"
#include "../src/player/player_id.h"
#include "../src/camera.h"
#include "../src/animation.h"
#include <functional>
#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>

extern int win_width;
extern int win_height;

extern bool is_debug;

class Bullet
{
public:
    Bullet() = default;
    ~Bullet() = default;

    void set_damage(int val){
        damage = val;
    }

    int get_damage(){
        return damage;
    }

    void set_position(float x, float y){
        position.x = x, position.y = y;
        dstrect.x = x, dstrect.y = y;
    }

    const Vector2& get_position() const
    {
        return position;
    }

    const Vector2& get_size() const
    {
        return size;
    }

    void set_velocity(float x, float y)
    {
        velocity.x = x, velocity.y = y;
    }

    void set_collide_target(PlayerID target){
        target_id = target;
    }

    const PlayerID& get_collide_target() const{
        return target_id;
    }

    void set_callback(std::function<void()> callback)
    {
        this->callback = callback;
    }

    void set_valid(bool flag){
        valid = flag;
    }

    bool get_valid() const
    {
        return valid;
    }

    bool check_can_remove() const
    {
        return can_remove;
    }

    virtual void on_collide()
    {
        if(callback){
            callback();
        }
    }

    virtual bool check_collision(const Vector2& position, const Vector2& size){
        return this->position.x + this->size.x / 2 >= position.x
            && this->position.x + this->size.x / 2 <= position.x + size.x
            && this->position.y + this->size.y / 2 >= position.y
            && this->position.y + this->size.y / 2 <= position.y + size.y;
    }

    virtual void on_update(int delta){}

    virtual void on_draw(const Camera& camera) const {
        if(is_debug)
        {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_RenderFillCircle(camera, position.x + size.x / 2, position.y + size.y / 2, 5);
            RenderRectCamera(camera, (SDL_FRect){position.x, position.y, size.x, size.y});
        }
    } 

protected:
    Vector2 size;
    Vector2 position;
    Vector2 velocity;
    SDL_FRect dstrect;
    int damage = 10;
    bool valid = true;
    bool can_remove = false;
    std::function<void()> callback;
    PlayerID target_id = PlayerID::P1;

protected:
    bool check_if_exceeds_screen()
    {
        return (position.x + size.x + 110 <= 0 || position.x >= win_width  + 110
            || position.y + size.y + 110 <= 0 || position.y >= win_height + 110);
    }
};