#pragma once

#include <string>
#include <vector>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "util.h"

extern SDL_Renderer* renderer;

class Atlas
{
public:
    Atlas() = default;
    ~Atlas() = default;

    void load_from_file(std::string path, int num){
        this->path = path;
        this->num = num;
        tex_list.clear();
        tex_list.resize(num);
        
        char path_file[256];
        for (int i = 0; i < num; i++)
        {
            snprintf(path_file, sizeof(path_file), path.c_str(), i + 1);
            tex_list[i] = IMG_LoadTexture(renderer, path_file);
            if (!tex_list[i]) {
                SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to load texture: %s", path_file);
            }
        }
    }

    void clear(){
        for (int i = 0; i < tex_list.size(); i++)
        {
            SDL_DestroyTexture(tex_list[i]);
        }
        tex_list.clear();
    }

    int get_size(){
        return (int)tex_list.size();
    }

    SDL_Texture* get_tex(int idx){
        if(idx < 0 || idx >= tex_list.size()){
            SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Atlas索引越界: %d", idx);
            return nullptr;
        }
        return tex_list[idx];
    }

    void add_tex(SDL_Texture* tex){
        tex_list.push_back(tex);
    }

    Atlas* clone_as_white() {
        Atlas* white_atlas = new Atlas();
        char path_file[256];
        for (int i = 0; i < num; i++) {
            snprintf(path_file, sizeof(path_file), path.c_str(), i + 1);
            SDL_Surface* surf = IMG_Load(path_file);
            if (surf) {
                white_atlas->add_tex(CreateWhiteSilhouetteFromSurface(renderer, surf));
                SDL_DestroySurface(surf);
            }
        }
        return white_atlas;
    }

private:
    std::vector<SDL_Texture*> tex_list;
    std::string path;
    int num;
};