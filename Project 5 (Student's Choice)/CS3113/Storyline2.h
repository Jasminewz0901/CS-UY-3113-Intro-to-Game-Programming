#ifndef STORYLINE2_H
#define STORYLINE2_H

#include "Scene.h"

class Storyline2 : public Scene {
private:
    static const int SCENE_COUNT = 14;

    Texture2D mScreenshots[SCENE_COUNT] = {};
    const char *mNarration[SCENE_COUNT] = {};

    int mCurrentScreenshot = 0;
    
    float mNarrationTime = 0.0f;
    int mVisibleCharacters = 0;
    char mDisplayedNarration[500] = {};

public:
    Storyline2(Vector2 origin, const char *bgHexCode);
    ~Storyline2();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
    void advanceNarration();
};

#endif // STORYLINE2_H