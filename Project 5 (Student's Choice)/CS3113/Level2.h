#ifndef LEVEL2_H
#define LEVEL2_H

#include "Scene.h"
#include <vector>

class Level2 : public Scene {
private:
    static constexpr int LEVEL_WIDTH = 60;
    static constexpr int LEVEL_HEIGHT = 45;
    static constexpr float TILE_DIMENSION = 40.0f;
    unsigned int mLevelData[LEVEL_WIDTH * LEVEL_HEIGHT] = {};

    Texture2D mBackgroundTexture = {};
    Texture2D mHeartsTexture = {};
    Sound mHurtSound = {};
    Sound mBucketSound = {};
    Music mSirenMusic = {};

    static constexpr float DAMAGE_COOLDOWN = 2.0f;
    static constexpr float DAMAGE_FLASH_DURATION = 0.3f;
    int mLives = 3;
    float mDamageCooldown = 0.0f;
    float mDamageFlashTime = 0.0f;

    static constexpr float HIDING_DURATION = 3.0f;
    static constexpr float HIDING_COOLDOWN = 2.0f;
    bool mIsHiding = false;
    Direction mDirectionBeforeHiding = DOWN;
    float mHidingTime = 0.0f;
    float mHidingCooldown = 0.0f;

    static constexpr int GUARD_COUNT = 7;
    static constexpr int GUARD_PATROL_SPEED = 90;
    static constexpr int GUARD_CHASE_SPEED = 120;
    static constexpr float RETURN_DISTANCE = 5.0f;
    Entity *mGuards[GUARD_COUNT] = {};
    bool mGuardMovingForward[GUARD_COUNT] = {
        true, true, true, true, true, true, true
    };
    bool mGuardHorizontal[GUARD_COUNT] = {
        true, true, false, false, true, false, true
    };
    float mGuardMin[GUARD_COUNT] = {};
    float mGuardMax[GUARD_COUNT] = {};
    Vector2 mGuardOriginalPositions[GUARD_COUNT] = {};
    bool mGuardReturning[GUARD_COUNT] = {};

    static constexpr float FLASHLIGHT_RANGE = 200.0f;
    static constexpr float FLASHLIGHT_WIDTH = 120.0f;
    static constexpr float FLASHLIGHT_STEP = 5.0f;
    static constexpr float ALERT_DURATION = 7.0f;
    bool mGuardsAlerted = false;
    float mAlertTime = 0.0f;

    static constexpr float PATH_UPDATE_INTERVAL = 1.0f;
    static constexpr float WAYPOINT_DISTANCE = 3.0f;
    std::vector<Vector2> mGuardPaths[GUARD_COUNT];
    int mGuardPathIndex[GUARD_COUNT] = {};
    float mGuardPathTimer[GUARD_COUNT] = {};

    void initialisePlayer();
    void initialiseMap();
    void initialiseGuards();

    void updateTimers(float deltaTime);
    void updateGuards(float deltaTime);
    void updateAlert(float deltaTime);
    void checkGuardCollisions();

    Vector2 getFlashlightPosition(int guardIndex);
    float getFlashlightLength(int guardIndex, float offset);
    bool isPlayerInFlashlight(int guardIndex);
    void renderFlashlights();

    bool canGuardMove(int guardIndex, Vector2 movement);
    bool isWalkableTile(int row, int col);
    void findGuardPath(int guardIndex, Vector2 target);
    void moveGuardTowards(int guardIndex, Vector2 target);

public:
    Level2(Vector2 origin, const char *bgHexCode);
    ~Level2();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
    void toggleHiding();
    bool isNearExit();
    void exitMall();
    void renderHidingBar();
    void renderObjectiveHUD();

    bool isHiding() const {
        return mIsHiding;
    }

    bool isSafelyHiding() const {
        return mIsHiding && mHidingTime < HIDING_DURATION;
    }

    float getHidingTime() const {
        return mHidingTime;
    }

    float getHidingCooldown() const {
        return mHidingCooldown;
    }

    int getLives() const {
        return mLives;
    }
    
    float getDamageIntensity() const {
        return (mDamageFlashTime / DAMAGE_FLASH_DURATION) * 0.25f;
    }
};

#endif // LEVEL2_H
