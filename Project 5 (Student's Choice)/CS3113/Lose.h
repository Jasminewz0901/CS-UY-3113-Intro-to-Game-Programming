#ifndef LOSE_H
#define LOSE_H

#include "Scene.h"

class Lose : public Scene {
private:
    Texture2D mLoseTexture = {};

    SceneID mRestartLevel = LEVEL1;

public:
    Lose(Vector2 origin, const char *bgHexCode);
    ~Lose();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;

    void setRestartLevel(SceneID level) {
        mRestartLevel = level;
    }

    SceneID getRestartLevel() const {
        return mRestartLevel;
    }
};

#endif // LOSE_H