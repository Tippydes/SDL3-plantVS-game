#pragma once

#include "bullet.h"

extern MIX_Audio* snd_pea_break_1;
extern MIX_Audio* snd_pea_break_2;
extern MIX_Audio* snd_pea_break_3;
extern MIX_Audio* snd_pea_shoot_1;
extern MIX_Audio* snd_pea_shoot_2;
extern MIX_Audio* snd_pea_shoot_ex;
extern Atlas atlas_pea_break;
extern SDL_Texture* tex_pea;

extern MIX_Mixer* mixer;

class PeaBullet : public Bullet
{
public:
    PeaBullet(){
        size.x = 64, size.y = 64;

        damage = 10;

        SDL_GetTextureSize(tex_pea, &dstrect.w, &dstrect.h);
        anim_break.set_atlas(&atlas_pea_break);
        anim_break.set_interval(100);
        anim_break.set_loop(false);
        anim_break.set_callback([&](){can_remove = true; });
    }
    ~PeaBullet() = default;

    void on_collide()
    {
        Bullet::on_collide();
        switch(SDL_rand(3))
        {
            case 0:
                MIX_PlayAudio(mixer, snd_pea_break_1);
                break;
            case 1:
                MIX_PlayAudio(mixer, snd_pea_break_2);
                break;
            case 2:
                MIX_PlayAudio(mixer, snd_pea_break_3);
                break;
            default:
                break;
        }
    }

    void on_update(int delta)
    {
        position += velocity * (float)delta;
        dstrect.x = position.x, dstrect.y = position.y;

        if(!valid) anim_break.on_update(delta);
        if(check_if_exceeds_screen()) can_remove = true;
    }

    void on_draw(const Camera& camera) const
    {
        if(valid) RenderTextureCamera(camera, tex_pea, NULL, &dstrect);
        else anim_break.on_draw(camera, position.x, position.y);
        Bullet::on_draw(camera);
    }

private:
    Animation anim_break;
};