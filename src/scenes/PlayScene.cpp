#include "PlayScene.h"
#include "Text.h"
#include "UiText.h"
#include "ItemDB.h"
#include "AudioManager.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace {
    struct MapInfo {
        const char* file;
        const char* name;
        MapId portalTo;
    };
    const MapInfo MAPS[] = {
        { "assets/maps/village.txt", TXT_MAP_VILLAGE, MapId::Wilds },
        { "assets/maps/wilds.txt",   TXT_MAP_WILDS,   MapId::Village },
    };
    const MapInfo& mapInfo(MapId id) { return MAPS[static_cast<int>(id)]; }
    
    constexpr float FADE_TIME = 0.35f;
    constexpr float STATION_REACH = 16;   // 離鍛造台 / 煉丹爐幾像素以內算「在合成區域裡」

    bool allLoaded(ALLEGRO_BITMAP* const* img, int n) {
        for (int i = 0; i < n; i++) if (!img[i]) return false;
        return true;
    }
}

PlayScene::PlayScene(const ALLEGRO_FONT* font, int screenW, int screenH, RunStats& stats) 
    : font(font), screenW(screenW), screenH(screenH), stats(stats), player(screenW / 2.0f - 16, screenH / 2.0f - 16), 
        zhFont(al_load_ttf_font("assets/fonts/Cubic_11.ttf", 22, 0)), dialogue(uiFont()), bag(screenW, screenH), crafting(screenW, screenH) {
    if (!zhFont) std::fprintf(stderr, "PlayScene: can't load assets/fonts/Cubic_11.ttf, Chinese text won't show\n");

    const char* playerFiles[8] = { "down_0", "down_1", "up_0", "up_1", "right_0", "right_1", "attack_0", "attack_1" };
    for (int i = 0; i < 8; i++) {
        playerImg[i] = al_load_bitmap(("assets/images/player/player_" + std::string(playerFiles[i]) + ".png").c_str());
        if (!playerImg[i]) std::fprintf(stderr, "PlayScene: can't load player_%s.png\n", playerFiles[i]);
    }
    if (allLoaded(playerImg, 8)) player.setFrames(playerImg);
    else std::fprintf(stderr, "PlayScene: some player images failed to load (check paths)\n");
    
    const char* slimeFiles[3] = { "idle", "squash", "jump"};
    for (int i=0;i<3;i++) {
        slimeImg[i] = al_load_bitmap(("assets/images/slime/slime_" + std::string(slimeFiles[i]) + ".png").c_str());
        if (!slimeImg[i]) std::fprintf(stderr, "PlayScene: can't load slime_%s.png\n", slimeFiles[i]);
    }
    
    const char* wolfFiles[7] = { "right_0", "right_1", "run", "attack_0", "attack_1", "down_0", "up_0" };
     for (int i = 0; i < 7; i++) {
        wolfImg[i] = al_load_bitmap(("assets/images/wolf/wolf_" + std::string(wolfFiles[i]) + ".png").c_str());
        if (!wolfImg[i]) std::fprintf(stderr, "PlayScene: can't load wolf_%s.png\n", wolfFiles[i]);
    }

    const char* bearFiles[7] = { "right_0", "right_1", "charge", "attack_0", "attack_1", "down_0", "up_0" };
    for (int i = 0; i < 7; i++) {
        bearImg[i] = al_load_bitmap(("assets/images/bear/bear_" + std::string(bearFiles[i]) + ".png").c_str());
        if (!bearImg[i]) std::fprintf(stderr, "PlayScene: can't load bear_%s.png\n", bearFiles[i]);
    }

    gatherImg[0] = al_load_bitmap("assets/images/mapObject/herb_bush.png");
    gatherImg[1] = al_load_bitmap("assets/images/mapObject/ore_vein.png");
    gatherImg[2] = al_load_bitmap("assets/images/mapObject/tree.png");
    gatherImg[3] = al_load_bitmap("assets/images/mapObject/fire_flower_plant.png");

    const char* npcFiles[3] = { "elder", "smith", "herbalist" };
    for (int i=0;i<3;i++) {
        npcSprite[i] = al_load_bitmap(("assets/images/npc/npc_" + std::string(npcFiles[i]) + ".png").c_str());
        npcPortrait[i] = al_load_bitmap(("assets/images/npc/portrait_" + std::string(npcFiles[i]) + ".png").c_str());
    }   

    loadMap(MapId::Village, '@');
}

