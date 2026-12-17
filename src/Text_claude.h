#ifndef TEXT_H
#define TEXT_H
#include <cstdarg>
#include <cstdio>
#include <string>

// ============================================================================
// Text_claude.h：Claude 寫的「修仙味」版本，跟 Text.h 有一模一樣的常數名稱。
// 想試用：把原本的 Text.h 改名備份（例如 Text_old.h），再把這個檔案改名成 Text.h，重新 build。
// （include guard 故意跟 Text.h 一樣用 TEXT_H，兩個檔案只能擇一使用。）
// 注意：主選單、About、按鈕、右下角地圖名、最下面的操作說明是用內建 8px 英文字型畫的，
//       所以那些常數和所有 _EN 結尾的常數都保留英文（換成中文會變成方塊）。
//
// ---- 以下是原本 Text.h 的說明 ----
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
constexpr const char* TXT_MENU_TITLE  = "WENDAO ZHUJI";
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
constexpr const char* TXT_FMT_DEATH_LOSS     = "道基受損，修為散去 %d";
constexpr const char* TXT_FMT_DEATH_LOSS_EN  = "Cultivation -%d";
constexpr const char* TXT_FMT_DEATH_REALM    = "當前境界：%s";
constexpr const char* TXT_FMT_DEATH_REALM_EN = "Realm: %s";
constexpr const char* TXT_FMT_DEATH_COUNT    = "此生已歷 %d 劫";
constexpr const char* TXT_FMT_DEATH_COUNT_EN = "Deaths: %d";
constexpr const char* TXT_DEATH_RESPAWN_NOTE    = "一縷殘魂飄回青雲村，重塑肉身";
constexpr const char* TXT_DEATH_RESPAWN_NOTE_EN = "You will respawn in the village";
constexpr const char* TXT_DEATH_TRY_AGAIN    = "道心未滅，仙路未絕";
constexpr const char* TXT_DEATH_TRY_AGAIN_EN = "Try again!";

// ---------------------------------------------------------------------------
// 勝利畫面（VictoryScene）
// ---------------------------------------------------------------------------
constexpr const char* TXT_VICTORY_TITLE       = "築基功成";
constexpr const char* TXT_VICTORY_TITLE_EN    = "FOUNDATION ESTABLISHED";
constexpr const char* TXT_VICTORY_SUBTITLE    = "靈台清明，道基已成，自此仙凡兩隔！";
constexpr const char* TXT_VICTORY_SUBTITLE_EN = "You have reached the Foundation realm!";
constexpr const char* TXT_VICTORY_RECORD      = "修行錄";
constexpr const char* TXT_VICTORY_RECORD_EN   = "RECORD";
constexpr const char* TXT_FMT_VICTORY_TIME    = "%02d:%02d";   // 分:秒
constexpr const char* TXT_VICTORY_ROW_TIME      = "閉關時長";
constexpr const char* TXT_VICTORY_ROW_TIME_EN   = "Time";
constexpr const char* TXT_VICTORY_ROW_KILLS     = "斬妖除魔";
constexpr const char* TXT_VICTORY_ROW_KILLS_EN  = "Kills";
constexpr const char* TXT_VICTORY_ROW_DEATHS    = "身隕次數";
constexpr const char* TXT_VICTORY_ROW_DEATHS_EN = "Deaths";
constexpr const char* TXT_VICTORY_ROW_FAILED    = "衝關失敗";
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

constexpr const char* TXT_MONSTER_SLIME = "靈液怪";
constexpr const char* TXT_MONSTER_WOLF  = "嘯月狼";
constexpr const char* TXT_BOSS_BEAR     = "鐵甲熊";
constexpr const char* TXT_FMT_BOSS_BAR  = "%s  %d / %d";   // 名字  血量 / 最大血量

// 採集物名字（PlayScene 也用這幾個常數判斷要播哪種採集音效）
constexpr const char* TXT_GATHER_HERB        = "靈草叢";
constexpr const char* TXT_GATHER_ORE         = "靈石礦脈";
constexpr const char* TXT_GATHER_TREE        = "靈木";
constexpr const char* TXT_GATHER_FIRE_FLOWER = "赤炎花";

