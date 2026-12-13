#include "PlayScene.h"
#include "ItemDB.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_acodec.h>
#include <cmath>
#include <cstdio>

PlayScene::PlayScene(const ALLEGRO_FONT* font, int screenW, int screenH) 
    : font(font), screenW(screenW), screenH(screenH), player(screenW / 2.0f - 16, screenH / 2.0f - 16) {
    if (al_is_audio_installed()) beep = createBeep();
        
    // 放幾隻測試用的怪物，都盯著玩家
    monsters.emplace_back(MonsterType::Slime, 120, 100);
    monsters.emplace_back(MonsterType::Slime, 650, 120);
    monsters.emplace_back(MonsterType::Slime, 150, 450);
    monsters.emplace_back(MonsterType::Wolf, 620, 450);

    gatherables.emplace_back(GatherableType::SpiritHerb, 280, 180);
    gatherables.emplace_back(GatherableType::SpiritHerb, 520, 360);
    gatherables.emplace_back(GatherableType::IronOre, 400, 120);
    gatherables.emplace_back(GatherableType::IronOre, 260, 420);
    gatherables.emplace_back(GatherableType::Tree, 120, 280);
    gatherables.emplace_back(GatherableType::Tree, 680, 280);

    for (Monster& m : monsters) m.setTarget(&player);
}

PlayScene::~PlayScene() {
    if (beep) al_destroy_sample(beep);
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
    int dx = keys[ALLEGRO_KEY_D] - keys[ALLEGRO_KEY_A];
    int dy = keys[ALLEGRO_KEY_S] - keys[ALLEGRO_KEY_W];

    player.setMoveDir(dx, dy);
    player.update(dt);
    player.clampTo(screenW, screenH);   // 之後有地圖與攝影機時，改成地圖大小

    for (Monster& m : monsters) {
        m.update(dt);
        m.clampTo(screenW, screenH);
    }

    updateGathering(dt);

    if (player.isDead()) {
        player.onDeath(screenW / 2.0f - 16, screenH / 2.0f - 16);
        setMessage("You died! Lost 20% cultivation");
    }
    if (messageTimer > 0) messageTimer -= dt;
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
    al_clear_to_color(al_map_rgb(20, 20, 30));
    for (const Gatherable& g : gatherables) g.draw(0, 0);
    for (const Monster& m : monsters) m.draw(0, 0);
    player.draw(0, 0);
    
    drawHud();
    al_flip_display();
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

    if (showInventory) player.getInventory().draw(font, screenW - 230, 10, bagIndex);
    if (showCrafting) Crafting::drawPanel(font, player.getInventory(), craftIndex, 10, 60);

    al_draw_text(font, al_map_rgb(180, 180, 180), 10, screenH - 20, 0,
                 "WASD: move  J: attack  K: breakthrough  C: +100 (cheat)  ESC: quit");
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