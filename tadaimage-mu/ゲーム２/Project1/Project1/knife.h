#pragma once

class knife
{
public:

    int startX;
    int startY;

    int x;
    int y;

    float speed;
    float moveX;
    float moveY;

    int image;

    bool active;
    bool downward;
    int respawnCounter;

    static const int HITBOX_MIN = 35;
    static const int  HITBOX_MAX=65;
    int imageWidth;
    int imageHeight;

    int srcWidth;
    int srcHeight;

    int waitTimer;  // 待った時間
    int waitTime;   // 設定された待ち時間

    void Initialize(int startX, int startY, bool downward = false, int waitTime = 0);

    void Upbate(
        int playerX,
        int playerY,
        int cameraY,
        int screenHeight
    );

    void Draw(int cameraX, int cameraY);

    bool IsHit(
        int playerLeft,
        int playerTop,
        int playerRight,
        int playerBottom
    );
};