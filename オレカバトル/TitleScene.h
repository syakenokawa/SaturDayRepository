#pragma once
#include "SceneBase.h"

class TitleScene : public SceneBase {
private:
    int bgImageHandle = -1; // ”wŒi‰æ‘œ‚Ìƒnƒ“ƒhƒ‹

public:
    TitleScene();
    ~TitleScene() override;

    SceneType Update(const MouseInput& mouse) override;
    void Draw(const MouseInput& mouse) override;
};