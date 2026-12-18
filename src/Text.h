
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
constexpr const char* TXT_WINDOW_TITLE = "問道築基 Demo";

// ---------------------------------------------------------------------------
// 主選單（MenuScene）
// ---------------------------------------------------------------------------
constexpr const char* TXT_MENU_TITLE  = "問道築基";
constexpr const char* TXT_MENU_SUBTITLE = "— 踏仙途，求大道 —";
constexpr const char* TXT_MENU_HINT     = "方向鍵／滑鼠：選擇　Enter／點擊：確認";

// 按鈕
constexpr const char* TXT_BTN_START   = "開始遊戲";
constexpr const char* TXT_BTN_ABOUT   = "遊戲介紹";
constexpr const char* TXT_BTN_EXIT    = "離開遊戲";
constexpr const char* TXT_BTN_BACK    = "回到主選單";
constexpr const char* TXT_BTN_RESPAWN = "重生";
constexpr const char* TXT_BTN_MENU    = "回到主選單";
constexpr const char* TXT_BTN_REPLAY  = "再玩一次";

// ---------------------------------------------------------------------------
// 關於頁（AboutScene）
// ---------------------------------------------------------------------------
constexpr const char* TXT_ABOUT_TITLE = "遊戲介紹";
constexpr const char* TXT_ABOUT_HEADING_CONTROLS = "操作說明";   // 這兩行會畫成金色標題
constexpr const char* TXT_ABOUT_HEADING_CREDITS  = "製作資訊";
// 一行一個字串，"" = 空一行
constexpr const char* TXT_ABOUT_LINES[] = {
    "《問道築基》是一款 2D 修仙角色扮演遊戲。",
    "斬妖除魔、採集靈物、煉製丹藥、鍛造法器，",
    "一路修行突破，直至築基成功，踏上仙途。",
    "",
    TXT_ABOUT_HEADING_CONTROLS,
    "WASD 移動   Q 攻擊   E 互動/採集/傳送/煉製",
    "I 開啟背包   K 突破   X 服用服丹   ESC 返回主選單",
    "",
    TXT_ABOUT_HEADING_CREDITS,
    "程式設計：朱傳翊 / 114070024",
    "遊戲引擎：Allegro 5",
    "美術資源：由 gemini 生成，並進行後處理",
    "音效資源：由 claude 生成",
    "背景 BGM：由 Eleven Music 生成"
};

// ---------------------------------------------------------------------------
// 死亡畫面（DeathScene）：每一句有中文版和英文版（沒有中文字型時用英文）
// ---------------------------------------------------------------------------
constexpr const char* TXT_DEATH_TITLE        = "身殞道消";
constexpr const char* TXT_DEATH_TITLE_EN     = "YOU HAVE FALLEN";
constexpr const char* TXT_FMT_DEATH_LOSS     = "修為散失 -%d";
constexpr const char* TXT_FMT_DEATH_LOSS_EN  = "Cultivation -%d";
constexpr const char* TXT_FMT_DEATH_REALM    = "當前境界：%s";
constexpr const char* TXT_FMT_DEATH_REALM_EN = "Realm: %s";
constexpr const char* TXT_FMT_DEATH_COUNT    = "已隕落 %d 次";
constexpr const char* TXT_FMT_DEATH_COUNT_EN = "Deaths: %d";
constexpr const char* TXT_DEATH_RESPAWN_NOTE    = "重返村落後可重新踏上仙途";
constexpr const char* TXT_DEATH_RESPAWN_NOTE_EN = "You will respawn in the village";
constexpr const char* TXT_DEATH_TRY_AGAIN    = "道心未滅，再戰一回";
constexpr const char* TXT_DEATH_TRY_AGAIN_EN = "Try again!";

