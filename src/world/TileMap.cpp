#include "TileMap.h"
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>

namespace {
    // ===== 地圖檔的字元表 =====
    // 地板：一個字元 = 一格地板
    //   .  草地      =  泥土路     #  石板地    b  木橋
    //   R  岩壁(擋)  ~  水(擋)
    // 物件：字元寫在物件的「左上角」那格，物件會往右、往下佔好幾格
    //   H 房子 4×4   f 籬笆 2×1   B 石頭 1×1
    //   F 煉器台 2×2 U 丹爐 2×2  P 傳送門 2×2（可以踩上去）
    //   物件只有「下面幾排」會擋路（樹只擋樹幹那排），所以主角可以走到樹冠、屋頂後面
    // 出生點：TileMap 只記位置，由 PlayScene 決定要放什麼
    //   @ 開局/復活點  * 從傳送門過來的落腳點
    //   S 史萊姆  W 妖狼  h 靈草  o 鐵礦  r 火靈花  X 鐵甲熊  1 2 3 NPC
    //   T / t 樹：兩個都一樣，都是可以砍的樹（Gatherable），圖 2×2 格，從這格往右下畫

    struct GroundInfo { char code; const char* file; bool solid; ALLEGRO_COLOR fallback; };
    const GroundInfo GROUNDS[] = {   // 順序要跟 enum class Ground 一樣
        // 用 128×128 的大材質（= 4×4 格），比 32×32 的小圖重複感少很多
        { '.', "assets/images/tile/tile_grass.png",  false, al_map_rgb(70, 140, 60) },
        { '=', "assets/images/tile/tile_path.png",   false, al_map_rgb(150, 110, 70) },
        { '#', "assets/images/tile/tile_stone.png",  false, al_map_rgb(150, 150, 150) },
        { 'R', "assets/images/tile/tile_rock.png",   true,  al_map_rgb(70, 70, 60) },
        { '~', "assets/images/tile/tile_water.png",  true,  al_map_rgb(40, 120, 160) },
        { 'b', "assets/images/tile/tile_bridge_v2.png", false, al_map_rgb(130, 90, 55) },
    };

    struct ObjectInfo {
        char code;
        const char* file;
        int wTiles, hTiles;   // 佔幾格（決定圖畫多大）
        int solidRows;        // 最下面幾排會擋路（0 = 完全不擋）
        bool flat;            // true = 平貼在地上（不用跟角色排前後，也沒有影子）
    };
    const ObjectInfo OBJECTS[] = {   // 順序要跟 enum class ObjectType 一樣
        { 'H', "assets/images/mapObject/house_v2.png",   4, 4, 3, false },
        { 'f', "assets/images/mapObject/fence.png",   2, 1, 1, false },
        { 'B', "assets/images/mapObject/boulder.png", 1, 1, 1, false },
        { 'F', "assets/images/mapObject/forge.png",   2, 2, 1, false },
        { 'U', "assets/images/mapObject/furnace.png", 2, 2, 1, false },
        { 'P', "assets/images/mapObject/portal.png",  2, 2, 0, true },
    };

    const char SPAWN_CODES[] = "@*SWXhotTr123";   // 'T' 加進來：大樹也交給 PlayScene 生成可採集的樹

    // 邊緣圖的檔名順序：上 下 左 右 左上 右上 左下 右下
    const char* EDGE_NAMES[8] = { "n", "s", "w", "e", "nw", "ne", "sw", "se" };
}

