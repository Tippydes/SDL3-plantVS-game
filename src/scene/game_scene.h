#pragma once

#include <algorithm>
#include "scene.h"
#include "scene_manager.h"
#include "../src/status_bar.h"
#include "../src/bullet/bullet.h"
#include "../src/util.h"
#include "../src/platform.h"
#include "../src/text.h"
#include "../src/player/player.h"

extern SDL_Texture* tex_sky;
extern SDL_Texture* tex_hills;
extern SDL_Texture* tex_platform_large;
extern SDL_Texture* tex_platform_small;

extern SDL_Texture* tex_player_1_avatar;
extern SDL_Texture* tex_player_2_avatar;
extern SDL_Texture* tex_1P_winner;
extern SDL_Texture* tex_2P_winner;
extern SDL_Texture* tex_winner_bar;

extern MIX_Track* track_bgm_game;
extern MIX_Audio* ui_win;
extern MIX_Mixer* mixer;

extern int win_width;
extern int win_height;
extern bool is_debug;
extern Player* player_1;
extern Player* player_2;

extern SDL_Renderer* renderer;
extern std::vector<Platform> platforms;
extern Camera main_camera;
extern SceneManager scene_manager;

class GameScene : public Scene
{
public:
    GameScene() = default;
    ~GameScene() = default;

    void on_enter(){
        is_game_over = false;
        is_slide_out_started = false;

        rect_tex_winner_bar.x = -tex_winner_bar->w;
        rect_tex_winner_bar.y = (win_height - tex_winner_bar->h) / 2;
        SDL_GetTextureSize(tex_winner_bar, &rect_tex_winner_bar.w, &rect_tex_winner_bar.h);
        pos_x_tex_winner_bar_dst = (win_width - tex_winner_bar->w) / 2;

        rect_tex_winner_text.x = rect_tex_winner_bar.x;
        rect_tex_winner_text.y = (win_height - tex_1P_winner->h) / 2;
        SDL_GetTextureSize(tex_1P_winner, &rect_tex_winner_text.w, &rect_tex_winner_text.h);
        pos_x_tex_winner_text_dst = (win_width - tex_1P_winner->w) / 2;

        timer_winner_slide_in.restart();
        timer_winner_slide_in.set_wait_time(2500);
        timer_winner_slide_in.set_one_shot(true);
        timer_winner_slide_in.set_callback([&]()
            {
                is_slide_out_started = true;
            });

        timer_winner_slide_out.restart();
        timer_winner_slide_out.set_wait_time(1000);
        timer_winner_slide_out.set_one_shot(true);
        timer_winner_slide_out.set_callback([&]()
            {
                scene_manager.switch_to(SceneManager::SceneType::Menu);
            });

        player_1->set_position(200, 50);
        player_2->set_position(975, 35);

        SDL_GetTextureSize(tex_sky, &rect_sky.w, &rect_sky.h);
        SDL_GetTextureSize(tex_hills, &rect_hills.w, &rect_hills.h);

        rect_sky.x = (win_width - rect_sky.w) / 2;
        rect_sky.y = (win_height - rect_sky.h) / 2;

        rect_hills.x = (win_width - rect_hills.w) / 2;
        rect_hills.y = (win_height - rect_hills.h) / 2;

        platforms.resize(4);
        Platform& large_platform = platforms[0];
        large_platform.texture = tex_platform_large;
        large_platform.render_position.x = 122;
        large_platform.render_position.y = 455;
        SDL_GetTextureSize(large_platform.texture, &large_platform.render_position.w, &large_platform.render_position.h);
        large_platform.shape.y = large_platform.render_position.y + 60;
        large_platform.shape.left = large_platform.render_position.x + 30;
        large_platform.shape.right = large_platform.render_position.x + large_platform.render_position.w - 30;

        Platform& small_platform_1 = platforms[1];
        small_platform_1.texture = tex_platform_small;
        small_platform_1.render_position.x = 170;
        small_platform_1.render_position.y = 360;
        SDL_GetTextureSize(small_platform_1.texture, &small_platform_1.render_position.w, &small_platform_1.render_position.h);
        small_platform_1.shape.y = small_platform_1.render_position.y + small_platform_1.render_position.h / 2;
        small_platform_1.shape.left = small_platform_1.render_position.x + 40;
        small_platform_1.shape.right = small_platform_1.render_position.x + small_platform_1.render_position.w - 40;

        Platform& small_platform_2 = platforms[2];
        small_platform_2.texture = tex_platform_small;
        small_platform_2.render_position.x = 855;
        small_platform_2.render_position.y = 360;
        SDL_GetTextureSize(small_platform_2.texture, &small_platform_2.render_position.w, &small_platform_2.render_position.h);
        small_platform_2.shape.y = small_platform_2.render_position.y + small_platform_2.render_position.h / 2;
        small_platform_2.shape.left = small_platform_2.render_position.x + 40;
        small_platform_2.shape.right = small_platform_2.render_position.x + small_platform_2.render_position.w - 40;

        Platform& small_platform_3 = platforms[3];
        small_platform_3.texture = tex_platform_small;
        small_platform_3.render_position.x = 515;
        small_platform_3.render_position.y = 225;
        SDL_GetTextureSize(small_platform_3.texture, &small_platform_3.render_position.w, &small_platform_3.render_position.h);
        small_platform_3.shape.y = small_platform_3.render_position.y + small_platform_3.render_position.h / 2;
        small_platform_3.shape.left = small_platform_3.render_position.x + 40;
        small_platform_3.shape.right = small_platform_3.render_position.x + small_platform_3.render_position.w - 40;

        status_bar_1P.set_avatar(tex_player_1_avatar);
        status_bar_2P.set_avatar(tex_player_2_avatar);

        status_bar_1P.set_position(235, 625);
        status_bar_2P.set_position(675, 625);

        SDL_PropertiesID props = SDL_CreateProperties();
        SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
        MIX_PlayTrack(track_bgm_game, props);
    }
    void on_update(int delta){
        player_1->on_update(delta);
        player_2->on_update(delta);

        main_camera.on_update(delta);

        bullets.erase(std::remove_if(
            bullets.begin(), bullets.end(),
            [](const Bullet* bullet)
            {
                bool deletable = bullet->check_can_remove();
                if(deletable) delete bullet;
                return deletable;
            }),
            bullets.end());

        for (Bullet* bullet : bullets)
        {
            bullet->on_update(delta);
        }

        const Vector2& player_1_position = player_1->get_position();
        const Vector2& player_2_position = player_2->get_position();

        if(player_1_position.y > win_height + 100){
            player_1->set_hp(0);
        }
        if(player_2_position.y > win_height + 100){
            player_2->set_hp(0);
        }
        if(player_1->get_hp() <= 0 || player_2->get_hp() <= 0){
            if(!is_game_over){
                winner = player_1->get_hp() <= 0 ? 0 : 1;
                MIX_PauseTrack(track_bgm_game);
                MIX_PlayAudio(mixer, ui_win);
            }
            is_game_over = true;
        }

        status_bar_1P.set_hp(player_1->get_hp());
        status_bar_1P.set_mp(player_1->get_mp());
        status_bar_2P.set_hp(player_2->get_hp());
        status_bar_2P.set_mp(player_2->get_mp());

        if(is_game_over){
            rect_tex_winner_bar.x += speed_winner_bar * delta;
            rect_tex_winner_text.x += speed_winner_text * delta;

            if(!is_slide_out_started){
                timer_winner_slide_in.on_update(delta);
                if(rect_tex_winner_bar.x > pos_x_tex_winner_bar_dst) rect_tex_winner_bar.x = pos_x_tex_winner_bar_dst;
                if(rect_tex_winner_text.x > pos_x_tex_winner_text_dst) rect_tex_winner_text.x = pos_x_tex_winner_text_dst;
            }
            else timer_winner_slide_out.on_update(delta);
        }
        
    }

