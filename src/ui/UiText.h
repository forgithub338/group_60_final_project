#ifndef UITEXT_H
#define UITEXT_H
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>

// 把文字放大畫出來。
// 有中文字型（assets/fonts/Cubic_11.ttf）時，用中文像素字型畫，中文、英文都能顯示；
// 載入失敗才退回內建 8 像素英文字型，放大 scale 倍（像素風）。
// 不管用哪一種字型，文字都會畫在「內建字型放大 scale 倍」的那一格高度裡（垂直置中），
// 所以原本排好的位置不用改。
// flags 跟 al_draw_text 一樣：0 = 靠左、ALLEGRO_ALIGN_CENTRE = 置中、ALLEGRO_ALIGN_RIGHT = 靠右
// shadow = true 時會先畫一層黑色影子，字在亮的背景上也看得清楚
void drawTextScaled(const ALLEGRO_FONT* font, ALLEGRO_COLOR color, float x, float y, 
                    float scale, int flags, const char* text, bool shadow = true);

// 拿到「跟內建字型放大 scale 倍差不多大」的中文字型（Cubic 11）。
// Cubic 11 是像素字型，只有 11 的倍數（11、22、33、44、55）最清楚，所以會挑最接近的那個大小。
// 字型第一次用到才載入，之後重複使用；載入失敗回傳 nullptr（呼叫的人要自己退回內建字型）。
const ALLEGRO_FONT* zhFontFor(float scale);

// 遊戲結束時呼叫一次，把上面載入的字型都釋放掉（Game::~Game 裡）
void destroyZhFonts();

#endif
