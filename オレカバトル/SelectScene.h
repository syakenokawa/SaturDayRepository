#pragma once
#include"SceneBase.h"
class SelectScene:public SceneBase
{
private:
	int tavernImgHanble = -1;
	int battleImgHandle = -1;

	const int tavernL = 140, tavernT = 180, tavernR = 560, tavernB = 540;

	const int battleL = 720, battleT = 180, battleR = 1140, battleB = 540;


public:
	SelectScene();
	~SelectScene()override;
	SceneType Update(const MouseInput& mouse) override;
	void Draw(const MouseInput& mouse) override;



};

