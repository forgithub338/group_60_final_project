#include "PlayScene.h"
#include "ItemDB.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_acodec.h>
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
}

PlayScene::PlayScene(const ALLEGRO_FONT* font, int screenW, int screenH) 
    : font(font), screenW(screenW), screenH(screenH), player(screenW / 2.0f - 16, screenH / 2.0f - 16) {
    if (al_is_audio_installed()) beep = createBeep();
        
    gatherImg[0] = al_load_bitmap("assets/images/mapObject/herb_bush.png");
    gatherImg[1] = al_load_bitmap("assets/images/mapObject/ore_vein.png");
    gatherImg[2] = al_load_bitmap("assets/images/mapObject/tree.png");

    loadMap(MapId::Village, '@');
}

PlayScene::~PlayScene() {
    if (beep) al_destroy_sample(beep);
    for (ALLEGRO_BITMAP* b : gatherImg) if (b) al_destroy_bitmap(b);
}

void PlayScene::handleEvent(const ALLEGRO_EVENT& ev) {
    switch (ev.type) {
        case ALLEGRO_EVENT_KEY_DOWN:
            keys[ev.keyboard.keycode] = true;
            switch (ev.keyboard.keycode) {
                case ALLEGRO_KEY_ESCAPE:
                    changeTo(SceneId::Menu); break;
                case ALLEGRO_KEY_Q:
                    playerAttack(); break;
                case ALLEGRO_KEY_K: {
                    BreakthroughResult result = player.tryBreakthrough();
                    if (result == BreakthroughResult::Success) setMessage(std::string("Breakthrough! Now ") + player.realmLabel());
                    else if (result == BreakthroughResult::Failed) setMessage("Breakthrough failed... lost some cultivation");
                    else if (result == BreakthroughResult::NotEnough) setMessage("Not enough cultivation");
                    else setMessage("Already at Foundation");
                    break;
                }
                case ALLEGRO_KEY_C:
                    player.addCultivation(100); break;
                case ALLEGRO_KEY_I:
                    showInventory = !showInventory;
                    showCrafting = false;
                    break;
                            case ALLEGRO_KEY_R:                
                    showCrafting = !showCrafting;
                    showInventory = false;
                    break;
                case ALLEGRO_KEY_UP:                   
                    if (showCrafting && craftIndex > 0) craftIndex--;
                    if (showInventory && bagIndex > 0) bagIndex--;
                    break;
                case ALLEGRO_KEY_DOWN:                
                    if (showCrafting && craftIndex + 1 < (int)Crafting::recipes().size()) craftIndex++;
                    if (showInventory && bagIndex + 1 < player.getInventory().size()) bagIndex++;
                    break;
                case ALLEGRO_KEY_ENTER:
                    if (showCrafting) craftSelected();
                    if (showInventory) useBagItem();
                    break;
                case ALLEGRO_KEY_X:          
                    eatPill();
                    break;
                case ALLEGRO_KEY_E:
                    if (fade == Fade::None && map.onPortal(player.hitbox())) startPortal();
                    break;
            }
            break;
        case ALLEGRO_EVENT_KEY_UP:
            keys[ev.keyboard.keycode] = false;
            break;
    }
}

void PlayScene::playerAttack() {
    if (!player.tryAttack()) return;
    if (beep) al_play_sample(beep, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);

    Rect box = player.attackBox();
    for (Monster& m : monsters) {
        if (!m.isAlive() || !box.intersects(m.hitbox())) continue;
        m.takeDamage(player.attackPower());
        if (m.isDead()) { // 剛被打死：給修為、擲掉落
            player.addCultivation(m.getCultivationReward());
            std::string text = std::string(m.getName()) + " killed! +" +
                               std::to_string(m.getCultivationReward()) + " cultivation";
            for (const ItemStack& item : m.rollDrops()) {
                player.getInventory().add(item);
                text += ", " + item.itemId + " x" + std::to_string(item.count);
            }
            setMessage(text);
        }
    }
}

void PlayScene::update(double dt) {
    if (messageTimer > 0) messageTimer -= dt;

    if (fade != Fade::None) {
        updateFade(dt);
        return;
    }

    int dx = keys[ALLEGRO_KEY_D] - keys[ALLEGRO_KEY_A];
    int dy = keys[ALLEGRO_KEY_S] - keys[ALLEGRO_KEY_W];

    player.setMoveDir(dx, dy);
    moveWithCollision(player, dt);

   for (Monster& m : monsters) moveWithCollision(m, dt);

    updateGathering(dt);

    if (player.isDead()) {
        respawnInVillage();
        setMessage("You died! Lost 20% cultivation");
    }

    // 鏡頭跟著主角的中心
    camera.follow(player.centerX(), player.centerY(), map.pixelW(), map.pixelH(), screenW, screenH);
}

