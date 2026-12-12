#include "MouseInput.h"
#include "DxLib.h"
void MouseInput::Update() {
    GetMousePoint(&x, &y);
    bool currentLeft = (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;
    // 押した瞬間（トリガー）のみ true にする
    isLeftClicked = (currentLeft && !prevLeft);
    prevLeft = currentLeft;
}
bool MouseInput::IsClickedBox(int left, int top, int right, int bottom)const
{
	return isLeftClicked && (x = left && x <= right && y >= top && y <= bottom);


}
bool MouseInput::IsHoverBox(int left, int top, int right, int bottom) const {
	return (x >= left && x <= right && y >= top && y <= bottom);
}
















































