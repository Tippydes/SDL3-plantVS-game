#pragma once

#include "atlas.h"
#include <functional>
#include "camera.h"
#include "util.h"

class Animation
{
public:
    Animation() = default;
    ~Animation() = default;

    void reset(){
        timer = 0;
        idx_frame = 0;
    }

    void set_atlas(Atlas* new_atlas){
        reset();
        atlas = new_atlas;
    }

    void set_loop(bool flag){
        is_loop = flag;
    }

    void set_interval(int ms){
        interval = ms;
    }

    int get_idx_frame(){
        return idx_frame;
    }

    SDL_Texture* get_frame(){
        return atlas->get_tex(idx_frame);
    }

    bool check_finished(){
        if(is_loop) return false;
        return (idx_frame == atlas->get_size() - 1);
    }

    void on_update(int delta){
        timer += delta;
        if(timer > interval){
            timer = 0;
            idx_frame++;
            if(idx_frame >= atlas->get_size()){
                idx_frame = is_loop ? 0 : atlas->get_size() - 1;
                if(callback && !is_loop) callback();
            }
        }
    }

    void on_draw(const Camera& camera, float x, float y, bool is_facing_right) const
    {
        if(!atlas) return;
        SDL_Texture* tex = atlas->get_tex(idx_frame);
        if(!tex) return;
        SDL_FRect dst_rect = {x, y, 0, 0};
        SDL_GetTextureSize(tex, &dst_rect.w, &dst_rect.h);
        SDL_FlipMode flip = is_facing_right ? SDL_FLIP_NONE : SDL_FLIP_HORIZONTAL;
        RenderTextureRotatedCamera(camera, tex, NULL, &dst_rect, 0, NULL, flip);
    }

    void on_draw(const Camera& camera, float x, float y) const
    {
        if(!atlas) return;
        SDL_Texture* tex = atlas->get_tex(idx_frame);
        if(!tex) return;
        SDL_FRect dst_rect = {x, y, 0, 0};
        SDL_GetTextureSize(tex, &dst_rect.w, &dst_rect.h);
        RenderTextureCamera(camera, tex, NULL, &dst_rect);
    }

    void on_draw(const Camera& camera, float x, float y, bool is_facing_right, Atlas* white_atlas) const 
    {
        // 1. 先正常绘制原动画帧
        on_draw(camera, x, y, is_facing_right);

        if (white_atlas) {
            SDL_Texture* white_tex = white_atlas->get_tex(idx_frame);
            if (!white_tex) return;

            SDL_FRect dst_rect = {x, y, 0, 0};
            SDL_GetTextureSize(white_tex, &dst_rect.w, &dst_rect.h);
            
            // 设置透明度
            SDL_SetTextureAlphaMod(white_tex, 255);
            SDL_SetTextureBlendMode(white_tex, SDL_BLENDMODE_BLEND);

            SDL_FlipMode flip = is_facing_right ? SDL_FLIP_NONE : SDL_FLIP_HORIZONTAL;
            RenderTextureRotatedCamera(camera, white_tex, NULL, &dst_rect, 0, NULL, flip);
            
            // 重置 Alpha (以防污染其他绘制)
            SDL_SetTextureAlphaMod(white_tex, 255);
        }
    }
    
    void set_callback(std::function<void()> callback)
    {
        this->callback = callback;
    }

private:
    int timer = 0;         // 计时器
    int interval = 100;    // 帧间隔
    int idx_frame = 0;     // 帧索引
    bool is_loop = true;   // 是否循环
    Atlas* atlas = nullptr;
    std::function<void()> callback = nullptr;
};