// ---------------------------------------------------------------------------
// 勝利畫面（VictoryScene）
// ---------------------------------------------------------------------------
constexpr const char* TXT_VICTORY_TITLE       = "築基功成";
constexpr const char* TXT_VICTORY_TITLE_EN    = "FOUNDATION ESTABLISHED";
constexpr const char* TXT_VICTORY_SUBTITLE    = "恭賀道友築基有成，自此仙途萬里！";
constexpr const char* TXT_VICTORY_SUBTITLE_EN = "You have reached the Foundation realm!";
constexpr const char* TXT_VICTORY_RECORD      = "修行紀錄";
constexpr const char* TXT_VICTORY_RECORD_EN   = "RECORD";
constexpr const char* TXT_FMT_VICTORY_TIME    = "%02d:%02d";   // 分:秒
constexpr const char* TXT_VICTORY_ROW_TIME      = "修行耗時";
constexpr const char* TXT_VICTORY_ROW_TIME_EN   = "Time";
constexpr const char* TXT_VICTORY_ROW_KILLS     = "斬妖數目";
constexpr const char* TXT_VICTORY_ROW_KILLS_EN  = "Kills";
constexpr const char* TXT_VICTORY_ROW_DEATHS    = "隕落次數";
constexpr const char* TXT_VICTORY_ROW_DEATHS_EN = "Deaths";
constexpr const char* TXT_VICTORY_ROW_FAILED    = "突破失敗";
constexpr const char* TXT_VICTORY_ROW_FAILED_EN = "Failed";

// ---------------------------------------------------------------------------
// 地圖名字（右下角、傳送後的訊息）
// ---------------------------------------------------------------------------
constexpr const char* TXT_MAP_VILLAGE = "青雲村";
constexpr const char* TXT_MAP_WILDS   = "靈獸山脈";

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
constexpr const char* TXT_MONSTER_WOLF  = "妖狼";
constexpr const char* TXT_BOSS_BEAR     = "鐵甲熊";
constexpr const char* TXT_FMT_BOSS_BAR  = "%s  %d / %d";   // 名字  血量 / 最大血量

// 採集物名字（PlayScene 也用這幾個常數判斷要播哪種採集音效）
constexpr const char* TXT_GATHER_HERB        = "靈草";
constexpr const char* TXT_GATHER_ORE         = "靈石礦";
constexpr const char* TXT_GATHER_TREE        = "靈木";
constexpr const char* TXT_GATHER_FIRE_FLOWER = "赤炎花";

// ---------------------------------------------------------------------------
// 物品名字（ItemDB）：中文名 + 英文名
// ---------------------------------------------------------------------------
constexpr const char* TXT_ITEM_WOOD            = "靈木";
constexpr const char* TXT_ITEM_WOOD_EN         = "Wood";
constexpr const char* TXT_ITEM_SPIRIT_HERB     = "靈草";
constexpr const char* TXT_ITEM_SPIRIT_HERB_EN  = "Spirit Herb";
constexpr const char* TXT_ITEM_IRON_ORE        = "靈石礦";
constexpr const char* TXT_ITEM_IRON_ORE_EN     = "Iron Ore";
constexpr const char* TXT_ITEM_SPIRIT_STONE    = "靈石";
constexpr const char* TXT_ITEM_SPIRIT_STONE_EN = "Spirit Stone";
constexpr const char* TXT_ITEM_SLIME_GEL       = "靈液";
constexpr const char* TXT_ITEM_SLIME_GEL_EN    = "Slime Gel";
constexpr const char* TXT_ITEM_WOLF_FANG       = "妖狼牙";
constexpr const char* TXT_ITEM_WOLF_FANG_EN    = "Wolf Fang";
constexpr const char* TXT_ITEM_WOLF_PELT       = "妖狼皮";
constexpr const char* TXT_ITEM_WOLF_PELT_EN    = "Wolf Pelt";
constexpr const char* TXT_ITEM_BEAR_PAW        = "熊掌";
constexpr const char* TXT_ITEM_BEAR_PAW_EN     = "Bear Paw";
constexpr const char* TXT_ITEM_FIRE_FLOWER     = "赤炎花";
constexpr const char* TXT_ITEM_FIRE_FLOWER_EN  = "Fire Flower";

