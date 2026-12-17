#ifndef TEXT_H
#define TEXT_H
#include <cstdarg>
#include <cstdio>
#include <string>

// ============================================================================
// Text.h：玩家在畫面上看得到的所有文字都集中在這裡。
//
// 想改台詞、改按鈕字、改物品名字，只要改這個檔案，不用到處翻 .cpp。
// （之後如果要做英文版，也只要換掉這個檔案的內容。）
//
// 兩種常數：
//   1. 一般文字：直接用，例如 setMessage(TXT_MSG_PILL_BACK);
//   2. 有數字 / 名字要填進去的「格式字串」：名字裡有 FMT，
//      裡面的 %d（整數）、%s（字串）會被換掉，要用下面的 textf() 來組字：
//        setMessage(textf(TXT_FMT_CRAFTED, name.c_str()));
//      注意 %s 要給 const char*，std::string 記得加 .c_str()。
//
// 不放在這裡的：除錯用的 fprintf 訊息、物品 id（"wood"）、音效名、圖片路徑，
// 這些玩家看不到，也不能隨便改（程式靠它們找東西）。
// ============================================================================

// 用法跟 printf 一樣，但回傳 std::string。
// 後面那串 __attribute__ 讓 g++ -Wall 幫忙檢查 %d / %s 跟參數有沒有對上。
inline std::string textf(const char* fmt, ...) __attribute__((format(gnu_printf, 1, 2)));
inline std::string textf(const char* fmt, ...) {
    char buf[256];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    return buf;
}

// ---------------------------------------------------------------------------
// 視窗
// ---------------------------------------------------------------------------
constexpr const char* TXT_WINDOW_TITLE = "Allegro Hello";

// ---------------------------------------------------------------------------
// 主選單（MenuScene）：內建英文字型畫的，只能用英文
// ---------------------------------------------------------------------------
constexpr const char* TXT_MENU_TITLE_1  = "WENDAO";
constexpr const char* TXT_MENU_TITLE_2  = "ZHUJI";
constexpr const char* TXT_MENU_SUBTITLE = "- The Path to Foundation -";
constexpr const char* TXT_MENU_HINT     = "Arrows / mouse: choose    Enter / click: OK";

// 按鈕
constexpr const char* TXT_BTN_START   = "START";
constexpr const char* TXT_BTN_ABOUT   = "ABOUT";
constexpr const char* TXT_BTN_EXIT    = "EXIT";
constexpr const char* TXT_BTN_BACK    = "BACK";
constexpr const char* TXT_BTN_RESPAWN = "RESPAWN";
constexpr const char* TXT_BTN_MENU    = "MENU";
constexpr const char* TXT_BTN_REPLAY  = "REPLAY";

// ---------------------------------------------------------------------------
// 關於頁（AboutScene）：一樣是內建英文字型
// ---------------------------------------------------------------------------
constexpr const char* TXT_ABOUT_TITLE = "ABOUT";
constexpr const char* TXT_ABOUT_HEADING_CONTROLS = "CONTROLS";   // 這兩行會畫成金色標題
constexpr const char* TXT_ABOUT_HEADING_CREDITS  = "CREDITS";
// 一行一個字串，"" = 空一行
constexpr const char* TXT_ABOUT_LINES[] = {
    "WenDao ZhuJi - a 2D cultivation RPG.",
    "Fight monsters, gather herbs and ore, craft pills and swords,",
    "and break through to Foundation Establishment to win.",
    "",
    TXT_ABOUT_HEADING_CONTROLS,
    "WASD move   Q attack   E gather (hold)   K breakthrough",
    "I bag   R craft   X eat pill   ESC back to menu",
    "",
    TXT_ABOUT_HEADING_CREDITS,
    "Programming: (your name / student ID)",
    "Engine: Allegro 5",
    "Art: AI-generated, see CREDITS.md",
};

