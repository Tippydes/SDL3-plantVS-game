#pragma once

#include <SDL3/SDL.h>
#include "util.h"

extern SDL_Renderer* renderer;
extern SDL_Texture* tex_roundrect;

class StatusBar
{
public:
    StatusBar() = default;
    ~StatusBar() = default;

    void set_avatar(SDL_Texture* tex)
    {
        tex_avatar = tex;
    }

    void set_position(float x, float  y)
    {
        dstrect.x = x, dstrect.y = y;
    }

    void set_hp(int val){
        hp = val;
    }

    void set_mp(int val){
        mp = val;
    }

    void on_draw(){
        SDL_GetTextureSize(tex_avatar, &dstrect.w, &dstrect.h);
        SDL_RenderTexture(renderer, tex_avatar, NULL, &dstrect);

        SDL_SetTextureColorMod(tex_roundrect, 5, 5, 5);
        SDL_FRect barrect = { dstrect.x + 100, dstrect.y + 10, width + 3 * 2, 26 };
        SDL_RenderTexture9Grid(renderer, tex_roundrect, NULL, 8, 8, 8, 8, 1.0f, &barrect);
        barrect = {dstrect.x + 100, dstrect.y + 45, barrect.w, barrect.h};
        SDL_RenderTexture9Grid(renderer, tex_roundrect, NULL, 8, 8, 8, 8, 1.0f, &barrect);
        
        SDL_SetTextureColorMod(tex_roundrect, 67, 67, 67);
        barrect = { dstrect.x + 100, dstrect.y + 10, width + 3, 23 };
        SDL_RenderTexture9Grid(renderer, tex_roundrect, NULL, 8, 8, 8, 8, 1.0f, &barrect);
        barrect = {dstrect.x + 100, dstrect.y + 45, barrect.w, barrect.h};
        SDL_RenderTexture9Grid(renderer, tex_roundrect, NULL, 8, 8, 8, 8, 1.0f, &barrect);


        float hp_bar_width = width * max(0, hp) / 100.0f;
        float mp_bar_width = width * min(100, mp) / 100.0f;
        barrect = {dstrect.x + 100, dstrect.y + 10, hp_bar_width + 3, 23};
        SDL_SetTextureColorMod(tex_roundrect, 197, 61, 67);
        SDL_RenderTexture9Grid(renderer, tex_roundrect, NULL, 8, 8, 8, 8, 1.0f, &barrect);

        barrect = {dstrect.x + 100, dstrect.y + 45, mp_bar_width + 3, 23};
        SDL_SetTextureColorMod(tex_roundrect, 83, 131, 195);
        SDL_RenderTexture9Grid(renderer, tex_roundrect, NULL, 8, 8, 8, 8, 1.0f, &barrect);
    }

private:
    const float width = 275;
    int hp = 0;
    int mp = 0;
    SDL_FRect dstrect;
    SDL_Texture* tex_avatar = nullptr;
};