// ---------------------------------------------------------------------------
// 物品名字（ItemDB）：中文名 + 英文名
// ---------------------------------------------------------------------------
constexpr const char* TXT_ITEM_WOOD            = "木材";
constexpr const char* TXT_ITEM_WOOD_EN         = "Wood";
constexpr const char* TXT_ITEM_SPIRIT_HERB     = "靈草";
constexpr const char* TXT_ITEM_SPIRIT_HERB_EN  = "Spirit Herb";
constexpr const char* TXT_ITEM_IRON_ORE        = "靈石礦";
constexpr const char* TXT_ITEM_IRON_ORE_EN     = "Iron Ore";
constexpr const char* TXT_ITEM_SPIRIT_STONE    = "靈石";
constexpr const char* TXT_ITEM_SPIRIT_STONE_EN = "Spirit Stone";
constexpr const char* TXT_ITEM_SLIME_GEL       = "靈液";
constexpr const char* TXT_ITEM_SLIME_GEL_EN    = "Slime Gel";
constexpr const char* TXT_ITEM_WOLF_FANG       = "狼牙";
constexpr const char* TXT_ITEM_WOLF_FANG_EN    = "Wolf Fang";
constexpr const char* TXT_ITEM_WOLF_PELT       = "狼皮";
constexpr const char* TXT_ITEM_WOLF_PELT_EN    = "Wolf Pelt";
constexpr const char* TXT_ITEM_BEAR_PAW        = "熊掌";
constexpr const char* TXT_ITEM_BEAR_PAW_EN     = "Bear Paw";
constexpr const char* TXT_ITEM_FIRE_FLOWER     = "赤炎花";
constexpr const char* TXT_ITEM_FIRE_FLOWER_EN  = "Fire Flower";

constexpr const char* TXT_ITEM_WOODEN_SWORD    = "木劍";
constexpr const char* TXT_ITEM_WOODEN_SWORD_EN = "Wooden Sword";
constexpr const char* TXT_ITEM_IRON_SWORD      = "鐵劍";
constexpr const char* TXT_ITEM_IRON_SWORD_EN   = "Iron Sword";
constexpr const char* TXT_ITEM_FANG_SWORD      = "狼牙劍";
constexpr const char* TXT_ITEM_FANG_SWORD_EN   = "Fang Sword";

constexpr const char* TXT_ITEM_AXE             = "採集斧";
constexpr const char* TXT_ITEM_AXE_EN          = "Axe";
constexpr const char* TXT_ITEM_PICKAXE         = "礦鎬";
constexpr const char* TXT_ITEM_PICKAXE_EN      = "Pickaxe";

constexpr const char* TXT_ITEM_HEAL_PILL          = "回血丹";
constexpr const char* TXT_ITEM_HEAL_PILL_EN       = "Heal Pill";
constexpr const char* TXT_ITEM_QI_PILL            = "聚氣丹";
constexpr const char* TXT_ITEM_QI_PILL_EN         = "Qi Pill";
constexpr const char* TXT_ITEM_FOUNDATION_PILL    = "築基丹";
constexpr const char* TXT_ITEM_FOUNDATION_PILL_EN = "Foundation Pill";

// 物品種類
constexpr const char* TXT_TYPE_WEAPON   = "武器";
constexpr const char* TXT_TYPE_PILL     = "丹藥";
constexpr const char* TXT_TYPE_TOOL     = "工具";
constexpr const char* TXT_TYPE_MATERIAL = "天材地寶";

// 物品說明（背包 / 合成頁共用；有些背包版寫得比較長）
constexpr const char* TXT_FMT_DESC_ATK        = "攻擊 +%d";
constexpr const char* TXT_DESC_FAST_SUFFIX    = "，劍出如風";   // 接在攻擊 +N 後面
constexpr const char* TXT_DESC_AXE            = "收於行囊，伐木快上一倍";
constexpr const char* TXT_DESC_PICKAXE        = "收於行囊，方能開採靈石礦脈";
constexpr const char* TXT_DESC_TOOL           = "採集法器";
constexpr const char* TXT_DESC_FOUNDATION_PILL       = "練氣三層服下，下次衝關成功率增至八成";   // 背包
constexpr const char* TXT_DESC_FOUNDATION_PILL_SHORT = "練氣三層服下，衝關成功率八成";        // 合成頁
constexpr const char* TXT_FMT_DESC_HEAL       = "服下回復 %d 點氣血";
constexpr const char* TXT_FMT_DESC_QI         = "服下修為 +%d";
constexpr const char* TXT_DESC_MATERIAL       = "煉器、煉丹所需之材（鍛造台 / 煉丹爐）";   // 背包
constexpr const char* TXT_DESC_MATERIAL_SHORT = "材料";                            // 合成頁

// ---------------------------------------------------------------------------
// 畫面左上 HUD（Hud.cpp）
// ---------------------------------------------------------------------------
constexpr const char* TXT_HUD_MAXED          = "大道初成";
constexpr const char* TXT_HUD_CAN_BREAK      = "[K] 可衝關";
constexpr const char* TXT_HUD_PILL_ACTIVE    = "築基丹藥力中";
constexpr const char* TXT_HUD_QI_GLYPH       = "修";      // 沒有 icon_qi.png 時，修為條旁邊畫這個字
constexpr const char* TXT_HUD_QI_FULL        = "圓滿";
constexpr const char* TXT_FMT_HUD_VALUE      = "%d / %d";   // 血條、修為條上的數字
constexpr const char* TXT_HUD_KEY_WEAPON     = "Q";
constexpr const char* TXT_HUD_KEY_PILL       = "X";

