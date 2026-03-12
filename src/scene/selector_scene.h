#pragma once

#include "scene.h"
#include "scene_manager.h"
#include "../src/animation.h"
#include "../src/text.h"
#include "../src/util.h"
#include "../src/player/peashooter_player.h"
#include "../src/player/sunflower_player.h"
#include "../src/player/player_id.h"
#include <SDL3_mixer/SDL_mixer.h>

extern SDL_Texture* tex_selector_bg;
extern SDL_Texture* tex_selector_tip;
extern SDL_Texture* tex_1P_selector_btn_idle_right;
extern SDL_Texture* tex_1P_selector_btn_down_right;
extern SDL_Texture* tex_2P_selector_btn_idle_right;
extern SDL_Texture* tex_2P_selector_btn_down_right;
extern SDL_Texture* tex_peashooter_selector_bg_right;
extern SDL_Texture* tex_sunflower_selector_bg_right;
extern SDL_Texture* tex_VS;
extern SDL_Texture* tex_1P;
extern SDL_Texture* tex_2P;
extern SDL_Texture* tex_1P_desc;
extern SDL_Texture* tex_2P_desc;
extern SDL_Texture* tex_gravestone_right;

extern SDL_Texture* tex_player_1_avatar;
extern SDL_Texture* tex_player_2_avatar;

extern Atlas atlas_peashooter_idle_right;
extern Atlas atlas_sunflower_idle_right;

extern SDL_Texture* tex_avatar_peashooter;
extern SDL_Texture* tex_avatar_sunflower;

extern MIX_Audio* ui_switch;
extern MIX_Track* track_bgm_menu;

extern SDL_Renderer* renderer;
extern SDL_Window* window;
extern SceneManager scene_manager;
extern MIX_Mixer* mixer;
extern int win_width;
extern int win_height;
extern Player* player_1;
extern Player* player_2;
class SelectorScene : public Scene
{
public:
    SelectorScene() = default;
    ~SelectorScene() = default;

