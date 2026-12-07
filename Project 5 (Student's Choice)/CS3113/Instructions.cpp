#include "Instructions.h"

/**
* Author: Jasmine Zhang
* Assignment: Crayon Shin-chan: Adult Empire Clash
* Date due: 12/14/2026, 2:00PM
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

Instructions::Instructions(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode } {}

Instructions::~Instructions() { shutdown(); }

void Instructions::initialise() {
    mGameState.nextSceneID = NO_SCENE;
    mGameState.player = nullptr;
    mGameState.map = nullptr;

    mInstructionsTexture = LoadTexture("assets/instructions/background.png");
}

void Instructions::update(float deltaTime) {}

void Instructions::render() {
    ClearBackground(ColorFromHex(mBGColourHexCode));

    DrawTexturePro(
        mInstructionsTexture,
        { 0.0f, 0.0f,
          (float)mInstructionsTexture.width,
          (float)mInstructionsTexture.height },
        { 0.0f, 0.0f, 800.0f, 450.0f },
        { 0.0f, 0.0f },
        0.0f,
        WHITE
    );
}

void Instructions::shutdown() {
    if (mInstructionsTexture.id != 0) {
        UnloadTexture(mInstructionsTexture);
        mInstructionsTexture = {};
    }
}