// 畫面最下面的操作說明
constexpr const char* TXT_HUD_CONTROLS =
    "WASD: move  Q: attack  E: talk/gather/portal/craft  I: bag  K: breakthrough  C: +100 (cheat)  ESC: quit";

// 走到可以互動的東西旁邊時，頭上的 [E] 提示
constexpr const char* TXT_PROMPT_TALK   = "[E] 交談";
constexpr const char* TXT_PROMPT_PORTAL = "[E] 踏入傳送陣";
constexpr const char* TXT_PROMPT_FORGE  = "[E] 煉器";
constexpr const char* TXT_PROMPT_FURNACE = "[E] 煉丹";
constexpr const char* TXT_PROMPT_GATHER = "[E] 採集";

// 對話框右下角「按 E 繼續」的小字
constexpr const char* TXT_DIALOGUE_NEXT_KEY = "E";

// 右上角任務追蹤
constexpr const char* TXT_FMT_QUEST_KILL   = "【除妖】斬靈液怪 %d/%d";
constexpr const char* TXT_QUEST_RETURN     = "【除妖】回村向李長老覆命";

// ---------------------------------------------------------------------------
// 遊戲中的訊息（PlayScene 的 setMessage，畫面下方中間）
// ---------------------------------------------------------------------------
// 突破
constexpr const char* TXT_FMT_BREAK_OK     = "衝關成功！踏入 %s";   // %s = 新境界
constexpr const char* TXT_MSG_BREAK_FAIL   = "衝關失敗，真氣逆行，修為受損……";
constexpr const char* TXT_MSG_BREAK_NOT_ENOUGH = "修為尚淺，還不能衝關";
constexpr const char* TXT_MSG_BREAK_MAXED  = "已入築基，此地再無可破之關";

// 打怪 / 採集：先印第一段，每個掉落物再接一段 TXT_FMT_DROP
constexpr const char* TXT_FMT_KILLED       = "斬殺 %s，修為 +%d";
constexpr const char* TXT_FMT_GATHERED     = "採得 %s";
constexpr const char* TXT_FMT_DROP         = "，%s x%d";
constexpr const char* TXT_FMT_NEED_TOOL    = "需要%s才能採集";

// 地圖 / 復活
constexpr const char* TXT_FMT_ENTERED_MAP  = "踏入 %s";
constexpr const char* TXT_MSG_RESPAWNED    = "殘魂歸位，你在青雲村重塑肉身";

// 任務
constexpr const char* TXT_MSG_QUEST_ACCEPTED = "接下委託：除去靈液怪";
constexpr const char* TXT_FMT_QUEST_DONE     = "委託完成！得回血丹 x%d、修為 +%d";

// 背包 / 丹藥
constexpr const char* TXT_MSG_PILL_BACK      = "丹藥收回行囊";
constexpr const char* TXT_FMT_EQUIPPED       = "已執 %s";
constexpr const char* TXT_FMT_PILL_SET       = "%s 已備好，按 [X] 服下";
constexpr const char* TXT_FMT_CANT_EQUIP     = "%s 無法裝備";
constexpr const char* TXT_FMT_ATE            = "服下 %s，藥力化開";
constexpr const char* TXT_MSG_PILL_EMPTY     = "丹藥欄空空如也（按 I 打開行囊，點一下丹藥）";
constexpr const char* TXT_MSG_PILL_WRONG_REALM = "境界未到，築基丹需練氣三層方可服用";
constexpr const char* TXT_MSG_PILL_ACTIVE    = "築基丹藥力尚在，不必再服";

// 合成
constexpr const char* TXT_MSG_NOT_AT_STATION = "須在鍛造台或煉丹爐旁才能煉製";
constexpr const char* TXT_FMT_CRAFT_FAIL     = "材料不足，煉不出 %s";
constexpr const char* TXT_FMT_CRAFT_OK       = "煉成 %s！已收入行囊";

