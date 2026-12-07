#ifndef ENDING_H
#define ENDING_H

#include "Scene.h"

class Ending : public Scene {
private:
    static const int SCENE_COUNT = 37;

    Texture2D mScreenshots[SCENE_COUNT] = {};
    const char *mNarration[SCENE_COUNT] = {};

    int mCurrentScreenshot = 0;
    
    float mNarrationTime = 0.0f;
    int mVisibleCharacters = 0;
    char mDisplayedNarration[500] = {};
    bool mEndingFinished = false;

public:
    Ending(Vector2 origin, const char *bgHexCode);
    ~Ending();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
    void advanceNarration();
    void returnToMenu();

    bool isEndingFinished() const {
        return mEndingFinished;
    }
};

#endif // ENDING_H