#pragma once

#include <SDL3/SDL.h>
#include "camera.h"

extern SDL_Renderer* renderer;

// 整数版：画实心圆
void SDL_RenderFillCircle(const Camera& camera, int cx, int cy, int r)
{
    cx -= camera.GetPosition().x;
    cy -= camera.GetPosition().y;
    int x = r, y = 0;
    int err = 1 - x;

    while (x >= y) {
        SDL_RenderLine(renderer, cx - x, cy + y, cx + x, cy + y);
        SDL_RenderLine(renderer, cx - x, cy - y, cx + x, cy - y);
        SDL_RenderLine(renderer, cx - y, cy + x, cx + y, cy + x);
        SDL_RenderLine(renderer, cx - y, cy - x, cx + y, cy - x);
        y++;
        if (err < 0) {
            err += 2 * y + 1;
        } else {
            x--;
            err += 2 * (y - x + 1);
        }
    }
}

void RenderTextureCamera(const Camera& camera, SDL_Texture* texture, const SDL_FRect* srcRect, const SDL_FRect* dstRect){
    if(!texture) return;
    SDL_FRect adjusted_dst = *dstRect;
    adjusted_dst.x -= camera.GetPosition().x;
    adjusted_dst.y -= camera.GetPosition().y;
    SDL_RenderTexture(renderer, texture, srcRect, &adjusted_dst);

}

void RenderTextureCamera(const Camera& camera, SDL_Texture* texture, const float x, const float y){
    if(!texture) return;
    SDL_FRect dstrect;
    dstrect.x = x - camera.GetPosition().x;
    dstrect.y = y - camera.GetPosition().y;
    SDL_GetTextureSize(texture, &dstrect.w, &dstrect.h);
    SDL_RenderTexture(renderer, texture, NULL, &dstrect);

}

void RenderTextureRotatedCamera(const Camera& camera, SDL_Texture* texture, const SDL_FRect* srcRect, const SDL_FRect* dstRect, double angle, const SDL_FPoint* center, SDL_FlipMode flip){
    if(!texture) return;
    SDL_FRect adjusted_dst = *dstRect;
    adjusted_dst.x -= camera.GetPosition().x;
    adjusted_dst.y -= camera.GetPosition().y;
    SDL_RenderTextureRotated(renderer, texture, srcRect, &adjusted_dst, angle, center, flip);
}

void RenderLineCamera(const Camera& camera, const float x1, const float y1, const float x2, const float y2){
    SDL_RenderLine(renderer, x1 - camera.GetPosition().x, y1 - camera.GetPosition().y, x2 - camera.GetPosition().x, y2 - camera.GetPosition().y);
}

void RenderRectCamera(const Camera& camera, const SDL_FRect rect){
    SDL_FRect dstrect = rect;
    dstrect.x -= camera.GetPosition().x;
    dstrect.y -= camera.GetPosition().y;

    SDL_RenderRect(renderer, &dstrect);
}

float max(float a, float b){
    return a > b ? a : b;
}

float min(float a, float b){
    return a < b ? a : b;
}

SDL_Texture* CreateWhiteSilhouetteFromSurface(SDL_Renderer* renderer, SDL_Surface* surface) {
    // 1. 创建一份 Surface 的副本，确保格式是 ARGB8888 以便操作
    SDL_Surface* temp = SDL_ConvertSurface(surface, SDL_PIXELFORMAT_ARGB8888);
    
    // 2. 遍历像素
    SDL_LockSurface(temp);
    const SDL_PixelFormatDetails* details = SDL_GetPixelFormatDetails(temp->format);
    Uint32* pixels = (Uint32*)temp->pixels;
    int pixelCount = temp->w * temp->h;

    for (int i = 0; i < pixelCount; i++) {
        Uint8 r, g, b, a;
        SDL_GetRGBA(pixels[i], details, NULL, &r, &g, &b, &a);
        if (a > 0) {
            // 只要不是全透明，全部设为白色
            pixels[i] = SDL_MapRGBA(details, NULL, 255, 255, 255, a);
        }
    }
    SDL_UnlockSurface(temp);

    // 3. 生成纹理
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, temp);
    SDL_DestroySurface(temp); // 释放副本
    return tex;
}

SDL_Texture* CreateRoundedRectTexture(SDL_Renderer* renderer) {
    const int size = 32;
    const int r = 8; // 圆角半径
    
    // 1. 创建一个带透明度的 Surface
    SDL_Surface* surface = SDL_CreateSurface(size, size, SDL_PIXELFORMAT_RGBA32);
    SDL_FillSurfaceRect(surface, NULL, 0x00000000); // 填充全透明

    Uint32 white = SDL_MapRGBA(SDL_GetPixelFormatDetails(surface->format), NULL, 255, 255, 255, 255);
    Uint32* pixels = (Uint32*)surface->pixels;

    // 2. 算法绘制圆角矩形
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            bool draw = true;
            // 检查四个角是否在圆角半径内
            if (x < r && y < r) { // 左上
                if ((x - r) * (x - r) + (y - r) * (y - r) > r * r) draw = false;
            } else if (x > size - r - 1 && y < r) { // 右上
                if ((x - (size - r - 1)) * (x - (size - r - 1)) + (y - r) * (y - r) > r * r) draw = false;
            } else if (x < r && y > size - r - 1) { // 左下
                if ((x - r) * (x - r) + (y - (size - r - 1)) * (y - (size - r - 1)) > r * r) draw = false;
            } else if (x > size - r - 1 && y > size - r - 1) { // 右下
                if ((x - (size - r - 1)) * (x - (size - r - 1)) + (y - (size - r - 1)) * (y - (size - r - 1)) > r * r) draw = false;
            }

            if (draw) {
                pixels[y * size + x] = white;
            }
        }
    }

    // 3. 转换为纹理并返回
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    return tex;
}