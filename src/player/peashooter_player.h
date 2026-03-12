#pragma once

#include "player.h"
#include "../src/bullet/pea_bullet.h"

extern Atlas atlas_peashooter_idle_right;
extern Atlas atlas_peashooter_run_right;
extern Atlas atlas_peashooter_attack_ex_right;
extern Atlas* atlas_peashooter_idle_right_white;
extern Atlas* atlas_peashooter_run_right_white;
extern Atlas* atlas_peashooter_attack_ex_right_white;
extern Atlas atlas_peashooter_die_right;

extern MIX_Audio* snd_pea_shoot_1;
extern MIX_Audio* snd_pea_shoot_2;
extern MIX_Audio* snd_pea_shoot_ex;

extern MIX_Mixer* mixer;

extern Camera main_camera;


class PeashooterPlayer : public Player
{
public:
    PeashooterPlayer(bool facing_right = true) : Player(facing_right)
    {
        anim_idle_right.set_atlas(&atlas_peashooter_idle_right);
        anim_idle_right.set_interval(75);
        anim_run_right.set_atlas(&atlas_peashooter_run_right);
        anim_run_right.set_interval(75);
        anim_atk_ex_right.set_atlas(&atlas_peashooter_attack_ex_right);
        anim_run_right.set_interval(75);
        anim_die_right.set_atlas(&atlas_peashooter_die_right);
        anim_die_right.set_interval(150);
        anim_die_right.set_loop(false);

        atlas_idle_w = atlas_peashooter_idle_right_white;
        atlas_run_w = atlas_peashooter_run_right_white;
        atlas_atk_ex_w = atlas_peashooter_attack_ex_right_white;

        size.x = 96;
        size.y = 96;

        timer_attack_ex.set_wait_time(attack_ex_duration);
        timer_attack_ex.set_one_shot(true);
        timer_attack_ex.set_callback([&](){ is_attacking_ex = false; });

        timer_spawn_pea_ex.set_wait_time(100);
        timer_spawn_pea_ex.set_callback([&](){ spawn_pea_bullet(speed_pea_ex); });
        attack_cd = 100;
    };
    ~PeashooterPlayer() = default;

    void on_update(int delta)
    {
        Player::on_update(delta);

        if(is_attacking_ex){
            main_camera.shake(5, 100);
            timer_attack_ex.on_update(delta);
            timer_spawn_pea_ex.on_update(delta);
        }
    }

private:
    void spawn_pea_bullet(float speed)
    {
        Bullet* bullet = new PeaBullet();
        Vector2 bullet_position;
        Vector2 bullet_velocity;
        const Vector2& bullet_size = bullet->get_size();
        bullet_position.x = is_facing_right ? position.x + size.x - bullet_size.x / 2 : position.x - bullet_size.x / 2;
        bullet_position.y = position.y;
        bullet_velocity.x = is_facing_right ? speed : -speed;
        bullet_velocity.y = 0;

        bullet->set_position(bullet_position.x, bullet_position.y);
        bullet->set_velocity(bullet_velocity.x, bullet_velocity.y);

        bullet->set_collide_target(id == PlayerID::P1 ? PlayerID::P2 : PlayerID::P1);

        bullet->set_callback([&]{ mp += 25; });

        bullets.push_back(bullet);
    }

    void on_attack(){
        spawn_pea_bullet(speed_pea);

        switch(SDL_rand(2))
        {
            case 0:
                MIX_PlayAudio(mixer, snd_pea_shoot_1);
                break;
            case 1:
                MIX_PlayAudio(mixer, snd_pea_shoot_2);
                break;
            default:
                break;
        }
    }

    void on_attack_ex(){
        is_attacking_ex = true;
        timer_attack_ex.restart();

        anim_atk_ex_right.reset();
        
        MIX_PlayAudio(mixer, snd_pea_shoot_ex);
    }


private:
    const float speed_pea = 0.75f;
    const float speed_pea_ex = 1.5f;
    const int attack_ex_duration = 2500;

private:
    Timer timer_attack_ex;
    Timer timer_spawn_pea_ex;
};