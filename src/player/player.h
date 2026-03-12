#pragma once

#include <SDL3/SDL.h>
#include "../src/camera.h"
#include "../src/vector2.h"
#include "../src/animation.h"
#include "../src/platform.h"
#include "../src/util.h"
#include "../src/particle.h"
#include "player_id.h"

extern std::vector<Bullet*> bullets;
extern std::vector<Platform> platforms;
extern SDL_Texture* tex_1P_cursor;
extern SDL_Texture* tex_2P_cursor;
extern Atlas atlas_run_effect;
extern Atlas atlas_jump_effect;
extern Atlas atlas_land_effect;

extern bool is_debug;

class Player
{
public:
    Player(bool facing_right) : is_facing_right(facing_right)
    {
        current_anim = &anim_idle_right;
        white_atlas = atlas_idle_w;

        timer_attack_cd.set_wait_time(attack_cd);
        timer_attack_cd.set_one_shot(true);
        timer_attack_cd.set_callback([&]()
        {
            can_attack = true;
        });

        timer_invulnerable.set_wait_time(500);
        timer_invulnerable.set_one_shot(true);
        timer_invulnerable.set_callback([&](){
            is_invulnerable = false;
        });

        timer_invulnerable_blink.set_wait_time(50);
        timer_invulnerable_blink.set_callback([&](){
            is_showing_sketch_frame = !is_showing_sketch_frame;
        });

        timer_run_effect_generation.set_wait_time(75);
        timer_run_effect_generation.set_callback([&](){
            Vector2 particle_pos = position;
            SDL_Texture* frame = atlas_run_effect.get_tex(0);
            particle_pos.x = position.x + (size.x - frame->w) / 2;
            particle_pos.y = position.y + size.y - frame->h;
            particles.emplace_back(particle_pos, &atlas_run_effect, 45);
        });

        timer_die_effect_generation.set_wait_time(35);
        timer_die_effect_generation.set_callback([&](){
            Vector2 particle_pos = position;
            SDL_Texture* frame = atlas_run_effect.get_tex(0);
            particle_pos.x = position.x + (size.x - frame->w) / 2;
            particle_pos.y = position.y + size.y - frame->h;
            particles.emplace_back(particle_pos, &atlas_run_effect, 150);
        });

        anim_jump_effect.set_atlas(&atlas_jump_effect);
        anim_jump_effect.set_interval(25);
        anim_jump_effect.set_loop(false);
        anim_jump_effect.set_callback([&]()
            {
                is_jump_effect_visible = false;
            });
        anim_land_effect.set_atlas(&atlas_land_effect);
        anim_land_effect.set_interval(50);
        anim_land_effect.set_loop(false);
        anim_land_effect.set_callback([&]
            {
                is_land_effect_visible = false;
            });
        
    }
    ~Player() = default;

    virtual void on_update(int delta)
    {
        int direction = is_right_key_down - is_left_key_down;

        if(direction != 0){
            if(!is_attacking_ex)
                is_facing_right = direction > 0;
            current_anim = &anim_run_right;
            white_atlas = atlas_run_w;
            float distance = direction * run_velocity * delta;
            on_run(distance);
        }
        else {
            current_anim = &anim_idle_right;
            white_atlas = atlas_idle_w;
            timer_run_effect_generation.pause();
        }

        if(is_attacking_ex) current_anim = &anim_atk_ex_right;

        if(hp <= 0) current_anim = &anim_die_right;

        current_anim->on_update(delta);
        anim_jump_effect.on_update(delta);
        anim_land_effect.on_update(delta);

        timer_attack_cd.on_update(delta);
        timer_invulnerable.on_update(delta);
        timer_invulnerable_blink.on_update(delta);
        timer_run_effect_generation.on_update(delta);

        if(hp <= 0) timer_die_effect_generation.on_update(delta);

        particles.erase(std::remove_if(
            particles.begin(), particles.end(),
            [](const Particle& particle)
            {
                return !particle.check_valid();
            }),
            particles.end());
        for(Particle& particle : particles) particle.on_update(delta);

        move_and_collide(delta);
    }