TileMap::TileMap() {
    // 圖片只在一開始載一次；換地圖（load）時不用重載
    for (int i = 0; i < (int)Ground::COUNT; i++) {
        groundImg[i] = al_load_bitmap(GROUNDS[i].file);
        if (!groundImg[i]) std::fprintf(stderr, "TileMap: can't load %s\n", GROUNDS[i].file);
    }
    for (int i = 0; i < (int)ObjectType::COUNT; i++) {
        objectImg[i] = al_load_bitmap(OBJECTS[i].file);
        if (!objectImg[i]) std::fprintf(stderr, "TileMap: can't load %s\n", OBJECTS[i].file);
    }
    const char* sets[2] = { "land", "water" };
    for (int s = 0; s < 2; s++) {
        for (int d = 0; d < 8; d++) {
            std::string file = std::string("assets/images/tile/edge/tile_") + sets[s] + "_edge_" + EDGE_NAMES[d] + "_v2.png";
            edgeImg[s][d] = al_load_bitmap(file.c_str());
            if (!edgeImg[s][d]) std::fprintf(stderr, "TileMap: can't load %s\n", file.c_str());
        }
    }
}

TileMap::~TileMap() {
    for (ALLEGRO_BITMAP* b : groundImg) if (b) al_destroy_bitmap(b);
    for (ALLEGRO_BITMAP* b : objectImg) if (b) al_destroy_bitmap(b);
    for (auto& set : edgeImg)
        for (ALLEGRO_BITMAP* b : set) if (b) al_destroy_bitmap(b);
}

bool TileMap::load(const std::string& path) {
    // 1. 先把整個檔案一行一行讀進來
    std::ifstream file(path);
    if (!file) {
        std::fprintf(stderr, "TileMap: can't open %s\n", path.c_str());
        cols = rows = 0;
        return false;
    }
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();   // Windows 換行是 \r\n
        if (!line.empty()) lines.push_back(line);
    }

    // 2. 地圖大小 = 行數 × 最長那行的字數（短的行，後面當草地）
    rows = (int)lines.size();
    cols = 0;
    for (const std::string& l : lines) cols = std::max(cols, (int)l.size());

    ground.assign(cols * rows, Ground::Grass);
    solid.assign(cols * rows, false);
    objects.clear();
    flatObjects.clear();
    spawns.clear();
    portals.clear();

    // 3. 一格一格看字元
    for (int ty = 0; ty < rows; ty++) {
        for (int tx = 0; tx < cols; tx++) {
            char c = tx < (int)lines[ty].size() ? lines[ty][tx] : '.';

            // 物件和出生點那格沒有寫地板，就沿用左邊那格的地板
            // （這樣把礦石放在泥土路上，底下也是泥土路，不會突然冒一格草）
            Ground under = tx > 0 ? ground[index(tx - 1, ty)] : Ground::Grass;

            bool handled = false;
            for (int g = 0; g < (int)Ground::COUNT; g++) {
                if (c == GROUNDS[g].code) {
                    ground[index(tx, ty)] = (Ground)g;
                    if (GROUNDS[g].solid) solid[index(tx, ty)] = true;
                    handled = true;
                }
            }
            if (handled) continue;
            ground[index(tx, ty)] = under;

            for (int o = 0; o < (int)ObjectType::COUNT; o++) {
                if (c == OBJECTS[o].code) {
                    MapObject obj = { (ObjectType)o, tx, ty };
                    if (OBJECTS[o].flat) flatObjects.push_back(obj);
                    else objects.push_back(obj);
                    handled = true;
                }
            }
            if (handled) continue;

            if (std::string(SPAWN_CODES).find(c) != std::string::npos) {
                spawns.push_back({ c, (float)tx * TILE, (float)ty * TILE });
            } else if (c != ' ') {
                std::fprintf(stderr, "TileMap: unknown char '%c' at (%d,%d), using ground\n", c, tx, ty);
            }
        }
    }

    // 4. 物件最下面 solidRows 排標成 solid；傳送門記下範圍
    for (const MapObject& obj : flatObjects) {
        const ObjectInfo& info = OBJECTS[(int)obj.type];
        if (obj.type == ObjectType::Portal)
            portals.push_back({ (float)obj.tx * TILE, (float)obj.ty * TILE,
                                (float)info.wTiles * TILE, (float)info.hTiles * TILE });
    }
    for (const MapObject& obj : objects) {
        const ObjectInfo& info = OBJECTS[(int)obj.type];
        for (int dy = info.hTiles - info.solidRows; dy < info.hTiles; dy++)
            for (int dx = 0; dx < info.wTiles; dx++) {
                int x = obj.tx + dx, y = obj.ty + dy;
                if (x < cols && y < rows) solid[index(x, y)] = true;
            }
    }

    std::printf("TileMap: loaded %s (%d x %d tiles)\n", path.c_str(), cols, rows);
    return true;
}

