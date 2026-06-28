#ifndef HARITA_H
#define HARITA_H

#include <SDL2/SDL.h>

typedef struct {
    int grid[12][12];
    int tileBoyut;
} Harita;

void haritaIlkLe(Harita* h);
void haritaCiz(SDL_Renderer* renderer, Harita* h);

#endif