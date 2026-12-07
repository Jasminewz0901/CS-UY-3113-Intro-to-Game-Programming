#include "Storyline1.h"

/**
* Author: Jasmine Zhang
* Assignment: Crayon Shin-chan: Adult Empire Clash
* Date due: 12/14/2026, 2:00PM
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

Storyline1::Storyline1(Vector2 origin, const char *bgHexCode)
    : Scene { origin, bgHexCode } {}

Storyline1::~Storyline1() { shutdown(); }

void Storyline1::initialise() {
    mGameState.nextSceneID = NO_SCENE;
    mGameState.player = nullptr;
    mGameState.map = nullptr;

    mCurrentScreenshot = 0;

    mNarrationTime = 0.0f;
    mVisibleCharacters = 0;
    mDisplayedNarration[0] = '\0';

    mGameState.bgm = LoadMusicStream("assets/storyline1/storyline1_bgm.mp3");
    SetMusicVolume(mGameState.bgm, 0.3f);
    PlayMusicStream(mGameState.bgm);

    for (int i = 0; i < SCENE_COUNT; i++) {
        mScreenshots[i] = LoadTexture(
            TextFormat("assets/storyline1/scene%d.png", i + 1)
        );
    }

    mNarration[0] = "Shin-chan and his friends run away with the food they found while being chased by the\n"
                    "bullies.";
    mNarration[1] = "When they get back, they realize that most of the food fell out while they were running.";
    mNarration[2] = "Shin-chan and his friends walk along the streets, sad, helpless, and hungry.";
    mNarration[3] = "They walk and walk, and before they know it, it's already nighttime.";
    mNarration[4] = "Suddenly, all the lights turn off. The kids assume it's because there are no adults\n"
                    "working.";
    mNarration[5] = "Everyone rushes home, leaving the streets empty and abandoned.";
    mNarration[6] = "Back at Shin-chan's house...";
    mNarration[7] = "Shin-chan and his friends don't know what to do. All they have is a radio that also acts\n"
                    "as a flashlight.";
    mNarration[8] = "Then, the radio starts playing an announcement from the organization 'Yesterday Once\n" 
                    "More.'";
    mNarration[9] = "If you want to be reunited with your parents, please get on the blue trucks.";
    mNarration[10] = "They will be arriving shortly. If you aren't on the trucks by tomorrow morning at 8 AM,\n" 
                     "we will start coming for you.";
    mNarration[11] = "So please, cooperate with us, and we will reunite you with your parents.";
    mNarration[12] = "Masao-kun wants to follow the instructions, but Shin-chan and his friends insist that\n" 
                     "it's a trap.";
    mNarration[13] = "Meanwhile, on one of the blue trucks, a member asks if the kids will really see their\n"
                     "parents. The other responds that they've been polluted by the 21st century and must\n"
                     "first undergo reeducation.";
    mNarration[14] = "Shin-chan and his friends want to find a good hiding spot, so Shin-chan suggests going\n"
                     "to the Action Department Store.";
    mNarration[15] = "The next morning...";
    mNarration[16] = "Ken and Chako are ready to capture the remaining children.";
    mNarration[17] = "Back at the Action Department Store...";
    mNarration[18] = "Shin-chan and his friends are still sleeping when the alarm goes off.";
    mNarration[19] = "Kazama-kun realizes that Shin-chan set the alarm for exactly 8 AM.";
    mNarration[20] = "Through binoculars, they see that children are already being captured.";
    mNarration[21] = "They start panicking.";
    mNarration[22] = "Then, they see people entering the building, so they quickly hide.";
}

void Storyline1::update(float deltaTime) {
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

void Storyline1::advanceNarration() {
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
            mGameState.nextSceneID = LEVEL2;
        } else {
            mNarrationTime = 0.0f;
            mVisibleCharacters = 0;
            mDisplayedNarration[0] = '\0';
        }
    }
}

void Storyline1::render() {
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

void Storyline1::shutdown() {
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