bool TileMap::solidAt(int tx, int ty) const {
    if (tx < 0 || ty < 0 || tx >= cols || ty >= rows) return true;   // 地圖外面一律當牆
    return solid[index(tx, ty)];
}

bool TileMap::isGrass(int tx, int ty) const {
    if (tx < 0 || ty < 0 || tx >= cols || ty >= rows) return false;
    return ground[index(tx, ty)] == Ground::Grass;
}

bool TileMap::blocks(const Rect& r) const {
    // 算出方框蓋到哪幾格（左上那格 ～ 右下那格），只要其中一格是牆就算撞到
    // 右下角要減一點點：剛好貼著牆邊（x+w 正好等於格線）不算撞到
    int left   = (int)std::floor(r.x / TILE);
    int top    = (int)std::floor(r.y / TILE);
    int right  = (int)std::floor((r.x + r.w - 0.01f) / TILE);
    int bottom = (int)std::floor((r.y + r.h - 0.01f) / TILE);

    for (int ty = top; ty <= bottom; ty++)
        for (int tx = left; tx <= right; tx++)
            if (solidAt(tx, ty)) return true;
    return false;
}

bool TileMap::onPortal(const Rect& r) const {
    for (const Rect& p : portals)
        if (p.intersects(r)) return true;
    return false;
}

bool TileMap::portalAt(const Rect& r, Rect& out) const {
    for (const Rect& p : portals)
        if (p.intersects(r)) { out = p; return true; }
    return false;
}

bool TileMap::stationNear(const Rect& r, float reach, MapObject& out, Rect& area) const {
    for (const MapObject& obj : objects) {
        if (obj.type != ObjectType::Forge && obj.type != ObjectType::Furnace) continue;
        const ObjectInfo& info = OBJECTS[(int)obj.type];
        // 台子整張圖的範圍（2×2 格）
        Rect box = { (float)obj.tx * TILE, (float)obj.ty * TILE,
                     (float)info.wTiles * TILE, (float)info.hTiles * TILE };
        // 往四周各放大 reach：這一圈就是「合成區域」，主角碰到就算站在旁邊
        Rect zone = { box.x - reach, box.y - reach, box.w + reach * 2, box.h + reach * 2 };
        if (zone.intersects(r)) {
            out = obj;
            area = box;
            return true;
        }
    }
    return false;
}

bool TileMap::findSpawn(char code, float& outX, float& outY) const {
    for (const Spawn& s : spawns) {
        if (s.code == code) { outX = s.x; outY = s.y; return true; }
    }
    return false;
}

// 材質圖是 128×128（= 4×4 格），第 (tx, ty) 格就取圖裡第 (tx%4, ty%4) 那一塊 32×32。
// 這樣相鄰的格子拼起來剛好是一張完整、無縫的大圖，不會每格都長一樣。
void TileMap::drawTile(ALLEGRO_BITMAP* img, int tx, int ty, float sx, float sy) const {
    int n = std::max(1, al_get_bitmap_width(img) / TILE);   // 圖裡橫的有幾塊（32 的舊圖就是 1）
    al_draw_bitmap_region(img, (tx % n) * TILE, (ty % n) * TILE, TILE, TILE, sx, sy, 0);
}

