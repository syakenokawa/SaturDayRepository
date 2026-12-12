#pragma once

struct MouseInput
{
	int x = 0;
	int y = 0;

	bool isLeftClicked = false;
	bool prevLeft = false;


	void Update();
	bool IsClickedBox(int left, int top, int right, int bottom)const;
	bool IsHoverBox(int left, int top, int right, int bottom)const;






};