// ---------------------------------------------------------------------------
// 死亡畫面（DeathScene）：每一句有中文版和英文版（沒有中文字型時用英文）
// ---------------------------------------------------------------------------
constexpr const char* TXT_DEATH_TITLE        = "身死道消";
constexpr const char* TXT_DEATH_TITLE_EN     = "YOU HAVE FALLEN";
constexpr const char* TXT_FMT_DEATH_LOSS     = "修為散盡 -%d";
constexpr const char* TXT_FMT_DEATH_LOSS_EN  = "Cultivation -%d";
constexpr const char* TXT_FMT_DEATH_REALM    = "當前境界：%s";
constexpr const char* TXT_FMT_DEATH_REALM_EN = "Realm: %s";
constexpr const char* TXT_FMT_DEATH_COUNT    = "歷劫隕落 %d 次";
constexpr const char* TXT_FMT_DEATH_COUNT_EN = "Deaths: %d";
constexpr const char* TXT_DEATH_RESPAWN_NOTE    = "殘魂歸位，重返青雲村";
constexpr const char* TXT_DEATH_RESPAWN_NOTE_EN = "You will respawn in the village";
constexpr const char* TXT_DEATH_TRY_AGAIN    = "道心猶存，再踏仙途";
constexpr const char* TXT_DEATH_TRY_AGAIN_EN = "Try again!";

// ---------------------------------------------------------------------------
// 勝利畫面（VictoryScene）
// ---------------------------------------------------------------------------
constexpr const char* TXT_VICTORY_TITLE       = "大道築基";
constexpr const char* TXT_VICTORY_TITLE_EN    = "FOUNDATION ESTABLISHED";
constexpr const char* TXT_VICTORY_SUBTITLE    = "道友靈台清明，終成築基，仙途自此坦蕩！";
constexpr const char* TXT_VICTORY_SUBTITLE_EN = "You have reached the Foundation realm!";
constexpr const char* TXT_VICTORY_RECORD      = "仙途錄";
constexpr const char* TXT_VICTORY_RECORD_EN   = "RECORD";
constexpr const char* TXT_FMT_VICTORY_TIME    = "%02d:%02d";   // 分:秒
constexpr const char* TXT_VICTORY_ROW_TIME      = "修行歲月";
constexpr const char* TXT_VICTORY_ROW_TIME_EN   = "Time";
constexpr const char* TXT_VICTORY_ROW_KILLS     = "斬妖除魔";
constexpr const char* TXT_VICTORY_ROW_KILLS_EN  = "Kills";
constexpr const char* TXT_VICTORY_ROW_DEATHS    = "歷劫隕落";
constexpr const char* TXT_VICTORY_ROW_DEATHS_EN = "Deaths";
constexpr const char* TXT_VICTORY_ROW_FAILED    = "衝關受挫";
constexpr const char* TXT_VICTORY_ROW_FAILED_EN = "Failed";

// ---------------------------------------------------------------------------
// 地圖名字（右下角、傳送後的訊息）
// ---------------------------------------------------------------------------
constexpr const char* TXT_MAP_VILLAGE = "Qingyun Village";
constexpr const char* TXT_MAP_WILDS   = "Spirit Beast Forest";

// ---------------------------------------------------------------------------
// 境界（Player.cpp 的境界表）：中文名 + 英文短名
// ---------------------------------------------------------------------------
constexpr const char* TXT_REALM_QI_1         = "練氣一層";
constexpr const char* TXT_REALM_QI_1_EN      = "Qi 1";
constexpr const char* TXT_REALM_QI_2         = "練氣二層";
constexpr const char* TXT_REALM_QI_2_EN      = "Qi 2";
constexpr const char* TXT_REALM_QI_3         = "練氣三層";
constexpr const char* TXT_REALM_QI_3_EN      = "Qi 3";
constexpr const char* TXT_REALM_FOUNDATION    = "築基期";
constexpr const char* TXT_REALM_FOUNDATION_EN = "Foundation";

// ---------------------------------------------------------------------------
// 名字：NPC、怪物、Boss、採集物
// ---------------------------------------------------------------------------
constexpr const char* TXT_NPC_ELDER     = "李長老";
constexpr const char* TXT_NPC_SMITH     = "王鐵匠";
constexpr const char* TXT_NPC_HERBALIST = "藥童小青";

