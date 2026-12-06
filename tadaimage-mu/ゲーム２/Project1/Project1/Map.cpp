#include "Map.h"
#include "DxLib.h"
#include <windows.h>

// マップ初期化
void Map::Initialize()
{
    // 背景画像を読み込む
    mapImage = LoadGraph("ge-mu/dungeon.png");

   

    // マップを全て通路にする
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            mapData[y][x] = 0;
        }
    }

    // 左右だけ壁にする
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        mapData[y][0] = 1;
        mapData[y][MAP_WIDTH - 1] = 1;
    }
}

// マップ描画
void Map::DrawMap(int cameraX, int cameraY)
{
    // 背景画像を繰り返す
    if (mapImage != -1)
    {
        int offsetY = cameraY % MAP_PIXEL_HEIGHT;

        for (int i = 0; i < 3; i++)
        {
            int drawY = i * MAP_PIXEL_HEIGHT - offsetY;

            DrawGraph(
                -cameraX,
                drawY,
                mapImage,
                TRUE
            );
        }
    }
}

// マップ情報取得
int Map::GetMapData(int x, int y)
{
    // 左右の範囲外
    if (x < 0 || x >= MAP_WIDTH)
    {
        return 1;
    }

    // 上には進めない
    if (y < 0)
    {
        return 1;
    }

    // 縦方向を繰り返す
    int mapY = y % MAP_HEIGHT;

    return mapData[mapY][x];
}

// 障害物・壁の当たり判定
bool Map::IsWall(int x, int y, int playerSize)
{
    int half = playerSize / 2;

    int playerLeft = x - half;
    int playerRight = x + half;
    int playerTop = y - half;

    // 灰色の通路の範囲
    const int WALK_LEFT = 260;
    const int WALK_RIGHT = 780;

    // 左右の通路制限
    if (playerLeft < WALK_LEFT ||
        playerRight > WALK_RIGHT)
    {
        return true;
    }

    // 上方向の制限
    if (playerTop < 0)
    {
        return true;
    }

    return false;
}