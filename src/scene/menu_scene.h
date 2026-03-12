#pragma once

#include "scene.h"
#include "scene_manager.h"
#include "../src/util.h"
#include <SDL3_mixer/SDL_mixer.h>

extern SDL_Texture* tex_menu_bg;
extern SDL_Renderer* renderer;
extern MIX_Mixer* mixer;
extern MIX_Track* track_bgm_menu;
extern SceneManager scene_manager;
extern MIX_Audio* ui_confirm;

class MenuScene : public Scene
{
public:
    MenuScene() = default;

    ~MenuScene() = default;

    void on_enter(){
        SDL_GetTextureSize(tex_menu_bg, &rect_menu_bg.w, &rect_menu_bg.h);
        SDL_PropertiesID props = SDL_CreateProperties();
        SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
        MIX_PlayTrack(track_bgm_menu, props);
    }

    void on_update(int delta){

    }

    void on_draw(const Camera& camera){
        RenderTextureCamera(camera, tex_menu_bg, NULL, &rect_menu_bg);
    }

    void on_input(const SDL_Event& event){
        if(event.type == SDL_EVENT_KEY_UP){
            MIX_PlayAudio(mixer, ui_confirm);
            scene_manager.switch_to(SceneManager::SceneType::Selector);
        }
    }

    void on_exit(){
    
    }

private:
    SDL_FRect rect_menu_bg = {0, 0, 0, 0};
};