    void on_draw(const Camera& camera)
    {
        RenderTextureCamera(camera, tex_sky, NULL, &rect_sky);
        RenderTextureCamera(camera, tex_hills, NULL, &rect_hills);

        for (const Platform& p : platforms)
        {
            p.on_draw(camera);
        }

        if(is_debug){
            Text text;
            text.set_color({255, 0, 0, 255});
            text.set_text("Debug Mode");
            text.on_draw(10, 10);
        }

        player_1->on_draw(camera);
        player_2->on_draw(camera);

        for (Bullet* bullet : bullets)
        {
            bullet->on_draw(camera);
        }

        if(is_game_over){
            RenderTextureCamera(camera, tex_winner_bar, NULL, &rect_tex_winner_bar);
            RenderTextureCamera(camera, winner ? tex_1P_winner : tex_2P_winner, NULL, &rect_tex_winner_text);
        }
        else{
            status_bar_1P.on_draw();
            status_bar_2P.on_draw();
        }
    }
    void on_input(const SDL_Event& event){
        player_1->on_input(event);
        player_2->on_input(event);
        if(event.type == SDL_EVENT_KEY_UP){
            switch (event.key.key)
            {
            case SDLK_ESCAPE:
                scene_manager.switch_to(SceneManager::SceneType::Menu);
                MIX_PauseTrack(track_bgm_game);
                break;
            case SDLK_Q:
                is_debug = !is_debug;
                break;
            
            default:
                break;
            }
        }
    }

    void on_exit(){
        for (Bullet* bullet : bullets) delete bullet;
        bullets.clear();

        is_debug = false;
        is_game_over = false;
        is_slide_out_started = false;
        winner = 0;
        main_camera.reset_position();
    }

private:
    const float speed_winner_bar = 3.0f;
    const float speed_winner_text = 1.5f;

private:
    SDL_FRect rect_sky;
    SDL_FRect rect_hills;

    StatusBar status_bar_1P;
    StatusBar status_bar_2P;

    bool is_game_over = false;

    bool winner = 0;

    SDL_FRect rect_tex_winner_bar;
    SDL_FRect rect_tex_winner_text;
    int pos_x_tex_winner_bar_dst = 0;
    int pos_x_tex_winner_text_dst = 0;
    Timer timer_winner_slide_in;
    Timer timer_winner_slide_out;
    bool is_slide_out_started = false;
};