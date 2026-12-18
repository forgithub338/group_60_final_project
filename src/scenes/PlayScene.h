#ifndef PLAYSCENE_H
#define PLAYSCENE_H
#include "Scene.h"
#include "Player.h"
#include "Monster.h"
#include "Bear.h"
#include "Gatherable.h"    
#include "Crafting.h"
#include "TileMap.h"
#include "Camera.h"
#include "NPC.h"
#include "Quest.h"
#include "NpcDialogue.h"
#include "DialogueBox.h"
#include "InventoryPanel.h"
#include "CraftingPanel.h"
#include "Hud.h"
#include "RunStats.h"
#include "CheatMode.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_font.h>
#include <string>
#include <vector>

enum class MapId { Village, Wilds };


class PlayScene : public Scene {
public:
    PlayScene(const ALLEGRO_FONT* font, int screenW, int screenH, RunStats& stats);
    ~PlayScene() override;

    void handleEvent(const ALLEGRO_EVENT& ev) override;
    void update(double dt) override;
    void draw() override;

protected:
    void onResume() override;

private:
    void drawHud();
    void playerAttack();
    void updateGathering(double dt);

    // 合成：站在鍛造台 / 煉丹爐旁邊按 E（或 R）打開合成介面
    // station / area 是「輸出用」的指標：不需要知道是哪個台子時可以不給（預設 nullptr）
    bool nearbyStation(Station* station = nullptr, Rect* area = nullptr);
    void tryOpenCrafting();
    void handleCraftEvent(const ALLEGRO_EVENT& ev);   // 合成介面開著時的輸入
    void craftRecipe(int index);
    void useBagItem(const std::string& id);
    void handleBagEvent(const ALLEGRO_EVENT& ev);   // 背包開著時的輸入
    void eatPill();

    // map
    void loadMap(MapId id, char spawnCode);
    void moveWithCollision(Character& c, double dt);
    bool isBlocked(const Rect& r, const Rect& before) const;   // 牆 + 採集物
    void startPortal();
    void updateFade(double dt);
    void respawnInVillage();
    void drawWorld();

    // NPC & quest
    NPC* nearbyNpc();
    void talkTo(const NPC& npc);
    void finishDialogue();
    void drawNpcLabels();

    // 互動提示：靠近時頭上浮出 [E] 對話 / [E] 傳送 / [E] 採集
    // 同時靠近好幾個時的優先順序：NPC > 傳送門 > 採集物（跟按 E 實際做的事一樣）
    Gatherable* nearbyGatherable();
    void drawInteractPrompts();
    void drawPrompt(float worldCX, float worldTopY, const char* text, ALLEGRO_COLOR color);

    void setMessage(const std::string& text);

    void toggleCheatMode();
    bool handleCheatKey(int keycode);   // 是作弊鍵、而且處理掉了就回傳 true
    void doBreakthrough(bool guaranteed);   // K 鍵和作弊鍵 2 共用：突破 + 顯示結果

    const ALLEGRO_FONT* font; 
    int screenW, screenH;
    RunStats& stats;
    double victoryTimer = -1;

    Player player;
    ALLEGRO_BITMAP* playerImg[8] = {};
    std::vector<Monster> monsters;
    ALLEGRO_BITMAP* slimeImg[3] = {};
    ALLEGRO_BITMAP* wolfImg[7] = {};
    std::vector<Bear> bears;
    ALLEGRO_BITMAP* bearImg[7] = {};
    std::vector<Gatherable> gatherables;

    ALLEGRO_FONT* zhFont = nullptr;
    const ALLEGRO_FONT* uiFont() const { return zhFont ? zhFont : font; }
    std::vector<NPC> npcs;
    ALLEGRO_BITMAP* npcSprite[3] = {};   
    ALLEGRO_BITMAP* npcPortrait[3] = {};   
    SlimeQuest quest;
    DialogueBox dialogue;  
    DialogueAction pendingAction = DialogueAction::None;  
    TileMap map;
    ALLEGRO_BITMAP* gatherImg[4] = {};
    Camera camera;
    MapId currentMap = MapId::Village;

    // 換地圖的淡入淡出：Out = 畫面漸黑，In = 漸亮，None = 正常遊戲
    enum class Fade { None, Out, In};
    Fade fade = Fade::None;
    float fadeTimer = 0;
    MapId pendingMap = MapId::Village;

    double gatherSoundTimer = 0;

    std::string message;
    double messageTimer = 0;

    bool keys[ALLEGRO_KEY_MAX] = {};
    InventoryPanel bag;   // 按 I 打開的背包介面
    Hud hud;              // 左上角的生命 / 修為 / 裝備欄
    CraftingPanel crafting;   // 站在鍛造台 / 煉丹爐旁按 E 打開的合成介面
    CheatMode cheat;          // F1 作弊模式
    float normalSpeed = 0;    // 開兩倍速前的原本速度（關掉時還原）
};
#endif
