#ifndef SCENE_H
#define SCENE_H
#include <allegro5/allegro.h>

enum class SceneId { None, Menu, About, Play, Death, Victory, Resume, Quit };

// 所有場景的共同父類別（抽象類別，不能直接 new 一個 Scene）
// 每個場景只要負責三件事：處理輸入、更新、畫圖。
// 要換場景時，場景「不自己切換」，而是呼叫 changeTo() 留一張紙條，
// 由 Game 在事件處理完之後讀紙條、刪掉舊場景、建立新場景。
// （如果場景在自己的函式裡把自己 delete 掉，函式後半段就會用到已釋放的記憶體）
class Scene {
public:
    virtual ~Scene() {}
    virtual void handleEvent(const ALLEGRO_EVENT& ev) = 0;
    virtual void update(double dt) = 0;
    virtual void draw() = 0;

    SceneId nextScene() const { return next; }
    void resume() { next = SceneId::None; onResume(); }

protected:
    void changeTo(SceneId id) { next = id; }
    virtual void onResume() {}

private:
    SceneId next = SceneId::None;
};

#endif