    void on_enter(){
        animation_peashooter.set_atlas(&atlas_peashooter_idle_right);
        animation_sunflower.set_atlas(&atlas_sunflower_idle_right);
        animation_peashooter.set_interval(100);
        animation_sunflower.set_interval(100);

        static const int OFFEST_X = 50;

        SDL_GetTextureSize(tex_VS, &rect_VS.w, &rect_VS.h);
        SDL_GetTextureSize(tex_1P, &rect_1P.w, &rect_1P.h);
        SDL_GetTextureSize(tex_2P, &rect_2P.w, &rect_2P.h);
        SDL_GetTextureSize(tex_1P_desc, &rect_1P_desc.w, &rect_1P_desc.h);
        SDL_GetTextureSize(tex_2P_desc, &rect_2P_desc.w, &rect_2P_desc.h);
        SDL_GetTextureSize(tex_gravestone_right, &rect_gravestone_1P.w, &rect_gravestone_1P.h);
        SDL_GetTextureSize(tex_gravestone_right, &rect_gravestone_2P.w, &rect_gravestone_2P.h);
        SDL_GetTextureSize(tex_selector_tip, &rect_tip.w, &rect_tip.h);
        SDL_GetTextureSize(atlas_peashooter_idle_right.get_tex(0), &rect_animation_1P.w, &rect_animation_1P.h);
        SDL_GetTextureSize(atlas_sunflower_idle_right.get_tex(0), &rect_animation_2P.w, &rect_animation_2P.h);
        SDL_GetTextureSize(tex_1P_selector_btn_idle_right, &rect_selector_1P_btn_left.w, &rect_selector_1P_btn_left.h);
        SDL_GetTextureSize(tex_1P_selector_btn_idle_right, &rect_selector_1P_btn_right.w, &rect_selector_1P_btn_right.h);
        SDL_GetTextureSize(tex_2P_selector_btn_idle_right, &rect_selector_2P_btn_left.w, &rect_selector_2P_btn_left.h);
        SDL_GetTextureSize(tex_2P_selector_btn_idle_right, &rect_selector_2P_btn_right.w, &rect_selector_2P_btn_right.h);
        SDL_GetTextureSize(tex_selector_bg, &rect_selector_bg.w, &rect_selector_bg.h);

        rect_VS.x = (win_width - rect_VS.w) / 2;
        rect_VS.y = (win_height - rect_VS.h) / 2;
        rect_tip.x = (win_width - rect_tip.w) / 2;
        rect_tip.y = win_height - 125;
        rect_1P.x = (win_width / 2 - rect_1P.w) / 2 - OFFEST_X;
        rect_1P.y = 35;
        rect_2P.x = win_width / 2 + (win_width / 2 - rect_2P.w) / 2 + OFFEST_X;
        rect_2P.y = rect_1P.y;
        rect_1P_desc.x = (win_width / 2 - rect_1P_desc.w) / 2 - OFFEST_X;
        rect_1P_desc.y = win_height - 150;
        rect_2P_desc.x = win_width / 2 + (win_width / 2 - rect_2P_desc.w) / 2 + OFFEST_X;
        rect_2P_desc.y = rect_1P_desc.y;
        rect_gravestone_1P.x = (win_width / 2 - rect_gravestone_1P.w) / 2 - OFFEST_X;
        rect_gravestone_1P.y = rect_1P.y + rect_1P.h + 35;
        rect_gravestone_2P.x = win_width / 2 + (win_width / 2 - rect_gravestone_2P.w) / 2 + OFFEST_X;
        rect_gravestone_2P.y = rect_gravestone_1P.y;
        rect_animation_1P.x = (win_width / 2 - rect_animation_1P.w) / 2 - OFFEST_X;
        rect_animation_1P.y = rect_gravestone_1P.y + 80;
        rect_animation_2P.x = win_width / 2 + (win_width / 2 - rect_animation_2P.w) / 2 + OFFEST_X;
        rect_animation_2P.y = rect_animation_1P.y;
        rect_1P_name.y = rect_animation_1P.y + 155;
        rect_2P_name.y = rect_1P_name.y;
        rect_selector_1P_btn_left.x = rect_gravestone_1P.x - rect_selector_1P_btn_left.w;
        rect_selector_1P_btn_left.y = rect_gravestone_1P.y + (rect_gravestone_1P.h - rect_selector_1P_btn_left.h) / 2;
        rect_selector_1P_btn_right.x = rect_gravestone_1P.x + rect_gravestone_1P.w;
        rect_selector_1P_btn_right.y = rect_selector_1P_btn_left.y;
        rect_selector_2P_btn_left.x = rect_gravestone_2P.x - rect_selector_2P_btn_left.w;
        rect_selector_2P_btn_left.y = rect_selector_1P_btn_left.y;
        rect_selector_2P_btn_right.x = rect_gravestone_2P.x + rect_gravestone_2P.w;
        rect_selector_2P_btn_right.y = rect_selector_2P_btn_left.y;

        str_peashooter_name.set_text("婉豆射手");
        str_sunflower_name.set_text("龙日葵");

        
    }

    void on_update(int delta){
        animation_peashooter.on_update(delta);
        animation_sunflower.on_update(delta);

        tex_selector_1P_background = (player_type_2 == PlayerType::Peashooter) ? tex_peashooter_selector_bg_right : tex_sunflower_selector_bg_right;
        tex_selector_2P_background = (player_type_1 == PlayerType::Peashooter) ? tex_peashooter_selector_bg_right : tex_sunflower_selector_bg_right;

        SDL_GetTextureSize(tex_selector_1P_background, &rect_selector_1P_bg.w, &rect_selector_1P_bg.h);
        SDL_GetTextureSize(tex_selector_2P_background, &rect_selector_2P_bg.w, &rect_selector_2P_bg.h);
        selector_background_scroll_offest_x += 1.0f;
        if(selector_background_scroll_offest_x >= rect_selector_1P_bg.w){
            selector_background_scroll_offest_x = 0;
        }

    }

