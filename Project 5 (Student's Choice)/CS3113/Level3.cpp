#include "Level3.h"

/**
* Author: Jasmine Zhang
* Assignment: Crayon Shin-chan: Adult Empire Clash
* Date due: 12/14/2026, 2:00PM
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

Level3::Level3(Vector2 origin, const char *bgHexCode)
    : Scene { origin, bgHexCode } {}

Level3::~Level3() {
    shutdown();
}

void Level3::initialise() {
    mGameState.nextSceneID = NO_SCENE;
    mGameState.map = nullptr;

    mRoadOffset = 0.0f;
    mElapsedTime = 0.0f;

    mBackgroundTexture = LoadTexture("assets/level3/road.png");
    mExplosionTexture = LoadTexture("assets/level3/explosion.png");

    mBusTextures[0] = LoadTexture("assets/level3/bus1.png");
    mBusTextures[1] = LoadTexture("assets/level3/bus2.png");
    mBusTextures[2] = LoadTexture("assets/level3/bus3.png");

    mGameState.player = new Entity(
        { 400.0f, 350.0f },
        { 75.0f, 100.0f },
        "assets/level3/bus1.png",
        PLAYER
    );

    mGameState.player->setSpeed(400.0f);
    mGameState.player->setAcceleration({ 0.0f, 0.0f });
    mGameState.player->setColliderDimensions({ 40.0f, 95.0f });
    mGameState.player->setAngle(180.0f);

    mBorderCarTimers[0] = 10.0f;
    mBorderCarTimers[1] = 20.0f;

    mBorderCarSpawns[0] = 0;
    mBorderCarSpawns[1] = 0;

    mRoadSpeed = 200.0f;
    mCarSpeed = 150.0f;
    mPursuitStage = 0;
    mPursuitFromLeft = true;

    for (int i = 0; i < CAR_COUNT; i++) {
        mCars[i] = new Entity(
            {
                100.0f + (i % 4) * 200.0f,
                -100.0f - i * 250.0f
            },
            { 75.0f, 100.0f },
            "assets/level3/enemy_car.png",
            NPC
        );

        mCars[i]->setSpeed(mCarSpeed);
        mCars[i]->setAcceleration({ 0.0f, 0.0f });
        mCars[i]->setColliderDimensions({ 45.0f, 75.0f });

        if (i == 5) {
            mCars[i]->setPosition({ 100.0f, 650.0f });
            mCars[i]->setAngle(0.0f);
        } else {
            mCars[i]->setAngle(180.0f);
        }

        if (i == 6) {
            mCars[i]->setPosition({ 40.0f, -1000.0f });
        }

        if (i == 7) {
            mCars[i]->setPosition({ 760.0f, -1000.0f });
        }

        mCarMovingLeft[i] = true;
        mExplosionActive[i] = false;
        mExplosionTimes[i] = 0.0f;
    }

    mLives = 3;

    mDamageFlashTime = 0.0f;

    mHurtSound = LoadSound("assets/level3/bus_crash.mp3");
    mExplosionSound = LoadSound("assets/level3/explosion.mp3");
    mHeartsTexture = LoadTexture("assets/level3/hearts.png");
    mGameState.bgm = LoadMusicStream("assets/level3/level3_bgm.mp3");
    SetMusicVolume(mGameState.bgm, 0.3f);
    PlayMusicStream(mGameState.bgm);
    mDrivingMusic = LoadMusicStream("assets/level3/driving.mp3");
    SetMusicVolume(mDrivingMusic, 2.0f);
    PlayMusicStream(mDrivingMusic);
}

void Level3::update(float deltaTime) {
    UpdateMusicStream(mGameState.bgm);
    UpdateMusicStream(mDrivingMusic);

    updateEffects(deltaTime);
    updateRoad(deltaTime);
    updatePlayer(deltaTime);
    updateCars(deltaTime);
    checkCarCollisions();

    if (mLives <= 0) {
        return;
    }

    mElapsedTime += deltaTime;

    if (mElapsedTime >= mLevelDuration) {
        mElapsedTime = mLevelDuration;
        mGameState.nextSceneID = ENDING;
    }
}

void Level3::updateEffects(float deltaTime) {
    for (int i = 0; i < CAR_COUNT; i++) {
        if (mExplosionActive[i]) {
            mExplosionTimes[i] += deltaTime;

            if (mExplosionTimes[i] >= EXPLOSION_DURATION) {
                mExplosionActive[i] = false;
            }
        }
    }

    if (mDamageFlashTime > 0.0f) {
        mDamageFlashTime -= deltaTime;

        if (mDamageFlashTime < 0.0f) {
            mDamageFlashTime = 0.0f;
        }
    }
}

void Level3::updateRoad(float deltaTime) {
    mRoadSpeed += mSpeedIncrease * deltaTime;
    mCarSpeed += mSpeedIncrease * deltaTime;

    if (mRoadSpeed > mMaxRoadSpeed) {
        mRoadSpeed = mMaxRoadSpeed;
    }

    if (mCarSpeed > mMaxCarSpeed) {
        mCarSpeed = mMaxCarSpeed;
    }

    mRoadOffset += mRoadSpeed * deltaTime;

    if (mRoadOffset >= ROAD_HEIGHT) {
        mRoadOffset -= ROAD_HEIGHT;
    }
}

void Level3::updatePlayer(float deltaTime) {
    mGameState.player->update(
        deltaTime, nullptr, nullptr, nullptr, 0
    );

    Vector2 position = mGameState.player->getPosition();

    if (position.x < 40.0f) {
        position.x = 40.0f;
    }

    if (position.x > 760.0f) {
        position.x = 760.0f;
    }

    mGameState.player->setPosition(position);
}

void Level3::updateCars(float deltaTime) {
    Vector2 position = mGameState.player->getPosition();

    for (int i = 0; i < CAR_COUNT; i++) {
        Vector2 carPosition = mCars[i]->getPosition();

        if (i == 6 || i == 7) {
            int index = i - 6;

            if (carPosition.y <= -1000.0f) {
                if (mBorderCarSpawns[index] < 3) {
                    mBorderCarTimers[index] -= deltaTime;

                    if (mBorderCarTimers[index] <= 0.0f) {
                        carPosition.y = -100.0f;
                        mBorderCarSpawns[index]++;
                        mBorderCarTimers[index] = 15.0f;
                    }
                }
            } else {
                carPosition.y += mCarSpeed * deltaTime;

                if (carPosition.y > 550.0f) {
                    carPosition.y = -1000.0f;
                }
            }

            mCars[i]->setPosition(carPosition);
            continue;
        }

        if (i == 5) {
            if (mPursuitStage == 0) {
                carPosition.y -= mPursuitSpeed * deltaTime;

                if (carPosition.y <= position.y - 180.0f) {
                    mPursuitStage = 1;
                }
            } else if (mPursuitStage == 1) {
                if (carPosition.x < position.x - 5.0f) {
                    carPosition.x +=
                        mPursuitHorizontalSpeed * deltaTime;
                } else if (carPosition.x > position.x + 5.0f) {
                    carPosition.x -=
                        mPursuitHorizontalSpeed * deltaTime;
                } else {
                    mPursuitStage = 2;
                }
            } else if (mPursuitStage == 2) {
                carPosition.y += mCarSpeed * deltaTime;
            }

            if (carPosition.y > 550.0f && mPursuitStage == 2) {
                carPosition = respawnPursuitCar();
            }

            mCars[i]->setPosition(carPosition);
            continue;
        }

        carPosition.y += mCarSpeed * deltaTime;

        if (i == 3 || i == 4) {
            if (mCarMovingLeft[i]) {
                carPosition.x -= mSwerveSpeed * deltaTime;
            } else {
                carPosition.x += mSwerveSpeed * deltaTime;
            }

            if (carPosition.x <= 40.0f) {
                carPosition.x = 40.0f;
                mCarMovingLeft[i] = false;
            }

            if (carPosition.x >= 760.0f) {
                carPosition.x = 760.0f;
                mCarMovingLeft[i] = true;
            }
        }

        if (carPosition.y > 550.0f) {
            carPosition.y = -150.0f - i * 100.0f;
        }

        mCars[i]->setPosition(carPosition);
    }
}

void Level3::checkCarCollisions() {
    Vector2 position = mGameState.player->getPosition();

    for (int i = 0; i < CAR_COUNT; i++) {
        if (mGameState.player->isColliding(mCars[i])) {

            Vector2 carPosition = mCars[i]->getPosition();

            mExplosionPositions[i] = carPosition;
            mExplosionTimes[i] = 0.0f;
            mExplosionActive[i] = true;

            PlaySound(mExplosionSound);

            float busLeft = position.x - 20.0f;
            float busRight = position.x + 20.0f;
            float busTop = position.y - 47.5f;
            float busFrontBottom = busTop + 10.0f;

            float carLeft = carPosition.x - 22.5f;
            float carRight = carPosition.x + 22.5f;
            float carBottom = carPosition.y + 37.5f;
            float carRearTop = carBottom - 10.0f;

            bool rearCollision =
                busRight > carLeft &&
                busLeft < carRight &&
                busFrontBottom > carRearTop &&
                busTop < carBottom &&
                position.y > carPosition.y;

            if (rearCollision) {
                mLives--;

                PlaySound(mHurtSound);
                mDamageFlashTime = DAMAGE_FLASH_DURATION;
            }

            if (i == 5) {
                carPosition = respawnPursuitCar();
            } else if (i == 6 || i == 7) {
                carPosition.y = -1000.0f;
            } else {
                carPosition.y = -150.0f - i * 100.0f;
            }

            mCars[i]->setPosition(carPosition);

            if (mLives <= 0) {
                mGameState.nextSceneID = LOSE;
                return;
            }
        }
    }
}


Vector2 Level3::respawnPursuitCar() {
    Vector2 carPosition = {};
    mPursuitFromLeft = !mPursuitFromLeft;

    if (mPursuitFromLeft) {
        carPosition.x = 100.0f;
    } else {
        carPosition.x = 700.0f;
    }

    carPosition.y = 650.0f;
    mPursuitStage = 0;
    return carPosition;
}

void Level3::render() {
    ClearBackground(BLACK);

    Rectangle source = {
        0.0f,
        0.0f,
        static_cast<float>(mBackgroundTexture.width),
        static_cast<float>(mBackgroundTexture.height)
    };

    DrawTexturePro(
        mBackgroundTexture,
        source,
        { 0.0f, mRoadOffset, ROAD_WIDTH, ROAD_HEIGHT },
        { 0.0f, 0.0f },
        0.0f,
        WHITE
    );

    DrawTexturePro(
        mBackgroundTexture,
        source,
        {
            0.0f,
            mRoadOffset - ROAD_HEIGHT,
            ROAD_WIDTH,
            ROAD_HEIGHT
        },
        { 0.0f, 0.0f },
        0.0f,
        WHITE
    );

    for (int i = 0; i < CAR_COUNT; i++) {
        mCars[i]->render();
    }

    int busFrame = 3 - mLives;

    if (busFrame > 2) {
        busFrame = 2;
    }

    Vector2 playerPosition = mGameState.player->getPosition();

    DrawTexturePro(
        mBusTextures[busFrame],
        {
            0.0f,
            0.0f,
            static_cast<float>(mBusTextures[busFrame].width),
            static_cast<float>(mBusTextures[busFrame].height)
        },
        {
            playerPosition.x,
            playerPosition.y,
            75.0f,
            100.0f
        },
        { 37.5f, 50.0f },
        180.0f,
        WHITE
    );

    for (int i = 0; i < CAR_COUNT; i++) {
        if (mExplosionActive[i]) {

            int frame = static_cast<int>(
                mExplosionTimes[i] /
                EXPLOSION_DURATION *
                EXPLOSION_FRAMES
            );

            float frameWidth = mExplosionTexture.width / (float)EXPLOSION_FRAMES;
            float frameHeight = static_cast<float>(mExplosionTexture.height);

            DrawTexturePro(
                mExplosionTexture,
                {
                    frame * frameWidth,
                    0.0f,
                    frameWidth,
                    frameHeight
                },
                {
                    mExplosionPositions[i].x,
                    mExplosionPositions[i].y,
                    100.0f,
                    100.0f
                },
                { 50.0f, 50.0f },
                0.0f,
                WHITE
            );
        }
    }

    /*
    // Debugger
    // Enemy car colliders
    for (int i = 0; i < CAR_COUNT; i++) {
        Vector2 carPosition = mCars[i]->getPosition();

        DrawRectangleLines(
            carPosition.x - 22.0f,
            carPosition.y - 37.5f,
            45.0f,
            75.0f,
            RED
        );
    }

    // Bus collider
    Vector2 busPosition = mGameState.player->getPosition();

    DrawRectangleLines(
        busPosition.x - 20.0f,
        busPosition.y - 47.5f,
        40.0f,
        95.0f,
        GREEN
    );
    */
}

