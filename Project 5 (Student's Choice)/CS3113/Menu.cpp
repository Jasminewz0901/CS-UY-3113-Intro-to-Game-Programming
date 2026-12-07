#include "Menu.h"

/**
* Author: Jasmine Zhang
* Assignment: Crayon Shin-chan: Adult Empire Clash
* Date due: 12/14/2026, 2:00PM
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

Menu::Menu(Vector2 origin, const char *bgHexCode) : Scene { origin, bgHexCode } {}

Menu::~Menu() { shutdown(); }

void Menu::initialise() {
    mGameState.nextSceneID = NO_SCENE;
    mGameState.player = nullptr;
    mGameState.map = nullptr;

    mMenuTexture = LoadTexture("assets/menu/background.png");
}

void Menu::update(float deltaTime) {}

void Menu::render() {
    ClearBackground(ColorFromHex(mBGColourHexCode));

    DrawTexturePro(
        mMenuTexture,
        { 0.0f, 0.0f, (float)mMenuTexture.width, (float)mMenuTexture.height },
        { 0.0f, 0.0f, 800.0f, 450.0f },
        { 0.0f, 0.0f },
        0.0f,
        WHITE
    );
}

void Menu::shutdown() {
    if (mMenuTexture.id != 0) {
        UnloadTexture(mMenuTexture);
        mMenuTexture = {};
    }
}
