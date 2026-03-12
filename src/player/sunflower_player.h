#pragma once

#include "player.h"
#include "../src/bullet/sun_bullet.h"
#include "../src/bullet/sun_bullet_ex.h"

extern Atlas atlas_sunflower_idle_right;
extern Atlas atlas_sunflower_run_right;
extern Atlas atlas_sunflower_attack_ex_right;
extern Atlas* atlas_sunflower_idle_right_white;
extern Atlas* atlas_sunflower_run_right_white;
extern Atlas* atlas_sunflower_attack_ex_right_white;
extern Atlas atlas_sun_text;
extern Atlas atlas_sunflower_die_right;

extern Player* player_1;
extern Player* player_2;

extern MIX_Mixer* mixer;
extern MIX_Audio* snd_sun_text;

class SunflowerPlayer : public Player
{
public:
    SunflowerPlayer(bool facing_right = true) : Player(facing_right)
    {
        anim_idle_right.set_atlas(&atlas_sunflower_idle_right);
        anim_idle_right.set_interval(75);
        anim_run_right.set_atlas(&atlas_sunflower_run_right);
        anim_run_right.set_interval(75);
        anim_atk_ex_right.set_atlas(&atlas_sunflower_attack_ex_right);
        anim_atk_ex_right.set_interval(100);
        anim_atk_ex_right.set_loop(false);
        anim_atk_ex_right.set_callback([&](){
            is_attacking_ex = false;
            is_sun_text_visible = false;
        });
        anim_sun_text.set_atlas(&atlas_sun_text);
        anim_sun_text.set_interval(100);
        anim_sun_text.set_loop(false);
        anim_die_right.set_atlas(&atlas_sunflower_die_right);
        anim_die_right.set_interval(150);
        anim_die_right.set_loop(false);

        atlas_idle_w = atlas_sunflower_idle_right_white;
        atlas_run_w = atlas_sunflower_run_right_white;
        atlas_atk_ex_w = atlas_sunflower_attack_ex_right_white;


        size.x = 96;
        size.y = 96;

        attack_cd = 250;

        timer_attack_ex.set_wait_time(attack_ex_duration);
        timer_attack_ex.set_one_shot(true);
        timer_attack_ex.set_callback([&](){
            is_attacking_ex = false;
            is_sun_text_visible = false;
        });
    }
    ~SunflowerPlayer() = default;

    void on_update(int delta)
    {
        Player::on_update(delta);
        if(is_sun_text_visible)
        {
            anim_sun_text.on_update(delta);
            timer_attack_ex.on_update(delta);
        }
    }

    void on_draw(const Camera& camera){
        Player::on_draw(camera);

        if(is_sun_text_visible)
        {
            SDL_GetTextureSize(anim_atk_ex_right.get_frame(), &textrect.w, &textrect.h);
            textrect.x = position.x + (size.x - textrect.w) / 2;
            textrect.y = position.y - textrect.h;
            anim_sun_text.on_draw(camera, textrect.x, textrect.y);
        }
    }

    void on_attack(){
        Bullet* bullet = new SunBullet();

        Vector2 bullet_position;
        const Vector2& bullet_size = bullet->get_size();
        bullet_position.x = position.x + (size.x - bullet_size.x) / 2;
        bullet_position.y = position.y;

        bullet->set_position(bullet_position.x, bullet_position.y);
        bullet->set_velocity(is_facing_right ? velocity_sun.x : -velocity_sun.x, velocity_sun.y);

        bullet->set_collide_target(id == PlayerID::P1 ? PlayerID::P2 : PlayerID::P1);

        bullet->set_callback([&](){ mp += 35; });

        bullets.push_back(bullet);
    }

    void on_attack_ex(){
        is_attacking_ex = true;
        is_sun_text_visible = true;

        anim_sun_text.reset();
        anim_atk_ex_right.reset();

        Bullet* bullet = new SunBulletEx();
        Player* target_player = (id == PlayerID::P1 ? player_2 : player_1);

        Vector2 bullet_position;
        Vector2 bullet_velocity;
        bullet_position.x = target_player->get_position().x + (target_player->get_size().x - bullet->get_size().x) / 2;
        bullet_position.y = -bullet->get_size().y;
        bullet_velocity.x = 0;
        bullet_velocity.y = speed_sun_ex;

        bullet->set_position(bullet_position.x, bullet_position.y);
        bullet->set_velocity(bullet_velocity.x, bullet_velocity.y);

        bullet->set_collide_target(id == PlayerID::P1 ? PlayerID::P2 : PlayerID::P1);

        bullet->set_callback([&](){ mp += 50; });

        bullets.push_back(bullet);

        MIX_PlayAudio(mixer, snd_sun_text);
    }

private:
    const float speed_sun_ex = 0.45f;
    const Vector2 velocity_sun = {0.25f, -0.5f};
    const int attack_ex_duration = 2500;

private:
    Animation anim_sun_text;
    SDL_FRect textrect;
    bool is_sun_text_visible = false;

private:
    Timer timer_attack_ex;
};