constexpr const char* TXT_ITEM_WOODEN_SWORD    = "桃木劍";
constexpr const char* TXT_ITEM_WOODEN_SWORD_EN = "Wooden Sword";
constexpr const char* TXT_ITEM_IRON_SWORD      = "精鐵劍";
constexpr const char* TXT_ITEM_IRON_SWORD_EN   = "Iron Sword";
constexpr const char* TXT_ITEM_FANG_SWORD      = "狼牙劍";
constexpr const char* TXT_ITEM_FANG_SWORD_EN   = "Fang Sword";

constexpr const char* TXT_ITEM_AXE             = "伐木斧";
constexpr const char* TXT_ITEM_AXE_EN          = "Axe";
constexpr const char* TXT_ITEM_PICKAXE         = "採礦鎬";
constexpr const char* TXT_ITEM_PICKAXE_EN      = "Pickaxe";

constexpr const char* TXT_ITEM_HEAL_PILL          = "回春丹";
constexpr const char* TXT_ITEM_HEAL_PILL_EN       = "Heal Pill";
constexpr const char* TXT_ITEM_QI_PILL            = "聚氣丹";
constexpr const char* TXT_ITEM_QI_PILL_EN         = "Qi Pill";
constexpr const char* TXT_ITEM_FOUNDATION_PILL    = "築基丹";
constexpr const char* TXT_ITEM_FOUNDATION_PILL_EN = "Foundation Pill";

// 物品種類
constexpr const char* TXT_TYPE_WEAPON   = "法器";
constexpr const char* TXT_TYPE_PILL     = "丹藥";
constexpr const char* TXT_TYPE_TOOL     = "工具";
constexpr const char* TXT_TYPE_MATERIAL = "材料";

// 物品說明（背包 / 合成頁共用；有些背包版寫得比較長）
constexpr const char* TXT_FMT_DESC_ATK        = "攻擊 +%d";
constexpr const char* TXT_DESC_FAST_SUFFIX    = "，出手更迅捷";   // 接在攻擊 +N 後面
constexpr const char* TXT_DESC_AXE            = "置於背包中，伐木效率提升一倍";
constexpr const char* TXT_DESC_PICKAXE        = "置於背包中，方可開採靈石礦";
constexpr const char* TXT_DESC_TOOL           = "採集法具";
constexpr const char* TXT_DESC_FOUNDATION_PILL       = "練氣三層服用，下次突破成功率提升至 80%";   // 背包
constexpr const char* TXT_DESC_FOUNDATION_PILL_SHORT = "練氣三層服用，下次突破成功率 80%";        // 合成頁
constexpr const char* TXT_FMT_DESC_HEAL       = "恢復 %d 點氣血";
constexpr const char* TXT_FMT_DESC_QI         = "修為 +%d";
constexpr const char* TXT_DESC_MATERIAL       = "煉器、煉丹所需材料";   // 背包
constexpr const char* TXT_DESC_MATERIAL_SHORT = "材料";                            // 合成頁

// ---------------------------------------------------------------------------
// 畫面左上 HUD（Hud.cpp）
// ---------------------------------------------------------------------------
constexpr const char* TXT_HUD_MAXED          = "大道圓滿";
constexpr const char* TXT_HUD_CAN_BREAK      = "[K] 可突破";
constexpr const char* TXT_HUD_PILL_ACTIVE    = "築基丹藥力運行中";
constexpr const char* TXT_HUD_QI_GLYPH       = "修";      // 沒有 icon_qi.png 時，修為條旁邊畫這個字
constexpr const char* TXT_HUD_QI_FULL        = "圓滿";
constexpr const char* TXT_FMT_HUD_VALUE      = "%d / %d";   // 血條、修為條上的數字
constexpr const char* TXT_HUD_KEY_WEAPON     = "Q";
constexpr const char* TXT_HUD_KEY_PILL       = "X";

