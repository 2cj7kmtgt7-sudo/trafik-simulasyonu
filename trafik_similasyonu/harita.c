#include "harita.h"
#include <SDL2/SDL.h>

void haritaIlkLe(Harita* h) {}
void haritaCiz(SDL_Renderer* ren, Harita* h) {
    // Yeşil Zemin
    SDL_SetRenderDrawColor(ren, 34, 139, 34, 255);
    SDL_RenderClear(ren);

    // Yollar
    SDL_SetRenderDrawColor(ren, 50, 50, 50, 255);
    SDL_Rect yatayYol = {0, 265, 600, 70};
    SDL_RenderFillRect(ren, &yatayYol);
    SDL_Rect dikeyYol = {265, 0, 70, 600};
    SDL_RenderFillRect(ren, &dikeyYol);
}