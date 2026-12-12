#include "DxLib.h"
#include "MouseInput.h"
#include "SceneBase.h"
#include "TitleScene.h"
#include "SelectScene.h"
#include "DummyScene.h"
#include <memory>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    ChangeWindowMode(TRUE);              // ウィンドウモードで起動
    SetGraphMode(1280, 720, 32);         // 解像度 1280x720
    if (DxLib_Init() == -1) return -1;   // DXライブラリ初期化
    SetDrawScreen(DX_SCREEN_BACK);       // 裏画面描画設定

    MouseInput mouse;
    SceneType currentSceneType = SceneType::Title;
    std::unique_ptr<SceneBase> currentScene = std::make_unique<TitleScene>();

    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0) {
        ClearDrawScreen();
        mouse.Update();

        // シーンの更新と切り替え判定
        SceneType nextSceneType = currentScene->Update(mouse);
        if (nextSceneType != currentSceneType) {
            currentSceneType = nextSceneType;
            switch (currentSceneType) {
            case SceneType::Title:
                currentScene = std::make_unique<TitleScene>();
                break;
            case SceneType::Select:
                currentScene = std::make_unique<SelectScene>();
                break;
            case SceneType::Tavern:
                currentScene = std::make_unique<DummyScene>("【酒場画面】", SceneType::Tavern);
                break;
            case SceneType::Battle:
                currentScene = std::make_unique<DummyScene>("【バトル画面】", SceneType::Battle);
                break;
            }
        }

        // 描画
        currentScene->Draw(mouse);
        ScreenFlip();
    }

    DxLib_End();
    return 0;
}