PlayScene::~PlayScene() {
    for (ALLEGRO_BITMAP* b : playerImg) if (b) al_destroy_bitmap(b);
    for (ALLEGRO_BITMAP* b : slimeImg) if (b) al_destroy_bitmap(b);
    for (ALLEGRO_BITMAP* b : wolfImg) if (b) al_destroy_bitmap(b);
    for (ALLEGRO_BITMAP* b : bearImg) if (b) al_destroy_bitmap(b);
    for (ALLEGRO_BITMAP* b : gatherImg) if (b) al_destroy_bitmap(b);
    for (ALLEGRO_BITMAP* b : npcSprite) if (b) al_destroy_bitmap(b);
    for (ALLEGRO_BITMAP* b : npcPortrait) if (b) al_destroy_bitmap(b);
    if (zhFont) al_destroy_font(zhFont);
}

void PlayScene::handleEvent(const ALLEGRO_EVENT& ev) {
    // 背包開著：鍵盤、滑鼠都交給背包介面（對話框優先，所以要先確定沒在對話）
    if (bag.isOpen() && !dialogue.isOpen()) {
        handleBagEvent(ev);
        return;
    }
    // 合成介面開著：輸入都交給合成介面
    if (crafting.isOpen() && !dialogue.isOpen()) {
        handleCraftEvent(ev);
        return;
    }

    switch (ev.type) {
        case ALLEGRO_EVENT_KEY_DOWN:
            keys[ev.keyboard.keycode] = true;

            if (dialogue.isOpen()) {
                int k = ev.keyboard.keycode;
                if (k == ALLEGRO_KEY_E || k == ALLEGRO_KEY_SPACE || k == ALLEGRO_KEY_ENTER) {
                    if (dialogue.next()) finishDialogue();
                }
                break;
            }

            // 作弊模式開著時，先看是不是作弊鍵（1~8、C）；是的話就不再往下處理
            if (handleCheatKey(ev.keyboard.keycode)) break;

            switch (ev.keyboard.keycode) {
                case ALLEGRO_KEY_ESCAPE:
                    changeTo(SceneId::Menu); break;
                case ALLEGRO_KEY_Q:
                    playerAttack(); break;
                case ALLEGRO_KEY_K:
                    doBreakthrough(false);
                    break;
                case ALLEGRO_KEY_F1:   // 開 / 關作弊模式
                    toggleCheatMode();
                    break;
                case ALLEGRO_KEY_I:   // 打開背包（關掉在 handleBagEvent 裡）
                    bag.open();
                    break;
                case ALLEGRO_KEY_X:          
                    eatPill();
                    break;
                case ALLEGRO_KEY_E:
                   if (fade != Fade::None) break;
                   if (NPC* npc = nearbyNpc()) talkTo(*npc);
                   else if (map.onPortal(player.hitbox())) startPortal();
                   else if (nearbyStation()) tryOpenCrafting();
                   break;
            }
            break;
        case ALLEGRO_EVENT_KEY_UP:
            keys[ev.keyboard.keycode] = false;
            break;
    }
}

void PlayScene::handleBagEvent(const ALLEGRO_EVENT& ev) {
    // 按鍵狀態照樣記錄，不然在背包裡放開 W，關掉背包後主角會一直往上走
    if (ev.type == ALLEGRO_EVENT_KEY_DOWN) keys[ev.keyboard.keycode] = true;
    if (ev.type == ALLEGRO_EVENT_KEY_UP) keys[ev.keyboard.keycode] = false;

    if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
        if (ev.keyboard.keycode == ALLEGRO_KEY_X) {   // 背包開著也能直接吃丹藥
            eatPill();
            return;
        }
    }

    PanelAction action = bag.handleEvent(ev, player);
    switch (action.type) {
        case PanelActionType::Close:
            bag.close();
            break;
        case PanelActionType::UseItem:
            useBagItem(action.itemId);
            break;
        case PanelActionType::UnequipPill:
            if (player.unequipPill()) {
                AudioManager::play("ui_click");
                setMessage(TXT_MSG_PILL_BACK);
            }
            break;
        case PanelActionType::None:
            break;
    }
}

