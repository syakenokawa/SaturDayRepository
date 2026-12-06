#pragma once

class Map
{
public:
    static const int MAP_WIDTH = 13;
    static const int MAP_HEIGHT = 40;
    static const int TILE_SIZE = 80;
    //
    static const int MAP_PIXEL_WIDTH = 1024;
    static const int MAP_PIXEL_HEIGHT = 1536;


    int mapData[MAP_HEIGHT][MAP_WIDTH];

    int mapImage;
    int wallImage;

    void Initialize();

    void DrawMap(int cameraX, int cameraY);

    int GetMapData(int x, int y);

    bool IsWall(int x, int y, int playerSize);
};