constexpr const char* TXT_MONSTER_SLIME = "Slime";
constexpr const char* TXT_MONSTER_WOLF  = "Wolf";
constexpr const char* TXT_BOSS_BEAR     = "鐵甲妖熊";
constexpr const char* TXT_FMT_BOSS_BAR  = "%s  %d / %d";   // 名字  血量 / 最大血量

// 採集物名字（PlayScene 也用這幾個常數判斷要播哪種採集音效）
constexpr const char* TXT_GATHER_HERB        = "Spirit Herb";
constexpr const char* TXT_GATHER_ORE         = "Iron Ore";
constexpr const char* TXT_GATHER_TREE        = "Tree";
constexpr const char* TXT_GATHER_FIRE_FLOWER = "Fire Flower";

// ---------------------------------------------------------------------------
// 物品名字（ItemDB）：中文名 + 英文名
// ---------------------------------------------------------------------------
constexpr const char* TXT_ITEM_WOOD            = "靈木";
constexpr const char* TXT_ITEM_WOOD_EN         = "Wood";
constexpr const char* TXT_ITEM_SPIRIT_HERB     = "靈草";
constexpr const char* TXT_ITEM_SPIRIT_HERB_EN  = "Spirit Herb";
constexpr const char* TXT_ITEM_IRON_ORE        = "靈鐵礦";
constexpr const char* TXT_ITEM_IRON_ORE_EN     = "Iron Ore";
constexpr const char* TXT_ITEM_SPIRIT_STONE    = "下品靈石";
constexpr const char* TXT_ITEM_SPIRIT_STONE_EN = "Spirit Stone";
constexpr const char* TXT_ITEM_SLIME_GEL       = "妖靈液";
constexpr const char* TXT_ITEM_SLIME_GEL_EN    = "Slime Gel";
constexpr const char* TXT_ITEM_WOLF_FANG       = "妖狼牙";
constexpr const char* TXT_ITEM_WOLF_FANG_EN    = "Wolf Fang";
constexpr const char* TXT_ITEM_WOLF_PELT       = "妖狼皮";
constexpr const char* TXT_ITEM_WOLF_PELT_EN    = "Wolf Pelt";
constexpr const char* TXT_ITEM_BEAR_PAW        = "鐵甲熊掌";
constexpr const char* TXT_ITEM_BEAR_PAW_EN     = "Bear Paw";
constexpr const char* TXT_ITEM_FIRE_FLOWER     = "赤炎靈花";
constexpr const char* TXT_ITEM_FIRE_FLOWER_EN  = "Fire Flower";

constexpr const char* TXT_ITEM_WOODEN_SWORD    = "青木法劍";
constexpr const char* TXT_ITEM_WOODEN_SWORD_EN = "Wooden Sword";
constexpr const char* TXT_ITEM_IRON_SWORD      = "玄鐵靈劍";
constexpr const char* TXT_ITEM_IRON_SWORD_EN   = "Iron Sword";
constexpr const char* TXT_ITEM_FANG_SWORD      = "狼牙妖劍";
constexpr const char* TXT_ITEM_FANG_SWORD_EN   = "Fang Sword";

constexpr const char* TXT_ITEM_AXE             = "伐木靈斧";
constexpr const char* TXT_ITEM_AXE_EN          = "Axe";
constexpr const char* TXT_ITEM_PICKAXE         = "開山靈鎬";
constexpr const char* TXT_ITEM_PICKAXE_EN      = "Pickaxe";

constexpr const char* TXT_ITEM_HEAL_PILL          = "回春丹";
constexpr const char* TXT_ITEM_HEAL_PILL_EN       = "Heal Pill";
constexpr const char* TXT_ITEM_QI_PILL            = "聚氣丹";
constexpr const char* TXT_ITEM_QI_PILL_EN         = "Qi Pill";
constexpr const char* TXT_ITEM_FOUNDATION_PILL    = "築基丹";
constexpr const char* TXT_ITEM_FOUNDATION_PILL_EN = "Foundation Pill";

// 物品種類
constexpr const char* TXT_TYPE_WEAPON   = "法器";
constexpr const char* TXT_TYPE_PILL     = "靈丹";
constexpr const char* TXT_TYPE_TOOL     = "器物";
constexpr const char* TXT_TYPE_MATERIAL = "靈材";