void PlayScene::playerAttack() {
    if (!player.tryAttack()) return;
    AudioManager::play("attack_swing");    

    Rect box = player.attackBox();
    for (Monster& m : monsters) {
        if (!m.isAlive() || !box.intersects(m.hitbox())) continue;
        m.takeDamage(player.attackPower());
        AudioManager::play("hit");    
        if (m.isDead()) { // 剛被打死：給修為、擲掉落
            stats.kills++;
            player.addCultivation(m.getCultivationReward());
            if (m.isType(MonsterType::Slime)) quest.onSlimeKilled();
            std::string text = textf(TXT_FMT_KILLED, m.getName(), m.getCultivationReward());
            for (const ItemStack& item : m.rollDrops()) {
                player.getInventory().add(item);
                text += textf(TXT_FMT_MONSTER_DROP, ItemDB::name(item.itemId).c_str(), item.count);
            }
            AudioManager::play("monster_die");
            setMessage(text);
        }
    }

    for (Bear& b : bears) {
        if (!b.isAlive() || !box.intersects(b.hitbox())) continue;
        b.takeDamage(player.attackPower());
        AudioManager::play("hit");    
        if (b.isDead()) { // 剛被打死：給修為、擲掉落
            stats.kills++;
            player.addCultivation(b.getCultivationReward());
            std::string text = textf(TXT_FMT_KILLED, b.getName(), b.getCultivationReward());
            for (const ItemStack& item : b.rollDrops()) {
                player.getInventory().add(item);
                text += textf(TXT_FMT_MONSTER_DROP, ItemDB::name(item.itemId).c_str(), item.count);
            }
            AudioManager::play("monster_die", 1.0f, 0.6f);
            setMessage(text);
        }
    }
}

void PlayScene::update(double dt) {
    stats.playTime += dt;
    if (messageTimer > 0) messageTimer -= dt;

    if (fade != Fade::None) {
        updateFade(dt);
        return;
    }

    if (victoryTimer > 0) {
        victoryTimer -= dt;
        if (victoryTimer <= 0) {
            stats.realmName = player.realmName();
            stats.realmLabel = player.realmLabel();
            changeTo(SceneId::Victory);
            return;
        }
    }

    // NPC 對話中：世界暫停
    if (dialogue.isOpen()) {
        dialogue.update(dt);
        return;
    }

    // 背包開著：世界也暫停（怪物不會趁你整理背包時打你）
    if (bag.isOpen()) return;

    // 合成介面開著：世界也暫停，只更新介面自己的小動畫（成品格閃光）
    if (crafting.isOpen()) {
        crafting.update(dt);
        return;
    }

    int dx = keys[ALLEGRO_KEY_D] - keys[ALLEGRO_KEY_A];
    int dy = keys[ALLEGRO_KEY_S] - keys[ALLEGRO_KEY_W];

    player.setMoveDir(dx, dy);
    moveWithCollision(player, dt);

   for (Monster& m : monsters) moveWithCollision(m, dt);
   for (Bear& b : bears) moveWithCollision(b, dt);

    updateGathering(dt);

    if (player.isDead()) {
        int before = player.getCultivation();
        respawnInVillage();
        stats.lastLoss = before - player.getCultivation();
        stats.deaths++;
        stats.realmName = player.realmName();
        stats.realmLabel = player.realmLabel();
        changeTo(SceneId::Death);
        return;
    }

    // 鏡頭跟著主角的中心
    camera.follow(player.centerX(), player.centerY(), map.pixelW(), map.pixelH(), screenW, screenH);
}

void PlayScene::loadMap(MapId id, char spawnCode) {
    currentMap = id;
    map.load(mapInfo(id).file);

    // 舊地圖的怪物、採集物全部丟掉，照新地圖檔重新放
    monsters.clear();
    bears.clear();
    gatherables.clear();
    npcs.clear();
    for (const Spawn& s : map.getSpawns()) {
        switch (s.code) {
            case 'S': 
                monsters.emplace_back(MonsterType::Slime, s.x, s.y); 
                if (allLoaded(slimeImg, 3)) monsters.back().setFrames(slimeImg);
                break;
            case 'W': 
                monsters.emplace_back(MonsterType::Wolf, s.x, s.y);
                if (allLoaded(wolfImg, 7)) monsters.back().setFrames(wolfImg);
                break;
            case 'X': {
                bears.emplace_back(s.x, s.y);
                bears.back().setFrames(bearImg);
                break;
            }
            // back() = 剛放進去的那個；順便套上圖片（圖片沒載到就維持原本的色塊）
            case 'h': gatherables.emplace_back(GatherableType::SpiritHerb, s.x, s.y);
                      gatherables.back().setSprite(gatherImg[0]); break;
            case 'o': gatherables.emplace_back(GatherableType::IronOre, s.x, s.y);
                      gatherables.back().setSprite(gatherImg[1]); break;
            case 't': case 'T':   // 大樹 T 和小樹 t 統一成可以砍的樹
                      gatherables.emplace_back(GatherableType::Tree, s.x, s.y);
                      gatherables.back().setSprite(gatherImg[2]); break;
            case 'r': gatherables.emplace_back(GatherableType::FireFlower, s.x, s.y);
                      gatherables.back().setSprite(gatherImg[3]); break;
            case '1': case '2': case '3': {
                int i = s.code - '1';
                npcs.emplace_back((NpcId)i, s.x, s.y);
                npcs.back().setSprite(npcSprite[i]);
                break;
            }
        }
    }

    for (Monster& m : monsters) m.setTarget(&player);
    for (Bear& b : bears) b.setTarget(&player);

    float px = map.pixelW() / 2, py = map.pixelH() / 2;
    if (!map.findSpawn(spawnCode, px, py)) std::fprintf(stderr, "PlayScene: map has no '%c', using center\n", spawnCode);
    player.setPosition(px, py);

    camera.follow(player.centerX(), player.centerY(), map.pixelW(), map.pixelH(), screenW, screenH);
}

