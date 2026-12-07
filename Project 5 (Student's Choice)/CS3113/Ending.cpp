#include "Ending.h"

/**
* Author: Jasmine Zhang
* Assignment: Crayon Shin-chan: Adult Empire Clash
* Date due: 12/14/2026, 2:00PM
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

Ending::Ending(Vector2 origin, const char *bgHexCode)
    : Scene { origin, bgHexCode } {}

Ending::~Ending() { shutdown(); }

void Ending::initialise() {
    mGameState.nextSceneID = NO_SCENE;
    mGameState.player = nullptr;
    mGameState.map = nullptr;

    mCurrentScreenshot = 0;

    mNarrationTime = 0.0f;
    mVisibleCharacters = 0;
    mDisplayedNarration[0] = '\0';
    mEndingFinished = false;

    mGameState.bgm = LoadMusicStream("assets/ending/ending_bgm.mp3");
    PlayMusicStream(mGameState.bgm);

    for (int i = 0; i < SCENE_COUNT; i++) {
        mScreenshots[i] = LoadTexture(
            TextFormat("assets/ending/scene%d.png", i + 1)
        );
    }

    mNarration[0] = "Shin-chan and his friends successfully reached the 20th Century Expo.";
    mNarration[1] = "They celebrate!";
    mNarration[2] = "Then, Shin-chan started following Shiro as he slowly sniffed his way to something."; 
    mNarration[3] = "The scene cuts to a little boy crying.";
    mNarration[4] = "His parents are saying that waiting in line for 3 hours just to see a gem isn't worth it";
    mNarration[5] = "The little boy continues crying and saying that he really wants to see it though.";
    mNarration[6] = "Then Shin-chan walks up to him and realizes that the little boy is his dad, but a lot\n"
                    "smaller like him.";
    mNarration[7] = "Then, the little boy's parents start leaving and the little boy tries to chase after\n"
                    "them, but Shin-chan stops him.";
    mNarration[8] = "Then Shin-chan remembered that the nostalgic smell resulted in the adults regressing\n"
                    "to a childhood state, so he pulled the shoe off his dad.";
    mNarration[9] = "Then, he put it up to his nose and made him smell it.";
    mNarration[10] = "His dad started having memories of when he went biking with his dad.";
    mNarration[11] = "Then him, a little older, biking by himself.";
    mNarration[12] = "Then him with a girlfriend.";
    mNarration[13] = "Then him by himself again.";
    mNarration[14] = "Then him going to a new place for the first time.";
    mNarration[15] = "Then him getting his first job.";
    mNarration[16] = "Then him working.";
    mNarration[17] = "Then him being scolded by his boss.";
    mNarration[18] = "Then him having meals together with his coworkers.";
    mNarration[19] = "Then him meeting Misae.";
    mNarration[20] = "Then him and Misae getting together.";
    mNarration[21] = "Then the birth of Shin-chan."; 
    mNarration[22] = "Then the first time touching Shin-chan.";
    mNarration[23] = "Then their first home.";
    mNarration[24] = "Then them admiring their first home.";
    mNarration[25] = "Then him back to work no matter the weather.";
    mNarration[26] = "Then him working countless night shifts.";
    mNarration[27] = "Then him taking the subway home at night.";
    mNarration[28] = "Then his kids smelling his sweaty socks.";
    mNarration[29] = "He laughs...";
    mNarration[30] = "He finally has a family of his own.";
    mNarration[31] = "The scene cuts back to Shin-chan's dad.";
    mNarration[32] = "He remembers everything now...everything.";
    mNarration[33] = "They use the same method to awaken Misae.";
    mNarration[34] = "Then Ken invites them over to his house to have a chat.";
    mNarration[35] = "He explains his plan to them and why he hates the 21st century.";
    mNarration[36] = "He then tells them the location of the button that will stop his plan, and that they\n"
                     "only have a few hours remaining to decide whether or not to stop him.";
}

void Ending::update(float deltaTime) {
    UpdateMusicStream(mGameState.bgm);

    if (mEndingFinished) {
        return;
    }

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

void Ending::advanceNarration() {
    if (mEndingFinished) {
        return;
    }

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
            mEndingFinished = true;
        } else {
            mNarrationTime = 0.0f;
            mVisibleCharacters = 0;
            mDisplayedNarration[0] = '\0';
        }
    }
}

void Ending::render() {
    ClearBackground(BLACK);

    if (mEndingFinished) {
        DrawText("To be continued...", 220, 100, 40, WHITE);
        DrawText("Would you choose to stay in the past", 180, 200, 24, WHITE);
        DrawText("or continue into the future?", 235, 235, 24, WHITE);
        DrawText("Press H to Return to Main Menu", 245, 310, 20, LIGHTGRAY);
        DrawText("Press Q to Quit Game",295, 340, 20, LIGHTGRAY);

        return;
    }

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

void Ending::returnToMenu() {
    mGameState.nextSceneID = MENU;
}

void Ending::shutdown() {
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
