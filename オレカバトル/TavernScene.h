#pragma once
#include"SceneBase.h"
#include"GameData.h"

class TavernScene:public SceneBase
{
	GameData& gameData; // 共通データへの参照
	int bgImageHandle = -1; // 酒場の背景画像ハンドル
	int draggingCardIndex = -1; // 現在ドラッグ中の所持カード番号

	// カード配置の定数（6列 × 4行 = 最大24枚・縦長カード比率）

    static constexpr int COLS = 6;
    static constexpr int ROWS = 4;
    static constexpr int START_X = 275;
    static constexpr int START_Y = 200;
    static constexpr int CARD_W = 112;
    static constexpr int CARD_H = 122;
    static constexpr int GAP_X = 16;
    static constexpr int GAP_Y = 8;

    void  GetGridCardPos(int index, int& outX, int& outY)const;
    void DrawCard(int x, int y, int w, int h, const Monster& m, bool isSelected, bool isHovered) const;



public:
    TavernScene(GameData& data);
    ~TavernScene()override;

    SceneType Update(const MouseInput& mouse)override;
    void Draw(const MouseInput& mouse)override;




};

