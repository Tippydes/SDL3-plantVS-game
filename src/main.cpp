#include "scene/scene.h"
#include "scene/game_scene.h"
#include "scene/menu_scene.h"
#include "scene/scene_manager.h"
#include "scene/selector_scene.h"
#include "bullet/bullet.h"
#include "atlas.h"
#include "util.h"
#include "animation.h"
#include "platform.h"
#include "player/player.h"
#include "bullet/bullet.h"

#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>

SDL_Window* window = NULL;
SDL_Renderer* renderer = NULL;
MIX_Mixer* mixer = NULL;

bool running = true;
bool is_debug = false;
Scene* game_scene = nullptr;
Scene* menu_scene = nullptr;
Scene* selector_scene = nullptr;
SceneManager scene_manager;
Player* player_1 = nullptr;
Player* player_2 = nullptr;
Camera main_camera;
int win_width;
int win_height;

SDL_Color textColor;
std::vector<Platform> platforms;
std::vector<Bullet*> bullets;

TTF_Font* font;

SDL_Texture* tex_player_1_avatar;
SDL_Texture* tex_player_2_avatar;

SDL_Texture* tex_menu_bg;

SDL_Texture* tex_VS;
SDL_Texture* tex_1P;
SDL_Texture* tex_2P;
SDL_Texture* tex_1P_desc;
SDL_Texture* tex_2P_desc;
SDL_Texture* tex_gravestone_right;
SDL_Texture* tex_selector_tip;
SDL_Texture* tex_selector_bg;
SDL_Texture* tex_1P_selector_btn_idle_right;
SDL_Texture* tex_1P_selector_btn_down_right;
SDL_Texture* tex_2P_selector_btn_idle_right;
SDL_Texture* tex_2P_selector_btn_down_right;
SDL_Texture* tex_peashooter_selector_bg_right;
SDL_Texture* tex_sunflower_selector_bg_right;

SDL_Texture* tex_sky;
SDL_Texture* tex_hills;
SDL_Texture* tex_platform_large;
SDL_Texture* tex_platform_small;

SDL_Texture* tex_1P_cursor;
SDL_Texture* tex_2P_cursor;

SDL_Texture* tex_1P_winner;
SDL_Texture* tex_2P_winner;
SDL_Texture* tex_winner_bar;

SDL_Texture* tex_avatar_peashooter;
SDL_Texture* tex_avatar_sunflower;

SDL_Texture* tex_pea;
SDL_Texture* tex_roundrect;

Atlas atlas_peashooter_idle_right;
Atlas* atlas_peashooter_idle_right_white;
Atlas atlas_peashooter_run_right;
Atlas* atlas_peashooter_run_right_white;
Atlas atlas_peashooter_attack_ex_right;
Atlas* atlas_peashooter_attack_ex_right_white;
Atlas atlas_peashooter_die_right;

Atlas atlas_sunflower_idle_right;
Atlas* atlas_sunflower_idle_right_white;
Atlas atlas_sunflower_run_right;
Atlas* atlas_sunflower_run_right_white;
Atlas atlas_sunflower_attack_ex_right;
Atlas* atlas_sunflower_attack_ex_right_white;
Atlas atlas_sunflower_die_right;

Atlas atlas_pea_break;
Atlas atlas_sun;
Atlas atlas_sun_explode;
Atlas atlas_sun_ex;
Atlas atlas_sun_ex_explode;
Atlas atlas_sun_text;

Atlas atlas_run_effect;
Atlas atlas_jump_effect;
Atlas atlas_land_effect;

MIX_Track* track_bgm_menu;
MIX_Track* track_bgm_game;
MIX_Audio* bgm_menu;
MIX_Audio* bgm_game;
MIX_Audio* snd_pea_break_1;
MIX_Audio* snd_pea_break_2;
MIX_Audio* snd_pea_break_3;
MIX_Audio* snd_pea_shoot_1;
MIX_Audio* snd_pea_shoot_2;
MIX_Audio* snd_pea_shoot_ex;
MIX_Audio* snd_sun_explode;
MIX_Audio* snd_sun_explode_ex;
MIX_Audio* snd_sun_text;
MIX_Audio* ui_confirm;
MIX_Audio* ui_switch;
MIX_Audio* ui_win;

