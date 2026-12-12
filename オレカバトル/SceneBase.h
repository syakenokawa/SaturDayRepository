#pragma once
#include "MouseInput.h"

// 画面の種類を定義
enum class SceneType {
    Title,
    Select,
    Tavern, // 酒場
    Battle  // バトル
};

// 全シーンの親クラス（インターフェース）
class SceneBase {
public:
    virtual ~SceneBase() = default;
    // 次のシーンを返す（変更なしなら現在のシーンを返す）
    virtual SceneType Update(const MouseInput& mouse) = 0;
    virtual void Draw(const MouseInput& mouse) = 0;
};