void PlayScene::loadMap(MapId id, char spawnCode) {
    currentMap = id;
    map.load(mapInfo(id).file);

    // 舊地圖的怪物、採集物全部丟掉，照新地圖檔重新放
    monsters.clear();
    gatherables.clear();
    for (const Spawn& s : map.getSpawns()) {
        switch (s.code) {
            case 'S': monsters.emplace_back(MonsterType::Slime, s.x, s.y); break;
            case 'W': monsters.emplace_back(MonsterType::Wolf, s.x, s.y); break;
            // back() = 剛放進去的那個；順便套上圖片（圖片沒載到就維持原本的色塊）
            case 'h': gatherables.emplace_back(GatherableType::SpiritHerb, s.x, s.y);
                      gatherables.back().setSprite(gatherImg[0]); break;
            case 'o': gatherables.emplace_back(GatherableType::IronOre, s.x, s.y);
                      gatherables.back().setSprite(gatherImg[1]); break;
            case 't': gatherables.emplace_back(GatherableType::Tree, s.x, s.y);
                      gatherables.back().setSprite(gatherImg[2]); break;
        }
    }

    for (Monster& m : monsters) m.setTarget(&player);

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
    return false;
}

void PlayScene::startPortal() {
    pendingMap = mapInfo(currentMap).portalTo;
    fade = Fade::Out;
    fadeTimer = FADE_TIME;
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

void PlayScene::updateGathering(double dt) {
    Gatherable* target = nullptr;
    if (keys[ALLEGRO_KEY_E] && player.isAlive()) {
        for (Gatherable& g : gatherables) {
            if (g.inReach(player.hitbox())) { target = &g; break; }
        }
    }

    for (Gatherable& g : gatherables) {
        g.update(dt);
        if (&g != target) g.cancelGather();
    }

    if (!target) return;
    float speed = target->toolSpeed(player.getInventory());
    if (speed == 0) {
        setMessage("Need " + ItemDB::label(target->getRequiredTool()));
        return;
    }
    if (target->gather(dt * speed)) {
        std::string text = std::string("Gathered ") + target->getName(); 
        for (const ItemStack& item : target->rollDrops()) {
            player.getInventory().add(item);
            text += ", " + item.itemId + " x" + std::to_string(item.count);
        }
        setMessage(text);
    }
}

void PlayScene::craftSelected() {
    const Recipe& r = Crafting::recipes()[craftIndex];
    if (!Crafting::craft(player.getInventory(), r)) {
        setMessage("Not enough materials");
        return;
    }
    setMessage("Crafted " + ItemDB::label(r.resultId) + " (in bag)");
}

void PlayScene::useBagItem() {
    std::string id = player.getInventory().idAt(bagIndex);
    if (id.empty()) return;

    const ItemInfo* item = ItemDB::find(id);
    if (item && item->type == ItemType::Weapon && player.equipWeapon(id)) {
        setMessage("Equipped " + ItemDB::label(id));
    } else if (item && item->type == ItemType::Pill && player.setPill(id)) {
        setMessage("Pill slot: " + ItemDB::label(id) + "  [X] eat");
    } else {
        setMessage("Can't equip " + ItemDB::label(id));
    }

    int n = player.getInventory().size();
    if (bagIndex >= n) bagIndex = n > 0 ? n-1 : 0;
}

void PlayScene::eatPill() {
    std::string id = player.getPillSlot().itemId;
    switch (player.eatPill()) {
        case PillResult::Eaten:         setMessage("Ate " + ItemDB::label(id)); break;
        case PillResult::Empty:         setMessage("Pill slot is empty (I -> ENTER on a pill)"); break;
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

    drawHud();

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
    for (const Monster& m : monsters)       items.push_back({ m.getY() + m.hitbox().h, &m, nullptr });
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


    // 右下角顯示目前地圖；站在傳送門上時提示按 E
    al_draw_text(font, al_map_rgb(255, 230, 120), screenW - 10, screenH - 20, ALLEGRO_ALIGN_RIGHT,
                 mapInfo(currentMap).name);
    if (fade == Fade::None && map.onPortal(player.hitbox()))
        al_draw_textf(font, al_map_rgb(150, 220, 255), screenW / 2, screenH / 2 - 40, ALLEGRO_ALIGN_CENTRE,
                      "[E] Go to %s", mapInfo(mapInfo(currentMap).portalTo).name);


    if (showInventory) player.getInventory().draw(font, screenW - 230, 10, bagIndex);
    if (showCrafting) Crafting::drawPanel(font, player.getInventory(), craftIndex, 10, 60);

    al_draw_text(font, al_map_rgb(180, 180, 180), 10, screenH - 20, 0,
                 "WASD: move  Q: attack  E: gather/portal  K: breakthrough  C: +100 (cheat)  ESC: quit");
    if (messageTimer > 0)
        al_draw_text(font, al_map_rgb(255, 230, 120), screenW / 2, screenH - 45, ALLEGRO_ALIGN_CENTRE,
                     message.c_str());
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