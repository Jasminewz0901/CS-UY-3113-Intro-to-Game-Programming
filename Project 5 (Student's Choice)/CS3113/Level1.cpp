#include "Level1.h"

/**
* Author: Jasmine Zhang
* Assignment: Student's Choice
* Date due: Crayon Shin-chan: Adult Empire Clash
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

Level1::Level1()
    : Scene{ { 0.0f, 0.0f }, "#000000" } {}

Level1::Level1(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode } {}

Level1::~Level1() { 
    shutdown(); 
}

void Level1::initialise() {
    mGameState.nextSceneID = NO_SCENE;

    mBackgroundTexture = LoadTexture( "assets/level1/house_interior.png");
    mTownTexture = LoadTexture("assets/level1/town.png");
    mBakeryTexture = LoadTexture("assets/level1/bread_store_interior.png");
    mCandyStoreTexture = LoadTexture("assets/level1/candy_store_interior.png");
    mConvenienceStoreTexture = LoadTexture("assets/level1/convenience_store_interior.png");
    mSupermarketTexture = LoadTexture("assets/level1/supermarket_interior.png");
    mFoodTexture = LoadTexture("assets/level1/food.png");
    mHeartsTexture = LoadTexture("assets/level1/hearts.png");
    mItemPickupSound = LoadSound("assets/level1/item_pickup.mp3");
    SetSoundVolume(mItemPickupSound, 0.5f);
    mHurtSound = LoadSound("assets/level1/hurt.mp3");
    SetSoundVolume(mHurtSound, 1.0f);
    mEnterSound = LoadSound("assets/level1/enter.mp3");
    SetSoundVolume(mEnterSound, 0.5f);

    mLives = 3;
    mDamageCooldown = 0.0f;
    mDamageFlashTime = 0.0f;

    mFoodCount = 0;

    for (int i = 0; i < FOOD_COUNT; i++) {
        mFoodCollected[i] = false;
    }

    mCurrentArea = HOUSE;

    mGameState.bgm = LoadMusicStream("assets/level1/level1_bgm.mp3");
    SetMusicVolume(mGameState.bgm, 0.30f);
    PlayMusicStream(mGameState.bgm);

    std::map<Direction, std::vector<int>> playerAnimationAtlas = {
        { DOWN,  { 0, 1, 2, 3, 4, 5 } },
        { LEFT,  { 6, 7, 8, 9, 10, 11 } },
        { RIGHT, { 12, 13, 14, 15, 16, 17 } },
        { UP,    { 18, 19, 20, 21, 22, 23 } },
        { HIDE,  { 24, 25, 26, 27, 28, 29 } },
        { IDLE_DIRECTION, { 30, 31, 32, 33, 34, 35 } }
    };

    mGameState.player = new Entity(
        { 1050.0f, 800.0f },
        { 100.0f, 100.0f },
        "assets/player/shinchan.png",
        ATLAS,
        { 6, 6 },
        playerAnimationAtlas,
        PLAYER
    );

    mGameState.player->setSpeed(200);
    mGameState.player->setFrameSpeed(8);
    mGameState.player->setDirection(DOWN);

    mGameState.player->setColliderDimensions({
        30.0f, 30.0f
    });

    mGameState.player->setAcceleration({
        0.0f, 0.0f
    });

    std::map<Direction, std::vector<int>> bullyAnimationAtlas = {
        { DOWN,  { 0, 1, 2, 3, 4, 5 } },
        { LEFT,  { 6, 7, 8, 9, 10, 11 } },
        { RIGHT, { 12, 13, 14, 15, 16, 17 } },
        { UP,    { 18, 19, 20, 21, 22, 23 } }
    };

    for (int i = 0; i < BULLY_COUNT; i++) {
        mBullies[i] = new Entity(
            mBullyPositions[i],
            { 120.0f, 120.0f },
            "assets/level1/bully.png",
            ATLAS,
            { 6, 4 },
            bullyAnimationAtlas,
            NPC
        );

        mBullies[i]->setAIType(PATROLLER);
        mBullies[i]->setSpeed(100);
        mBullies[i]->setFrameSpeed(8);

        if (mBullyHorizontal[i]) {
            mBullies[i]->setDirection(LEFT);
        } else {
            mBullies[i]->setDirection(UP);
        }

        mBullies[i]->setColliderDimensions({
            55.0f, 40.0f
        });

        mBullies[i]->setAcceleration({
            0.0f, 0.0f
        });

        mBullyMovingLeft[i] = true;
    }

    mHouseMap = new Map(
        HOUSE_COLUMNS,
        HOUSE_ROWS,
        mHouseData,
        "assets/level1/collision_tile.png",
        TILE_DIMENSION,
        1,
        1,
        { 800.0f, 600.0f }
    );

    mTownMap = new Map(
        TOWN_COLUMNS,
        TOWN_ROWS,
        mTownData,
        "assets/level1/collision_tile.png",
        TILE_DIMENSION,
        1,
        1,
        { 1600.0f, 912.5f }
    );

    for (int row = 0; row < STORE_ROWS; row++) {
        for (int col = 0; col < STORE_COLUMNS; col++) {

            // Outer walls
            if (row <= 10 || row >= 28 || col <= 2 || col >= 61) {
                mBakeryData[row * STORE_COLUMNS + col] = 1;
            }

            // Cashier counter
            else if (row >= 8 && row <= 12 && col >= 9 && col <= 20) {
                mBakeryData[row * STORE_COLUMNS + col] = 1;
            }

            // Shelves against the back wall
            else if (row <= 12 && col >= 22 && col <= 53) {
                mBakeryData[row * STORE_COLUMNS + col] = 1;
            }

            // Left wall shelf
            else if (row >= 14 && row <= 23 && col >= 2 && col <= 6) {
                mBakeryData[row * STORE_COLUMNS + col] = 1;
            }

            // Middle-left bread shelf
            else if (row >= 16 && row <= 23 && col >= 14 && col <= 27) {
                mBakeryData[row * STORE_COLUMNS + col] = 1;
            }

            // Middle-right donut shelf
            else if (row >= 16 && row <= 23 && col >= 34 && col <= 47) {
                mBakeryData[row * STORE_COLUMNS + col] = 1;
            }

            // Right-side display table
            else if (row >= 16 && row <= 25 && col >= 53 && col <= 60) {
                mBakeryData[row * STORE_COLUMNS + col] = 1;
            }

            // Bottom-left plant
            else if (row >= 24 && row <= 28 && col >= 2 && col <= 5) {
                mBakeryData[row * STORE_COLUMNS + col] = 1;
            } else {
                mBakeryData[row * STORE_COLUMNS + col] = 0;
            }
        }
    }

    mBakeryMap = new Map(
        STORE_COLUMNS,
        STORE_ROWS,
        mBakeryData,
        "assets/level1/collision_tile.png",
        TILE_DIMENSION,
        1,
        1,
        { 800.0f, 450.0f }
    );

    for (int row = 0; row < STORE_ROWS; row++) {
        for (int col = 0; col < STORE_COLUMNS; col++) {

            // Outer walls and back wall
            if (row <= 10 || row >= 33 || col <= 1 || col >= 62) {
                mCandyStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Cashier counter
            else if (row >= 9 && row <= 11 && col >= 7 && col <= 18) {
                mCandyStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Candy machines and back shelves
            else if (row >= 6 && row <= 10 && col >= 20 && col <= 43) {
                mCandyStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Back-right shelf
            else if (row >= 8 && row <= 10 && col >= 45 && col <= 57) {
                mCandyStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // First middle shelf
            else if (row >= 14 && row <= 24 && col >= 6 && col <= 13) {
                mCandyStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Second middle shelf
            else if (row >= 14 && row <= 24 && col >= 18 && col <= 23) {
                mCandyStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Third middle shelf
            else if (row >= 14 && row <= 24 && col >= 28 && col <= 37) {
                mCandyStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Fourth middle shelf
            else if (row >= 14 && row <= 24 && col >= 42 && col <= 48) {
                mCandyStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Bottom-left shelf
            else if (row >= 27 && row <= 31 && col >= 5 && col <= 15) {
                mCandyStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Bottom-right shelf
            else if (row >= 28 && row <= 31 && col >= 48 && col <= 58) {
                mCandyStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Plants near entrance
            else if (row >= 29 && row <= 33 &&
                    ((col >= 22 && col <= 24) || (col >= 39 && col <= 42))) {
                mCandyStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Entrance door
            else if (row >= 28 && col >= 26 && col <= 37) {
                mCandyStoreData[row * STORE_COLUMNS + col] = 1;
            } else {
                mCandyStoreData[row * STORE_COLUMNS + col] = 0;
            }
        }
    }

    mCandyStoreMap = new Map(
        STORE_COLUMNS,
        STORE_ROWS,
        mCandyStoreData,
        "assets/level1/collision_tile.png",
        TILE_DIMENSION,
        1,
        1,
        { 800.0f, 450.0f }
    );

    for (int row = 0; row < STORE_ROWS; row++) {
        for (int col = 0; col < STORE_COLUMNS; col++) {

            // Outer walls
            if (row <= 4 || row >= 33 || col <= 2 || col >= 61) {
                mConvenienceStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Cashier counter
            else if (row >= 8 && row <= 12 && col >= 6 && col <= 18) {
                mConvenienceStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Drink refrigerators
            else if (row >= 5 && row <= 11 && col >= 21 && col <= 37) {
                mConvenienceStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Microwave and trash can
            else if (row >= 8 && row <= 11 && col >= 37 && col <= 51) {
                mConvenienceStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Top-right food display
            else if (row >= 7 && row <= 14 && col >= 51 && col <= 56) {
                mConvenienceStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Left wall refrigerator
            else if (row >= 15 && row <= 26 && col >= 3 && col <= 5) {
                mConvenienceStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Middle-left shelf
            else if (row >= 15 && row <= 23 && col >= 12 && col <= 26) {
                mConvenienceStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Middle-right shelf
            else if (row >= 15 && row <= 23 && col >= 35 && col <= 47) {
                mConvenienceStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Right wall shelf
            else if (row >= 13 && row <= 23 && col >= 58 && col <= 60) {
                mConvenienceStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Ice cream freezer
            else if (row >= 23 && row <= 29 && col >= 53 && col <= 59) {
                mConvenienceStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Plants
            else if ((row >= 27 && row <= 30 && col >= 3 && col <= 5) ||
                     (row >= 28 && row <= 32 && col >= 22 && col <= 24) ||
                     (row >= 28 && row <= 32 && col >= 38 && col <= 40) ||
                     (row >= 26 && row <= 30 && col >= 50 && col <= 52)) {
                mConvenienceStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Bottom wall and entrance
            else if (row >= 30 ||
                    (row >= 28 && col >= 25 && col <= 36)) {
                mConvenienceStoreData[row * STORE_COLUMNS + col] = 1;
            }

            // Diagonal upper-right wall
            else if (row <= 8 && col >= 55 + row - 4) {
                mConvenienceStoreData[row * STORE_COLUMNS + col] = 1;
            } else {
                mConvenienceStoreData[row * STORE_COLUMNS + col] = 0;
            }
        }
    }

    mConvenienceStoreMap = new Map(
        STORE_COLUMNS,
        STORE_ROWS,
        mConvenienceStoreData,
        "assets/level1/collision_tile.png",
        TILE_DIMENSION,
        1,
        1,
        { 800.0f, 450.0f }
    );

    for (int row = 0; row < STORE_ROWS; row++) {
        for (int col = 0; col < STORE_COLUMNS; col++) {

            // Outer walls
            if (row <= 3 || row >= 33 || col <= 1 || col >= 62) {
                mSupermarketData[row * STORE_COLUMNS + col] = 1;
            }

            // Cashier counter
            else if (row >= 7 && row <= 10 && col >= 5 && col <= 16) {
                mSupermarketData[row * STORE_COLUMNS + col] = 1;
            }

            // Shopping baskets
            else if (row >= 6 && row <= 10 && col >= 19 && col <= 21) {
                mSupermarketData[row * STORE_COLUMNS + col] = 1;
            }

            // Back refrigerators
            else if (row >= 4 && row <= 8 && col >= 24 && col <= 38) {
                mSupermarketData[row * STORE_COLUMNS + col] = 1;
            }

            // Drink refrigerators
            else if (row >= 4 && row <= 9 && col >= 41 && col <= 51) {
                mSupermarketData[row * STORE_COLUMNS + col] = 1;
            }

            // Meat refrigerator
            else if (row >= 7 && row <= 9 && col >= 51 && col <= 62) {
                mSupermarketData[row * STORE_COLUMNS + col] = 1;
            }

            // Upper-left shelf
            else if (row >= 13 && row <= 17 && col >= 9 && col <= 27) {
                mSupermarketData[row * STORE_COLUMNS + col] = 1;
            }

            // Upper-right shelf
            else if (row >= 13 && row <= 17 && col >= 36 && col <= 54) {
                mSupermarketData[row * STORE_COLUMNS + col] = 1;
            }

            // Lower-left shelf
            else if (row >= 20 && row <= 25 && col >= 9 && col <= 27) {
                mSupermarketData[row * STORE_COLUMNS + col] = 1;
            }

            // Lower-right shelf
            else if (row >= 20 && row <= 25 && col >= 36 && col <= 54) {
                mSupermarketData[row * STORE_COLUMNS + col] = 1;
            }

            // Bottom-left produce
            else if (row >= 28 && row <= 33 && col >= 5 && col <= 11) {
                mSupermarketData[row * STORE_COLUMNS + col] = 1;
            }

            // Bottom-right produce
            else if (row >= 28 && row <= 33 && col >= 51 && col <= 59) {
                mSupermarketData[row * STORE_COLUMNS + col] = 1;
            }

            // Plants
            else if (row >= 29 && row <= 33 &&
                    ((col >= 22 && col <= 24) || (col >= 39 && col <= 41))) {
                mSupermarketData[row * STORE_COLUMNS + col] = 1;
            }

            // Entrance
            else if (row >= 28 && col >= 26 && col <= 37) {
                mSupermarketData[row * STORE_COLUMNS + col] = 1;
            } else {
                mSupermarketData[row * STORE_COLUMNS + col] = 0;
            }
        }
    }

    mSupermarketMap = new Map(
        STORE_COLUMNS,
        STORE_ROWS,
        mSupermarketData,
        "assets/level1/collision_tile.png",
        TILE_DIMENSION,
        1,
        1,
        { 800.0f, 450.0f }
    );

    mGameState.map = mHouseMap;
}

void Level1::update(float deltaTime) {
    UpdateMusicStream(mGameState.bgm);

    if (mDamageCooldown > 0.0f) {
        mDamageCooldown -= deltaTime;
    }

    if (mDamageFlashTime > 0.0f) {
        mDamageFlashTime -= deltaTime;

        if (mDamageFlashTime < 0.0f) {
            mDamageFlashTime = 0.0f;
        }
    }

    mGameState.player->update(
        deltaTime,
        nullptr,
        mGameState.map,
        nullptr,
        0
    );

    updateInteractions(false);
    updateFoodCollection();
    updateBullies(deltaTime);

    if (mLives <= 0) {
        mGameState.nextSceneID = LOSE;
        return;
    }

    if (mFoodCount == FOOD_COUNT) {
        mGameState.nextSceneID = STORYLINE1;
        return;
    }
}

void Level1::updateInteractions(bool interact) {
    Vector2 playerPosition = mGameState.player->getPosition();
    mInteractionText = nullptr;

    if (mCurrentArea == HOUSE) {
        if (playerPosition.x >= 1075.0f &&
            playerPosition.x <= 1150.0f &&
            playerPosition.y >= 900.0f) {

            mInteractionText = "[SPACE] Leave House";

            if (interact) {
                mCurrentArea = TOWN;
                mGameState.map = mTownMap;

                mGameState.player->setPosition({
                    1100.0f, 630.0f
                });

                mGameState.player->setDirection(DOWN);
                mInteractionText = nullptr;
            }
        }
    } else if (mCurrentArea == TOWN) {
        if (playerPosition.x >= 1050.0f &&
            playerPosition.x <= 1150.0f &&
            playerPosition.y >= 450.0f &&
            playerPosition.y <= 550.0f) {

            mInteractionText = "[SPACE] Enter House";

            if (interact) {
                mCurrentArea = HOUSE;
                mGameState.map = mHouseMap;

                mGameState.player->setPosition({
                    1080.0f, 940.0f
                });

                mGameState.player->setDirection(UP);
                mInteractionText = nullptr;
            }
        } else if (playerPosition.x >= 1250.0f &&
                   playerPosition.x <= 1425.0f &&
                   playerPosition.y >= 975.0f &&
                   playerPosition.y <= 1075.0f) {

            mInteractionText = "[SPACE] Enter Bakery";

            if (interact) {
                PlaySound(mEnterSound);

                mCurrentArea = BAKERY;
                mGameState.map = mBakeryMap;

                mGameState.player->setPosition({
                    800.0f, 675.0f
                });

                mGameState.player->setDirection(UP);
            }
        } else if (playerPosition.x >= 2850.0f &&
                   playerPosition.x <= 3075.0f &&
                   playerPosition.y >= 450.0f &&
                   playerPosition.y <= 550.0f) {

            mInteractionText = "[SPACE] Enter Candy Store";

            if (interact) {
                PlaySound(mEnterSound);

                mCurrentArea = CANDY_STORE;
                mGameState.map = mCandyStoreMap;

                mGameState.player->setPosition({
                    800.0f, 675.0f
                });

                mGameState.player->setDirection(UP);
            }
        } else if (playerPosition.x >= 2950.0f &&
                   playerPosition.x <= 3050.0f &&
                   playerPosition.y >= 1525.0f &&
                   playerPosition.y <= 1625.0f) {

            mInteractionText = "[SPACE] Enter Convenience Store";

            if (interact) {
                PlaySound(mEnterSound);

                mCurrentArea = CONVENIENCE_STORE;
                mGameState.map = mConvenienceStoreMap;

                mGameState.player->setPosition({
                    800.0f, 675.0f
                });

                mGameState.player->setDirection(UP);
            }
        } else if (playerPosition.x >= 1925.0f &&
                   playerPosition.x <= 2125.0f &&
                   playerPosition.y >= 425.0f &&
                   playerPosition.y <= 525.0f) {

            mInteractionText = "[SPACE] Enter Supermarket";

            if (interact) {
                PlaySound(mEnterSound);

                mCurrentArea = SUPERMARKET;
                mGameState.map = mSupermarketMap;

                mGameState.player->setPosition({
                    800.0f, 675.0f
                });

                mGameState.player->setDirection(UP);
            }
        }
    } else if (mCurrentArea == BAKERY) {
        if (playerPosition.x >= 675.0f &&
            playerPosition.x <= 925.0f &&
            playerPosition.y >= 675.0f) {

            mInteractionText = "[SPACE] Exit Bakery";

            if (interact) {
                mCurrentArea = TOWN;
                mGameState.map = mTownMap;

                mGameState.player->setPosition({
                    1330.0f, 1050.0f
                });

                mGameState.player->setDirection(DOWN);
                mInteractionText = nullptr;
            }
        }
    } else if (mCurrentArea == CANDY_STORE) {
        if (playerPosition.x >= 675.0f &&
            playerPosition.x <= 925.0f &&
            playerPosition.y >= 675.0f) {

            mInteractionText = "[SPACE] Exit Candy Store";

            if (interact) {
                mCurrentArea = TOWN;
                mGameState.map = mTownMap;

                mGameState.player->setPosition({
                    2950.0f, 575.0f
                });

                mGameState.player->setDirection(DOWN);
                mInteractionText = nullptr;
            }
        }
    } else if (mCurrentArea == CONVENIENCE_STORE) {
        if (playerPosition.x >= 675.0f &&
            playerPosition.x <= 925.0f &&
            playerPosition.y >= 675.0f) {

            mInteractionText = "[SPACE] Exit Convenience Store";

            if (interact) {
                mCurrentArea = TOWN;
                mGameState.map = mTownMap;

                mGameState.player->setPosition({
                    3025.0f, 1600.0f
                });

                mGameState.player->setDirection(DOWN);
                mInteractionText = nullptr;
            }
        }
    } else if (mCurrentArea == SUPERMARKET) {
        if (playerPosition.x >= 675.0f &&
            playerPosition.x <= 925.0f &&
            playerPosition.y >= 675.0f) {

            mInteractionText = "[SPACE] Exit Supermarket";

            if (interact) {
                mCurrentArea = TOWN;
                mGameState.map = mTownMap;

                mGameState.player->setPosition({
                    2025.0f, 550.0f
                });

                mGameState.player->setDirection(DOWN);
                mInteractionText = nullptr;
            }
        }
    }
}

void Level1::updateFoodCollection() {
    Vector2 playerPosition = mGameState.player->getPosition();

    for (int i = 0; i < FOOD_COUNT; i++) {
        if (mCurrentArea == mFoodAreas[i] &&
            !mFoodCollected[i]) {

            if (playerPosition.x >= mFoodPositions[i].x - 30.0f &&
                playerPosition.x <= mFoodPositions[i].x + 30.0f &&
                playerPosition.y >= mFoodPositions[i].y - 30.0f &&
                playerPosition.y <= mFoodPositions[i].y + 30.0f) {

                mFoodCollected[i] = true;
                mFoodCount++;

                PlaySound(mItemPickupSound);
            }
        }
    }
}

void Level1::updateBullies(float deltaTime) {
    for (int i = 0; i < BULLY_COUNT; i++) {
        if (mCurrentArea == mBullyAreas[i]) {
            mBullies[i]->resetMovement();

            if (mBullyHorizontal[i]) {
                float bullyX = mBullies[i]->getPosition().x;

                if (bullyX <= mBullyMinBoundary[i]) {
                    mBullyMovingLeft[i] = false;
                } else if (bullyX >= mBullyMaxBoundary[i]) {
                    mBullyMovingLeft[i] = true;
                }

                if (mBullyMovingLeft[i]) {
                    mBullies[i]->moveLeft();
                } else {
                    mBullies[i]->moveRight();
                }
            } else {
                float bullyY = mBullies[i]->getPosition().y;

                if (bullyY <= mBullyMinBoundary[i]) {
                    mBullyMovingLeft[i] = false;
                } else if (bullyY >= mBullyMaxBoundary[i]) {
                    mBullyMovingLeft[i] = true;
                }

                if (mBullyMovingLeft[i]) {
                    mBullies[i]->moveUp();
                } else {
                    mBullies[i]->moveDown();
                }
            }

            mBullies[i]->update(
                deltaTime,
                nullptr,
                mGameState.map,
                nullptr,
                0
            );

            if (mDamageCooldown <= 0.0f) {
                if (mGameState.player->isColliding(mBullies[i])) {
                    mLives--;
                    PlaySound(mHurtSound);
                    mDamageCooldown = 2.0f;
                    mDamageFlashTime = DAMAGE_FLASH_DURATION;
                }
            }
        }
    }
}

void Level1::render() {
    ClearBackground(ColorFromHex(mBGColourHexCode));

    Texture2D background = mBackgroundTexture;
    float width = mHouseWidth;

    if (mCurrentArea == TOWN) {
        background = mTownTexture;
        width = mTownWidth;
    } else if (mCurrentArea == BAKERY) {
        background = mBakeryTexture;
        width = mStoreWidth;
    } else if (mCurrentArea == CANDY_STORE) {
        background = mCandyStoreTexture;
        width = mStoreWidth;
    } else if (mCurrentArea == CONVENIENCE_STORE) {
        background = mConvenienceStoreTexture;
        width = mStoreWidth;
    } else if (mCurrentArea == SUPERMARKET) {
        background = mSupermarketTexture;
        width = mStoreWidth;
    }

    DrawTexturePro(
        background,
        {
            0.0f,
            0.0f,
            (float)background.width,
            (float)background.height
        },
        {
            0.0f,
            0.0f,
            width,
            width * background.height / background.width
        },
        { 0.0f, 0.0f },
        0.0f,
        WHITE
    );

    float foodWidth = (float)mFoodTexture.width / 4;
    float foodHeight = (float)mFoodTexture.height / 2;

    for (int i = 0; i < FOOD_COUNT; i++) {
        if (mCurrentArea == mFoodAreas[i] &&
            !mFoodCollected[i]) {

            DrawTexturePro(
                mFoodTexture,
                {
                    (i % 4) * foodWidth,
                    (i / 4) * foodHeight,
                    foodWidth,
                    foodHeight
                },
                {
                    mFoodPositions[i].x,
                    mFoodPositions[i].y,
                    50.0f,
                    50.0f
                },
                { 25.0f, 25.0f },
                0.0f,
                WHITE
            );
        }
    }

    for (int i = 0; i < BULLY_COUNT; i++) {
        if (mCurrentArea == mBullyAreas[i]) {
            mBullies[i]->render();

        }
    }

    mGameState.player->render();

    // Debugging
    //mGameState.map->render();
    //mGameState.player->displayCollider();

    for (int i = 0; i < BULLY_COUNT; i++) {
        if (mCurrentArea == mBullyAreas[i]) {
            //mBullies[i]->displayCollider();
        }
    }

    if (mInteractionText != nullptr) {
        Vector2 playerPosition = mGameState.player->getPosition();

        int textWidth = MeasureText(mInteractionText, 18);

        DrawRectangle(
            playerPosition.x - textWidth / 2 - 10,
            playerPosition.y - 70,
            textWidth + 20,
            28,
            DARKGRAY
        );

        DrawText(
            mInteractionText,
            playerPosition.x - textWidth / 2,
            playerPosition.y - 65,
            18,
            WHITE
        );
    }
}

void Level1::renderFoodHUD() {
    DrawRectangle(445, 10, 345, 85, DARKGRAY);

    DrawText(
        TextFormat("Food Collected: %i/8", mFoodCount),
        460, 20, 20, WHITE
    );

    float foodWidth = (float)mFoodTexture.width / 4;
    float foodHeight = (float)mFoodTexture.height / 2;

    for (int i = 0; i < FOOD_COUNT; i++) {
        DrawRectangle(
            460 + i * 40,
            45,
            35,
            35,
            WHITE
        );

        if (mFoodCollected[i]) {
            DrawTexturePro(
                mFoodTexture,
                {
                    (i % 4) * foodWidth,
                    (i / 4) * foodHeight,
                    foodWidth,
                    foodHeight
                },
                {
                    460.0f + i * 40.0f,
                    45.0f,
                    35.0f,
                    35.0f
                },
                { 0.0f, 0.0f },
                0.0f,
                WHITE
            );
        }
    }

    float heartWidth = (float)mHeartsTexture.width / 4;
    float heartHeight = (float)mHeartsTexture.height;

    int heartFrame = 3 - mLives;

    if (heartFrame > 3) {
        heartFrame = 3;
    }

    DrawTexturePro(
        mHeartsTexture,
        {
            heartFrame * heartWidth,
            0.0f,
            heartWidth,
            heartHeight
        },
        {
            10.0f,
            -65.0f,
            150.0f,
            200.0f
        },
        { 0.0f, 0.0f },
        0.0f,
        WHITE
    );
}

void Level1::renderObjectiveHUD() {
    const char *objective = nullptr;

    if (mCurrentArea == HOUSE) {
        objective = "Leave the house and find food.";
    } else if (mCurrentArea == TOWN) {
        objective = "Explore and find the four accessible stores to collect food.";
    } else {
        objective = "Collect food and avoid the bullies.";
    }

    DrawRectangle(10, 385, 530, 55, DARKGRAY);

    DrawText(
        "CURRENT OBJECTIVE",
        20, 393, 16, YELLOW
    );

    DrawText(
        objective,
        20, 416, 18, WHITE
    );
}

void Level1::shutdown() {
    delete mGameState.player;
    mGameState.player = nullptr;

    delete mHouseMap;
    mHouseMap = nullptr;

    delete mTownMap;
    mTownMap = nullptr;

    delete mBakeryMap;
    mBakeryMap = nullptr;

    delete mCandyStoreMap;
    mCandyStoreMap = nullptr;

    delete mConvenienceStoreMap;
    mConvenienceStoreMap = nullptr;

    delete mSupermarketMap;
    mSupermarketMap = nullptr;

    mGameState.map = nullptr;

    for (int i = 0; i < BULLY_COUNT; i++) {
        delete mBullies[i];
        mBullies[i] = nullptr;
    }

    if (mTownTexture.id != 0) {
        UnloadTexture(mTownTexture);
        UnloadTexture(mBackgroundTexture);
        UnloadTexture(mBakeryTexture);
        UnloadTexture(mCandyStoreTexture);
        UnloadTexture(mConvenienceStoreTexture);
        UnloadTexture(mSupermarketTexture);
        UnloadTexture(mFoodTexture);
        UnloadTexture(mHeartsTexture);

        mTownTexture = {};
        mBackgroundTexture = {};
        mBakeryTexture = {};
        mCandyStoreTexture = {};
        mConvenienceStoreTexture = {};
        mSupermarketTexture = {};
        mFoodTexture = {};
        mHeartsTexture = {};

        UnloadSound(mItemPickupSound);
        UnloadSound(mHurtSound);
        UnloadSound(mEnterSound);

        mItemPickupSound = {};
        mHurtSound = {};
        mEnterSound = {};

        StopMusicStream(mGameState.bgm);
        UnloadMusicStream(mGameState.bgm);
        mGameState.bgm = {};
    }
}