void load_game_resources(){
    font = TTF_OpenFont("res/IPix.ttf", 28.0f);
    if(!font){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "字体加载失败：%s", SDL_GetError());
    }
    textColor = {225, 255, 225, 255};

    SDL_GetWindowSize(window, &win_width, &win_height);
    
    tex_menu_bg = IMG_LoadTexture(renderer, "res/menu_background.png");
    tex_VS = IMG_LoadTexture(renderer, "res/VS.png");
    tex_1P = IMG_LoadTexture(renderer, "res/1P.png");
    tex_2P = IMG_LoadTexture(renderer, "res/2P.png");
    tex_1P_desc = IMG_LoadTexture(renderer, "res/1P_desc.png");
    tex_2P_desc = IMG_LoadTexture(renderer, "res/2P_desc.png");
    tex_gravestone_right = IMG_LoadTexture(renderer, "res/gravestone.png");
    tex_selector_tip = IMG_LoadTexture(renderer, "res/selector_tip.png");
    tex_selector_bg = IMG_LoadTexture(renderer, "res/selector_background.png");
    tex_1P_selector_btn_idle_right = IMG_LoadTexture(renderer, "res/1P_selector_btn_idle.png");
    tex_1P_selector_btn_down_right = IMG_LoadTexture(renderer, "res/1P_selector_btn_down.png");
    tex_2P_selector_btn_idle_right = IMG_LoadTexture(renderer, "res/2P_selector_btn_idle.png");
    tex_2P_selector_btn_down_right = IMG_LoadTexture(renderer, "res/2P_selector_btn_down.png");
    tex_peashooter_selector_bg_right = IMG_LoadTexture(renderer, "res/peashooter_selector_background.png");
    tex_sunflower_selector_bg_right = IMG_LoadTexture(renderer, "res/sunflower_selector_background.png");

    tex_sky = IMG_LoadTexture(renderer, "res/sky.png");
    tex_hills = IMG_LoadTexture(renderer, "res/hills.png");
    tex_platform_large = IMG_LoadTexture(renderer, "res/platform_large.png");
    tex_platform_small = IMG_LoadTexture(renderer, "res/platform_small.png");

    tex_1P_cursor = IMG_LoadTexture(renderer, "res/1P_cursor.png");
    tex_2P_cursor = IMG_LoadTexture(renderer, "res/2P_cursor.png");

    tex_pea = IMG_LoadTexture(renderer, "res/pea.png");

    tex_1P_winner = IMG_LoadTexture(renderer, "res/1P_winner.png");
    tex_2P_winner = IMG_LoadTexture(renderer, "res/2P_winner.png");
    tex_winner_bar = IMG_LoadTexture(renderer, "res/winner_bar.png");

    tex_avatar_peashooter = IMG_LoadTexture(renderer, "res/avatar_peashooter.png");
    tex_avatar_sunflower = IMG_LoadTexture(renderer, "res/avatar_sunflower.png");

    atlas_peashooter_idle_right.load_from_file("res/peashooter_idle_%d.png", 9);
    atlas_peashooter_run_right.load_from_file("res/peashooter_run_%d.png", 5);
    atlas_peashooter_attack_ex_right.load_from_file("res/peashooter_attack_ex_%d.png", 3);
    atlas_peashooter_die_right.load_from_file("res/peashooter_die_%d.png", 4);

    atlas_sunflower_idle_right.load_from_file("res/sunflower_idle_%d.png", 8);
    atlas_sunflower_run_right.load_from_file("res/sunflower_run_%d.png", 5);
    atlas_sunflower_attack_ex_right.load_from_file("res/sunflower_attack_ex_%d.png", 9);
    atlas_sunflower_die_right.load_from_file("res/sunflower_die_%d.png", 2);

    atlas_pea_break.load_from_file("res/pea_break_%d.png", 3);
    atlas_sun.load_from_file("res/sun_%d.png", 5);
    atlas_sun_explode.load_from_file("res/sun_explode_%d.png", 5);
    atlas_sun_ex.load_from_file("res/sun_ex_%d.png", 5);
    atlas_sun_ex_explode.load_from_file("res/sun_ex_explode_%d.png", 5);
    atlas_sun_text.load_from_file("res/sun_text_%d.png", 6);

    atlas_run_effect.load_from_file("res/run_effect_%d.png", 4);
    atlas_jump_effect.load_from_file("res/jump_effect_%d.png", 5);
    atlas_land_effect.load_from_file("res/land_effect_%d.png", 2);

    atlas_peashooter_idle_right_white = atlas_peashooter_idle_right.clone_as_white();
    atlas_peashooter_run_right_white = atlas_peashooter_run_right.clone_as_white();
    atlas_peashooter_attack_ex_right_white = atlas_peashooter_attack_ex_right.clone_as_white();
    atlas_sunflower_idle_right_white = atlas_sunflower_idle_right.clone_as_white();
    atlas_sunflower_run_right_white = atlas_sunflower_run_right.clone_as_white();
    atlas_sunflower_attack_ex_right_white = atlas_sunflower_attack_ex_right.clone_as_white();

    track_bgm_menu = MIX_CreateTrack(mixer);
    track_bgm_game = MIX_CreateTrack(mixer);
    
    bgm_game = MIX_LoadAudio(mixer ,"res/bgm_game.mp3", false);
    MIX_SetTrackAudio(track_bgm_game, bgm_game);
    bgm_menu = MIX_LoadAudio(mixer ,"res/bgm_menu.mp3", false);
    MIX_SetTrackAudio(track_bgm_menu, bgm_menu);

    snd_pea_break_1 = MIX_LoadAudio(mixer ,"res/pea_break_1.mp3", false);
    snd_pea_break_2 = MIX_LoadAudio(mixer ,"res/pea_break_2.mp3", false);
    snd_pea_break_3 = MIX_LoadAudio(mixer ,"res/pea_break_3.mp3", false);
    snd_pea_shoot_1 = MIX_LoadAudio(mixer ,"res/pea_shoot_1.mp3", false);
    snd_pea_shoot_2 = MIX_LoadAudio(mixer ,"res/pea_shoot_2.mp3", false);
    snd_pea_shoot_ex = MIX_LoadAudio(mixer ,"res/pea_shoot_ex.mp3", false);
    snd_sun_explode = MIX_LoadAudio(mixer ,"res/sun_explode.mp3", false);
    snd_sun_explode_ex = MIX_LoadAudio(mixer ,"res/sun_explode_ex.mp3", false);
    snd_sun_text = MIX_LoadAudio(mixer ,"res/sun_text.mp3", false);
    
    ui_confirm = MIX_LoadAudio(mixer ,"res/ui_confirm.wav", false);
    ui_switch = MIX_LoadAudio(mixer ,"res/ui_switch.wav", false);
    ui_win = MIX_LoadAudio(mixer ,"res/ui_win.wav", false);
    
    tex_roundrect = CreateRoundedRectTexture(renderer);
}