void PlayScene::moveWithCollision(Character& c, double dt) {
    float oldX = c.getX(), oldY = c.getY();
    Rect before = c.hitbox();
    c.update(dt);
    if (!isBlocked(c.hitbox(), before)) return;

    float newX = c.getX(), newY = c.getY();
    c.setPosition(newX, oldY);
    if (!isBlocked(c.hitbox(), before)) return; // 只保留 X 方向的移動
    c.setPosition(oldX, newY);
    if (!isBlocked(c.hitbox(), before)) return;
    c.setPosition(oldX, oldY); // 兩個方向都會撞：不動
}

// 這個方框能不能站：地圖的牆或是還活著（沒被採走）的採集物，都算擋住。
// 「移動前就已經疊在一起」的採集物不算：採集物重生時剛好長在主角身上，如果也算擋住，就永遠卡住
bool PlayScene::isBlocked(const Rect& r, const Rect& before) const {
    if (map.blocks(r)) return true;
    for (const Gatherable& g : gatherables) {
        if (!g.isAlive()) continue;
        Rect box = g.hitbox();
        if (box.intersects(r) && !box.intersects(before)) return true;
    }
    for (const NPC& n : npcs) {
        Rect box = n.hitbox();
        if (box.intersects(r) && !box.intersects(before)) return true;
    }
    return false;
}

NPC* PlayScene::nearbyNpc() {
    for (NPC& n : npcs) if (n.inTalkRange(player.hitbox())) return &n;
    return nullptr;
}

void PlayScene::talkTo(const NPC& npc) {
    DialogueScript script = dialogueFor(npc.getId(), quest, player);
    dialogue.open(npc.getName(), npcPortrait[(int)npc.getId()], script.lines);
    pendingAction = script.action;
    for (bool& k : keys) k = false;
}

void PlayScene::finishDialogue() {
    switch(pendingAction) {
        case DialogueAction::AcceptQuest:
            quest.accept();
            setMessage(TXT_MSG_QUEST_ACCEPTED);
            break;
        case DialogueAction::TurnInQuest:
            quest.turnIn();
            player.getInventory().add("heal_pill", SlimeQuest::REWARD_PILLS);
            player.addCultivation(SlimeQuest::REWARD_CULTIVATION);
            setMessage(textf(TXT_FMT_QUEST_DONE, SlimeQuest::REWARD_PILLS, SlimeQuest::REWARD_CULTIVATION));
            break;
        case DialogueAction::None:
            break;
    }
    pendingAction = DialogueAction::None;
}

void PlayScene::drawNpcLabels() {
    const ALLEGRO_FONT* f = uiFont();
    float lineH = al_get_font_line_height(f);
    NPC* near = (dialogue.isOpen() || fade != Fade::None) ? nullptr : nearbyNpc();
    for (const NPC& n : npcs) {
        float sx = n.centerX() - camera.x;
        float sy = n.visualTop() - camera.y - lineH - 4;   // 名字畫在「圖」的上面（圖比碰撞框高）
        // 名字：黑色陰影 + 白字
        al_draw_text(f, al_map_rgb(0, 0, 0), sx + 2, sy + 2, ALLEGRO_ALIGN_CENTRE, n.getName());
        al_draw_text(f, al_map_rgb(255, 255, 255), sx, sy, ALLEGRO_ALIGN_CENTRE, n.getName());
        // 站在旁邊：名字上面再浮一個「[E] 對話」
        if (&n == near) drawPrompt(n.centerX(), n.visualTop() - lineH - 4, TXT_PROMPT_TALK, al_map_rgb(255, 230, 120));
    }
}

// 在世界座標 (worldCX, worldTopY) 的正上方畫一個上下飄的提示字（黑色陰影 + 彩色字）
void PlayScene::drawPrompt(float worldCX, float worldTopY, const char* text, ALLEGRO_COLOR color) {
    const ALLEGRO_FONT* f = uiFont();
    float lineH = al_get_font_line_height(f);
    float bob = std::sin(al_get_time() * 5) * 3;   // 上下飄
    float sx = worldCX - camera.x;
    float sy = worldTopY - camera.y - lineH - 2 + bob;
    al_draw_text(f, al_map_rgb(0, 0, 0), sx + 2, sy + 2, ALLEGRO_ALIGN_CENTRE, text);
    al_draw_text(f, color, sx, sy, ALLEGRO_ALIGN_CENTRE, text);
}

