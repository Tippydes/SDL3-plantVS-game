#pragma once

#include "bullet.h"

extern Atlas atlas_sun_ex;
extern Atlas atlas_sun_ex_explode;
extern MIX_Audio* snd_sun_explode_ex;

extern Camera main_camera;
extern MIX_Mixer* mixer;

class SunBulletEx :  public Bullet
{
public:
    SunBulletEx()
    {
        size.x = 288, size.y = 288;

        damage = 20;
        anim_idle.set_atlas(&atlas_sun_ex);
        anim_idle.set_interval(50);

        anim_explode.set_atlas(&atlas_sun_ex_explode);
        anim_explode.set_interval(50);
        anim_explode.set_loop(false);
        anim_explode.set_callback([&](){can_remove = true;});
    }
    ~SunBulletEx() = default;

    void on_collide()
    {
        Bullet::on_collide();
        main_camera.shake(20, 350);
        MIX_PlayAudio(mixer, snd_sun_explode_ex);
    }

    bool check_collision(const Vector2& position, const Vector2& size)
    {
        bool is_collide_x = (max(this->position.x + this->size.x, position.x + size.x) - min(this->position.x, position.x) <= this->size.x + size.x);
        bool is_collide_y = (max(this->position.y + this->size.y, position.y + size.y) - min(this->position.y, position.y) <= this->size.y + size.y);
        return is_collide_x && is_collide_y;
    }

    void on_update(int delta)
    {
        if(valid){
            position += velocity * (float)delta;
        }
        if(!valid) anim_explode.on_update(delta);
        else anim_idle.on_update(delta);

        if(check_if_exceeds_screen()) can_remove = true;
    }

    void on_draw(const Camera& camera) const
    {
        if(valid) anim_idle.on_draw(camera, position.x, position.y);
        else{
            anim_explode.on_draw(camera, position.x + explode_render_offset.x, position.y + explode_render_offset.y);
        }
        Bullet::on_draw(camera);
    }

private:
    Animation anim_idle;
    Animation anim_explode;
    Vector2 explode_render_offset;
};