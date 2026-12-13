#include "ItemDB.h"

namespace {
     // 欄位順序：id, 中文名, 英文名, 種類, 加攻, 冷卻倍率, 回血, 加修為
    const ItemInfo ITEMS[] = {
        // ---- 素材 ----
        { "wood",         "木材",   "Wood",         ItemType::Material, 0, 1.0f, 0, 0 },
        { "spirit_herb",  "靈草",   "Spirit Herb",  ItemType::Material, 0, 1.0f, 0, 0 },
        { "iron_ore",     "靈石礦", "Iron Ore",     ItemType::Material, 0, 1.0f, 0, 0 },
        { "spirit_stone", "靈石",   "Spirit Stone", ItemType::Material, 0, 1.0f, 0, 0 },
        { "slime_gel",    "靈液",   "Slime Gel",    ItemType::Material, 0, 1.0f, 0, 0 },
        { "wolf_fang",    "狼牙",   "Wolf Fang",    ItemType::Material, 0, 1.0f, 0, 0 },
        { "wolf_pelt",    "狼皮",   "Wolf Pelt",    ItemType::Material, 0, 1.0f, 0, 0 },
        { "bear_paw",     "熊掌",   "Bear Paw",     ItemType::Material, 0, 1.0f, 0, 0 },
        { "fire_flower",  "赤炎花", "Fire Flower",  ItemType::Material, 0, 1.0f, 0, 0 },

        // ---- 武器 ----
        { "wooden_sword", "木劍",   "Wooden Sword", ItemType::Weapon,   0, 1.0f, 0, 0 },
        { "iron_sword",   "鐵劍",   "Iron Sword",   ItemType::Weapon,   8, 1.0f, 0, 0 },
        { "fang_sword",   "狼牙劍", "Fang Sword",   ItemType::Weapon,  15, 0.7f, 0, 0 },

        // ---- 工具（效果寫在 Gatherable 的資料表裡）----
        { "axe",          "採集斧", "Axe",          ItemType::Tool,     0, 1.0f, 0, 0 },
        { "pickaxe",      "礦鎬",   "Pickaxe",      ItemType::Tool,     0, 1.0f, 0, 0 },

        // ---- 丹藥 ----
        { "heal_pill",       "回血丹", "Heal Pill",       ItemType::Pill, 0, 1.0f, 50,  0 },
        { "qi_pill",         "聚氣丹", "Qi Pill",         ItemType::Pill, 0, 1.0f,  0, 30 },
        // 築基丹：只有練氣三層能吃，吃了之後下一次突破成功率變 80%（見 Player::eatPill）
        { "foundation_pill", "築基丹", "Foundation Pill", ItemType::Pill, 0, 1.0f,  0,  0 },
    };
}

const ItemInfo* ItemDB::find(const std::string& id) {
    for (const ItemInfo& item : ITEMS) {
        if (id == item.id) return &item;
    }
    return nullptr;
}

std::string ItemDB::label(const std::string& id) {
    const ItemInfo* item = find(id);
    if (item) return item->label;
    return id;
}