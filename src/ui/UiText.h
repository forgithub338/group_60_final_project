#ifndef UITEXT_H
#define UITEXT_H
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>

// 把文字放大畫出來。內建字型只有 8 像素高，放大 2～4 倍剛好有像素風。
// flags 跟 al_draw_text 一樣：0 = 靠左、ALLEGRO_ALIGN_CENTRE = 置中、ALLEGRO_ALIGN_RIGHT = 靠右
// shadow = true 時會先畫一層黑色影子，字在亮的背景上也看得清楚
void drawTextScaled(const ALLEGRO_FONT* font, ALLEGRO_COLOR color, float x, float y, 
                    float scale, int flags, const char* text, bool shadow = true);

#endif