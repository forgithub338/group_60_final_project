#ifndef TILEMAP_H
#define TILEMAP_H
#include "Entity.h" 
#include <allegro5/allegro.h>
#include <string>
#include <vector>

enum class Ground { Grass, Path, Stone, Rock, Water, Bridge, COUNT };
enum class ObjectType { House, Tree, Fence, Boulder, Forge, Furnace, Portal, COUNT };

struct MapObject {
    ObjectType type;
    int tx, ty;
};

struct Spawn {
    char code;
    float x, y;
};

class TileMap {
public:
    static constexpr int TILE = 32;
    
    TileMap();
    ~TileMap();
    TileMap(const TileMap&) = delete;
    TileMap& operator=(const TileMap&) = delete;

    bool load(const std::string& path);

    void drawGround(float camX, float camY, int screenW, int screenH) const;
    void drawObject(const MapObject& obj, float camX, float camY) const;
    float objectBottom(const MapObject& obj) const;
    const std::vector<MapObject>& getObjects() const { return objects; }

    bool blocks(const Rect& r) const;
    bool onPortal(const Rect& r) const;
    bool findSpawn(char code, float& outX, float& outY) const;

    const std::vector<Spawn> getSpawns() const { return spawns; }
    float pixelW() const { return cols * TILE; }
    float pixelH() const { return rows * TILE; }

private:
    bool solidAt(int tx, int ty) const;
    int index(int tx, int ty) const { return ty * cols + tx; }
    bool isGrass(int tx, int ty) const;
    void drawTile(ALLEGRO_BITMAP* img, int tx, int ty, float sx, float sy) const;
    void drawEdges(int tx, int ty, float sx, float sy) const;

    int cols = 0, rows = 0;
    std::vector<Ground> ground;
    std::vector<bool> solid;
    std::vector<MapObject> objects;
    std::vector<MapObject> flatObjects;
    std::vector<Spawn> spawns;
    std::vector<Rect> portals;

    ALLEGRO_BITMAP* groundImg[static_cast<int>(Ground::COUNT)] = {};
    ALLEGRO_BITMAP* objectImg[static_cast<int>(ObjectType::COUNT)] = {};
    ALLEGRO_BITMAP* edgeImg[2][8] = {};

};

#endif