    void on_draw(const Camera& camera)
    {
        RenderTextureCamera(camera, tex_selector_bg, NULL, &rect_selector_bg);

        rect_selector_1P_bg.x = selector_background_scroll_offest_x - rect_selector_1P_bg.w;
        rect_selector_1P_bg.y = 0;
        RenderTextureCamera(camera, tex_selector_1P_background, NULL, &rect_selector_1P_bg);
        rect_selector_1P_bg.x = selector_background_scroll_offest_x;
        rect_selector_1P_bg.w -= selector_background_scroll_offest_x;
        SDL_FRect src_rect_1P = {0, 0, rect_selector_1P_bg.w, rect_selector_1P_bg.h};
        RenderTextureCamera(camera, tex_selector_1P_background, &src_rect_1P, &rect_selector_1P_bg);

        rect_selector_2P_bg.x = win_width - selector_background_scroll_offest_x;
        rect_selector_2P_bg.y = 0;
        RenderTextureCamera(camera, tex_selector_2P_background, NULL, &rect_selector_2P_bg);
        rect_selector_2P_bg.x = win_width - rect_selector_2P_bg.w;
        rect_selector_2P_bg.w -= selector_background_scroll_offest_x;
        SDL_FRect src_rect_2P = {selector_background_scroll_offest_x, 0, rect_selector_2P_bg.w, rect_selector_2P_bg.h};
        RenderTextureCamera(camera, tex_selector_2P_background, &src_rect_2P, &rect_selector_2P_bg);
        
        
        RenderTextureCamera(camera, tex_VS, NULL, &rect_VS);
        RenderTextureCamera(camera, tex_1P, NULL, &rect_1P);
        RenderTextureCamera(camera, tex_2P, NULL, &rect_2P);
        RenderTextureCamera(camera, tex_gravestone_right, NULL, &rect_gravestone_1P);
        RenderTextureRotatedCamera(camera, tex_gravestone_right, NULL, &rect_gravestone_2P, 0, NULL, SDL_FLIP_HORIZONTAL);

        switch (player_type_1)
        {
        case PlayerType::Peashooter:
            animation_peashooter.on_draw(camera, rect_animation_1P.x, rect_animation_1P.y);
            rect_1P_name.x = rect_gravestone_1P.x + (rect_gravestone_1P.w - str_peashooter_name.get_width()) / 2;
            Rendertext_shaded(rect_1P_name.x, rect_1P_name.y, str_peashooter_name);
            break;
        case PlayerType::Sunflower:
            animation_sunflower.on_draw(camera, rect_animation_1P.x, rect_animation_1P.y);
            rect_1P_name.x = rect_gravestone_1P.x + (rect_gravestone_1P.w - str_sunflower_name.get_width()) / 2;
            Rendertext_shaded(rect_1P_name.x, rect_1P_name.y, str_sunflower_name);
            break;
        default:
            break;
        }

        switch (player_type_2)
        {
        case PlayerType::Peashooter:
            animation_peashooter.on_draw(camera, rect_animation_2P.x, rect_animation_2P.y);
            rect_2P_name.x = rect_gravestone_2P.x + (rect_gravestone_2P.w - str_peashooter_name.get_width()) / 2;
            Rendertext_shaded(rect_2P_name.x, rect_2P_name.y, str_peashooter_name);
            break;
        case PlayerType::Sunflower:
            animation_sunflower.on_draw(camera, rect_animation_2P.x, rect_animation_2P.y);
            rect_2P_name.x = rect_gravestone_2P.x + (rect_gravestone_2P.w - str_sunflower_name.get_width()) / 2;
            Rendertext_shaded(rect_2P_name.x, rect_2P_name.y, str_sunflower_name);
            break;
        default:
            break;
        }

        RenderTextureRotatedCamera(camera, is_btn_1P_left_down ? tex_1P_selector_btn_down_right : tex_1P_selector_btn_idle_right, NULL, &rect_selector_1P_btn_left, 0, NULL, SDL_FLIP_HORIZONTAL);
        RenderTextureCamera(camera, is_btn_1P_right_down ? tex_1P_selector_btn_down_right : tex_1P_selector_btn_idle_right, NULL, &rect_selector_1P_btn_right);
        RenderTextureRotatedCamera(camera, is_btn_2P_left_down ? tex_2P_selector_btn_down_right : tex_2P_selector_btn_idle_right, NULL, &rect_selector_2P_btn_left, 0, NULL, SDL_FLIP_HORIZONTAL);
        RenderTextureCamera(camera, is_btn_2P_right_down ? tex_2P_selector_btn_down_right : tex_2P_selector_btn_idle_right, NULL, &rect_selector_2P_btn_right);
        
        RenderTextureCamera(camera, tex_1P_desc, NULL, &rect_1P_desc);
        RenderTextureCamera(camera, tex_2P_desc, NULL, &rect_2P_desc);
        
        RenderTextureCamera(camera, tex_selector_tip, NULL, &rect_tip);


    }