// 畫面最下面的操作說明
constexpr const char* TXT_HUD_CONTROLS =
    "WASD: 移動  Q: 攻擊  E: 互動/採集/傳送/煉製  I: 背包  K: 突破  X 服丹  F1: 作弊  ESC: 返回主選單";

// 走到可以互動的東西旁邊時，頭上的 [E] 提示
constexpr const char* TXT_PROMPT_TALK   = "[E] 對話";
constexpr const char* TXT_PROMPT_PORTAL = "[E] 傳送";
constexpr const char* TXT_PROMPT_FORGE  = "[E] 鍛造";
constexpr const char* TXT_PROMPT_FURNACE = "[E] 煉丹";
constexpr const char* TXT_PROMPT_GATHER = "[E] 採集";

// 對話框右下角「按 E 繼續」的小字
constexpr const char* TXT_DIALOGUE_NEXT_KEY = "E";

// 右上角任務追蹤
constexpr const char* TXT_FMT_QUEST_KILL   = "除妖：擊敗靈液怪 %d/%d";
constexpr const char* TXT_QUEST_RETURN     = "任務：返回村中向李長老覆命";

// ---------------------------------------------------------------------------
// 遊戲中的訊息（PlayScene 的 setMessage，畫面下方中間）
// ---------------------------------------------------------------------------
// 突破
constexpr const char* TXT_FMT_BREAK_OK     = "突破成功！當前境界：%s";   // %s = 新境界
constexpr const char* TXT_MSG_BREAK_FAIL   = "突破失敗……修為有所折損";
constexpr const char* TXT_MSG_BREAK_NOT_ENOUGH = "修為尚淺，尚不足以突破";
constexpr const char* TXT_MSG_BREAK_MAXED  = "已臻築基境界";

// 打怪 / 採集：先印第一段，每個掉落物再接一段 TXT_FMT_DROP
constexpr const char* TXT_FMT_KILLED            = "斬殺 %s！修為 +%d";
constexpr const char* TXT_FMT_GATHERED          = "取得 %s";
constexpr const char* TXT_FMT_MONSTER_DROP      = "，獲得 %s x%d";
constexpr const char* TXT_FMT_GATHERABLE_DROP   = " x%d";
constexpr const char* TXT_FMT_NEED_TOOL         = "需要 %s";

// 地圖 / 復活
constexpr const char* TXT_FMT_ENTERED_MAP  = "已抵達 %s";
constexpr const char* TXT_MSG_RESPAWNED    = "已於青雲村重生";

// 任務
constexpr const char* TXT_MSG_QUEST_ACCEPTED = "領取除妖委託：清剿靈液怪";
constexpr const char* TXT_FMT_QUEST_DONE     = "委託完成！獲得 回春丹 x%d、修為 +%d";

// 背包 / 丹藥
constexpr const char* TXT_MSG_PILL_BACK      = "丹藥已收入儲物袋";
constexpr const char* TXT_FMT_EQUIPPED       = "已裝備 %s";
constexpr const char* TXT_FMT_PILL_SET       = "%s 已置入丹藥欄，按 [X] 服用";
constexpr const char* TXT_FMT_CANT_EQUIP     = "%s 無法裝備";
constexpr const char* TXT_FMT_ATE            = "服用了 %s";
constexpr const char* TXT_MSG_PILL_EMPTY     = "丹藥欄空無一物（按 I 開啟儲物袋，點選丹藥）";
constexpr const char* TXT_MSG_PILL_WRONG_REALM = "築基丹須達練氣三層方可服用";
constexpr const char* TXT_MSG_PILL_ACTIVE    = "築基丹藥力已在運行";

// 合成
constexpr const char* TXT_MSG_NOT_AT_STATION = "須靠近鍛造台或煉丹爐方可煉製";
constexpr const char* TXT_FMT_CRAFT_FAIL     = "材料不足，無法煉製 %s";
constexpr const char* TXT_FMT_CRAFT_OK       = "成功煉製 %s（已收入儲物袋）";