// 找主角搆得到、而且最近的採集物（好幾個疊在一起時，採離自己最近的那個）
Gatherable* PlayScene::nearbyGatherable() {
    Gatherable* best = nullptr;
    float bestDist = 1e9f;
    for (Gatherable& g : gatherables) {
        if (!g.inReach(player.hitbox())) continue;
        float dx = g.centerX() - player.centerX(), dy = g.centerY() - player.centerY();
        float d = dx * dx + dy * dy;
        if (d < bestDist) { bestDist = d; best = &g; }
    }
    return best;
}

// 傳送門和採集物的 [E] 提示（NPC 的在 drawNpcLabels 裡，跟名字一起畫）
void PlayScene::drawInteractPrompts() {
    if (dialogue.isOpen() || fade != Fade::None || !player.isAlive()) return;
    if (nearbyNpc()) return;   // NPC 優先：旁邊有 NPC 時按 E 是對話，就不顯示別的提示

    Rect portal;
    if (map.portalAt(player.hitbox(), portal)) {
        // 畫在傳送門上方；主角站在門上時頭可能比門還高，就畫在主角頭上，免得被蓋住
        float top = std::min(portal.y, player.visualTop());
        drawPrompt(portal.x + portal.w / 2, top, TXT_PROMPT_PORTAL, al_map_rgb(150, 220, 255));
        return;                // 傳送門第二優先
    }

    // 鍛造台 / 煉丹爐：第三優先（比採集物優先，跟按 E 實際做的事一樣）
    Station station;
    Rect area;
    if (nearbyStation(&station, &area)) {
        float top = std::min(area.y, player.visualTop());
        const char* text = (station == Station::Forge) ? TXT_PROMPT_FORGE : TXT_PROMPT_FURNACE;
        drawPrompt(area.x + area.w / 2, top, text, al_map_rgb(255, 190, 120));
        return;
    }

    // 採集物：正在採的時候頭上已經有進度條，就不再顯示提示
    if (Gatherable* g = nearbyGatherable()) {
        if (!g->isGathering())
            drawPrompt(g->centerX(), g->visualTop(), TXT_PROMPT_GATHER, al_map_rgb(170, 255, 150));
    }
}

void PlayScene::startPortal() {
    pendingMap = mapInfo(currentMap).portalTo;
    fade = Fade::Out;
    fadeTimer = FADE_TIME;

    AudioManager::play("portal");
    AudioManager::playBgm(pendingMap == MapId::Wilds ? "bgm_wilds" : "bgm_village");

    for (bool& k : keys) k = false;
}

void PlayScene::updateFade(double dt) {
    fadeTimer -= dt;
    if (fadeTimer > 0) return;

    if (fade == Fade::Out) {
        loadMap(pendingMap, '*');
       setMessage(textf(TXT_FMT_ENTERED_MAP, mapInfo(currentMap).name));
       fade = Fade::In;
       fadeTimer = FADE_TIME;
    } else {
        fade = Fade::None;
    }
}

void PlayScene::respawnInVillage() {
    if (currentMap != MapId::Village) loadMap(MapId::Village, '@');
    float x = 0, y = 0;
    map.findSpawn('@', x, y);
    player.onDeath(x, y);
}

void PlayScene::onResume() {
    for (bool& k : keys) k = false;
    setMessage(TXT_MSG_RESPAWNED);
}

void PlayScene::updateGathering(double dt) {
    // 按住 E 才採。旁邊有 NPC 或站在傳送門上時，E 是對話 / 傳送，不採集（跟提示的優先順序一致）
    Gatherable* target = nullptr;
    if (keys[ALLEGRO_KEY_E] && player.isAlive() && !nearbyNpc() && !map.onPortal(player.hitbox()) && !nearbyStation())
        target = nearbyGatherable();

    for (Gatherable& g : gatherables) {
        g.update(dt);
        if (&g != target) g.cancelGather();
    }

    if (!target) {
        gatherSoundTimer = 0; 
        return;
    }

    float speed = target->toolSpeed(player.getInventory());
    if (speed == 0) {
        setMessage(textf(TXT_FMT_NEED_TOOL, ItemDB::label(target->getRequiredTool()).c_str()));
        return;
    }

    gatherSoundTimer -= dt;
    if (gatherSoundTimer <= 0) {
        std::string n = target->getName();
        if (n == TXT_GATHER_ORE) AudioManager::play("gather_mine");
        else if (n == TXT_GATHER_TREE) AudioManager::play("gather_wood");
        else AudioManager::play("gather_herb");
        gatherSoundTimer = 0.5;
    }

    if (target->gather(dt * speed)) {
        std::string text = textf(TXT_FMT_GATHERED, target->getName());
        for (const ItemStack& item : target->rollDrops()) {
            player.getInventory().add(item);
            text += textf(TXT_FMT_GATHERABLE_DROP, item.count);
        }
        AudioManager::play("pickup");
        setMessage(text);
    }
 }

