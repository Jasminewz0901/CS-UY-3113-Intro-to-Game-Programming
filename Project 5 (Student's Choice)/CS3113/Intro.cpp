#include "Intro.h"

/**
* Author: Jasmine Zhang
* Assignment: Crayon Shin-chan: Adult Empire Clash
* Date due: 12/14/2026, 2:00PM
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

Intro::Intro(Vector2 origin, const char *bgHexCode)
    : Scene { origin, bgHexCode } {}

Intro::~Intro() { shutdown(); }

void Intro::initialise() {
    mGameState.nextSceneID = NO_SCENE;
    mGameState.player = nullptr;
    mGameState.map = nullptr;

    mCurrentScreenshot = 0;

    mNarrationTime = 0.0f;
    mVisibleCharacters = 0;
    mDisplayedNarration[0] = '\0';

    mGameState.bgm = LoadMusicStream("assets/intro/intro_bgm.mp3");
    PlayMusicStream(mGameState.bgm);

    for (int i = 0; i < SCENE_COUNT; i++) {
        mScreenshots[i] = LoadTexture(
            TextFormat("assets/intro/scene%d.png", i + 1)
        );
    }

    mNarration[0] = "The 20th Century Expo has opened in Kasukabe.";
    mNarration[1] = "Shin-chan and his family visit the expo.";
    mNarration[2] = "Adults can relive their childhood memories here by dressing up as their childhood dreams,\n" 
                    "eating nostalgic food, purchasing nostalgic merchandise, and so much more."; 
    mNarration[3] = "It's truly a place just for adults.";
    mNarration[4] = "Ken and Chako, founders of the organization 'Yesterday Once More' and the leaders of\n" 
                    "the 20th Century Expo, have a secret plan.";
    mNarration[5] = "They want to bring back the 20th century and abandon the ugly and emotionally hollow\n" 
                    "21st century.";
    mNarration[6] = "Their plan is to make adults reminisce about the past.";
    mNarration[7] = "Once they have collected enough nostalgic scent, they will release it to hypnotize adults\n" 
                    "all over the world and regress them to a childhood state. Their first step is a television\n" 
                    "broadcast.\n"; 
    mNarration[8] = "They have been planning this for years...";
    mNarration[9] = "...and tonight is the night where everything changes.";
    mNarration[10] = "A mysterious announcement appears on TV.";
    mNarration[11] = "Tomorrow, we will come to pick you all up. Please look forward to it.";
    mNarration[12] = "Shin-chan notices his parents acting strangely, but doesn't think much of it.";
    mNarration[13] = "The next morning, his parents behave like children.";
    mNarration[14] = "They no longer take care of Shin-chan and Himawari.";
    mNarration[15] = "Other adults in the neighborhood are acting strangely too.";
    mNarration[16] = "Even the kindergarten teachers have changed.";
    mNarration[17] = "Then, mysterious blue trucks arrive in the neighborhood.";
    mNarration[18] = "All the adults excitedly climb onto the trucks.";
    mNarration[19] = "They leave their homes and children behind.";
    mNarration[20] = "Shin-chan watches as the trucks drive away with all the adults on board.";
    mNarration[21] = "Shin-chan and his friends are now left alone and hungry. They need to find something\n" 
                     "to eat.";
}

void Intro::update(float deltaTime) {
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

void Intro::advanceNarration() {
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
            mGameState.nextSceneID = LEVEL1;
        } else {
            mNarrationTime = 0.0f;
            mVisibleCharacters = 0;
            mDisplayedNarration[0] = '\0';
        }
    }
}

void Intro::render() {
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

    DrawRectangle(0, 325, 800, 125, ColorFromHex("#E9D3AB"));
    DrawRectangleLines(5, 330, 790, 115, ColorFromHex("#98734B"));
    DrawText("Narrator", 20, 338, 18, ColorFromHex("#604329"));
    DrawText(mDisplayedNarration, 20, 362, 18, ColorFromHex("#392A20"));
    DrawText(TextFormat("%d / %d", mCurrentScreenshot + 1, SCENE_COUNT), 20, 425, 14, ColorFromHex("#98734B"));
    DrawText("Press Enter to Continue", 605, 425, 14, ColorFromHex("#98734B"));
}

void Intro::shutdown() {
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
