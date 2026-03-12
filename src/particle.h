#pragma once

#include "vector2.h"
#include "atlas.h"
#include "util.h"

class Particle
{
public:
    Particle() = default;
    Particle(const Vector2& position, Atlas* atlas, int lifespan)
        : position(position), atlas(atlas), lifespan(lifespan) { }
    ~Particle() = default;

    void set_atlas(Atlas* new_atlas)
    {
        atlas = new_atlas;
    }

    void set_position(const Vector2& new_position)
    {
        position = new_position;
    }

    void set_lifespan(int ms)
    {
        lifespan = ms;
    }

    bool check_valid() const
    {
        return valid;
    }

    void on_update(int delta)
    {
        timer += delta;
        if(timer >= lifespan)
        {
            timer = 0;
            idx_frame++;
            if(idx_frame >= atlas->get_size())
            {
                idx_frame = atlas->get_size() - 1;
                valid = false;
            }
        }
    }

    void on_draw(const Camera& camera) const
    {
        RenderTextureCamera(camera, atlas->get_tex(idx_frame), position.x, position.y);
    }

private:
    int timer = 0;      // 粒子动画播放定时器
    int lifespan = 0;   // 单帧粒子动画持续时长
    int idx_frame = 0;  // 当前正在播放的动画帧
    Vector2 position;
    bool valid = true;
    Atlas* atlas = nullptr;
};