// ---------------------------------------------------------------------------
// 背包頁（InventoryPanel）
// ---------------------------------------------------------------------------
constexpr const char* TXT_BAG_TITLE          = "儲物袋";
constexpr const char* TXT_BAG_WEAPON         = "法器";
constexpr const char* TXT_BAG_PILL           = "丹藥 [X]";
constexpr const char* TXT_BAG_BARE_HANDS     = "（徒手）";
constexpr const char* TXT_BAG_EMPTY_SLOT     = "（空）";
constexpr const char* TXT_FMT_BAG_PILL_COUNT = "%s x%d";
constexpr const char* TXT_FMT_BAG_REALM      = "境界　%s";
constexpr const char* TXT_BAG_QI_FULL        = "修為　圓滿";
constexpr const char* TXT_FMT_BAG_QI         = "修為　%d / %d";
constexpr const char* TXT_FMT_BAG_HP         = "氣血　%d / %d";
constexpr const char* TXT_FMT_BAG_ATK        = "攻擊　%d";
constexpr const char* TXT_FMT_BAG_DEF        = "防禦　%d";
constexpr const char* TXT_BAG_PILL_ACTIVE    = "築基丹藥力運行中";
constexpr const char* TXT_FMT_BAG_OVERFLOW   = "尚有 %d 種無法收納";
constexpr const char* TXT_BAG_HINT_WEAPON_SLOT = "裝備中（點選其他法器即可替換）";
constexpr const char* TXT_BAG_HINT_PILL_SLOT   = "[X] 服用　左鍵：收入儲物袋";
constexpr const char* TXT_BAG_PILL_SLOT_EMPTY  = "丹藥欄空置：點選儲物袋中的丹藥放入，再按 [X] 服用";
constexpr const char* TXT_BAG_HOVER_HINT     = "將游標移至物品上查看詳情";
constexpr const char* TXT_BAG_HINT_EQUIP     = "左鍵 / ENTER：裝備";
constexpr const char* TXT_BAG_HINT_TO_PILL   = "左鍵 / ENTER：放入丹藥欄";
constexpr const char* TXT_BAG_CONTROLS       = "[I] 關閉　左鍵 / ENTER：使用　[X] 服丹";

// ---------------------------------------------------------------------------
// 合成頁（CraftingPanel）
// ---------------------------------------------------------------------------
constexpr const char* TXT_CRAFT_FORGE        = "鍛造台";
constexpr const char* TXT_CRAFT_FORGE_SUB    = "煉製法寶與採集工具";
constexpr const char* TXT_CRAFT_FURNACE      = "煉丹爐";
constexpr const char* TXT_CRAFT_FURNACE_SUB  = "煉製靈丹妙藥";
constexpr const char* TXT_CRAFT_CAN          = "可煉製";
constexpr const char* TXT_CRAFT_NOTHING      = "此處暫無可煉製之物";
constexpr const char* TXT_FMT_CRAFT_HAVE_NEED = "%d/%d";   // 有幾個 / 要幾個
constexpr const char* TXT_CRAFT_ARROW        = "→";
constexpr const char* TXT_FMT_CRAFT_OWNED    = "儲物袋中有 %d 個";
constexpr const char* TXT_CRAFT_BUTTON       = "煉製";
constexpr const char* TXT_CRAFT_BUTTON_NO    = "材料不足";
constexpr const char* TXT_CRAFT_CONTROLS     = "[E] / [ESC] 關閉　↑↓ 選擇配方　ENTER 或點擊按鈕：煉製";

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
    "斬妖除魔、採集靈物皆可增長修為，圓滿後按 K 嘗試突破。",
    "近日靈獸山脈常有妖物作亂，還請替老夫誅滅 3 隻靈液怪。",
};
// 李長老：任務進行中（%d = 還剩幾隻）
constexpr const char* TXT_FMT_ELDER_ACTIVE = "尚餘 %d 隻靈液怪未除，村口傳送陣可通往靈獸山脈。";
// 李長老：可以回報（講完發獎勵）
constexpr const char* TXT_ELDER_TURN_IN[] = {
    "做得不錯！這 3 顆回春丹與些許修為，便賞予你了。",
    "若要精進修為，可以去找王鐵匠與藥童小青。",
};
// 李長老：任務完成以後
constexpr const char* TXT_ELDER_DONE = "築基機緣藏於山林深處，切記提防鐵甲熊。";