    virtual void on_draw(const Camera& camera)
    {
        if(is_jump_effect_visible) anim_jump_effect.on_draw(camera, position_jump_effect.x, position_jump_effect.y);
        if(is_land_effect_visible) anim_land_effect.on_draw(camera, position_land_effect.x, position_land_effect.y);
        for(const Particle& particle : particles) particle.on_draw(camera);

        if(hp > 0 && is_invulnerable && is_showing_sketch_frame)  current_anim->on_draw(camera, position.x, position.y, is_facing_right, white_atlas);
        else current_anim->on_draw(camera, position.x, position.y, is_facing_right);
        if(is_debug)
        {
            SDL_SetRenderDrawColor(renderer, 0, 125, 255, 255);
            RenderRectCamera(camera, (SDL_FRect){position.x, position.y, size.x, size.y});
        }

        switch (id)
        {
        case PlayerID::P1:
            RenderTextureCamera(camera, tex_1P_cursor, position.x + (size.x - tex_1P_cursor->w) / 2, position.y - tex_1P_cursor->h);
            break;
        case PlayerID::P2:
            RenderTextureCamera(camera, tex_2P_cursor, position.x + (size.x - tex_2P_cursor->w) / 2, position.y - tex_2P_cursor->h);
            break;
        }
    }

    virtual void on_input(const SDL_Event& event)
    {
        const bool* keystate = SDL_GetKeyboardState(NULL);
        switch (id)
        {
        case PlayerID::P1:
            switch (event.type)
            {
            case SDL_EVENT_KEY_DOWN:
                switch (event.key.scancode)
                {
                case SDL_SCANCODE_A:
                    is_left_key_down = true;
                    break;
                case SDL_SCANCODE_D:
                    is_right_key_down = true;
                    break;
                case SDL_SCANCODE_W:
                    on_jump();
                    break;
                case SDL_SCANCODE_F:    //普攻
                    if(can_attack)
                    {
                        on_attack();
                        can_attack = false;
                        timer_attack_cd.restart();
                    }
                    break;
                case SDL_SCANCODE_G:    //ex技
                    if(mp >= 100){
                        on_attack_ex();
                        mp = 0;
                    }
                    break;
                default:
                    break;
                }
                break;
            case SDL_EVENT_KEY_UP:
                switch (event.key.scancode)
                    {
                    case SDL_SCANCODE_A:
                        is_left_key_down = false;
                        break;
                    case SDL_SCANCODE_D:
                        is_right_key_down = false;
                        break;
                    default:
                        break;
                    }
                break;
            }
            break;
        case PlayerID::P2:
            switch (event.type)
            {
            case SDL_EVENT_KEY_DOWN:
                switch (event.key.scancode)
                {
                case SDL_SCANCODE_LEFT:
                    is_left_key_down = true;
                    break;
                case SDL_SCANCODE_RIGHT:
                    is_right_key_down = true;
                    break;
                case SDL_SCANCODE_UP:
                    on_jump();
                    break;
                case SDL_SCANCODE_PERIOD: // '.'键普通攻击
                    if(can_attack)
                    {
                        on_attack();
                        can_attack = false;
                        timer_attack_cd.restart();
                    }
                    break;
                case SDL_SCANCODE_SLASH:    //'/'ex技
                    if(mp >= 100){
                        on_attack_ex();
                        mp = 0;
                    }
                    break;
                default:
                    break;
                }
                break;
            case SDL_EVENT_KEY_UP:
                switch (event.key.scancode)
                    {
                    case SDL_SCANCODE_LEFT:
                        is_left_key_down = false;
                        break;
                    case SDL_SCANCODE_RIGHT:
                        is_right_key_down = false;
                        break;
                    default:
                        break;
                    }
                break;
            }
            break;
        }
    }

    virtual void on_run(float distance)
    {
        if(is_attacking_ex) return;
        if(hp <= 0)return;
        position.x += distance;
        timer_run_effect_generation.resume();
    }

    virtual void on_jump()
    {
        if(velocity.y != 0 || is_attacking_ex) return;
        velocity.y += jump_velocity;
        is_jump_effect_visible = true;
        anim_jump_effect.reset();

        SDL_Texture* effect_frame = anim_jump_effect.get_frame();
        position_jump_effect.x = position.x + (size.x - effect_frame->w) / 2;
        position_jump_effect.y = position.y + size.y - effect_frame->h;
    }

