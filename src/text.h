#pragma once

#include <SDL3_ttf/SDL_ttf.h>

extern TTF_Font* font;
extern SDL_Renderer* renderer;

class Text
{
public:
    Text() = default;
    ~Text() = default;

    void set_text(const char* new_text){
        text = new_text;
    }

    void set_color(SDL_Color new_color){
        color = new_color;
    }

    void on_draw(int x, int y){
        SDL_Surface* surface = TTF_RenderText_Solid(font, text, 0, color);
        if(surface){
            SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
            SDL_FRect rect;
            rect.x = x;
            rect.y = y;
            rect.w = surface->w;
            rect.h = surface->h;
            SDL_RenderTexture(renderer, texture, NULL, &rect);
            SDL_DestroyTexture(texture);
            SDL_DestroySurface(surface);
        }
    }

    int get_width(){
        SDL_Surface* surface = TTF_RenderText_Solid(font, text, 0, color);
        if(surface){
            int width = surface->w;
            SDL_DestroySurface(surface);
            return width;
        }
        return 0;
    }

    int get_height(){
        SDL_Surface* surface = TTF_RenderText_Solid(font, text, 0, color);
        if(surface){
            int height = surface->h;
            SDL_DestroySurface(surface);
            return height;
        }
        return 0;
    }

private:
    SDL_Color color = {255, 255, 255, 255};
    const char* text = "";
};