    void on_input(const SDL_Event& event){
        if(event.type == SDL_EVENT_KEY_DOWN){
            switch (event.key.key)
            {
            case SDLK_A:
                is_btn_1P_left_down = true;
                break;
            case SDLK_D:
                is_btn_1P_right_down = true;
                break;
            case SDLK_LEFT:
                is_btn_2P_left_down = true;
                break;
            case SDLK_RIGHT:
                is_btn_2P_right_down = true;
                break;
            default:
                break;
            }
        }
        if(event.type == SDL_EVENT_KEY_UP){
            switch (event.key.key)
            {
            case SDLK_A:
                is_btn_1P_left_down = false;
                player_type_1 = (PlayerType)(((int)PlayerType::Invalid + (int)player_type_1 - 1) % (int)PlayerType::Invalid);
                MIX_PlayAudio(mixer, ui_switch);
                break;
            case SDLK_D:
                is_btn_1P_right_down = false;
                player_type_1 = (PlayerType)(((int)player_type_1 + 1) % (int)PlayerType::Invalid);
                MIX_PlayAudio(mixer, ui_switch);
                break;
            case SDLK_LEFT:
                is_btn_2P_left_down = false;
                player_type_2 = (PlayerType)(((int)PlayerType::Invalid + (int)player_type_2 - 1) % (int)PlayerType::Invalid);
                MIX_PlayAudio(mixer, ui_switch);
                break;
            case SDLK_RIGHT:
                is_btn_2P_right_down = false;
                player_type_2 = (PlayerType)(((int)player_type_2 + 1) % (int)PlayerType::Invalid);
                MIX_PlayAudio(mixer, ui_switch);
                break;
            case SDLK_RETURN:
                scene_manager.switch_to(SceneManager::SceneType::Game);
                MIX_PlayAudio(mixer, ui_switch);
                MIX_PauseTrack(track_bgm_menu);
                break;
            default:
                break;
            }
        }
    }

    void on_exit()
    {
        switch (player_type_1)
        {
        case PlayerType::Peashooter:
            player_1 = new PeashooterPlayer();
            tex_player_1_avatar = tex_avatar_peashooter;
            break;
        case PlayerType::Sunflower:
            player_1 = new SunflowerPlayer();
            tex_player_1_avatar = tex_avatar_sunflower;
            break;
        default:
            break;
        }
        player_1->set_id(PlayerID::P1);
        switch (player_type_2)
        {
        case PlayerType::Peashooter:
            player_2 = new PeashooterPlayer(false);
            tex_player_2_avatar = tex_avatar_peashooter;
            break;
        case PlayerType::Sunflower:
            player_2 = new SunflowerPlayer(false);
            tex_player_2_avatar = tex_avatar_sunflower;
            break;
        default:
            break;
        }
        player_2->set_id(PlayerID::P2);
    }

private:
    enum class PlayerType
    {
        Peashooter = 0,
        Sunflower,
        Invalid
    };

private:
    SDL_FRect rect_VS;
    SDL_FRect rect_tip;
    SDL_FRect rect_1P;
    SDL_FRect rect_2P;
    SDL_FRect rect_1P_desc;
    SDL_FRect rect_2P_desc;
    SDL_FRect rect_1P_name;
    SDL_FRect rect_2P_name;
    SDL_FRect rect_animation_1P;
    SDL_FRect rect_animation_2P;
    SDL_FRect rect_gravestone_1P;
    SDL_FRect rect_gravestone_2P;
    SDL_FRect rect_selector_1P_btn_left;
    SDL_FRect rect_selector_1P_btn_right;
    SDL_FRect rect_selector_2P_btn_left;
    SDL_FRect rect_selector_2P_btn_right;
    SDL_FRect rect_selector_1P_bg;
    SDL_FRect rect_selector_2P_bg;
    SDL_FRect rect_selector_bg = {0, 0, 0, 0};

    Animation animation_peashooter;
    Animation animation_sunflower;
    
    PlayerType player_type_1 = PlayerType::Peashooter;
    PlayerType player_type_2 = PlayerType::Sunflower;

    Text str_peashooter_name;
    Text str_sunflower_name;

    float selector_background_scroll_offest_x = 0;
    SDL_Texture* tex_selector_1P_background = nullptr;
    SDL_Texture* tex_selector_2P_background = nullptr;

    bool is_btn_1P_left_down = false;
    bool is_btn_1P_right_down = false;
    bool is_btn_2P_left_down = false;
    bool is_btn_2P_right_down = false;

private:
    void Rendertext_shaded(int x, int y, Text& text){
        text.set_color({45, 45, 45, 255});
        text.on_draw(x + 3, y + 3);
        text.set_color({255, 255, 255, 255});
        text.on_draw(x, y);
    }
};