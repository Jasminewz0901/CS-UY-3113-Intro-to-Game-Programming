#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

#include "Scene.h"

class Instructions : public Scene {
private:
    Texture2D mInstructionsTexture = {};

public:
    Instructions(Vector2 origin, const char *bgHexCode);
    ~Instructions();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif // INSTRUCTIONS_H