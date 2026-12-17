#include "ItemDB.h"
#include "Text.h"

namespace {
     // 欄位順序：id, 中文名, 英文名, 種類, 加攻, 冷卻倍率, 回血, 加修為
    const ItemInfo ITEMS[] = {
        // ---- 素材 ----
        { "wood",         TXT_ITEM_WOOD,   TXT_ITEM_WOOD_EN,         ItemType::Material, 0, 1.0f, 0, 0 },
        { "spirit_herb",  TXT_ITEM_SPIRIT_HERB,   TXT_ITEM_SPIRIT_HERB_EN,  ItemType::Material, 0, 1.0f, 0, 0 },
        { "iron_ore",     TXT_ITEM_IRON_ORE, TXT_ITEM_IRON_ORE_EN,     ItemType::Material, 0, 1.0f, 0, 0 },
        { "spirit_stone", TXT_ITEM_SPIRIT_STONE,   TXT_ITEM_SPIRIT_STONE_EN, ItemType::Material, 0, 1.0f, 0, 0 },
        { "slime_gel",    TXT_ITEM_SLIME_GEL,   TXT_ITEM_SLIME_GEL_EN,    ItemType::Material, 0, 1.0f, 0, 0 },
        { "wolf_fang",    TXT_ITEM_WOLF_FANG,   TXT_ITEM_WOLF_FANG_EN,    ItemType::Material, 0, 1.0f, 0, 0 },
        { "wolf_pelt",    TXT_ITEM_WOLF_PELT,   TXT_ITEM_WOLF_PELT_EN,    ItemType::Material, 0, 1.0f, 0, 0 },
        { "bear_paw",     TXT_ITEM_BEAR_PAW,   TXT_ITEM_BEAR_PAW_EN,     ItemType::Material, 0, 1.0f, 0, 0 },
        { "fire_flower",  TXT_ITEM_FIRE_FLOWER, TXT_ITEM_FIRE_FLOWER_EN,  ItemType::Material, 0, 1.0f, 0, 0 },

        // ---- 武器 ----
        { "wooden_sword", TXT_ITEM_WOODEN_SWORD,   TXT_ITEM_WOODEN_SWORD_EN, ItemType::Weapon,   0, 1.0f, 0, 0 },
        { "iron_sword",   TXT_ITEM_IRON_SWORD,   TXT_ITEM_IRON_SWORD_EN,   ItemType::Weapon,   8, 1.0f, 0, 0 },
        { "fang_sword",   TXT_ITEM_FANG_SWORD, TXT_ITEM_FANG_SWORD_EN,   ItemType::Weapon,  15, 0.7f, 0, 0 },

        // ---- 工具（效果寫在 Gatherable 的資料表裡）----
        { "axe",          TXT_ITEM_AXE, TXT_ITEM_AXE_EN,          ItemType::Tool,     0, 1.0f, 0, 0 },
        { "pickaxe",      TXT_ITEM_PICKAXE,   TXT_ITEM_PICKAXE_EN,      ItemType::Tool,     0, 1.0f, 0, 0 },

        // ---- 丹藥 ----
        { "heal_pill",       TXT_ITEM_HEAL_PILL, TXT_ITEM_HEAL_PILL_EN,       ItemType::Pill, 0, 1.0f, 50,  0 },
        { "qi_pill",         TXT_ITEM_QI_PILL, TXT_ITEM_QI_PILL_EN,         ItemType::Pill, 0, 1.0f,  0, 30 },
        // 築基丹：只有練氣三層能吃，吃了之後下一次突破成功率變 80%（見 Player::eatPill）
        { "foundation_pill", TXT_ITEM_FOUNDATION_PILL, TXT_ITEM_FOUNDATION_PILL_EN, ItemType::Pill, 0, 1.0f,  0,  0 },
    };
}

const ItemInfo* ItemDB::find(const std::string& id) {
    for (const ItemInfo& item : ITEMS) {
        if (id == item.id) return &item;
    }
    return nullptr;
}

std::string ItemDB::name(const std::string& id) {
    const ItemInfo* item = find(id);
    if (item) return item->name;
    return id;
}

std::string ItemDB::label(const std::string& id) {
    const ItemInfo* item = find(id);
    if (item) return item->label;
    return id;
}