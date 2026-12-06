#include "knife.h"
#include "DxLib.h"
#include <cmath>

// 初期設定
void knife::Initialize(int startX, int startY, bool downward, int waitTime)
{
    this->startX = startX;
    this->startY = startY;
    this->downward = downward;

    // 待ち時間を設定
    this->waitTime = waitTime;
    waitTimer = 0;

    x = startX;
    y = startY;

    speed = 5.0f;
    moveX = 0.0f;
    moveY = downward ? 1.0f : -1.0f;

    image = LoadGraph("ge-mu/knife.png.png");

    active = true;
    respawnCounter = 0;

    imageWidth = 0;
    imageHeight = 0;
    srcWidth = 0;
    srcHeight = 0;

    if (image == -1)
    {
        active = false;
    }
    else
    {
        GetGraphSize(image, &imageWidth, &imageHeight);

        srcWidth = imageWidth;
        srcHeight = imageHeight;
    }
}

// 更新
void knife::Upbate(
    int playerX,
    int playerY,
    int cameraY,
    int screenHeight
)
{
    
    // 待ち時間が残っている場合
    if (waitTimer < waitTime)
    {
        waitTimer++;
        return;
    }
    //処理を止めるための条件分岐
    if (image == -1 || active == false)
    {
        return;
    }

    // ナイフを移動させる
    x += (int)(moveX * speed);
    y += (int)(moveY * speed);

    // 画面外に出たら消す
    if (downward)
    {
        // 下向きナイフ
        if (y > cameraY + screenHeight)
        {
            active = false;
        }
    }
    else
    {
        // 上向きナイフ
        if (y + 100 < cameraY)
        {
            active = false;
        }
    }
    
}
// 描画
void knife::Draw(int cameraX, int cameraY)
{
    // 初期化されていない画像や無効なナイフは描画しない
    if (active == false || image == -1)
    {
        return;
    }

    // 画像サイズを表示
    DrawFormatString(
        0, 0,
        GetColor(255, 255, 255),
        "画像サイズ: %d x %d",
        imageWidth,
        imageHeight
    );

    int srcX1;
    int srcX2;
    int drawWidth = 70;

    if (downward)
    {
        // 下向き：画像の右側
        srcX1 = 720;
        srcX2 = 1035;
    }
    else
    {
        // 上向き：画像の左側
        srcX1 = 165;
        srcX2 = 565;
    }

    // 中心位置を揃える
    int drawX = x - cameraX - (drawWidth - 45) / 2;

    DrawRectExtendGraph(
        drawX,
        y - cameraY,
        drawX + drawWidth,
        y - cameraY + 150,
        srcX1,
        45,
        srcX2,
        1165,
        image,
        TRUE
    );
}

bool knife::IsHit(
    int playerLeft,
    int playerTop,
    int playerRight,
    int playerBottom
)
{
    if (!active) return false;

    // ナイフの当たり判定
    int knifeLeft = x + 5;
    int knifeRight = x + 40;
    int knifeTop = y + 15;
    int knifeBottom = y + 135;

    // プレイヤーとナイフの当たり判定
    if (playerRight > knifeLeft &&
        playerLeft < knifeRight &&
        playerBottom > knifeTop &&
        playerTop < knifeBottom)
    {
        active = false;
        return true;
    }

    return false;
}