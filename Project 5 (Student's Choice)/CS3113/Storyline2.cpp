#include "Storyline2.h"

/**
* Author: Jasmine Zhang
* Assignment: Crayon Shin-chan: Adult Empire Clash
* Date due: 12/14/2026, 2:00PM
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

Storyline2::Storyline2(Vector2 origin, const char *bgHexCode)
    : Scene { origin, bgHexCode } {}

Storyline2::~Storyline2() { shutdown(); }

void Storyline2::initialise() {
    mGameState.nextSceneID = NO_SCENE;
    mGameState.player = nullptr;
    mGameState.map = nullptr;

    mCurrentScreenshot = 0;

    mNarrationTime = 0.0f;
    mVisibleCharacters = 0;
    mDisplayedNarration[0] = '\0';

    mGameState.bgm = LoadMusicStream("assets/storyline2/storyline2_bgm.mp3");
    PlayMusicStream(mGameState.bgm);

    for (int i = 0; i < SCENE_COUNT; i++) {
        mScreenshots[i] = LoadTexture(
            TextFormat("assets/storyline2/scene%d.png", i + 1)
        );
    }

    mNarration[0] = "They escape the Action Department Store and look around to see if there are any bad\n"
                    "people nearby.";
    mNarration[1] = "They start running away.";
    mNarration[2] = "Then they hide...";
    mNarration[3] = "...and they hide...";
    mNarration[4] = "...and they hide...";
    mNarration[5] = "...and they hide...";
    mNarration[6] = "...and they hide...";
    mNarration[7] = "...and they hide...";
    mNarration[8] = "...and they hide...";
    mNarration[9] = "...and they find themselves under the Futaba Kindergarten bus, the bus they take to\n"
                    "school.";
    mNarration[10] = "They don't know where to go from here.";
    mNarration[11] = "They climb into the bus through the side window.";
    mNarration[12] = "Shin-chan and his friends don't know what to do anymore.";
    mNarration[13] = "Then, Shin-chan suggests that they drive to the 20th Century Expo...";
}

void Storyline2::update(float deltaTime) {
    UpdateMusicStream(mGameState.bgm);

    mNarrationTime += deltaTime;

    if (mNarrationTime >= 0.05f) {
        if (mNarration[mCurrentScreenshot][mVisibleCharacters] != '\0') {
            mDisplayedNarration[mVisibleCharacters] =
                mNarration[mCurrentScreenshot][mVisibleCharacters];

            mVisibleCharacters++;
            mDisplayedNarration[mVisibleCharacters] = '\0';
        }

        mNarrationTime = 0.0f;
    }
}

void Storyline2::advanceNarration() {
    if (mNarration[mCurrentScreenshot][mVisibleCharacters] != '\0') {
        while (mNarration[mCurrentScreenshot][mVisibleCharacters] != '\0') {
            mDisplayedNarration[mVisibleCharacters] =
                mNarration[mCurrentScreenshot][mVisibleCharacters];

            mVisibleCharacters++;
        }

        mDisplayedNarration[mVisibleCharacters] = '\0';
    } else {
        mCurrentScreenshot++;

        if (mCurrentScreenshot >= SCENE_COUNT) {
            mCurrentScreenshot = SCENE_COUNT - 1;
            mGameState.nextSceneID = LEVEL3;
        } else {
            mNarrationTime = 0.0f;
            mVisibleCharacters = 0;
            mDisplayedNarration[0] = '\0';
        }
    }
}

void Storyline2::render() {
    ClearBackground(BLACK);

    Texture2D screenshot = mScreenshots[mCurrentScreenshot];

    float height = 380.0f;
    float width = height * screenshot.width / screenshot.height;

    DrawTexturePro(
        screenshot,
        { 0.0f, 0.0f,
          (float)screenshot.width,
          (float)screenshot.height },
        { (800.0f - width) / 2.0f,
          (325.0f - height) / 2.0f,
          width, height },
        { 0.0f, 0.0f },
        0.0f,
        WHITE
    );

    DrawRectangle(0, 325, 800, 125,
                  ColorFromHex("#E9D3AB"));

    DrawRectangleLines(5, 330, 790, 115,
                       ColorFromHex("#98734B"));

    DrawText("Narrator", 20, 338, 18,
             ColorFromHex("#604329"));

    DrawText(mDisplayedNarration,
            20, 362, 18,
            ColorFromHex("#392A20"));

    DrawText(TextFormat("%d / %d",
                        mCurrentScreenshot + 1,
                        SCENE_COUNT),
             20, 425, 14,
             ColorFromHex("#98734B"));

    DrawText("Press Enter to Continue",
             605, 425, 14,
             ColorFromHex("#98734B"));
}

void Storyline2::shutdown() {
    if (mGameState.bgm.stream.buffer != nullptr) {
        StopMusicStream(mGameState.bgm);
        UnloadMusicStream(mGameState.bgm);
        mGameState.bgm = {};
    }

    for (int i = 0; i < SCENE_COUNT; i++) {
        if (mScreenshots[i].id != 0) {
            UnloadTexture(mScreenshots[i]);
            mScreenshots[i] = {};
        }
    }
}
