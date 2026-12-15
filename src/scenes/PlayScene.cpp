#include "PlayScene.h"
#include "ItemDB.h"
#include "AudioManager.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_acodec.h>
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
        { "assets/maps/village.txt", "Qingyun Village",     MapId::Wilds },
        { "assets/maps/wilds.txt",   "Spirit Beast Forest", MapId::Village },
    };
    const MapInfo& mapInfo(MapId id) { return MAPS[static_cast<int>(id)]; }
    
    constexpr float FADE_TIME = 0.35f;

    bool allLoaded(ALLEGRO_BITMAP* const* img, int n) {
        for (int i = 0; i < n; i++) if (!img[i]) return false;
        return true;
    }
}

PlayScene::PlayScene(const ALLEGRO_FONT* font, int screenW, int screenH, RunStats& stats) 
    : font(font), screenW(screenW), screenH(screenH), stats(stats), player(screenW / 2.0f - 16, screenH / 2.0f - 16), 
        zhFont(al_load_ttf_font("assets/fonts/Cubic_11.ttf", 22, 0)), dialogue(uiFont()), bag(screenW, screenH) {
    if (!zhFont) std::fprintf(stderr, "PlayScene: can't load assets/fonts/Cubic_11.ttf, Chinese text won't show\n");
    if (al_is_audio_installed()) beep = createBeep();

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
    if (beep) al_destroy_sample(beep);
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

            switch (ev.keyboard.keycode) {
                case ALLEGRO_KEY_ESCAPE:
                    changeTo(SceneId::Menu); break;
                case ALLEGRO_KEY_Q:
                    playerAttack(); break;
                case ALLEGRO_KEY_K: {
                    BreakthroughResult result = player.tryBreakthrough();
                    if (result == BreakthroughResult::Success) {
                        AudioManager::play("breakthrough_success");
                        setMessage(std::string("Breakthrough! Now ") + player.realmLabel());
                        if (player.reachedFoundation()) victoryTimer = 0.3;
                    } else if (result == BreakthroughResult::Failed) {
                        stats.failedBreakthroughs++;
                        AudioManager::play("breakthrough_fail");
                        setMessage("Breakthrough failed... lost some cultivation");
                    } else if (result == BreakthroughResult::NotEnough) {
                        setMessage("Not enough cultivation");
                    } else setMessage("Already at Foundation");
                    break;
                }
                case ALLEGRO_KEY_C:
                    player.addCultivation(100); break;
                case ALLEGRO_KEY_I:   // 打開背包（關掉在 handleBagEvent 裡）
                    bag.open();
                    showCrafting = false;
                    break;
                case ALLEGRO_KEY_R:                
                    showCrafting = !showCrafting;
                    break;
                case ALLEGRO_KEY_UP:                   
                    if (showCrafting && craftIndex > 0) craftIndex--;
                    break;
                case ALLEGRO_KEY_DOWN:                
                    if (showCrafting && craftIndex + 1 < (int)Crafting::recipes().size()) craftIndex++;
                    break;
                case ALLEGRO_KEY_ENTER:
                    if (showCrafting) craftSelected();
                    break;
                case ALLEGRO_KEY_X:          
                    eatPill();
                    break;
                case ALLEGRO_KEY_E:
                   if (fade != Fade::None) break;
                   if (NPC* npc = nearbyNpc()) talkTo(*npc);
                   else if (map.onPortal(player.hitbox())) startPortal();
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
        if (ev.keyboard.keycode == ALLEGRO_KEY_R) {   // 直接切到合成
            bag.close();
            showCrafting = true;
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
                setMessage("丹藥放回背包");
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
            std::string text = std::string(m.getName()) + " killed! +" +
                               std::to_string(m.getCultivationReward()) + " cultivation";
            for (const ItemStack& item : m.rollDrops()) {
                player.getInventory().add(item);
                text += ", " + item.itemId + " x" + std::to_string(item.count);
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
            std::string text = std::string(b.getName()) + " killed! +" +
                               std::to_string(b.getCultivationReward()) + " cultivation";
            for (const ItemStack& item : b.rollDrops()) {
                player.getInventory().add(item);
                text += ", " + ItemDB::label(item.itemId) + " x" + std::to_string(item.count);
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
            setMessage("接下任務：清除靈液怪");
            break;
        case DialogueAction::TurnInQuest:
            quest.turnIn();
            player.getInventory().add("heal_pill", SlimeQuest::REWARD_PILLS);
            player.addCultivation(SlimeQuest::REWARD_CULTIVATION);
            setMessage("任務完成！獲得 回血丹 x" + std::to_string(SlimeQuest::REWARD_PILLS) +
                    "、修為 +" + std::to_string(SlimeQuest::REWARD_CULTIVATION));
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
        if (&n == near) drawPrompt(n.centerX(), n.visualTop() - lineH - 4, "[E] 對話", al_map_rgb(255, 230, 120));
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
        drawPrompt(portal.x + portal.w / 2, top, "[E] 傳送", al_map_rgb(150, 220, 255));
        return;                // 傳送門第二優先
    }

    // 採集物：正在採的時候頭上已經有進度條，就不再顯示提示
    if (Gatherable* g = nearbyGatherable()) {
        if (!g->isGathering())
            drawPrompt(g->centerX(), g->visualTop(), "[E] 採集", al_map_rgb(170, 255, 150));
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
       setMessage(std::string("Entered ") + mapInfo(currentMap).name);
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
    setMessage("You respawned in Qingyun Village");
}

void PlayScene::updateGathering(double dt) {
    // 按住 E 才採。旁邊有 NPC 或站在傳送門上時，E 是對話 / 傳送，不採集（跟提示的優先順序一致）
    Gatherable* target = nullptr;
    if (keys[ALLEGRO_KEY_E] && player.isAlive() && !nearbyNpc() && !map.onPortal(player.hitbox()))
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
        setMessage("Need " + ItemDB::label(target->getRequiredTool()));
        return;
    }

    gatherSoundTimer -= dt;
    if (gatherSoundTimer <= 0) {
        std::string n = target->getName();
        if (n == "Iron Ore") AudioManager::play("gather_mine");
        else if (n == "Tree") AudioManager::play("gather_wood");
        else AudioManager::play("gather_herb");
        gatherSoundTimer = 0.5;
    }

    if (target->gather(dt * speed)) {
        std::string text = std::string("Gathered ") + target->getName(); 
        for (const ItemStack& item : target->rollDrops()) {
            player.getInventory().add(item);
            text += ", " + item.itemId + " x" + std::to_string(item.count);
        }
        AudioManager::play("pickup");
        setMessage(text);
    }
 }

void PlayScene::craftSelected() {
    const Recipe& r = Crafting::recipes()[craftIndex];
    if (!Crafting::craft(player.getInventory(), r)) {
        setMessage("Not enough materials");
        return;
    }
    AudioManager::play("craft_done");
    setMessage("Crafted " + ItemDB::label(r.resultId) + " (in bag)");
}

void PlayScene::useBagItem(const std::string& id) {
    const ItemInfo* item = ItemDB::find(id);
    if (!item) return;
    std::string name = item->name;   // 中文名（訊息用 uiFont 畫，中文 OK）

    if (item->type == ItemType::Weapon && player.equipWeapon(id)) {
        AudioManager::play("ui_confirm");
        setMessage("裝備了 " + name);
    } else if (item->type == ItemType::Pill && player.setPill(id)) {
        AudioManager::play("ui_confirm");
        setMessage(name + " 放進丹藥欄，按 [X] 服用");
    } else {
        setMessage(name + " 不能裝備");
    }
}

void PlayScene::eatPill() {
    std::string id = player.getPillSlot().itemId;
    switch (player.eatPill()) {
        case PillResult::Eaten:         
            setMessage("Ate " + ItemDB::label(id));
            AudioManager::play("pill_eat");
            break;
        case PillResult::Empty:         setMessage("丹藥欄是空的（按 I 打開背包，點一下丹藥）"); break;
        case PillResult::WrongRealm:    setMessage("Foundation Pill needs Qi 3"); break;
        case PillResult::AlreadyActive: setMessage("Foundation Pill already active"); break;
    }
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
    ALLEGRO_COLOR white = al_map_rgb(255, 255, 255);
    // al_draw_textf 跟 printf 一樣可以帶格式
    al_draw_textf(font, white, 10, 10, 0, "HP %d/%d  ATK %d  DEF %d",
                  player.getHp(), player.getMaxHp(), player.attackPower(), player.getDef());
    if (player.reachedFoundation()) {
        al_draw_textf(font, al_map_rgb(255, 215, 0), 10, 25, 0, "Realm: %s  -- YOU WIN!", player.realmLabel());
    } else {
        al_draw_textf(font, white, 10, 25, 0, "Realm: %s  Cultivation %d/%d%s", player.realmLabel(),
                      player.getCultivation(), player.cultivationNeeded(),
                      player.canBreakthrough() ? "  [K] breakthrough!" : "");
    }

    const ItemStack& pill = player.getPillSlot();
    std::string slots = "Weapon: " + ItemDB::label(player.getWeapon()) + "   Pill [X]: " +
                        (pill.count > 0 ? ItemDB::label(pill.itemId) + " x" + std::to_string(pill.count) : "(empty)");
    if (player.foundationPillActive()) slots += "   *Foundation Pill active*";
    al_draw_text(font, white, 10, 40, 0, slots.c_str());


    // 右下角顯示目前地圖（站在傳送門上的 [E] 傳送 提示改到 drawInteractPrompts，畫在門上）
    al_draw_text(font, al_map_rgb(255, 230, 120), screenW - 10, screenH - 20, ALLEGRO_ALIGN_RIGHT,
                 mapInfo(currentMap).name);

    // 右上角任務追蹤
    std::string tracker = quest.traceText();
    if (!tracker.empty()) {
        al_draw_text(uiFont(), al_map_rgb(0, 0, 0), screenW - 12 + 2, 12 + 2, ALLEGRO_ALIGN_RIGHT, tracker.c_str());
        al_draw_text(uiFont(), al_map_rgb(255, 230, 120), screenW - 12, 12, ALLEGRO_ALIGN_RIGHT, tracker.c_str());
    }

    for (const Bear& b : bears) b.drawBossBar(uiFont(), screenW);

    if (showCrafting) Crafting::drawPanel(font, player.getInventory(), craftIndex, 10, 60);

    al_draw_text(font, al_map_rgb(180, 180, 180), 10, screenH - 20, 0,
                 "WASD: move  Q: attack  E: talk/gather/portal  I: bag  R: craft  K: breakthrough  C: +100 (cheat)  ESC: quit");
    if (messageTimer > 0)
        al_draw_text(uiFont(), al_map_rgb(255, 230, 120), screenW / 2, screenH - 45, ALLEGRO_ALIGN_CENTRE, message.c_str());
}

ALLEGRO_SAMPLE* PlayScene::createBeep() {
    const double PI = 3.14159265358979;
    const unsigned freq = 44100;
    const unsigned samples = freq / 10;  // 0.1 秒
    auto* buf = static_cast<int16_t*>(al_malloc(samples * sizeof(int16_t)));
    for (unsigned i = 0; i < samples; ++i) {
        double t = static_cast<double>(i) / freq;
        double fade = 1.0 - static_cast<double>(i) / samples;  // 漸弱，避免「啪」聲
        buf[i] = static_cast<int16_t>(std::sin(2 * PI * 880 * t) * 6000 * fade);
    }
    // 最後一個參數 true = 由 Allegro 負責 free 這塊記憶體
    return al_create_sample(buf, samples, freq, ALLEGRO_AUDIO_DEPTH_INT16,
                            ALLEGRO_CHANNEL_CONF_1, true);
}