    virtual void on_land(){
        is_land_effect_visible = true;
        anim_land_effect.reset();

        SDL_Texture* effect_frame = anim_land_effect.get_frame();
        position_land_effect.x = position.x + (size.x - effect_frame->w) / 2;
        position_land_effect.y = position.y + size.y - effect_frame->h;
    }

    virtual void on_attack(){
    }

    virtual void on_attack_ex(){

    }

    void set_id(PlayerID id)
    {
        this->id = id;
    }

    void set_position(float x, float y)
    {
        position.x = x, position.y = y;
    }

    const Vector2& get_position() const
    {
        return position;
    }

    const Vector2& get_size() const
    {
        return size;
    }

    void make_invulnerable()
    {
        is_invulnerable = true;
        timer_invulnerable.restart();
    }

    int get_hp()const{
        return hp;
    }

    void set_hp(int hp){
        this->hp = hp;
    }

    int get_mp()const{
        return mp;
    }

protected:
    void move_and_collide(int delta){
        float last_velocity_y = velocity.y;

        velocity.y += gravity * delta;
        position += velocity * (float)delta;
        
        if(hp <= 0) return;

        if(velocity.y > 0)
        {
            for(const Platform& p : platforms)
            {
                const Platform::CollisionShape& shape = p.shape;
                bool is_collide_x = (max(position.x + size.x, shape.right) - min(position.x, shape.left) <= size.x + (shape.right - shape.left));
                bool is_collide_y = (shape.y >= position.y && shape.y <= position.y + size.y);
                if(is_collide_x && is_collide_y){
                    float delta_pos_y = velocity.y * (float)delta;
                    float last_tick_foot_pos_y = position.y - delta_pos_y + size.y;
                    if(last_tick_foot_pos_y <= shape.y)
                    {
                        position.y = shape.y - size.y;
                        velocity.y = 0;
                        if(last_velocity_y != 0) on_land();
                        break;
                    }
                }
            }    
        }
        if(!is_invulnerable){
            for(Bullet* bullet : bullets){
                if(!bullet->get_valid() || bullet->get_collide_target() != id) continue;
                if(bullet->check_collision(position, size))
                {
                    make_invulnerable();
                    bullet->on_collide();
                    bullet->set_valid(false);
                    hp -= bullet->get_damage();
                    last_hurt_direction = bullet->get_position() - position;
                    if(hp <= 0)
                    {
                        velocity.x = last_hurt_direction.x < 0 ?  0.35f : -0.35f;
                        velocity.y = -1.0f;
                    }
                }
            }
        }
    }

protected:
    const float run_velocity = 0.55f;
    const float gravity = 1.6e-3f;
    const float jump_velocity = -0.85f;

protected:
    int mp = 0;     // 能量
    int hp = 100;   // 血量

    Vector2 size;   // 碰撞箱
    Vector2 position = {0, 0}; // 位置
    Vector2 velocity;   // 速度

    Animation anim_idle_right;
    Animation anim_run_right;
    Animation anim_atk_ex_right;
    Animation anim_jump_effect;
    Animation anim_land_effect;
    Animation anim_die_right;

    bool is_jump_effect_visible = false;
    bool is_land_effect_visible = false;

    Vector2 position_jump_effect;
    Vector2 position_land_effect;

    Atlas* atlas_idle_w;
    Atlas* atlas_run_w;
    Atlas* atlas_atk_ex_w;

    Animation* current_anim = nullptr;
    Atlas* white_atlas = nullptr;

    PlayerID id = PlayerID::P1;

    bool is_left_key_down = false;
    bool is_right_key_down = false;

    bool is_facing_right = true;

    bool can_attack = true;
    int attack_cd = 500; // ms
    Timer timer_attack_cd;
    
    bool is_attacking_ex = false;

    SDL_Texture* tex_white;
    bool is_invulnerable = false;         // 角色是否处于无敌状态
    bool is_showing_sketch_frame = false; // 当前帧是否应该显示剪影
    Timer timer_invulnerable;             // 无敌状态定时器
    Timer timer_invulnerable_blink;       // 无敌状态闪烁定时器

    std::vector<Particle> particles; // 粒子系统

    Timer timer_run_effect_generation;
    Timer timer_die_effect_generation;

    Vector2 last_hurt_direction;
};