// 物品說明（背包 / 合成頁共用；有些背包版寫得比較長）
constexpr const char* TXT_FMT_DESC_ATK        = "攻伐 +%d";
constexpr const char* TXT_DESC_FAST_SUFFIX    = "，出劍更疾";   // 接在攻擊 +N 後面
constexpr const char* TXT_DESC_AXE            = "置於儲物袋中，伐木之速倍增";
constexpr const char* TXT_DESC_PICKAXE        = "置於儲物袋中，方可開採靈鐵礦";
constexpr const char* TXT_DESC_TOOL           = "採集器物";
constexpr const char* TXT_DESC_FOUNDATION_PILL       = "練氣三層服之，下次衝關成功率增至 80%";   // 背包
constexpr const char* TXT_DESC_FOUNDATION_PILL_SHORT = "練氣三層服之，下次衝關成功率 80%";        // 合成頁
constexpr const char* TXT_FMT_DESC_HEAL       = "恢復 %d 點氣血";
constexpr const char* TXT_FMT_DESC_QI         = "靈力 +%d";
constexpr const char* TXT_DESC_MATERIAL       = "煉器煉丹靈材（鍛造台 / 煉丹爐）";   // 背包
constexpr const char* TXT_DESC_MATERIAL_SHORT = "靈材";                            // 合成頁

// ---------------------------------------------------------------------------
// 畫面左上 HUD（Hud.cpp）
// ---------------------------------------------------------------------------
constexpr const char* TXT_HUD_MAXED          = "大道初成";
constexpr const char* TXT_HUD_CAN_BREAK      = "[K] 可衝關";
constexpr const char* TXT_HUD_PILL_ACTIVE    = "築基丹力湧動";
constexpr const char* TXT_HUD_QI_GLYPH       = "靈";      // 沒有 icon_qi.png 時，修為條旁邊畫這個字
constexpr const char* TXT_HUD_QI_FULL        = "圓滿";
constexpr const char* TXT_FMT_HUD_VALUE      = "%d / %d";   // 血條、修為條上的數字
constexpr const char* TXT_HUD_KEY_WEAPON     = "Q";
constexpr const char* TXT_HUD_KEY_PILL       = "X";

// 畫面最下面的操作說明
constexpr const char* TXT_HUD_CONTROLS =
    "WASD: move  Q: attack  E: talk/gather/portal/craft  I: bag  K: breakthrough  C: +100 (cheat)  ESC: quit";

// 走到可以互動的東西旁邊時，頭上的 [E] 提示
constexpr const char* TXT_PROMPT_TALK   = "[E] 交談";
constexpr const char* TXT_PROMPT_PORTAL = "[E] 傳送陣";
constexpr const char* TXT_PROMPT_FORGE  = "[E] 煉器";
constexpr const char* TXT_PROMPT_FURNACE = "[E] 煉丹";
constexpr const char* TXT_PROMPT_GATHER = "[E] 採集";

// 對話框右下角「按 E 繼續」的小字
constexpr const char* TXT_DIALOGUE_NEXT_KEY = "E";

// 右上角任務追蹤
constexpr const char* TXT_FMT_QUEST_KILL   = "宗門委託：斬殺靈液怪 %d/%d";
constexpr const char* TXT_QUEST_RETURN     = "宗門委託：回村稟報李長老";

// ---------------------------------------------------------------------------
// 遊戲中的訊息（PlayScene 的 setMessage，畫面下方中間）
// ---------------------------------------------------------------------------
// 突破
constexpr const char* TXT_FMT_BREAK_OK     = "靈台頓悟！晉入%s";   // %s = 新境界
constexpr const char* TXT_MSG_BREAK_FAIL   = "衝關失利，靈力反噬散失";
constexpr const char* TXT_MSG_BREAK_NOT_ENOUGH = "靈力未滿，尚難衝關";
constexpr const char* TXT_MSG_BREAK_MAXED  = "已臻築基之境";

// 打怪 / 採集：先印第一段，每個掉落物再接一段 TXT_FMT_DROP
constexpr const char* TXT_FMT_KILLED       = "斬殺 %s！靈力 +%d";
constexpr const char* TXT_FMT_GATHERED     = "採得 %s";
constexpr const char* TXT_FMT_DROP         = "，獲 %s x%d";
constexpr const char* TXT_FMT_NEED_TOOL    = "需備有 %s";