// 主角是不是站在鍛造台 / 煉丹爐旁邊（合成區域裡）。
// 有給指標的話，順便把「哪一種台子」和「台子的範圍」寫進去
bool PlayScene::nearbyStation(Station* station, Rect* area) {
    MapObject obj;
    Rect box;
    if (!map.stationNear(player.hitbox(), STATION_REACH, obj, box)) return false;
    if (station) *station = (obj.type == ObjectType::Forge) ? Station::Forge : Station::Furnace;
    if (area) *area = box;
    return true;
}

void PlayScene::tryOpenCrafting() {
    Station station;
    if (!nearbyStation(&station)) {
        setMessage(TXT_MSG_NOT_AT_STATION);
        return;
    }
    crafting.open(station);
    AudioManager::play("ui_click");
    for (bool& k : keys) k = false;   // 跟對話一樣：打開時把按鍵清掉，關掉後主角才不會自己走
}

void PlayScene::handleCraftEvent(const ALLEGRO_EVENT& ev) {
    // 按鍵狀態照樣記錄（跟背包一樣的理由）
    if (ev.type == ALLEGRO_EVENT_KEY_DOWN) keys[ev.keyboard.keycode] = true;
    if (ev.type == ALLEGRO_EVENT_KEY_UP) keys[ev.keyboard.keycode] = false;

    CraftAction action = crafting.handleEvent(ev, player.getInventory());
    switch (action.type) {
        case CraftActionType::Close:
            crafting.close();
            break;
        case CraftActionType::Craft:
            craftRecipe(action.recipeIndex);
            break;
        case CraftActionType::None:
            break;
    }
}

void PlayScene::craftRecipe(int index) {
    const Recipe& r = Crafting::recipes()[index];
    const ItemInfo* item = ItemDB::find(r.resultId);
    std::string name = item ? item->name : r.resultId;

    if (!Crafting::craft(player.getInventory(), r)) {
        setMessage(textf(TXT_FMT_CRAFT_FAIL, name.c_str()));
        return;
    }
    AudioManager::play("craft_done");
    crafting.flashResult();   // 成品格閃一下
    setMessage(textf(TXT_FMT_CRAFT_OK, name.c_str()));
}

void PlayScene::useBagItem(const std::string& id) {
    const ItemInfo* item = ItemDB::find(id);
    if (!item) return;
    std::string name = item->name;   // 中文名（訊息用 uiFont 畫，中文 OK）

    if (item->type == ItemType::Weapon && player.equipWeapon(id)) {
        AudioManager::play("ui_confirm");
        setMessage(textf(TXT_FMT_EQUIPPED, name.c_str()));
    } else if (item->type == ItemType::Pill && player.setPill(id)) {
        AudioManager::play("ui_confirm");
        setMessage(textf(TXT_FMT_PILL_SET, name.c_str()));
    } else {
        setMessage(textf(TXT_FMT_CANT_EQUIP, name.c_str()));
    }
}

void PlayScene::eatPill() {
    std::string id = player.getPillSlot().itemId;
    switch (player.eatPill()) {
        case PillResult::Eaten:         
            setMessage(textf(TXT_FMT_ATE, ItemDB::name(id).c_str()));
            AudioManager::play("pill_eat");
            break;
        case PillResult::Empty:         setMessage(TXT_MSG_PILL_EMPTY); break;
        case PillResult::WrongRealm:    setMessage(TXT_MSG_PILL_WRONG_REALM); break;
        case PillResult::AlreadyActive: setMessage(TXT_MSG_PILL_ACTIVE); break;
    }
}

// ---------------------------------------------------------------------------
// 突破：K 鍵和作弊鍵 2 都走這裡
// guaranteed = true（作弊）：失敗就把修為補滿再試，直到成功為止，
//                           而且不算進「突破失敗次數」統計
// ---------------------------------------------------------------------------
void PlayScene::doBreakthrough(bool guaranteed) {
    BreakthroughResult result = player.tryBreakthrough();
    while (guaranteed && result != BreakthroughResult::Success && result != BreakthroughResult::MaxRealm) {
        // NotEnough（修為不夠）或 Failed（失敗扣了修為）：補到剛好夠，再試一次
        int lack = player.cultivationNeeded() - player.getCultivation();
        if (lack > 0) player.addCultivation(lack);
        result = player.tryBreakthrough();
    }

    if (result == BreakthroughResult::Success) {
        AudioManager::play("breakthrough_success");
        setMessage(textf(TXT_FMT_BREAK_OK, player.realmName()));
        if (player.reachedFoundation()) victoryTimer = 0.3;
    } else if (result == BreakthroughResult::Failed) {
        stats.failedBreakthroughs++;
        AudioManager::play("breakthrough_fail");
        setMessage(TXT_MSG_BREAK_FAIL);
    } else if (result == BreakthroughResult::NotEnough) {
        setMessage(TXT_MSG_BREAK_NOT_ENOUGH);
    } else setMessage(TXT_MSG_BREAK_MAXED);
}