// 草地「長」到旁邊的路、水上面：這格不是草地、但隔壁是草地，就在那一側蓋一條鋸齒狀的草邊。
// 邊緣圖是事先用 Python 做好的（草地材質 + 鋸齒形狀 + 一點陰影），這裡只負責判斷要蓋哪幾張。
void TileMap::drawEdges(int tx, int ty, float sx, float sy) const {
    Ground g = ground[index(tx, ty)];
    if (g == Ground::Grass || g == Ground::Bridge) return;
    int set = (g == Ground::Water) ? 1 : 0;   // 水岸用另一組（多一圈泥土岸）

    bool n = isGrass(tx, ty - 1), s = isGrass(tx, ty + 1);
    bool w = isGrass(tx - 1, ty), e = isGrass(tx + 1, ty);
    // 斜角：只有斜對角是草、兩側都不是草時才需要（不然兩側的邊已經蓋住角落了）
    bool nw = !n && !w && isGrass(tx - 1, ty - 1);
    bool ne = !n && !e && isGrass(tx + 1, ty - 1);
    bool sw = !s && !w && isGrass(tx - 1, ty + 1);
    bool se = !s && !e && isGrass(tx + 1, ty + 1);

    bool need[8] = { n, s, w, e, nw, ne, sw, se };
    for (int d = 0; d < 8; d++)
        if (need[d] && edgeImg[set][d]) drawTile(edgeImg[set][d], tx, ty, sx, sy);
}

void TileMap::drawGround(float camX, float camY, int screenW, int screenH) const {
    // 只畫「畫面看得到的格子」：60×40 的地圖有 2400 格，但畫面只放得下 41×23 格
    int firstX = std::max(0, (int)std::floor(camX / TILE));
    int firstY = std::max(0, (int)std::floor(camY / TILE));
    int lastX  = std::min(cols - 1, (int)std::floor((camX + screenW) / TILE));
    int lastY  = std::min(rows - 1, (int)std::floor((camY + screenH) / TILE));

    // hold = 先把一堆畫圖指令攢起來一次送給顯示卡，畫很多小圖時快很多
    al_hold_bitmap_drawing(true);
    for (int ty = firstY; ty <= lastY; ty++) {
        for (int tx = firstX; tx <= lastX; tx++) {
            int g = (int)ground[index(tx, ty)];
            float sx = tx * TILE - camX;   // 世界座標 − 鏡頭位置 = 螢幕座標
            float sy = ty * TILE - camY;
            if (groundImg[g]) drawTile(groundImg[g], tx, ty, sx, sy);
            else al_draw_filled_rectangle(sx, sy, sx + TILE, sy + TILE, GROUNDS[g].fallback);
            drawEdges(tx, ty, sx, sy);
        }
    }
    al_hold_bitmap_drawing(false);

    for (const MapObject& obj : flatObjects) drawObject(obj, camX, camY);
}

float TileMap::objectBottom(const MapObject& obj) const {
    return (float)(obj.ty + OBJECTS[(int)obj.type].hTiles) * TILE;
}

void TileMap::drawObject(const MapObject& obj, float camX, float camY) const {
    const ObjectInfo& info = OBJECTS[(int)obj.type];
    float sx = obj.tx * TILE - camX;
    float sy = obj.ty * TILE - camY;
    float w = info.wTiles * TILE, h = info.hTiles * TILE;

    // 腳下的影子：半透明黑色橢圓，讓東西看起來「站」在地上而不是貼紙
    if (!info.flat)
        al_draw_filled_ellipse(sx + w / 2, sy + h - 4, w * 0.4f, 7, al_map_rgba(0, 0, 0, 70));

    ALLEGRO_BITMAP* img = objectImg[(int)obj.type];
    if (img) {
        // 縮放成剛好佔滿它的格子（圖片本身大小不一定剛好）
        al_draw_scaled_bitmap(img, 0, 0, al_get_bitmap_width(img), al_get_bitmap_height(img),
                              sx, sy, w, h, 0);
    } else {
        al_draw_filled_rectangle(sx, sy, sx + w, sy + h, al_map_rgb(120, 80, 160));
    }
}
