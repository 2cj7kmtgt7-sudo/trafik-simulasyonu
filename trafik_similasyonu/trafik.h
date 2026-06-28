#ifndef TRAFIK_H
#define TRAFIK_H
#include <SDL2/SDL.h>
#include <stdbool.h>

typedef struct {
    int x, y;
    int durum; 
    int sure;
    int yogunluk;
    bool ambulansVarMi;
    int zamanModu;
} TrafikIsigi;

void trafikIlkLe(TrafikIsigi* t, int x, int y);
void trafikIsigiGuncelle(TrafikIsigi* t);
void trafikIsigiCiz(SDL_Renderer* ren, TrafikIsigi* t);
#endif