// 作弊模式
void PlayScene::toggleCheatMode() {
    cheat.toggle();
    if (cheat.isOn()) {
        setMessage(TXT_CHEAT_ON);
        return;
    }
    // 關掉作弊模式時，順便把「還開著的」無敵、兩倍速也關掉，回到正常遊戲
    if (cheat.god) {
        cheat.god = false;
        player.setInvincible(false);
    }
    if (cheat.fast) {
        cheat.fast = false;
        player.setSpeed(normalSpeed);
    }
    setMessage(TXT_CHEAT_OFF);
}

bool PlayScene::handleCheatKey(int keycode) {
    if (!cheat.isOn()) return false;   // 作弊模式關著：數字鍵、C 都不是作弊鍵

    switch (keycode) {
        case ALLEGRO_KEY_1: case ALLEGRO_KEY_PAD_1: {   // 修為補滿到可以突破
            int lack = player.cultivationNeeded() - player.getCultivation();
            if (lack > 0) player.addCultivation(lack);
            setMessage(TXT_CHEAT_MSG_FULL_QI);
            return true;
        }
        case ALLEGRO_KEY_2: case ALLEGRO_KEY_PAD_2:     // 必定突破
            doBreakthrough(true);
            return true;
        case ALLEGRO_KEY_3: case ALLEGRO_KEY_PAD_3:     // 生命補滿
            player.heal(player.getMaxHp());
            setMessage(TXT_CHEAT_MSG_HEAL);
            return true;
        case ALLEGRO_KEY_4: case ALLEGRO_KEY_PAD_4:     // 無敵 開 / 關
            cheat.god = !cheat.god;
            player.setInvincible(cheat.god);
            setMessage(cheat.god ? TXT_CHEAT_MSG_GOD_ON : TXT_CHEAT_MSG_GOD_OFF);
            return true;
        case ALLEGRO_KEY_5: case ALLEGRO_KEY_PAD_5:     // 兩倍速 開 / 關
            cheat.fast = !cheat.fast;
            if (cheat.fast) {
                normalSpeed = player.getSpeed();   // 先記住原本速度，關掉時才還原得回來
                player.setSpeed(normalSpeed * 2);
            } else {
                player.setSpeed(normalSpeed);
            }
            setMessage(cheat.fast ? TXT_CHEAT_MSG_FAST_ON : TXT_CHEAT_MSG_FAST_OFF);
            return true;
        case ALLEGRO_KEY_6: case ALLEGRO_KEY_PAD_6: {   // 材料包 + 工具
            const char* materials[] = { "wood", "spirit_herb", "iron_ore", "spirit_stone", "slime_gel",
                                        "wolf_fang", "wolf_pelt", "bear_paw", "fire_flower" };
            Inventory& inv = player.getInventory();
            for (const char* id : materials) inv.add(id, 10);
            // 工具一把就夠，已經有的就不再給
            if (inv.count("axe") == 0) inv.add("axe", 1);
            if (inv.count("pickaxe") == 0) inv.add("pickaxe", 1);
            AudioManager::play("pickup");
            setMessage(TXT_CHEAT_MSG_MATERIALS);
            return true;
        }
        case ALLEGRO_KEY_7: case ALLEGRO_KEY_PAD_7: {   // 丹藥包
            Inventory& inv = player.getInventory();
            inv.add("heal_pill", 5);
            inv.add("qi_pill", 5);
            inv.add("foundation_pill", 1);
            player.setPill("foundation_pill");   // 築基丹直接放進丹藥欄，按 X 就能吃
            AudioManager::play("pickup");
            setMessage(TXT_CHEAT_MSG_PILLS);
            return true;
        }
        case ALLEGRO_KEY_8: case ALLEGRO_KEY_PAD_8:     // 傳送到另一張地圖（跟走進傳送門一樣）
            if (fade == Fade::None) startPortal();
            return true;
    }
    return false;   // 不是作弊鍵：交回 handleEvent 照一般按鍵處理
}

