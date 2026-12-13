# assets/images 說明

這個資料夾放遊戲用到的所有圖片，都是 PNG，背景是透明的，可以直接用 `al_load_bitmap()` 載入。
載入時路徑要帶子資料夾，大小寫也要一致，例如：

```cpp
ALLEGRO_BITMAP* img = al_load_bitmap("assets/images/player/player_down_0.png");
```

像素風的圖如果要放大：
不要設定 `al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR)`。
應該用預設值（最近鄰取樣），圖才不會糊掉。

**方向的規則**：角色和怪物都只畫了朝右（right）、朝下（down）、朝上（up）三個方向。
朝左的時候，就拿 right 的圖用 `ALLEGRO_FLIP_HORIZONTAL` 水平翻轉。

---

## background/ 全螢幕背景（1280x720）

| 檔案 | 用途 |
|---|---|
| bg_menu.png | 主選單（Start / About / Exit）的背景 |
| bg_intro.png | 開場說明或 About 畫面的背景 |
| bg_victory.png | 突破築基、遊戲勝利畫面 |
| bg_death.png | 死亡畫面 |

## tile/ 地板

每種地形各有兩個版本：

- `tile_xxx.png`（128x128）：這是無縫的大貼圖，一張涵蓋 4x4 格地圖。
- `tile_xxx_32.png`（32x32）：單格版本，比較簡單，但重複鋪的時候看得出格線。

用 128 版的時候，第 (col, row) 格這樣畫：

```cpp
al_draw_bitmap_region(tex, (col % 4) * 32, (row % 4) * 32, 32, 32,
                      col * 32 - camX, row * 32 - camY, 0);
```

| 檔案 | 地形 |
|---|---|
| tile_grass | 草地 |
| tile_path | 泥土路 |
| tile_stone | 石板地（村莊廣場） |
| tile_rock | 岩石地（野外） |
| tile_water | 水（不能走） |

## mapObject/ 地圖物件與可採集資源

物件都貼齊畫布底部、左右置中，畫的時候讓圖片底邊對齊物件站的位置。

| 檔案 | 尺寸 | 用途 |
|---|---|---|
| house.png | 128x128 | 村莊房屋（障礙物） |
| tree.png | 64x64 | 樹，用斧頭採集，掉落木材 |
| forge.png | 64x64 | 王鐵匠的鍛造台，在附近才能合成武器和工具 |
| furnace.png | 64x64 | 煉丹爐，在附近才能煉丹 |
| portal.png | 64x64 | 傳送陣，切換村莊和野外地圖 |
| fence.png | 64x32 | 籬笆（障礙物） |
| boulder.png | 32x32 | 大石頭（障礙物） |
| ore_vein.png | 32x32 | 礦脈，用礦鎬採集，掉落靈石礦 |
| herb_bush.png | 32x32 | 靈草叢，掉落靈草 |
| fire_flower_plant.png | 32x32 | 赤炎花，掉落赤炎花 |

## item/ 物品圖示（全部 32x32）

給背包、合成面板和掉落物用。

| 檔案 | 物品 |
|---|---|
| wood.png | 木材 |
| spirit_herb.png | 靈草 |
| iron_ore.png | 靈石礦 |
| spirit_stone.png | 靈石 |
| slime_gel.png | 靈液 |
| wolf_fang.png | 狼牙 |
| wolf_pelt.png | 狼皮 |
| bear_paw.png | 熊掌 |
| fire_flower.png | 赤炎花 |
| wooden_sword.png | 木劍 |
| iron_sword.png | 鐵劍 |
| fang_sword.png | 狼牙劍 |
| axe.png | 採集斧 |
| pickaxe.png | 礦鎬 |
| heal_pill.png | 回血丹 |
| qi_pill.png | 聚氣丹 |
| foundation_pill.png | 築基丹 |

> 所有圖示的檔名都和 ItemDB 的 id 一樣，可以直接用 `"assets/images/item/" + id + ".png"` 載入。

## effect/ 特效

| 檔案 | 尺寸 | 用途 |
|---|---|---|
| fx_hit.png | 32x32 | 命中閃光，打中怪物或被打時，在目標身上閃一下 |
| fx_slash.png | 64x64 | 揮劍的刀光 |
| fx_aura.png | 128x128 | 突破時的靈氣光環，畫在主角腳下，可以邊旋轉邊淡出 |