// 王鐵匠：已經有鐵劍 / 狼牙劍
constexpr const char* TXT_SMITH_HAS_SWORD = "好劍！備齊 4 根狼牙、2 塊礦石、1 張狼皮，便可再鑄狼牙劍。";
// 王鐵匠：第一次見面
constexpr const char* TXT_SMITH_GREET[] = {
    "喲，來了位新弟子！法寶工具皆可在我這裡鑄造，靠近鍛造台按 E 即可。",
    "備妥 3 塊木材，即可打造伐木斧；再加 1 根狼牙，便能製成礦鎬。",
    "持礦鎬開採靈石礦，集齊 3 塊礦石與 2 塊木材，便可鑄造鐵劍。",
};

// 藥童小青：已經有築基丹
constexpr const char* TXT_HERBALIST_HAS_PILL = "待修為提升至練氣三層再服築基丹，可大幅提升突破成功率！";
// 藥童小青：第一次見面
constexpr const char* TXT_HERBALIST_GREET[] = {
    "小女子名喚小青，是此處藥童。",
    "以 2 株靈草可煉回春丹，再添 2 份靈液便能煉成聚氣丹。",
    "築基丹需赤炎花、熊掌與 2 塊靈石礦，皆藏於靈獸山脈深處喔！",
};

// ---------------------------------------------------------------------------
// 作弊模式（F1 開關，Demo 用）
// ---------------------------------------------------------------------------
constexpr const char* TXT_CHEAT_ON       = "作弊模式：開啟（F1 關閉）";
constexpr const char* TXT_CHEAT_OFF      = "作弊模式：關閉";
constexpr const char* TXT_CHEAT_TITLE    = "作弊模式 [F1]";
constexpr const char* TXT_CHEAT_STATE_ON  = "開";
constexpr const char* TXT_CHEAT_STATE_OFF = "關";
// 右下角面板的每一行（順序 = 按鍵 1~8，最後一行是 C）
constexpr const char* TXT_CHEAT_LINES[] = {
    "1  補滿修為",
    "2  突破（100% 成功）",
    "3  補滿生命",
    "4  無敵",        // 後面會接上「開 / 關」
    "5  兩倍速",      // 後面會接上「開 / 關」
    "6  獲得工具 & 材料包",
    "7  獲得丹藥包",
    "8  切換地圖",
};
constexpr const char* TXT_CHEAT_MSG_FULL_QI   = "[作弊] 修為已補滿，可按 K 突破";
constexpr const char* TXT_CHEAT_MSG_HEAL      = "[作弊] 生命已補滿";
constexpr const char* TXT_CHEAT_MSG_GOD_ON    = "[作弊] 無敵：開";
constexpr const char* TXT_CHEAT_MSG_GOD_OFF   = "[作弊] 無敵：關";
constexpr const char* TXT_CHEAT_MSG_FAST_ON   = "[作弊] 兩倍速：開";
constexpr const char* TXT_CHEAT_MSG_FAST_OFF  = "[作弊] 兩倍速：關";
constexpr const char* TXT_CHEAT_MSG_MATERIALS = "[作弊] 獲得伐木斧、採礦鎬，以及各種材料 x10 ";
constexpr const char* TXT_CHEAT_MSG_PILLS     = "[作弊] 獲得回春丹、聚氣丹 x5 ，築基丹自動放入丹藥欄";

#endif