static void cleanup_resources()
{
    // Stop and free any remaining bullets
    for (Bullet* bullet : bullets) delete bullet;
    bullets.clear();

    // Scenes and player objects are owned by main
    delete menu_scene;
    menu_scene = nullptr;
    delete game_scene;
    game_scene = nullptr;
    delete selector_scene;
    selector_scene = nullptr;
    delete player_1;
    player_1 = nullptr;
    delete player_2;
    player_2 = nullptr;

    // Audio cleanup
    MIX_DestroyMixer(mixer);
    if (snd_pea_break_1) MIX_DestroyAudio(snd_pea_break_1);
    if (snd_pea_break_2) MIX_DestroyAudio(snd_pea_break_2);
    if (snd_pea_break_3) MIX_DestroyAudio(snd_pea_break_3);
    if (snd_pea_shoot_1) MIX_DestroyAudio(snd_pea_shoot_1);
    if (snd_pea_shoot_2) MIX_DestroyAudio(snd_pea_shoot_2);
    if (snd_pea_shoot_ex) MIX_DestroyAudio(snd_pea_shoot_ex);
    if (snd_sun_explode) MIX_DestroyAudio(snd_sun_explode);
    if (snd_sun_explode_ex) MIX_DestroyAudio(snd_sun_explode_ex);
    if (snd_sun_text) MIX_DestroyAudio(snd_sun_text);
    if (ui_confirm) MIX_DestroyAudio(ui_confirm);
    if (ui_switch) MIX_DestroyAudio(ui_switch);
    if (ui_win) MIX_DestroyAudio(ui_win);
    if (bgm_game) MIX_DestroyAudio(bgm_game);
    if (bgm_menu) MIX_DestroyAudio(bgm_menu);

    if (track_bgm_menu) MIX_DestroyTrack(track_bgm_menu);
    if (track_bgm_game) MIX_DestroyTrack(track_bgm_game);
    if (mixer) MIX_DestroyMixer(mixer);
    MIX_Quit();

    if (font) {
        TTF_CloseFont(font);
        font = nullptr;
    }
    TTF_Quit();

    // Texture cleanup
    SDL_DestroyTexture(tex_menu_bg);
    SDL_DestroyTexture(tex_VS);
    SDL_DestroyTexture(tex_1P);
    SDL_DestroyTexture(tex_2P);
    SDL_DestroyTexture(tex_1P_desc);
    SDL_DestroyTexture(tex_2P_desc);
    SDL_DestroyTexture(tex_gravestone_right);
    SDL_DestroyTexture(tex_selector_tip);
    SDL_DestroyTexture(tex_selector_bg);
    SDL_DestroyTexture(tex_1P_selector_btn_idle_right);
    SDL_DestroyTexture(tex_1P_selector_btn_down_right);
    SDL_DestroyTexture(tex_2P_selector_btn_idle_right);
    SDL_DestroyTexture(tex_2P_selector_btn_down_right);
    SDL_DestroyTexture(tex_peashooter_selector_bg_right);
    SDL_DestroyTexture(tex_sunflower_selector_bg_right);

    SDL_DestroyTexture(tex_sky);
    SDL_DestroyTexture(tex_hills);
    SDL_DestroyTexture(tex_platform_large);
    SDL_DestroyTexture(tex_platform_small);

    SDL_DestroyTexture(tex_1P_cursor);
    SDL_DestroyTexture(tex_2P_cursor);

    SDL_DestroyTexture(tex_1P_winner);
    SDL_DestroyTexture(tex_2P_winner);
    SDL_DestroyTexture(tex_winner_bar);

    SDL_DestroyTexture(tex_avatar_peashooter);
    SDL_DestroyTexture(tex_avatar_sunflower);

    SDL_DestroyTexture(tex_pea);

    SDL_DestroyTexture(tex_roundrect);

    // Atlas cleanup
    atlas_peashooter_idle_right.clear();
    atlas_peashooter_run_right.clear();
    atlas_peashooter_attack_ex_right.clear();
    atlas_peashooter_die_right.clear();

    atlas_sunflower_idle_right.clear();
    atlas_sunflower_run_right.clear();
    atlas_sunflower_attack_ex_right.clear();
    atlas_sunflower_die_right.clear();

    atlas_pea_break.clear();
    atlas_sun.clear();
    atlas_sun_explode.clear();
    atlas_sun_ex.clear();
    atlas_sun_ex_explode.clear();
    atlas_sun_text.clear();

    atlas_run_effect.clear();
    atlas_jump_effect.clear();
    atlas_land_effect.clear();

    delete atlas_peashooter_idle_right_white;
    atlas_peashooter_idle_right_white = nullptr;
    delete atlas_peashooter_run_right_white;
    atlas_peashooter_run_right_white = nullptr;
    delete atlas_peashooter_attack_ex_right_white;
    atlas_peashooter_attack_ex_right_white = nullptr;
    delete atlas_sunflower_idle_right_white;
    atlas_sunflower_idle_right_white = nullptr;
    delete atlas_sunflower_run_right_white;
    atlas_sunflower_run_right_white = nullptr;
    delete atlas_sunflower_attack_ex_right_white;
    atlas_sunflower_attack_ex_right_white = nullptr;

    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);

    SDL_Quit();
}

