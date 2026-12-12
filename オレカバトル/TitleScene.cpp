#include "TitleScene.h"
#include"DxLib.h"

TitleScene::TitleScene()
{
	// プロジェクトフォルダ内の背景画像を読み込む（ファイル名は適宜変更してください）
	bgImageHandle = LoadGraph("title_bg.png");
}

TitleScene::~TitleScene()
{
	// シーン切り替え時に画像メモリを解放
	if (bgImageHandle != -1)
	{
		DeleteGraph(bgImageHandle);
	}

}


SceneType TitleScene::Update(const MouseInput& mouse)
{
	// 画面のどこをクリックしてもモード選択（酒場・バトル選択）へ進む
	if (mouse.isLeftClicked)
	{
		return SceneType::Select;
	}
	return SceneType::Title;
}
void TitleScene::Draw(const MouseInput& mouse) 
{
	// 1. 全体を真っ黒に塗りつぶす
	DrawExtendGraph(0, 0, 1280, 720, bgImageHandle, TRUE);

	// 2. 黒背景の上にタイトル画像を描画（画面サイズ 1280x720 に合わせて表示）

	if (bgImageHandle != -1)
	{
		DrawExtendGraph(0, 0, 1280, 720, bgImageHandle, TRUE);
		
	}
	
	SetFontSize(64);
	DrawString(320, 220, "OREKA STYLE BATTLE", GetColor(255, 215, 0));

	SetFontSize(32);
	DrawString(460, 480, "- CLICK TO START -", GetColor(255, 255, 255));


}














