#ifndef LEVEL3_H
#define LEVEL3_H

#include "Scene.h"

class Level3 : public Scene {
private:
    Texture2D mBackgroundTexture = {};
    Texture2D mBusTextures[3] = {};
    Texture2D mExplosionTexture = {};
    Texture2D mHeartsTexture = {};
    Sound mHurtSound = {};
    Sound mExplosionSound = {};
    Music mDrivingMusic = {};

    static constexpr float ROAD_WIDTH = 800.0f;
    static constexpr float ROAD_HEIGHT = 450.0f;
    float mRoadOffset = 0.0f;
    float mRoadSpeed = 200.0f;
    float mMaxRoadSpeed = 600.0f;
    float mSpeedIncrease = 10.0f;

    int mLives = 3;
    static constexpr float DAMAGE_FLASH_DURATION = 0.3f;
    float mDamageFlashTime = 0.0f;

    float mElapsedTime = 0.0f;
    float mLevelDuration = 60.0f;

    static constexpr int CAR_COUNT = 8;
    Entity *mCars[CAR_COUNT] = {};
    float mCarSpeed = 150.0f;
    float mMaxCarSpeed = 550.0f;

    bool mCarMovingLeft[CAR_COUNT] = {};
    float mSwerveSpeed = 150.0f;

    float mPursuitSpeed = 350.0f;
    float mPursuitHorizontalSpeed = 200.0f;
    int mPursuitStage = 0;
    bool mPursuitFromLeft = true;

    float mBorderCarTimers[2] = {};
    int mBorderCarSpawns[2] = {};

    static constexpr int EXPLOSION_FRAMES = 8;
    static constexpr float EXPLOSION_DURATION = 0.4f;
    Vector2 mExplosionPositions[CAR_COUNT] = {};
    float mExplosionTimes[CAR_COUNT] = {};
    bool mExplosionActive[CAR_COUNT] = {};

    void updateEffects(float deltaTime);
    void updateRoad(float deltaTime);
    void updatePlayer(float deltaTime);
    void updateCars(float deltaTime);
    void checkCarCollisions();
    Vector2 respawnPursuitCar();

public:
    Level3(Vector2 origin, const char *bgHexCode);
    ~Level3();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
    void renderHearts();
    void renderProgressBar();

    float getDamageIntensity() const {
        return mDamageFlashTime / DAMAGE_FLASH_DURATION * 0.25f;
    }
};

#endif // LEVEL3_H
