#include "Level2.h"

/**
* Author: Jasmine Zhang
* Assignment: Crayon Shin-chan: Adult Empire Clash
* Date due: 12/14/2026, 2:00PM
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

Level2::Level2(Vector2 origin, const char *bgHexCode)
    : Scene { origin, bgHexCode } {}

Level2::~Level2() {
    shutdown();
}

void Level2::initialise() {
    mGameState.bgm = LoadMusicStream(
        "assets/level2/level2_bgm.mp3"
    );
    SetMusicVolume(mGameState.bgm, 0.30f);
    PlayMusicStream(mGameState.bgm);

    mGameState.nextSceneID = NO_SCENE;

    mLives = 3;
    mDamageCooldown = 0.0f;
    mDamageFlashTime = 0.0f;

    mIsHiding = false;
    mDirectionBeforeHiding = DOWN;
    mHidingTime = 0.0f;
    mHidingCooldown = 0.0f;

    mGuardsAlerted = false;
    mAlertTime = 0.0f;

    mBackgroundTexture = LoadTexture("assets/level2/mall.png");
    mHeartsTexture = LoadTexture("assets/level2/hearts.png");
    mHurtSound = LoadSound("assets/level2/hurt.mp3");
    mBucketSound = LoadSound("assets/level2/bucket.mp3");
    SetSoundVolume(mBucketSound, 0.5f);
    mSirenMusic = LoadMusicStream("assets/level2/siren.mp3");
    SetMusicVolume(mSirenMusic, 0.4f);

    initialisePlayer();
    initialiseMap();
    initialiseGuards();
}

void Level2::toggleHiding() {

    if (mIsHiding) {
        mIsHiding = false;
        mHidingTime = 0.0f;
        mHidingCooldown = HIDING_COOLDOWN;

        mGameState.player->setDirection(
            mDirectionBeforeHiding
        );
    } else if (mHidingCooldown <= 0.0f) {
        mIsHiding = true;
        mHidingTime = 0.0f;

        mDirectionBeforeHiding =
            mGameState.player->getDirection();

        mGameState.player->resetMovement();
        mGameState.player->setDirection(HIDE);

        PlaySound(mBucketSound);
    }
}

Vector2 Level2::getFlashlightPosition(int guardIndex) {
    Vector2 position = mGuards[guardIndex]->getPosition();
    Direction direction = mGuards[guardIndex]->getDirection();

    if (direction == LEFT) {
        position.x -= 35.0f;
        position.y += 10.0f;
    } else if (direction == RIGHT) {
        position.x += 50.0f;
        position.y += 5.0f;
    } else if (direction == DOWN) {
        position.x += 45.0f;
        position.y += 30.0f;
    }

    return position;
}

float Level2::getFlashlightLength(int guardIndex, float offset) {
    Vector2 position = getFlashlightPosition(guardIndex);
    Direction direction = mGuards[guardIndex]->getDirection();

    for (float distance = 0.0f;
         distance < FLASHLIGHT_RANGE;
         distance += FLASHLIGHT_STEP) {

        Vector2 checkPosition = position;

        if (direction == RIGHT) {
            checkPosition.x += distance;
            checkPosition.y += offset;
        } else if (direction == LEFT) {
            checkPosition.x -= distance;
            checkPosition.y += offset;
        } else if (direction == DOWN) {
            checkPosition.x += offset;
            checkPosition.y += distance;
        } else if (direction == UP) {
            checkPosition.x += offset;
            checkPosition.y -= distance;
        }

        float xOverlap = 0.0f;
        float yOverlap = 0.0f;

        if (mGameState.map->isSolidTileAt(checkPosition, &xOverlap, &yOverlap)) {
            return distance;
        }
    }

    return FLASHLIGHT_RANGE;
}

void Level2::renderFlashlights() {
    Color flashlightColour = { 255, 255, 100, 90 };

    if (mGuardsAlerted) {
        flashlightColour = { 255, 60, 60, 90 };
    }

    for (int i = 0; i < GUARD_COUNT; i++) {
        Vector2 position = getFlashlightPosition(i);
        Direction direction = mGuards[i]->getDirection();

        for (float offset = -FLASHLIGHT_WIDTH / 2.0f;
             offset < FLASHLIGHT_WIDTH / 2.0f;
             offset += FLASHLIGHT_STEP) {
            float length = getFlashlightLength(
                i, offset + FLASHLIGHT_STEP / 2.0f
            );

            if (direction == RIGHT) {
                DrawRectangle(
                    position.x,
                    position.y + offset,
                    length,
                    FLASHLIGHT_STEP,
                    flashlightColour
                );
            } else if (direction == LEFT) {
                DrawRectangle(
                    position.x - length,
                    position.y + offset,
                    length,
                    FLASHLIGHT_STEP,
                    flashlightColour
                );
            } else if (direction == DOWN) {
                DrawRectangle(
                    position.x + offset,
                    position.y,
                    FLASHLIGHT_STEP,
                    length,
                    flashlightColour
                );
            } else if (direction == UP) {
                DrawRectangle(
                    position.x + offset,
                    position.y - length,
                    FLASHLIGHT_STEP,
                    length,
                    flashlightColour
                );
            }
        }
    }
}

bool Level2::isPlayerInFlashlight(int guardIndex) {
    Vector2 guardPosition = getFlashlightPosition(guardIndex);
    Vector2 playerPosition = mGameState.player->getPosition();

    Direction direction = mGuards[guardIndex]->getDirection();

    float distance = 0.0f;
    float offset = 0.0f;

    if (direction == RIGHT) {
        distance = playerPosition.x - guardPosition.x;
        offset = playerPosition.y - guardPosition.y;
    } else if (direction == LEFT) {
        distance = guardPosition.x - playerPosition.x;
        offset = playerPosition.y - guardPosition.y;
    } else if (direction == DOWN) {
        distance = playerPosition.y - guardPosition.y;
        offset = playerPosition.x - guardPosition.x;
    } else if (direction == UP) {
        distance = guardPosition.y - playerPosition.y;
        offset = playerPosition.x - guardPosition.x;
    }

    if (distance < 0.0f || distance >= FLASHLIGHT_RANGE) {
        return false;
    }

    if (offset < -FLASHLIGHT_WIDTH / 2.0f || offset >= FLASHLIGHT_WIDTH / 2.0f) {
        return false;
    }

    int strip = (int)((offset + FLASHLIGHT_WIDTH / 2.0f) / FLASHLIGHT_STEP);

    float stripOffset = -FLASHLIGHT_WIDTH / 2.0f
        + strip * FLASHLIGHT_STEP
        + FLASHLIGHT_STEP / 2.0f;

    return distance < getFlashlightLength(
        guardIndex, stripOffset
    );
}

bool Level2::isWalkableTile(int row, int col) {
    if (row < 0 || row >= LEVEL_HEIGHT || col < 0 || col >= LEVEL_WIDTH) {
        return false;
    }

    return mLevelData[row * LEVEL_WIDTH + col] == 0;
}

void Level2::findGuardPath(int guardIndex, Vector2 target) {
    mGuardPaths[guardIndex].clear();
    mGuardPathIndex[guardIndex] = 0;

    Vector2 position = mGuards[guardIndex]->getPosition();

    int startRow = (int)(position.y / TILE_DIMENSION);
    int startCol = (int)(position.x / TILE_DIMENSION);

    int targetRow = (int)(target.y / TILE_DIMENSION);
    int targetCol = (int)(target.x / TILE_DIMENSION);

    if (!isWalkableTile(startRow, startCol) ||
        !isWalkableTile(targetRow, targetCol)) {
        return;
    }

    bool visited[LEVEL_HEIGHT][LEVEL_WIDTH] = {};

    int parentRow[LEVEL_HEIGHT][LEVEL_WIDTH] = {};
    int parentCol[LEVEL_HEIGHT][LEVEL_WIDTH] = {};

    int queueRow[LEVEL_WIDTH * LEVEL_HEIGHT];
    int queueCol[LEVEL_WIDTH * LEVEL_HEIGHT];

    int front = 0;
    int back = 0;

    queueRow[back] = startRow;
    queueCol[back] = startCol;
    back++;

    visited[startRow][startCol] = true;

    int rowDirections[4] = { -1, 1, 0, 0 };
    int colDirections[4] = { 0, 0, -1, 1 };

    bool found = false;

    while (front < back) {
        int row = queueRow[front];
        int col = queueCol[front];
        front++;

        if (row == targetRow && col == targetCol) {
            found = true;
            break;
        }

        for (int i = 0; i < 4; i++) {
            int nextRow = row + rowDirections[i];
            int nextCol = col + colDirections[i];

            if (isWalkableTile(nextRow, nextCol) &&
                !visited[nextRow][nextCol]) {

                visited[nextRow][nextCol] = true;

                parentRow[nextRow][nextCol] = row;
                parentCol[nextRow][nextCol] = col;

                queueRow[back] = nextRow;
                queueCol[back] = nextCol;
                back++;
            }
        }
    }

    if (!found) {
        return;
    }

    int row = targetRow;
    int col = targetCol;

    std::vector<Vector2> reversePath;

    while (row != startRow || col != startCol) {
        reversePath.push_back({
            col * TILE_DIMENSION + TILE_DIMENSION / 2.0f,
            row * TILE_DIMENSION + TILE_DIMENSION / 2.0f
        });

        int previousRow = parentRow[row][col];
        int previousCol = parentCol[row][col];

        row = previousRow;
        col = previousCol;
    }

    mGuardPaths[guardIndex].push_back({
        startCol * TILE_DIMENSION + TILE_DIMENSION / 2.0f,
        startRow * TILE_DIMENSION + TILE_DIMENSION / 2.0f
    });

    for (int i = (int)reversePath.size() - 1; i >= 0; i--) {
        mGuardPaths[guardIndex].push_back(reversePath[i]);
    }

    mGuardPaths[guardIndex].push_back(target);
}

bool Level2::canGuardMove(int guardIndex, Vector2 movement) {
    Vector2 position = mGuards[guardIndex]->getPosition();
    Vector2 collider = mGuards[guardIndex]->getColliderDimensions();

    position.x += movement.x * 5.0f;
    position.y += movement.y * 5.0f;

    float halfWidth = collider.x / 2.0f;
    float halfHeight = collider.y / 2.0f;

    Vector2 corners[4] = {
        { position.x - halfWidth, position.y - halfHeight },
        { position.x + halfWidth, position.y - halfHeight },
        { position.x - halfWidth, position.y + halfHeight },
        { position.x + halfWidth, position.y + halfHeight }
    };

    for (int i = 0; i < 4; i++) {
        float xOverlap = 0.0f;
        float yOverlap = 0.0f;

        if (mGameState.map->isSolidTileAt(
                corners[i], &xOverlap, &yOverlap)) {
            return false;
        }
    }

    return true;
}

void Level2::moveGuardTowards(int guardIndex, Vector2 target) {
    mGuards[guardIndex]->resetMovement();

    Vector2 targetDifference = {
        target.x - mGuards[guardIndex]->getPosition().x,
        target.y - mGuards[guardIndex]->getPosition().y
    };

    if (GetLength(targetDifference) <= WAYPOINT_DISTANCE) {
        return;
    }

    if (mGuardPathIndex[guardIndex] >= (int)mGuardPaths[guardIndex].size()) {
        findGuardPath(guardIndex, target);
        mGuardPathTimer[guardIndex] = PATH_UPDATE_INTERVAL;
    }

    if (mGuardPathIndex[guardIndex] >= (int)mGuardPaths[guardIndex].size()) {
        return;
    }

    Vector2 position = mGuards[guardIndex]->getPosition();
    Vector2 waypoint = mGuardPaths[guardIndex][mGuardPathIndex[guardIndex]];

    Vector2 difference = {
        waypoint.x - position.x,
        waypoint.y - position.y
    };

    if (GetLength(difference) <= WAYPOINT_DISTANCE) {
        mGuards[guardIndex]->setPosition(waypoint);
        mGuardPathIndex[guardIndex]++;

        if (mGuardPathTimer[guardIndex] <= 0.0f) {
            findGuardPath(guardIndex, target);
            mGuardPathTimer[guardIndex] = PATH_UPDATE_INTERVAL;
        }

        return;
    }

    if (difference.x > 1.0f) {
        mGuards[guardIndex]->moveRight();
    } else if (difference.x < -1.0f) {
        mGuards[guardIndex]->moveLeft();
    }

    if (difference.y > 1.0f) {
        mGuards[guardIndex]->moveDown();
    } else if (difference.y < -1.0f) {
        mGuards[guardIndex]->moveUp();
    }

    if (GetLength(mGuards[guardIndex]->getMovement()) > 0.0f) {
        mGuards[guardIndex]->normaliseMovement();
    }
}

bool Level2::isNearExit() {
    Vector2 position = mGameState.player->getPosition();

    return position.x >= 2140.0f &&
           position.x <= 2300.0f &&
           position.y >= 1400.0f &&
           position.y <= 1500.0f;
}

void Level2::exitMall() {
    if (isNearExit() && !mIsHiding && mLives > 0) {
        mGameState.nextSceneID = STORYLINE2;
    }
}

void Level2::initialisePlayer() {
    std::map<Direction, std::vector<int>> playerAnimationAtlas = {
        { DOWN,  { 0, 1, 2, 3, 4, 5 } },
        { LEFT,  { 6, 7, 8, 9, 10, 11 } },
        { RIGHT, { 12, 13, 14, 15, 16, 17 } },
        { UP,    { 18, 19, 20, 21, 22, 23 } },
        { HIDE,  { 24, 25, 26, 27, 28, 29 } },
        { IDLE_DIRECTION, { 30, 31, 32, 33, 34, 35 } }
    };

    mGameState.player = new Entity(
        { 440.0f, 600.0f },
        { 100.0f, 100.0f },
        "assets/player/shinchan.png",
        ATLAS,
        { 6, 6 },
        playerAnimationAtlas,
        PLAYER
    );

    mGameState.player->setSpeed(200.0f);
    mGameState.player->setFrameSpeed(8);
    mGameState.player->setDirection(DOWN);

    mGameState.player->setColliderDimensions({
        35.0f, 40.0f
    });

    mGameState.player->setAcceleration({
        0.0f, 0.0f
    });
}

void Level2::initialiseMap() {
    for (int row = 0; row < LEVEL_HEIGHT; row++) {
        for (int col = 0; col < LEVEL_WIDTH; col++) {

            // Outer walls
            if (row <= 1 || row >= LEVEL_HEIGHT - 2 || col <= 1 || col >= LEVEL_WIDTH - 2) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Top window display
            else if (row <= 5 && col >= 20 && col <= 39) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Beds and nightstands
            else if (row >= 5 && row <= 11 && col >= 2 && col <= 17) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Right nightstand
            else if (row == 8 && col == 18) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Bed section right wall
            else if (row <= 10 && col == 19) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Clothing section left wall
            else if (row <= 10 && col == 40) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Clothing racks and statue
            else if (row >= 5 && row <= 9 && col >= 41 && col <= 57) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Clothing display tables
            else if (row >= 10 && row <= 11 &&
                    ((col >= 46 && col <= 50) || (col >= 52 && col <= 56))) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Upper benches and plant
            else if (row >= 12 && row <= 14 &&
                    ((col >= 24 && col <= 27) ||
                    (col >= 29 && col <= 30) ||
                    (col >= 32 && col <= 35))) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Upper pillars
            else if (row >= 13 && row <= 16 &&
                    (col == 20 || col == 21 || col == 38 || col == 39)) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Toy section upper wall
            else if (row >= 17 && row <= 18 && col <= 18) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Toy section right wall
            else if (row >= 18 && row <= 21 && col >= 17 && col <= 18) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Toy displays
            else if (row >= 20 && row <= 25 && col >= 2 && col <= 16) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Electronics section upper wall
            else if (row >= 17 && row <= 18 && col >= 41) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Electronics section left wall
            else if (row >= 18 && row <= 20 && col >= 41 && col <= 42) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Electronics displays
            else if (row >= 20 && row <= 25 && col >= 43 && col <= 57) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Central statue display
            else if (row >= 17 && row <= 26 && col >= 25 && col <= 34) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Plants beside the central statue
            else if (row >= 22 && row <= 24 &&
                    ((col >= 22 && col <= 23) || (col >= 36 && col <= 37))) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Lower pillars
            else if (row >= 26 && row <= 29 &&
                    ((col >= 19 && col <= 20) || (col >= 39 && col <= 40))) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Plants along the left and right walls
            else if (((row >= 13 && row <= 16) || (row >= 27 && row <= 29)) &&
                    ((col >= 2 && col <= 3) || (col >= 56 && col <= 57))) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Food section upper wall
            else if (row >= 31 && row <= 32 && col <= 18) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Food section right wall
            else if (row >= 32 && row <= 34 && col >= 17 && col <= 18) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Food shelves and refrigerator
            else if (row >= 34 && row <= 37 && col >= 2 && col <= 16) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Souvenir section upper wall
            else if (row >= 31 && row <= 32 && col >= 21 && col <= 35) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Souvenir section side walls
            else if (row >= 32 && row <= 34 &&
                    ((col >= 21 && col <= 22) || (col >= 34 && col <= 35))) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Souvenir shelves
            else if (row >= 34 && row <= 37 && col >= 22 && col <= 33) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Home and decor upper wall
            else if (row >= 31 && row <= 32 && col >= 38 && col <= 52) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Home and decor left wall
            else if (row >= 32 && row <= 34 && col >= 38 && col <= 39) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Wall beside exit corridor
            else if (row >= 32 && col >= 51 && col <= 52) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Furniture displays
            else if (row >= 34 && row <= 37 && col >= 39 && col <= 50) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Bottom benches
            else if (row >= 40 && row <= 42 &&
                    ((col >= 21 && col <= 24) || (col >= 31 && col <= 34))) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Bottom plants
            else if (row >= 39 && row <= 42 &&
                    ((col >= 2 && col <= 3) ||
                    (col >= 17 && col <= 18) ||
                    (col >= 27 && col <= 28) ||
                    (col >= 37 && col <= 38))) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            }

            // Exit doors
            else if (row >= 38 && col >= 53 && col <= 57) {
                mLevelData[row * LEVEL_WIDTH + col] = 1;
            } else {
                mLevelData[row * LEVEL_WIDTH + col] = 0;
            }
        }
    }

    mGameState.map = new Map(
        LEVEL_WIDTH,
        LEVEL_HEIGHT,
        mLevelData,
        "assets/level2/collision_tile.png",
        TILE_DIMENSION,
        1,
        1,
        { 1200.0f, 900.0f }
    );
}

void Level2::initialiseGuards() {
    std::map<Direction, std::vector<int>> guardAnimationAtlas = {
        { DOWN,  { 0, 1, 2, 3, 4, 5 } },
        { LEFT,  { 6, 7, 8, 9, 10, 11 } },
        { RIGHT, { 12, 13, 14, 15, 16, 17 } },
        { UP,    { 18, 19, 20, 21, 22, 23 } }
    };

    Vector2 guardPositions[GUARD_COUNT] = {
        { 1200.0f, 400.0f },
        { 1720.0f, 560.0f },
        { 860.0f, 720.0f },
        { 1540.0f, 720.0f },
        { 300.0f, 1220.0f },
        { 2220.0f, 1220.0f },
        { 300.0f, 1540.0 }
    };

    float guardMin[GUARD_COUNT] = {
        880.0f,
        1700.0f,
        720.0f,
        720.0f,
        140.0f,
        1120.0f,
        140.0f
    };

    float guardMax[GUARD_COUNT] = {
        1500.0f,
        2280.0f,
        1080.0f,
        1080.0f,
        2080.0f,
        1480.0f,
        1940.0f
    };

    for (int i = 0; i < GUARD_COUNT; i++) {
        mGuards[i] = new Entity(
            guardPositions[i],
            { 160.0f, 160.0f },
            "assets/level2/guard.png",
            ATLAS,
            { 6, 4 },
            guardAnimationAtlas,
            NPC
        );

        mGuards[i]->setAIType(PATROLLER);
        mGuards[i]->setSpeed(100);
        mGuards[i]->setFrameSpeed(8);
        mGuards[i]->setColliderDimensions({ 35.0f, 35.0f });
        mGuards[i]->setAcceleration({ 0.0f, 0.0f });

        mGuardMin[i] = guardMin[i];
        mGuardMax[i] = guardMax[i];
        mGuardMovingForward[i] = true;

        if (mGuardHorizontal[i]) {
            mGuards[i]->setDirection(RIGHT);
        } else {
            mGuards[i]->setDirection(DOWN);
        }

        mGuardOriginalPositions[i] = guardPositions[i];
        mGuardReturning[i] = false;

        mGuardPaths[i].clear();
        mGuardPathIndex[i] = 0;
        mGuardPathTimer[i] = 0.0f;
    }
}

void Level2::updateTimers(float deltaTime) {
    if (mDamageCooldown > 0.0f) {
        mDamageCooldown -= deltaTime;

        if (mDamageCooldown < 0.0f) {
            mDamageCooldown = 0.0f;
        }
    }

    if (mDamageFlashTime > 0.0f) {
        mDamageFlashTime -= deltaTime;

        if (mDamageFlashTime < 0.0f) {
            mDamageFlashTime = 0.0f;
        }
    }

    if (mIsHiding) {
        mHidingTime += deltaTime;

        if (mHidingTime > HIDING_DURATION) {
            mHidingTime = HIDING_DURATION;
        }

        mGameState.player->resetMovement();
    }

    if (mHidingCooldown > 0.0f) {
        mHidingCooldown -= deltaTime;

        if (mHidingCooldown < 0.0f) {
            mHidingCooldown = 0.0f;
        }
    }
}

void Level2::updateGuards(float deltaTime) {
    for (int i = 0; i < GUARD_COUNT; i++) {
        mGuards[i]->resetMovement();

        if (mGuardPathTimer[i] > 0.0f) {
            mGuardPathTimer[i] -= deltaTime;
        }

        if (mGuardsAlerted) {
            mGuards[i]->setSpeed(GUARD_CHASE_SPEED);
            mGuards[i]->setFrameSpeed(8);

            if (!isSafelyHiding()) {
                moveGuardTowards(
                    i, mGameState.player->getPosition()
                );
            } else {
                Vector2 target = mGuards[i]->getPosition();
                Direction direction = mGuards[i]->getDirection();

                if (direction == RIGHT) {
                    target.x += 100.0f;
                } else if (direction == LEFT) {
                    target.x -= 100.0f;
                } else if (direction == UP) {
                    target.y -= 100.0f;
                } else if (direction == DOWN) {
                    target.y += 100.0f;
                }

                moveGuardTowards(i, target);
            }
        } else if (mGuardReturning[i]) {
            mGuards[i]->setSpeed(GUARD_PATROL_SPEED);
            mGuards[i]->setFrameSpeed(8);

            Vector2 position = mGuards[i]->getPosition();

            Vector2 difference = {
                mGuardOriginalPositions[i].x - position.x,
                mGuardOriginalPositions[i].y - position.y
            };

            if (GetLength(difference) <= RETURN_DISTANCE) {
                mGuards[i]->setPosition(
                    mGuardOriginalPositions[i]
                );

                mGuardReturning[i] = false;
                mGuardMovingForward[i] = true;
            } else {
                moveGuardTowards(
                    i, mGuardOriginalPositions[i]
                );
            }
        } else {
            mGuards[i]->setSpeed(GUARD_PATROL_SPEED);
            mGuards[i]->setFrameSpeed(8);

            if (mGuardHorizontal[i]) {
                float guardX = mGuards[i]->getPosition().x;

                if (mGuardMovingForward[i]) {
                    if (guardX >= mGuardMax[i] ||
                        !canGuardMove(i, { 1.0f, 0.0f })) {
                        mGuardMovingForward[i] = false;
                    }
                } else {
                    if (guardX <= mGuardMin[i] ||
                        !canGuardMove(i, { -1.0f, 0.0f })) {
                        mGuardMovingForward[i] = true;
                    }
                }

                if (mGuardMovingForward[i]) {
                    mGuards[i]->moveRight();
                } else {
                    mGuards[i]->moveLeft();
                }
            } else {
                float guardY = mGuards[i]->getPosition().y;

                if (mGuardMovingForward[i]) {
                    if (guardY >= mGuardMax[i] ||
                        !canGuardMove(i, { 0.0f, 1.0f })) {
                        mGuardMovingForward[i] = false;
                    }
                } else {
                    if (guardY <= mGuardMin[i] ||
                        !canGuardMove(i, { 0.0f, -1.0f })) {
                        mGuardMovingForward[i] = true;
                    }
                }

                if (mGuardMovingForward[i]) {
                    mGuards[i]->moveDown();
                } else {
                    mGuards[i]->moveUp();
                }
            }
        }

        mGuards[i]->update(
            deltaTime,
            nullptr,
            mGameState.map,
            nullptr,
            0
        );
    }
}

void Level2::updateAlert(float deltaTime) {
    if (mGuardsAlerted) {
        UpdateMusicStream(mSirenMusic);

        mAlertTime -= deltaTime;

        if (mAlertTime <= 0.0f) {
            mAlertTime = 0.0f;
            mGuardsAlerted = false;

            StopMusicStream(mSirenMusic);

            for (int i = 0; i < GUARD_COUNT; i++) {
                mGuardReturning[i] = true;

                mGuardPaths[i].clear();
                mGuardPathIndex[i] = 0;
                mGuardPathTimer[i] = 0.0f;
            }
        }
    } else if (!isSafelyHiding()) {
        for (int i = 0; i < GUARD_COUNT; i++) {
            if (isPlayerInFlashlight(i)) {
                mGuardsAlerted = true;
                mAlertTime = ALERT_DURATION;

                PlayMusicStream(mSirenMusic);

                for (int j = 0; j < GUARD_COUNT; j++) {
                    mGuardReturning[j] = false;

                    mGuardPaths[j].clear();
                    mGuardPathIndex[j] = 0;
                    mGuardPathTimer[j] = 0.0f;
                }

                break;
            }
        }
    }
}

void Level2::checkGuardCollisions() {
    if (mDamageCooldown <= 0.0f && !isSafelyHiding()) {
        for (int i = 0; i < GUARD_COUNT; i++) {
            if (mGameState.player->isColliding(mGuards[i])) {
                mLives--;

                mDamageCooldown = DAMAGE_COOLDOWN;
                mDamageFlashTime = DAMAGE_FLASH_DURATION;

                PlaySound(mHurtSound);

                break;
            }
        }
    }
}

void Level2::update(float deltaTime) {
    UpdateMusicStream(mGameState.bgm);

    updateTimers(deltaTime);

    mGameState.player->update(
        deltaTime,
        nullptr,
        mGameState.map,
        nullptr,
        0
    );

    updateGuards(deltaTime);
    updateAlert(deltaTime);

    checkGuardCollisions();

    if (mLives <= 0) {
        mGameState.nextSceneID = LOSE;
    }
}

void Level2::render() {
    ClearBackground(ColorFromHex(mBGColourHexCode));

    DrawTexturePro(
        mBackgroundTexture,
        {
            0.0f,
            0.0f,
            (float)mBackgroundTexture.width,
            (float)mBackgroundTexture.height
        },
        {
            0.0f,
            0.0f,
            2400.0f,
            1800.0f
        },
        { 0.0f, 0.0f },
        0.0f,
        WHITE
    );

    renderFlashlights();

    for (int i = 0; i < GUARD_COUNT; i++) {
        mGuards[i]->render();
    }

    mGameState.player->render();

    // Debugging
    //mGameState.map->render();
    //mGameState.player->displayCollider();

    for (int i = 0; i < GUARD_COUNT; i++) {
        //mGuards[i]->displayCollider();
    }

    if (isNearExit() && !mIsHiding) {
        Vector2 playerPosition = mGameState.player->getPosition();

        const char *text = "[SPACE] Exit Mall";
        int textWidth = MeasureText(text, 18);

        DrawRectangle(
            playerPosition.x - textWidth / 2 - 10,
            playerPosition.y - 70,
            textWidth + 20,
            28,
            DARKGRAY
        );

        DrawText(
            text,
            playerPosition.x - textWidth / 2,
            playerPosition.y - 65,
            18,
            WHITE
        );
    }
}

void Level2::renderHidingBar() {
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

    if (mGuardsAlerted) {
        DrawRectangle(280, 10, 240, 35, DARKGRAY);
        DrawRectangleLines(280, 10, 240, 35, WHITE);

        DrawText(
            TextFormat("ALERT: %.1fs", mAlertTime),
            295, 18, 20, RED
        );
    }

    float barX = 580.0f;
    float barY = 40.0f;
    float barWidth = 200.0f;
    float barHeight = 15.0f;

    float progress = 1.0f;
    Color barColour = GREEN;

    float boxHeight = 55.0f;

    if (mIsHiding && mHidingTime >= HIDING_DURATION) {
        boxHeight = 80.0f;
    }

    DrawRectangle(570, 10, 220, boxHeight, DARKGRAY);
    DrawRectangleLines(570, 10, 220, boxHeight, WHITE);

    if (mIsHiding) {
        float remainingTime = HIDING_DURATION - mHidingTime;

        progress = remainingTime / HIDING_DURATION;

        if (mHidingTime < HIDING_DURATION) {
            DrawText(
                TextFormat("Hiding: %.1fs", remainingTime),
                580, 17, 18, WHITE
            );

            barColour = GREEN;
        } else {
            DrawText("Protection expired!", 580, 17, 18, RED);
            DrawText("[SPACE] Unhide", 580, 65, 16, WHITE);

            barColour = RED;
        }
    } else if (mHidingCooldown > 0.0f) {
        progress = mHidingCooldown / HIDING_COOLDOWN;

        DrawText(
            TextFormat("Cooldown: %.1fs", mHidingCooldown),
            580, 17, 18, WHITE
        );

        barColour = ORANGE;
    } else {
        DrawText("[SPACE] Hide", 580, 17, 18, WHITE);

        progress = 1.0f;
        barColour = GREEN;
    }

    DrawRectangle(
        barX,
        barY,
        barWidth,
        barHeight,
        DARKGRAY
    );

    DrawRectangle(
        barX,
        barY,
        barWidth * progress,
        barHeight,
        barColour
    );

    DrawRectangleLines(
        barX,
        barY,
        barWidth,
        barHeight,
        WHITE
    );
}

void Level2::renderObjectiveHUD() {
    const char *objective = "Find the exit. Press SPACE to hide safely for 3 seconds.";

    DrawRectangle(10, 385, 530, 55, DARKGRAY);
    DrawText("CURRENT OBJECTIVE", 20, 393, 16, YELLOW);
    DrawText(objective, 20, 416, 18, WHITE);
}

void Level2::shutdown() {
    delete mGameState.player;
    mGameState.player = nullptr;

    delete mGameState.map;
    mGameState.map = nullptr;

    for (int i = 0; i < GUARD_COUNT; i++) {
        delete mGuards[i];
        mGuards[i] = nullptr;
    }

    if (mBackgroundTexture.id != 0) {
        UnloadTexture(mBackgroundTexture);
        UnloadTexture(mHeartsTexture);

        mBackgroundTexture = {};
        mHeartsTexture = {};

        UnloadSound(mHurtSound);
        UnloadSound(mBucketSound);

        mHurtSound = {};
        mBucketSound = {};

        StopMusicStream(mGameState.bgm);
        UnloadMusicStream(mGameState.bgm);
        mGameState.bgm = {};

        StopMusicStream(mSirenMusic);
        UnloadMusicStream(mSirenMusic);
        mSirenMusic = {};
    }
}
