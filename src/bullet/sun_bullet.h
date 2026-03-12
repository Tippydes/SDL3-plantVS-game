#pragma once

#include "bullet.h"

extern Atlas atlas_sun;
extern Atlas atlas_sun_explode;
extern Camera main_camera;
extern MIX_Audio* snd_sun_explode;
extern MIX_Mixer* mixer;

class SunBullet : public Bullet
{
public:
    SunBullet()
    {
        size.x = 96, size.y = 96;
        damage = 20;
        anim_idle.set_atlas(&atlas_sun);
        anim_idle.set_interval(50);

        anim_explode.set_atlas(&atlas_sun_explode);
        anim_explode.set_interval(50);
        anim_explode.set_loop(false);
        anim_explode.set_callback([&](){ can_remove = true;});
        SDL_GetTextureSize(anim_idle.get_frame(), &dstrect.w, &dstrect.h);
        SDL_GetTextureSize(anim_explode.get_frame(), &offset_rect.w, &offset_rect.h);
        explode_render_offset.x = (dstrect.w - offset_rect.w) / 2.0f;
        explode_render_offset.y = (dstrect.h - offset_rect.h) / 2.0f;
    }
    ~SunBullet() = default;

    void on_collide(){
        Bullet::on_collide();
        main_camera.shake(5, 250);
        MIX_PlayAudio(mixer, snd_sun_explode);
    }

    void on_update(int delta)
    {
        if(valid){
            velocity.y += gravity * delta;
            position += velocity * (float)delta;
        }

        if(!valid)anim_explode.on_update(delta);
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
    const float gravity = 1e-3f;

private:
    Animation anim_idle;
    Animation anim_explode;
    Vector2 explode_render_offset;
    SDL_FRect offset_rect;
};