// ---------------------------------------------------------------------------
// 背包頁（InventoryPanel）
// ---------------------------------------------------------------------------
constexpr const char* TXT_BAG_TITLE          = "行囊";
constexpr const char* TXT_BAG_WEAPON         = "兵器";
constexpr const char* TXT_BAG_PILL           = "丹藥 [X]";
constexpr const char* TXT_BAG_BARE_HANDS     = "（赤手空拳）";
constexpr const char* TXT_BAG_EMPTY_SLOT     = "（空）";
constexpr const char* TXT_FMT_BAG_PILL_COUNT = "%s x%d";
constexpr const char* TXT_FMT_BAG_REALM      = "境界　%s";
constexpr const char* TXT_BAG_QI_FULL        = "修為　圓滿";
constexpr const char* TXT_FMT_BAG_QI         = "修為　%d / %d";
constexpr const char* TXT_FMT_BAG_HP         = "氣血　%d / %d";
constexpr const char* TXT_FMT_BAG_ATK        = "攻擊　%d";
constexpr const char* TXT_FMT_BAG_DEF        = "防禦　%d";
constexpr const char* TXT_BAG_PILL_ACTIVE    = "築基丹藥力運轉中";
constexpr const char* TXT_FMT_BAG_OVERFLOW   = "尚有 %d 種裝不下";
constexpr const char* TXT_BAG_HINT_WEAPON_SLOT = "手中兵器（點行囊裡別的兵器即可替換）";
constexpr const char* TXT_BAG_HINT_PILL_SLOT   = "[X] 服下　左鍵：收回行囊";
constexpr const char* TXT_BAG_PILL_SLOT_EMPTY  = "丹藥欄是空的：點行囊裡的丹藥放進來，再按 [X] 服下";
constexpr const char* TXT_BAG_HOVER_HINT     = "滑鼠移到物品上，可看其來歷";
constexpr const char* TXT_BAG_HINT_EQUIP     = "左鍵 / ENTER：持握";
constexpr const char* TXT_BAG_HINT_TO_PILL   = "左鍵 / ENTER：放入丹藥欄";
constexpr const char* TXT_BAG_CONTROLS       = "[I] 收起　左鍵 / ENTER：使用　[X] 服丹";

// ---------------------------------------------------------------------------
// 合成頁（CraftingPanel）
// ---------------------------------------------------------------------------
constexpr const char* TXT_CRAFT_FORGE        = "鍛造台";
constexpr const char* TXT_CRAFT_FORGE_SUB    = "鍛兵器、製法器";
constexpr const char* TXT_CRAFT_FURNACE      = "煉丹爐";
constexpr const char* TXT_CRAFT_FURNACE_SUB  = "以靈材煉丹";
constexpr const char* TXT_CRAFT_CAN          = "可煉製";
constexpr const char* TXT_CRAFT_NOTHING      = "此處無物可煉";
constexpr const char* TXT_FMT_CRAFT_HAVE_NEED = "%d/%d";   // 有幾個 / 要幾個
constexpr const char* TXT_CRAFT_ARROW        = "→";
constexpr const char* TXT_FMT_CRAFT_OWNED    = "行囊中有 %d 個";
constexpr const char* TXT_CRAFT_BUTTON       = "煉製";
constexpr const char* TXT_CRAFT_BUTTON_NO    = "材料不足";
constexpr const char* TXT_CRAFT_CONTROLS     = "[E] / [ESC] 離開　↑↓ 選配方　ENTER 或點按鈕：煉製";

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
    "斬妖、採藥皆可積累修為，修為圓滿便按 K 衝關。",
    "近來山林靈液怪作亂，去替村子除掉 3 隻吧！",
};
// 李長老：任務進行中（%d = 還剩幾隻）
constexpr const char* TXT_FMT_ELDER_ACTIVE = "還有 %d 隻靈液怪在山林作亂，出村口傳送陣便是。";
// 李長老：可以回報（講完發獎勵）
constexpr const char* TXT_ELDER_TURN_IN[] = {
    "好！除妖有功，這 3 顆回血丹與些許修為，收下吧。",
    "想再精進，去尋王鐵匠和藥童小青。",
};
// 李長老：任務完成以後
constexpr const char* TXT_ELDER_DONE = "築基機緣藏在山林深處，那頭鐵甲熊可不好惹，多加小心。";

// 王鐵匠：已經有鐵劍 / 狼牙劍
constexpr const char* TXT_SMITH_HAS_SWORD = "好劍！再湊 4 狼牙、2 塊礦、1 張狼皮，老夫給你打把狼牙劍。";
// 王鐵匠：第一次見面
constexpr const char* TXT_SMITH_GREET[] = {
    "喲，新來的小道友！兵器法器都在我這鍛造台打，站旁邊按 E。",
    "3 塊木材打把採集斧，再添 1 顆狼牙便是礦鎬。",
    "有了礦鎬去挖靈石礦，3 塊礦配 2 塊木材，就能鍛把鐵劍。",
};

// 藥童小青：已經有築基丹
constexpr const char* TXT_HERBALIST_HAS_PILL = "等到練氣三層再服築基丹，衝關把握就大多了！";
// 藥童小青：第一次見面
constexpr const char* TXT_HERBALIST_GREET[] = {
    "師兄好～我是藥童小青。",
    "2 株靈草煉回血丹，再添 2 份靈液就是聚氣丹。",
    "築基丹要赤炎花、熊掌和 2 塊靈石礦，都在山林深處喔！",
};

#endif
