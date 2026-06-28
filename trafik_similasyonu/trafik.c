#include "trafik.h"

void trafikIlkLe(TrafikIsigi* t, int x, int y) {
    t->x = x; t->y = y; t->durum = 0; t->sure = 0; t->yogunluk = 0;
    t->ambulansVarMi = false; 
    t->zamanModu = 0; 
}

void trafikIsigiGuncelle(TrafikIsigi* t) {
    t->sure++;
    
    // Gece/Gündüz Otomatik Geçiş (600 frame = 10 saniye)
    t->zamanModu = (t->sure / 600) % 2; 

    // Yapay Zeka: Yoğunluk varsa yeşil süresi uzar
    int limit = (t->yogunluk > 2) ? 300 : 150; 
    
    // Ambulans Varsa Işığı YEŞİL YAP
    if (t->ambulansVarMi) {
        t->durum = 1;
    } else if (t->sure % limit == 0) { // Limit dolunca değişim
        t->durum = (t->durum == 0) ? 1 : 0;
    }
}

void trafikIsigiCiz(SDL_Renderer* ren, TrafikIsigi* t) {
    SDL_Rect kutu = {t->x, t->y, 20, 50};
    SDL_SetRenderDrawColor(ren, 50, 50, 50, 255);
    SDL_RenderFillRect(ren, &kutu);
    
    // Işık rengi (Kırmızı/Yeşil)
    SDL_SetRenderDrawColor(ren, (t->durum == 0 ? 255 : 0), (t->durum == 1 ? 255 : 0), 0, 255);
    SDL_Rect lamba = {t->x + 5, t->durum == 0 ? t->y + 5 : t->y + 25, 10, 10};
    SDL_RenderFillRect(ren, &lamba);
}