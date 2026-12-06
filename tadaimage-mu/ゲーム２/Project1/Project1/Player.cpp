#include <windows.h>
#include <stdio.h>
#include "DxLib.h"
#include "Map.h"
#include "knife.h"
#include "Timer.h"

const int PLAYER_SIZE = 40;
const int FRAME_COUNT = 5;

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow
)
{
    // 画面設定
    ChangeWindowMode(FALSE);

    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 900;

    SetGraphMode(SCREEN_WIDTH, SCREEN_HEIGHT, 32);

    // DXライブラリ初期化
    if (DxLib_Init() == -1)
    {
        return -1;
    }

    SetDrawScreen(DX_SCREEN_BACK);
    SetTransColor(0, 0, 0);

    // マップ
    Map map;
    map.Initialize();

    // ナイフ
    const int KNIFE_COUNT = 30;
    knife knives[KNIFE_COUNT];

    // プレイヤー画像
    int playerImage = LoadGraph("ge-mu/player.bmp.png");

   

    int imageWidth, imageHeight;
    GetGraphSize(playerImage, &imageWidth, &imageHeight);

    // プレイヤーの方向
    const int DIRECTION_COUNT = 4;

    // プレイヤー座標
    int playerX = 7 * Map::TILE_SIZE + Map::TILE_SIZE / 2;
    int playerY = 5 * Map::TILE_SIZE + Map::TILE_SIZE / 2 + 100;

    // 方向
    int direction = 0;

    // カメラ
    int cameraX = 135;
    int cameraY = 0;

    // アニメーション
    int animationFrame = 0;
    int animationCounter = 0;

    int rowTop[5] = { 0, 286, 542, 796, 1057 };

    // ゲーム状態
    bool titleScreen = true;
    bool gameOver = false;
    bool gameClear = false;

    // キー入力
    bool oldEsc = false;
    bool oldSpace = false;

    // タイマー
    Timer timer;
    timer.Initialize(180, 10);

    while (ProcessMessage() == 0)
    {
        bool escNow = CheckHitKey(KEY_INPUT_ESCAPE);
        bool spaceNow = CheckHitKey(KEY_INPUT_SPACE);

        bool escPressed = escNow && !oldEsc;
        bool spacePressed = spaceNow && !oldSpace;

        oldEsc = escNow;
        oldSpace = spaceNow;

        ClearDrawScreen();

        // タイトル画面
        if (titleScreen)
        {
            DrawString(250, 250, "KNIFE SURVIVAL", GetColor(255, 255, 255));
            DrawString(280, 500, "180秒間生き延びろ！", GetColor(255, 255, 255));
            DrawString(280, 550, "SPACE KEY START", GetColor(255, 255, 0));
            DrawString(280, 600, "ESC KEY EXIT", GetColor(255, 255, 255));

            if (spacePressed)
            {
                titleScreen = false;

                timer.Initialize(180, 10);

                gameOver = false;
                gameClear = false;

                playerX = 7 * Map::TILE_SIZE + Map::TILE_SIZE / 2;
                playerY = 5 * Map::TILE_SIZE + Map::TILE_SIZE / 2 + 100;

                //今7本目マックス750　左200 真ん中が475
                //座標、タイマ
               // 下から上に飛ぶナイフ
                knives[0].Initialize(200, playerY + 300, false, 0);
                knives[1].Initialize(400, playerY + 300, false, 30);
                knives[4].Initialize(200, playerY + 300, false, 200);
                knives[7].Initialize(600, playerY + 300, false, 240);
                knives[9].Initialize(500, playerY + 300, false, 240);
                knives[14].Initialize(200, playerY + 300, false, 290);
                knives[15].Initialize(450, playerY + 300, false, 300);
                knives[12].Initialize(500, playerY + 300, false, 320);
                knives[16].Initialize(300, playerY + 300, false, 410);
                // 上から下に飛ぶナイフ
                knives[2].Initialize(300, -30, true, 60);
                knives[3].Initialize(500, -30, true, 60);
                knives[5].Initialize(650, -30, true, 190);
                knives[6].Initialize(700, -30, true, 220);
                knives[8].Initialize(475, -30, true, 260);
                knives[10].Initialize(500, -30,  true, 240);
                knives[11].Initialize(610, -30 , true, 300);
                knives[13].Initialize(660,  -30, true, 275);
                knives[12].Initialize(500,  - 300, true, 360);


                animationFrame = 0;
                animationCounter = 0;
                direction = 0;
            }

            if (escPressed)
            {
                break;
            }

            ScreenFlip();
            continue;
        }

        // ゲームオーバー
        if (gameOver)
        {
            DrawString(300, 400, "GAME OVER", GetColor(255, 0, 0));
            DrawString(280, 420, "きゅう・・・り（・ｍ・）", GetColor(255, 255, 255));
            DrawString(280, 480, "ESCキーでタイトルに戻る", GetColor(255, 255, 255));

            if (escPressed)
            {
                gameOver = false;
                titleScreen = true;
            }

            ScreenFlip();
            continue;
        }

        // ゲームクリア
        if (gameClear)
        {
            DrawString(300, 400, "GAME CLEAR", GetColor(0, 255, 0));
            DrawString(280, 420, "キュウリはお肌にいいですから（>m<）", GetColor(255, 255, 255));
            DrawString(280, 480, "ESCキーでタイトルに戻る", GetColor(255, 255, 255));

            if (escPressed)
            {
                gameClear = false;
                titleScreen = true;
            }

            ScreenFlip();
            continue;
        }

        // 3分経過したらクリア
        if (timer.IsTimeUp())
        {
            gameClear = true;
        }

        // プレイヤー移動
        bool isMoving = false;
        int moveSpeed = 5;

        if (CheckHitKey(KEY_INPUT_W))
        {
            if (!map.IsWall(playerX, playerY - moveSpeed, PLAYER_SIZE))
                playerY -= moveSpeed;

            direction = 3;
            isMoving = true;
        }

        if (CheckHitKey(KEY_INPUT_S))
        {
            if (!map.IsWall(playerX, playerY + moveSpeed, PLAYER_SIZE))
                playerY += moveSpeed;

            direction = 0;
            isMoving = true;
        }

        if (CheckHitKey(KEY_INPUT_A))
        {
            if (!map.IsWall(playerX - moveSpeed, playerY, PLAYER_SIZE))
                playerX -= moveSpeed;

            direction = 1;
            isMoving = true;
        }

        if (CheckHitKey(KEY_INPUT_D))
        {
            if (!map.IsWall(playerX + moveSpeed, playerY, PLAYER_SIZE))
                playerX += moveSpeed;

            direction = 2;
            isMoving = true;
        }

        // 歩くアニメーション
        if (isMoving)
        {
            animationCounter++;

            if (animationCounter >= 8)
            {
                animationCounter = 0;
                animationFrame++;

                if (animationFrame >= FRAME_COUNT)
                    animationFrame = 0;
            }
        }
        else
        {
            animationFrame = 0;
            animationCounter = 0;
        }

        // プレイヤー画像の切り取り
        int srcX = animationFrame * imageWidth / FRAME_COUNT;
        int srcRight = (animationFrame + 1) * imageWidth / FRAME_COUNT;

        int srcY = rowTop[direction];
        int srcBottom = rowTop[direction + 1];

        int frameWidth = srcRight - srcX;
        int frameHeight = srcBottom - srcY;

        // プレイヤー描画位置
        int drawX = playerX - cameraX - frameWidth / 2;
        int drawY = playerY - cameraY - frameHeight;
        // プレイヤー当たり判定
        int hitboxMarginLeft = 65;
        int hitboxMarginRight = 75;
        int hitboxMarginY = 45;

        // 左向きだけ
        if (direction == 1)
        {
            
            hitboxMarginLeft = 60;  // 左側を少し広げる
            hitboxMarginRight = 65;
            hitboxMarginY = 10;
        }

        // 右向きだけ
        if (direction == 2)
        {
            hitboxMarginLeft = 50;
            hitboxMarginRight = 75;
            hitboxMarginY = 10;
        }

        // 上向きの場合
        if (direction == 3)
        {
            hitboxMarginLeft = 65;
            hitboxMarginRight = 75;
            hitboxMarginY = 15;
        }

        // 当たり判定の位置
        int playerLeft = playerX - frameWidth / 2 + hitboxMarginLeft;
        int playerRight = playerX + frameWidth / 2 - hitboxMarginRight;

        int playerTop = playerY - frameHeight + hitboxMarginY;
        int playerBottom = playerY;        // ナイフ更新と当たり判定
        for (int i = 0; i < KNIFE_COUNT; i++)
        {
            knives[i].Upbate(
                playerX,
                playerY,
                cameraY,
                SCREEN_HEIGHT
            );

            if (knives[i].IsHit(
                playerLeft,
                playerTop,
                playerRight,
                playerBottom))
            {
                gameOver = true;
            }
        }

        // マップ描画
        map.DrawMap(cameraX, cameraY);

        // ナイフ描画
        for (int i = 0; i < KNIFE_COUNT; i++)
        {
            knives[i].Draw(cameraX, cameraY);
        }

        // プレイヤー描画
        DrawRectGraph(
            drawX,
            drawY,
            srcX,
            srcY,
            frameWidth,
            frameHeight,
            playerImage,
            TRUE
        );
        DrawBox(
            playerLeft - cameraX,
            playerTop - cameraY,
            playerRight - cameraX,
            playerBottom - cameraY,
            GetColor(255, 0, 0),
            FALSE
        );
        // 残り時間
        int remainingTime = timer.GetRemainingTime();

        char timeText[100];
        sprintf_s(timeText, "TIME: %d", remainingTime);

        DrawString(20, 20, timeText, GetColor(255, 255, 0));

        ScreenFlip();
    }

    // 画像解放
    if (playerImage != -1)
    {
        DeleteGraph(playerImage);
    }

    DxLib_End();

    return 0;
}