#pragma once

#include <functional>

class Timer
{
public:
    Timer() = default;
    ~Timer() = default;

    void restart(){
        pass_time = 0;
        shotted = false;
    }

    void set_wait_time(int ms){
        wait_time = ms;
    }

    void set_one_shot(bool flag){
        one_shot = flag;
    }

    void set_callback(std::function<void()> func){
        callback = func;
    }

    void pause(){
        paused = true;
    }

    void resume(){
        paused = false;
    }

    void on_update(int delta){
        if(paused || (one_shot && shotted)) return;
        pass_time += delta;
        if(pass_time >= wait_time){
            pass_time = 0;
            shotted = true;
            if(callback) callback();
        }
    }

private:
    int pass_time = 0;
    int wait_time = 0;
    bool paused = false;
    bool shotted = false;
    bool one_shot = false;
    std::function<void()> callback;
};