int main(int argc, char* argv[]){
    
    const int FPS = 60;
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        SDL_Log(" SDL init falid : %s\n", SDL_GetError());
        return -1;
    }
    if (!MIX_Init()){
        SDL_LogError(SDL_LOG_CATEGORY_AUDIO, "无法初始化 SDL_mixer: %s", SDL_GetError());
    }
    if(TTF_Init() == -1){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL_ttf初始化失败：%s\n", SDL_GetError());
    }

    window = SDL_CreateWindow("植物明星大乱斗", 1280, 720, SDL_WINDOW_OPENGL);
    if (!window) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "create window fail: %s", SDL_GetError());
    }
    renderer = SDL_CreateRenderer(window, NULL);
    if(!renderer){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "渲染器创建失败:%s", SDL_GetError());
    }
    mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
    if(!mixer){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "音频设备打开失败：%s\n", SDL_GetError());
    }

    load_game_resources();

    menu_scene = new MenuScene();
    game_scene = new GameScene();
    selector_scene = new SelectorScene();
    
    scene_manager.set_current_scene(menu_scene);

    Uint64 perfFreq = SDL_GetPerformanceFrequency(); // CPU性能计数器帧率
    Uint64 frameStart = SDL_GetPerformanceCounter(); // 每帧开始时间
    while(running){
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT) {
                running = 0;
            }
            scene_manager.on_input(event);
        }
        
        static Uint64 lastUpdateTime = SDL_GetPerformanceCounter();
        Uint64 currentUpdateTime = SDL_GetPerformanceCounter();
        float deltaTime = (currentUpdateTime - lastUpdateTime) / (float)perfFreq;
        scene_manager.on_update((int)(deltaTime * 1000));
        lastUpdateTime = currentUpdateTime;

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        scene_manager.on_draw(main_camera);

        SDL_RenderPresent(renderer);

        Uint64 frameEnd = SDL_GetPerformanceCounter();// 每帧开始记录时间
        float frameTime = (frameEnd - frameStart) / (float)perfFreq;//每帧结束耗时（秒）
        // 若每帧耗时 < 1/60秒（≈16.67ms），则延时补足
        if(frameTime < 1.0f / FPS){
            SDL_Delay((Uint32)((1.0f / FPS - frameTime) * 1000));
        }
    }
    
    cleanup_resources();
    return 0;
}
