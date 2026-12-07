#ifndef INTRO_H
#define INTRO_H

#include "Scene.h"

class Intro : public Scene {
private:
    static const int SCENE_COUNT = 22;

    Texture2D mScreenshots[SCENE_COUNT] = {};
    const char *mNarration[SCENE_COUNT] = {};

    int mCurrentScreenshot = 0;
    
    float mNarrationTime = 0.0f;
    int mVisibleCharacters = 0;
    char mDisplayedNarration[500] = {};

public:
    Intro(Vector2 origin, const char *bgHexCode);
    ~Intro();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
    void advanceNarration();
};

#endif // INTRO_H
