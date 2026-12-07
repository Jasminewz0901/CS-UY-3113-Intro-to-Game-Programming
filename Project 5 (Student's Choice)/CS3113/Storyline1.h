#ifndef STORYLINE1_H
#define STORYLINE1_H

#include "Scene.h"

class Storyline1 : public Scene {
private:
    static const int SCENE_COUNT = 23;

    Texture2D mScreenshots[SCENE_COUNT] = {};
    const char *mNarration[SCENE_COUNT] = {};

    int mCurrentScreenshot = 0;
    
    float mNarrationTime = 0.0f;
    int mVisibleCharacters = 0;
    char mDisplayedNarration[500] = {};

public:
    Storyline1(Vector2 origin, const char *bgHexCode);
    ~Storyline1();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
    void advanceNarration();
};

#endif // STORYLINE1_H