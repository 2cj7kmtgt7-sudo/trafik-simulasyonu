#include "araba.h"

void arabaIlkLe(Araba* a, float x, float y, int tip) { 
    a->x = x; a->y = y; a->tip = tip; a->duruyor = false; 
}

void arabaCiz(SDL_Renderer* ren, Araba* a, bool oyuncuMu) {
    SDL_Rect r = {(int)a->x, (int)a->y, 20, 20};
    if(a->tip == 1) SDL_SetRenderDrawColor(ren, 0, 0, 255, 255); // Ambulans Mavi
    else SDL_SetRenderDrawColor(ren, 255, 255, 0, 255); // Normal Sarı
    SDL_RenderFillRect(ren, &r);
}

void arabaHareketEttir(Araba* a, const Uint8* keys, void* h) {
    if (keys[SDL_SCANCODE_UP]) a->y -= 3.0f;
    if (keys[SDL_SCANCODE_DOWN]) a->y += 3.0f;
    if (keys[SDL_SCANCODE_LEFT]) a->x -= 3.0f;
    if (keys[SDL_SCANCODE_RIGHT]) a->x += 3.0f;
}