void PlayScene::setMessage(const std::string& text) {
    message = text;
    messageTimer = 3.0;
}

void PlayScene::draw() {
    al_clear_to_color(al_map_rgb(0, 0, 0));
    map.drawGround(camera.x, camera.y, screenW, screenH);
    drawWorld();
    drawNpcLabels();
    drawInteractPrompts();
    drawHud();
    bag.draw(player, font, uiFont(), playerImg[0]);   // 背包蓋在 HUD 上面（沒打開時什麼都不畫）
    crafting.draw(player.getInventory(), font, uiFont());   // 合成介面也一樣（沒打開時什麼都不畫）
    // 合成介面開著時，訊息（合成了什麼 / 材料不足）再畫一次在最上層，不然會被變暗的背景蓋住
    if (crafting.isOpen() && messageTimer > 0)
        al_draw_text(uiFont(), al_map_rgb(255, 230, 120), screenW / 2, screenH - 45, ALLEGRO_ALIGN_CENTRE, message.c_str());
    dialogue.draw(screenW, screenH);

    if (fade != Fade::None) {
        float t = std::min(1.0f, 1.0f - fadeTimer / FADE_TIME);
        float alpha = (fade == Fade::Out) ? t : 1.0f - t;
        al_draw_filled_rectangle(0, 0, screenW, screenH, al_map_rgba(0, 0, 0, (int)(alpha * 255)));
    }
}

void PlayScene::drawWorld() {
    struct DrawItem {
        float footY;
        const Entity* entity;
        const MapObject* object;
    };
    std::vector<DrawItem> items;
    for (const MapObject& obj : map.getObjects()) 
        items.push_back({ map.objectBottom(obj), nullptr, &obj });
    for (const Gatherable& g : gatherables) items.push_back({ g.getY() + g.hitbox().h, &g, nullptr });
    for (const Monster& m : monsters) items.push_back({ m.getY() + m.hitbox().h, &m, nullptr });
    for (const Bear& b : bears) items.push_back({ b.getY() + b.hitbox().h, &b, nullptr });
    for (const NPC& n : npcs) items.push_back({ n.getY() + n.hitbox().h, &n, nullptr });
    items.push_back({ player.getY() + player.hitbox().h, &player, nullptr });

    std::sort(items.begin(), items.end(),
              [](const DrawItem& a, const DrawItem& b) { return a.footY < b.footY; });

    for (const DrawItem& it : items) {
        if (it.object) {
            map.drawObject(*it.object, camera.x, camera.y);
        } else if (it.entity->isAlive()) {
            Rect r = it.entity->hitbox();
            al_draw_filled_ellipse(r.x + r.w / 2 - camera.x, r.y + r.h - 2 - camera.y,
                                    r.w * 0.45f, r.w * 0.18f, al_map_rgba(0, 0, 0, 70));
            it.entity->draw(camera.x, camera.y);
        }
    }
}

void PlayScene::drawHud() {
    // 左上角：境界、生命條、修為條、武器 / 丹藥格、攻擊 / 防禦（畫法都在 src/ui/Hud.cpp）
    hud.draw(player, font, uiFont());

    // 右下角顯示目前地圖（站在傳送門上的 [E] 傳送 提示改到 drawInteractPrompts，畫在門上）
    // 最下面這一行（地圖名、操作說明）用 11px 中文字型，沒有的話退回內建字型
    const ALLEGRO_FONT* small = zhFontFor(1);
    if (!small) small = font;
    float bottomY = screenH - al_get_font_line_height(small) - 10;
    al_draw_text(small, al_map_rgb(255, 230, 120), screenW - 10, bottomY, ALLEGRO_ALIGN_RIGHT,
                 mapInfo(currentMap).name);

    // 右上角任務追蹤
    std::string tracker = quest.traceText();
    if (!tracker.empty()) {
        al_draw_text(uiFont(), al_map_rgb(0, 0, 0), screenW - 12 + 2, 12 + 2, ALLEGRO_ALIGN_RIGHT, tracker.c_str());
        al_draw_text(uiFont(), al_map_rgb(255, 230, 120), screenW - 12, 12, ALLEGRO_ALIGN_RIGHT, tracker.c_str());
    }

    for (const Bear& b : bears) b.drawBossBar(uiFont(), screenW);

    al_draw_text(small, al_map_rgb(180, 180, 180), 10, bottomY, 0,
                 TXT_HUD_CONTROLS);

    cheat.draw(font, screenW, screenH);   // ★作弊模式開著時，右下角畫作弊面板
    if (messageTimer > 0)
        al_draw_text(uiFont(), al_map_rgb(255, 230, 120), screenW / 2, screenH - 45, ALLEGRO_ALIGN_CENTRE, message.c_str());
}