## uiComponent/ 介面元件

| 檔案 | 尺寸 | 用途 |
|---|---|---|
| button.png | 240x96 | 選單按鈕的一般狀態 |
| button_hover.png | 240x96 | 滑鼠移上去時的按鈕（兩張位置對齊，直接替換即可） |
| slot.png | 40x40 | 背包或合成面板的格子，32x32 的物品圖示放中間（偏移 4px） |

按鈕上的文字用 TTF 字型另外畫上去。

## npc/ NPC

| 檔案 | 尺寸 | 用途 |
|---|---|---|
| npc_elder.png | 32x32 | 李長老（給任務） |
| npc_smith.png | 32x32 | 王鐵匠（鍛造台旁） |
| npc_herbalist.png | 32x32 | 藥童小青（煉丹爐旁） |
| portrait_elder.png | 128x128 | 對話框裡的李長老頭像 |
| portrait_smith.png | 128x128 | 對話框裡的王鐵匠頭像 |
| portrait_herbalist.png | 128x128 | 對話框裡的小青頭像 |

## player/ 主角（每張 48x48）

人物本身大約 32 高。畫布留大一點是為了讓劍伸得出去。
每張的腳都在最底列，頭在 x=24，所以換圖不會抖動。
如果碰撞框是 32x32、左上角在 (x, y)，就畫在 `(x - 8, y - 16)`。

| 檔案 | 用途 |
|---|---|
| player_down_0 / player_down_1 | 朝下：站立 / 跨步 |
| player_up_0 / player_up_1 | 朝上：站立 / 跨步 |
| player_right_0 / player_right_1 | 朝右：站立 / 跨步（朝左就翻轉） |
| player_attack_0 / player_attack_1 | 攻擊：舉劍預備 / 揮出（含刀光），朝右 |
| player_sheet.png | 96x192 的整合圖，每列是 down/up/right/attack，每列 2 格 |

走路動畫可以這樣循環：站立 → 跨步 → 站立 → 跨步（翻轉）。

## slime/ 靈液怪（每張 40x40，底部對齊）

| 檔案 | 用途 |
|---|---|
| slime_idle.png | 平常的樣子 |
| slime_squash.png | 壓扁，準備跳 |
| slime_jump.png | 拉長，跳在空中（程式裡把 y 往上偏移，做出彈跳） |
| slime_sheet.png | 120x40 的整合圖，順序是 idle / squash / jump |

## wolf/ 妖狼（每張 48x48，狼大約 48x25，底部對齊）

| 檔案 | 用途 |
|---|---|
| wolf_right_0 / wolf_right_1 | 朝右：站立 / 抬腳，兩張交替就是走路 |
| wolf_run.png | 奔跑，追擊主角時用 |
| wolf_attack_0 / wolf_attack_1 | 攻擊：壓低身體蓄勢 / 撲咬 |
| wolf_down_0.png | 朝下（臉朝鏡頭） |
| wolf_up_0.png | 朝上（背對鏡頭） |
| wolf_sheet.png | 336x48 的整合圖，順序是 right_0, right_1, run, attack_0, attack_1, down_0, up_0 |

## bear/ 鐵甲熊 Boss（每張 100x100，熊大約 74x70，底部對齊）

| 檔案 | 用途 |
|---|---|
| bear_right_0 / bear_right_1 | 朝右：站立 / 走路 |
| bear_charge.png | 衝撞技能，身後有揚起的塵土 |
| bear_attack_0.png | 人立起來，舉掌預備，比較高（92px） |
| bear_attack_1.png | 一掌拍下 |
| bear_down_0.png | 朝下（正面）。注意：這張頭朝左 |
| bear_up_0.png | 朝上（背面）。注意：這張頭朝左 |
| bear_sheet.png | 700x100 的整合圖，順序是 right_0, right_1, charge, attack_0, attack_1, down_0, up_0 |

---

`*_sheet.png` 和單張圖的內容是一樣的，二選一用就好。
單張圖比較好懂；用 sheet 的話，要搭配 `al_draw_bitmap_region` 切出每一格。