// 地圖 / 復活
constexpr const char* TXT_FMT_ENTERED_MAP  = "踏入 %s";
constexpr const char* TXT_MSG_RESPAWNED    = "神魂歸位，已重返青雲村";

// 任務
constexpr const char* TXT_MSG_QUEST_ACCEPTED = "領命：清剿靈液怪";
constexpr const char* TXT_FMT_QUEST_DONE     = "委託達成！賜予 回春丹 x%d、靈力 +%d";

// 背包 / 丹藥
constexpr const char* TXT_MSG_PILL_BACK      = "靈丹收入儲物袋";
constexpr const char* TXT_FMT_EQUIPPED       = "祭出法器 %s";
constexpr const char* TXT_FMT_PILL_SET       = "%s 已備妥，按 [X] 吞服";
constexpr const char* TXT_FMT_CANT_EQUIP     = "%s 無法佩帶";
constexpr const char* TXT_FMT_ATE            = "吞服 %s";
constexpr const char* TXT_MSG_PILL_EMPTY     = "丹匣空空（按 I 開啟儲物袋擇丹）";
constexpr const char* TXT_MSG_PILL_WRONG_REALM = "須至練氣三層方可服用築基丹";
constexpr const char* TXT_MSG_PILL_ACTIVE    = "築基丹藥力尚在，無需重複吞服";

// 合成
constexpr const char* TXT_MSG_NOT_AT_STATION = "須臨近鍛造台或煉丹爐方可開爐";
constexpr const char* TXT_FMT_CRAFT_FAIL     = "靈材不足，難成 %s";
constexpr const char* TXT_FMT_CRAFT_OK       = "煉成 %s（已收入儲物袋）";

// ---------------------------------------------------------------------------
// 背包頁（InventoryPanel）
// ---------------------------------------------------------------------------
constexpr const char* TXT_BAG_TITLE          = "儲物袋";
constexpr const char* TXT_BAG_WEAPON         = "法器";
constexpr const char* TXT_BAG_PILL           = "靈丹 [X]";
constexpr const char* TXT_BAG_BARE_HANDS     = "（赤手）";
constexpr const char* TXT_BAG_EMPTY_SLOT     = "（空置）";
constexpr const char* TXT_FMT_BAG_PILL_COUNT = "%s x%d";
constexpr const char* TXT_FMT_BAG_REALM      = "境界 %s";
constexpr const char* TXT_BAG_QI_FULL        = "靈力 圓滿";
constexpr const char* TXT_FMT_BAG_QI         = "靈力 %d / %d";
constexpr const char* TXT_FMT_BAG_HP         = "氣血 %d / %d";
constexpr const char* TXT_FMT_BAG_ATK        = "攻伐 %d";
constexpr const char* TXT_FMT_BAG_DEF        = "護體 %d";
constexpr const char* TXT_BAG_PILL_ACTIVE    = "築基丹藥力正盛";
constexpr const char* TXT_FMT_BAG_OVERFLOW   = "尚有 %d 種靈物未顯";
constexpr const char* TXT_BAG_HINT_WEAPON_SLOT = "佩帶中（點選袋中他器即可替換）";
constexpr const char* TXT_BAG_HINT_PILL_SLOT   = "[X] 吞服 左鍵：收歸袋中";
constexpr const char* TXT_BAG_PILL_SLOT_EMPTY  = "丹匣未置丹：點選袋中靈丹備妥，按 [X] 即可吞服";
constexpr const char* TXT_BAG_HOVER_HINT     = "游標移至靈物可觀其詳";
constexpr const char* TXT_BAG_HINT_EQUIP     = "左鍵 / ENTER：佩帶";
constexpr const char* TXT_BAG_HINT_TO_PILL   = "左鍵 / ENTER：置入丹匣";
constexpr const char* TXT_BAG_CONTROLS       = "[I] 收起 左鍵 / ENTER：啟用 [X] 服丹";

