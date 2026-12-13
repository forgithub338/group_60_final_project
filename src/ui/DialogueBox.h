#ifndef DIALOGUE_BOX_H
#define DIALOGUE_BOX_H
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <string>
#include <vector>

// 畫面下方的對話框：頭像 + 名字 + 一句一句、一個字一個字跑出來的文字。
//
// 用法（PlayScene 裡）：
//   dialogue.open("李長老", 頭像圖, {"第一句", "第二句"});
//   按 E → if (dialogue.next()) { 整段講完了，做該做的事 }
//   每幀 dialogue.update(dt); 畫面最上層 dialogue.draw(...)
class DialogueBox {
public:
    explicit DialogueBox(const ALLEGRO_FONT* font) : font(font) {}
    
    void open(const std::string& speaker, ALLEGRO_BITMAP* portrait, const std::vector<std::string>& lines);
    bool isOpen() const { return open_; }

    // 按 E 時呼叫：
    //   字還在跑 → 直接顯示整句；
    //   整句已經顯示 → 換下一句；
    //   已經是最後一句 → 關掉對話框並回傳 true（代表「整段講完了」）
    bool next();
    void update(double dt);
    void draw(int screenW, int screenH) const;

private:
    std::vector<std::string> wrap(const std::string& text, float maxWidth) const;

    const ALLEGRO_FONT* font;
    bool open_ = false;
    std::string speaker;
    ALLEGRO_BITMAP* portrait = nullptr;
    std::vector<std::string> lines;
    int lineIndex = 0;
    float shownChars = 0;
    float blinkTimer = 0;
};

#endif