void Level3::renderHearts() {
    float frameWidth = mHeartsTexture.width / 4.0f;
    float frameHeight = static_cast<float>(mHeartsTexture.height);

    DrawTexturePro(
        mHeartsTexture,
        {
            (3 - mLives) * frameWidth,
            0.0f,
            frameWidth,
            frameHeight
        },
        {
            675.0f,
            -50.0f,
            115.0f,
            115.0f * frameHeight / frameWidth
        },
        { 0.0f, 0.0f },
        0.0f,
        WHITE
    );
}

void Level3::renderProgressBar() {
    float progress = mElapsedTime / mLevelDuration;

    float barX = 740.0f;
    float barY = 80.0f;
    float barWidth = 15.0f;
    float barHeight = 300.0f;

    float filledHeight = barHeight * progress;

    DrawRectangle(
        barX,
        barY,
        barWidth,
        barHeight,
        DARKGRAY
    );

    DrawRectangle(
        barX,
        barY + barHeight - filledHeight,
        barWidth,
        filledHeight,
        LIME
    );

    DrawRectangleLines(
        barX,
        barY,
        barWidth,
        barHeight,
        WHITE
    );

    DrawText("EXPO", 725, 60, 16, WHITE);

    DrawText(
        TextFormat("%d%%", static_cast<int>(progress * 100)),
        737,
        390,
        16,
        WHITE
    );
}

void Level3::shutdown() {
    delete mGameState.player;
    mGameState.player = nullptr;

    for (int i = 0; i < CAR_COUNT; i++) {
        delete mCars[i];
        mCars[i] = nullptr;
    }

    if (mBackgroundTexture.id != 0) {
        UnloadTexture(mBackgroundTexture);
        UnloadTexture(mHeartsTexture);
        UnloadTexture(mExplosionTexture);

        mBackgroundTexture = {};
        mHeartsTexture = {};
        mExplosionTexture = {};

        for (int i = 0; i < 3; i++) {
            UnloadTexture(mBusTextures[i]);
            mBusTextures[i] = {};
        }

        UnloadSound(mHurtSound);
        UnloadSound(mExplosionSound);

        mHurtSound = {};
        mExplosionSound = {};

        StopMusicStream(mGameState.bgm);
        UnloadMusicStream(mGameState.bgm);
        mGameState.bgm = {};

        StopMusicStream(mDrivingMusic);
        UnloadMusicStream(mDrivingMusic);
        mDrivingMusic = {};
    }
}