// ---------------------------------------------------------------------------
// 合成頁（CraftingPanel）
// ---------------------------------------------------------------------------
constexpr const char* TXT_CRAFT_FORGE        = "鍛造台";
constexpr const char* TXT_CRAFT_FORGE_SUB    = "鍛造法器與器物";
constexpr const char* TXT_CRAFT_FURNACE      = "煉丹爐";
constexpr const char* TXT_CRAFT_FURNACE_SUB  = "開爐煉製靈丹";
constexpr const char* TXT_CRAFT_CAN          = "可煉製";
constexpr const char* TXT_CRAFT_NOTHING      = "此處無物可煉";
constexpr const char* TXT_FMT_CRAFT_HAVE_NEED = "%d/%d";   // 有幾個 / 要幾個
constexpr const char* TXT_CRAFT_ARROW        = "→";
constexpr const char* TXT_FMT_CRAFT_OWNED    = "袋中存有 %d 件";
constexpr const char* TXT_CRAFT_BUTTON       = "煉製";
constexpr const char* TXT_CRAFT_BUTTON_NO    = "靈材不足";
constexpr const char* TXT_CRAFT_CONTROLS     = "[E] / [ESC] 離開 ↑↓ 擇方 ENTER 或點按：煉製";

// 舊版合成清單（Crafting::drawPanel，目前沒有被呼叫，留著備用）
constexpr const char* TXT_OLD_CRAFT_TITLE    = "Crafting  [R] close";
constexpr const char* TXT_OLD_CRAFT_SELECTOR = ">";
constexpr const char* TXT_OLD_CRAFT_HINT     = "UP/DOWN: select ENTER: craft";
constexpr const char* TXT_FMT_OLD_CRAFT_NEED = "%s %d/%d";   // 素材名 有幾個/要幾個

// ---------------------------------------------------------------------------
// NPC 對話（NpcDialogue.cpp）：每個陣列 = 一段對話，一個字串 = 對話框的一頁
// ---------------------------------------------------------------------------
// 李長老：還沒接任務（講完自動接任務）
constexpr const char* TXT_ELDER_GREET[] = {
    "你便是新入門的弟子？老夫乃青雲村李長老。",
    "斬妖採藥皆可積蓄靈力，靈力圓滿按 K 即可衝關。",
    "靈獸山林近來靈液怪作祟，替老夫除掉 3 隻吧！",
};
// 李長老：任務進行中（%d = 還剩幾隻）
constexpr const char* TXT_FMT_ELDER_ACTIVE = "靈液怪尚餘 %d 隻，踏出村口傳送陣便是山林。";
// 李長老：可以回報（講完發獎勵）
constexpr const char* TXT_ELDER_TURN_IN[] = {
    "善哉！這 3 枚回春丹與些許靈力，便賜予你吧。",
    "欲求精進，可去尋王鐵匠與藥童小青指點。",
};
// 李長老：任務完成以後
constexpr const char* TXT_ELDER_DONE = "築基機緣隱於山林深處，切記提防那頭鐵甲妖熊。";

// 王鐵匠：已經有鐵劍 / 狼牙劍
constexpr const char* TXT_SMITH_HAS_SWORD = "好劍！備齊 4 狼牙、2 礦、1 狼皮，還可鑄狼牙妖劍。";
// 王鐵匠：第一次見面
constexpr const char* TXT_SMITH_GREET[] = {
    "呦，新來的師弟！法器皆在我這鍛造台鑄，站旁按 E。",
    "3 塊靈木可打伐木靈斧，再添 1 顆狼牙便是開山靈鎬。",
    "持鎬方可採靈鐵礦，3 塊靈礦配 2 塊靈木即成玄鐵靈劍。",
};

// 藥童小青：已經有築基丹
constexpr const char* TXT_HERBALIST_HAS_PILL = "修至練氣三層再服築基丹，衝關成算方可大增！";
// 藥童小青：第一次見面
constexpr const char* TXT_HERBALIST_GREET[] = {
    "師兄安好～小青在此看守丹爐。",
    "2 株靈草煉回春丹，再佐 2 份妖靈液便是聚氣丹。",
    "築基丹需赤炎靈花、熊掌與 2 塊靈礦，皆在山林深處！",
};

#endif