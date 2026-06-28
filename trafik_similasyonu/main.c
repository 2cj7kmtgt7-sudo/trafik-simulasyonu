#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "harita.h"
#include "araba.h"
#include "trafik.h"

#define MAX_ARABA 6

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* win = SDL_CreateWindow("Pro Simülasyon - Full", 100, 100, 600, 600, 0);
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, 0);
    
    Harita h; haritaIlkLe(&h);
    TrafikIsigi t; trafikIlkLe(&t, 275, 275);
    Araba oyuncu; arabaIlkLe(&oyuncu, 50, 50, 0);
    
    Araba trafik[MAX_ARABA];
    for(int i = 0; i < 3; i++) arabaIlkLe(&trafik[i], i*100.0f, 290.0f, 0);
    arabaIlkLe(&trafik[3], 290.0f, 0.0f, 1);
    for(int i = 4; i < MAX_ARABA; i++) arabaIlkLe(&trafik[i], 290.0f, i*100.0f, 0);

    bool run = true; SDL_Event e;
    static bool kazaOldu = false;
    int havaDurumu = 0; 
    int frameSayac = 0;

    while(run) {
        while(SDL_PollEvent(&e)) {
            if(e.type == SDL_QUIT) run = false;
            if(e.type == SDL_KEYDOWN) {
                if(e.key.keysym.sym == SDLK_a) t.ambulansVarMi = !t.ambulansVarMi;
                if(e.key.keysym.sym == SDLK_w) {
                    havaDurumu = (havaDurumu + 1) % 3;
                    printf("[SİSTEM] Hava: %s\n", (havaDurumu==0 ? "Güneşli" : (havaDurumu==1 ? "Yağmurlu" : "Karlı")));
                    fflush(stdout);
                }
            }
        }
        
        trafikIsigiGuncelle(&t);
        arabaHareketEttir(&oyuncu, SDL_GetKeyboardState(NULL), &h);
        
        float hiz = (havaDurumu == 0) ? 2.0f : 1.0f;
        for(int i = 0; i < MAX_ARABA; i++) {
            if (i < 3) { trafik[i].x += hiz; if(trafik[i].x > 600) trafik[i].x = 0; }
            else { trafik[i].y += hiz; if(trafik[i].y > 600) trafik[i].y = 0; }

            float dist = ((trafik[i].x - oyuncu.x)*(trafik[i].x - oyuncu.x)) + ((trafik[i].y - oyuncu.y)*(trafik[i].y - oyuncu.y));
            if (dist < 100) { if (!kazaOldu) { printf("[UYARI] KAZA YAPTINIZ!\n"); fflush(stdout); kazaOldu = true; } }
            else kazaOldu = false;
        }

        // TAM EKSİKSİZ TERMİNAL GÜNCELLEMESİ
        if (frameSayac++ % 100 == 0) {
            printf("[İSTATİSTİK] Süre: %d | Işık: %s | Amb: %s | Zaman: %s | Hava: %s | GPS(X:%.1f, Y:%.1f)\n", 
                t.sure/60, (t.durum==1 ? "YEŞİL" : "KIRMIZI"), (t.ambulansVarMi ? "VAR" : "YOK"), 
                (t.zamanModu==1 ? "GECE" : "GÜN"), (havaDurumu==0 ? "GÜNEŞ" : (havaDurumu==1 ? "YAĞMUR" : "KAR")),
                oyuncu.x, oyuncu.y);
            fflush(stdout);
        }

        // ÇİZİM
        if (t.zamanModu == 1) SDL_SetRenderDrawColor(ren, 20, 20, 40, 255); else SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
        SDL_RenderClear(ren);

        haritaCiz(ren, &h);
        trafikIsigiCiz(ren, &t);
        for(int i = 0; i < MAX_ARABA; i++) arabaCiz(ren, &trafik[i], false);
        arabaCiz(ren, &oyuncu, true);

        if(havaDurumu == 1) { SDL_SetRenderDrawColor(ren, 200, 200, 255, 150); for(int i=0; i<100; i++) SDL_RenderDrawLine(ren, rand()%600, rand()%600, rand()%600, rand()%600); }
        else if(havaDurumu == 2) { SDL_SetRenderDrawColor(ren, 255, 255, 255, 200); for(int i=0; i<50; i++) { SDL_Rect k = {rand()%600, rand()%600, 4, 4}; SDL_RenderFillRect(ren, &k); } }
        
        // DASHBOARD
        SDL_Rect p = {400, 10, 190, 150}; SDL_SetRenderDrawColor(ren, 100, 100, 100, 200); SDL_RenderFillRect(ren, &p);
        SDL_Rect isik = {410, 20, 20, 20}; SDL_SetRenderDrawColor(ren, (t.durum == 1 ? 0 : 255), (t.durum == 1 ? 255 : 0), 0, 255); SDL_RenderFillRect(ren, &isik);
        if(t.ambulansVarMi) { SDL_Rect a = {440, 20, 20, 20}; SDL_SetRenderDrawColor(ren, 0, 0, 255, 255); SDL_RenderFillRect(ren, &a); }
        if(t.zamanModu == 1) { SDL_Rect g = {470, 20, 20, 20}; SDL_SetRenderDrawColor(ren, 255, 255, 0, 255); SDL_RenderFillRect(ren, &g); }
        if(havaDurumu != 0) { SDL_Rect hBox = {500, 20, 20, 20}; SDL_SetRenderDrawColor(ren, 200, 200, 255, 255); SDL_RenderFillRect(ren, &hBox); }
        
        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }
    SDL_DestroyRenderer(ren); SDL_DestroyWindow(win); SDL_Quit();
    return 0;
}