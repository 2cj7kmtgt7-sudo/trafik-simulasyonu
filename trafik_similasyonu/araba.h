#ifndef ARABA_H
#define ARABA_H

#include <SDL2/SDL.h>
#include <stdbool.h>

typedef struct {
    float x, y;
    bool duruyor;
    int tip; // <--- BU SATIR EKSİKTİ, BUNU EKLE
} Araba;

// Fonksiyon imzasını yeni parametreyle eşleştiriyoruz
void arabaIlkLe(Araba* a, float x, float y, int tip);
void arabaCiz(SDL_Renderer* ren, Araba* a, bool oyuncuMu);
void arabaHareketEttir(Araba* a, const Uint8* keys, void* h);

#endif