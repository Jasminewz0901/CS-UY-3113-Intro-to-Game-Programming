#include "CS3113/Menu.h"
#include "CS3113/Instructions.h"
#include "CS3113/Intro.h"
#include "CS3113/Level1.h"
#include "CS3113/Level2.h"
#include "CS3113/Level3.h"
#include "CS3113/Lose.h"
#include "CS3113/Storyline1.h"
#include "CS3113/Storyline2.h"
#include "CS3113/Ending.h"
#include "CS3113/ShaderProgram.h"

/**
* Author: Jasmine Zhang
* Assignment: Crayon Shin-chan: Adult Empire Clash
* Date due: 12/14/2026, 2:00PM
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

// Global Constants
constexpr int SCREEN_WIDTH  = 800,
              SCREEN_HEIGHT = 450,
              FPS           = 120;

constexpr Vector2 ORIGIN = {
    SCREEN_WIDTH / 2, 
    SCREEN_HEIGHT / 2
};

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

// Global Variables
AppStatus gAppStatus       = RUNNING;
float     gPreviousTicks   = 0.0f,
          gTimeAccumulator = 0.0f;

bool gInstructionsPaused = false;

Scene *gCurrentScene = nullptr;
std::map<SceneID, Scene *> gLevels = {};

Music gMenuMusic = {};
Camera2D gCamera = {};

ShaderProgram gDamageShader;

// Function Declarations
bool isGameplayScene();
void updateCamera();
void clampCamera(float maxX);
void renderGameplay();
void switchToScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void shutdown();

void switchToScene(Scene *scene) {
    bool wasMenu = gCurrentScene == gLevels[MENU] || gCurrentScene == gLevels[INSTRUCTIONS];

    bool goingToMenu = scene == gLevels[MENU] || scene == gLevels[INSTRUCTIONS];

    if (gCurrentScene != nullptr) {
        gCurrentScene->shutdown();
    }

    if (wasMenu && !goingToMenu) {
        StopMusicStream(gMenuMusic);
    }

    gCurrentScene = scene;
    gCurrentScene->initialise();

    if (goingToMenu && !wasMenu) {
        PlayMusicStream(gMenuMusic);
    }

    if (gCurrentScene->getState().player != nullptr) {
        gCamera.target = gCurrentScene->getState().player->getPosition();
    } else {
        gCamera.target = ORIGIN;
    }

    gCamera.zoom = 1.0f;
}

void initialise() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Crayon Shin-chan: Adult Empire Clash");

    gDamageShader.load(
        "CS3113/shaders/vertex.glsl",
        "CS3113/shaders/damage.glsl"
    );

    InitAudioDevice();

    gMenuMusic = LoadMusicStream("assets/menu/menu_bgm.mp3");
    SetMusicVolume(gMenuMusic, 0.50f);

    gLevels[MENU] = new Menu(ORIGIN, "#000000");
    gLevels[INSTRUCTIONS] = new Instructions(ORIGIN, "#000000");
    gLevels[INTRO] = new Intro(ORIGIN, "#000000");
    gLevels[LEVEL1] = new Level1(ORIGIN, "#000000");
    gLevels[STORYLINE1] = new Storyline1(ORIGIN, "#000000");
    gLevels[LEVEL2] = new Level2(ORIGIN, "#000000");
    gLevels[STORYLINE2] = new Storyline2(ORIGIN, "#000000");
    gLevels[LEVEL3] = new Level3(ORIGIN, "#000000");
    gLevels[ENDING] = new Ending(ORIGIN, "#000000");
    gLevels[LOSE] = new Lose(ORIGIN, "#000000");

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    switchToScene(gLevels[MENU]);

    SetTargetFPS(FPS);
}

void processInput() {
    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) {
        gAppStatus = TERMINATED;
        return;
    }

    // Menu screen controls
    if (gCurrentScene == gLevels.at(MENU)) {
        if (IsKeyPressed(KEY_ENTER)) {
            switchToScene(gLevels.at(INSTRUCTIONS));
            gTimeAccumulator = 0.0f;
        }

        return;
    }

    // Instructions screen controls
    if (gCurrentScene == gLevels.at(INSTRUCTIONS)) {
        if (IsKeyPressed(KEY_ENTER)) {
            switchToScene(gLevels.at(INTRO));
            gTimeAccumulator = 0.0f;
        }

        return;
    }

    // Intro screen controls
    if (gCurrentScene == gLevels.at(INTRO)) {
        Intro *intro = static_cast<Intro *>(gCurrentScene);

        if (IsKeyPressed(KEY_ENTER)) {
            intro->advanceNarration();
        }

        return;
    }

    // Storyline 1 controls
    if (gCurrentScene == gLevels.at(STORYLINE1)) {
        Storyline1 *storyline1 = static_cast<Storyline1 *>(gCurrentScene);

        if (IsKeyPressed(KEY_ENTER)) {
            storyline1->advanceNarration();
        }

        return;
    }

    // Storyline 2 controls
    if (gCurrentScene == gLevels.at(STORYLINE2)) {
        Storyline2 *storyline2 = static_cast<Storyline2 *>(gCurrentScene);

        if (IsKeyPressed(KEY_ENTER)) {
            storyline2->advanceNarration();
        }

        return;
    }

    // Ending screen controls
    if (gCurrentScene == gLevels.at(ENDING)) {
        Ending *ending = static_cast<Ending *>(gCurrentScene);

        if (ending->isEndingFinished()) {
            if (IsKeyPressed(KEY_H)) {
                ending->returnToMenu();
            }
        } else if (IsKeyPressed(KEY_ENTER)) {
            ending->advanceNarration();
        }

        return;
    }

    // Lose screen controls
    if (gCurrentScene == gLevels.at(LOSE)) {
        Lose *lose = static_cast<Lose *>(gCurrentScene);

        if (IsKeyPressed(KEY_R)) {
            switchToScene(gLevels.at(lose->getRestartLevel()));
            gTimeAccumulator = 0.0f;
        } else if (IsKeyPressed(KEY_H)) {
            switchToScene(gLevels.at(MENU));
            gTimeAccumulator = 0.0f;
        }

        return;
    }

    // Restart current level
    if (IsKeyPressed(KEY_R) &&
        isGameplayScene()) {

        if (gInstructionsPaused) {
            gLevels.at(INSTRUCTIONS)->shutdown();
            gInstructionsPaused = false;
        }

        switchToScene(gCurrentScene);
        gTimeAccumulator = 0.0f;
        return;
    }

    // Return from instructions
    if (gInstructionsPaused) {
        if (IsKeyPressed(KEY_ENTER)) {
            gLevels.at(INSTRUCTIONS)->shutdown();
            gInstructionsPaused = false;
        }

        return;
    }

    // View instructions
    if (IsKeyPressed(KEY_H) &&
        isGameplayScene()) {

        gLevels.at(INSTRUCTIONS)->initialise();
        gInstructionsPaused = true;
        return;
    }

    // Level 1 building interactions
    if (gCurrentScene == gLevels.at(LEVEL1)) {
        Level1 *level1 = static_cast<Level1 *>(gCurrentScene);

        if (IsKeyPressed(KEY_SPACE)) {
            level1->updateInteractions(true);
        }
    }

    // Level 2 hiding
    if (gCurrentScene == gLevels.at(LEVEL2)) {
        Level2 *level2 = static_cast<Level2 *>(gCurrentScene);

        if (IsKeyPressed(KEY_SPACE)) {
            if (level2->isNearExit() && !level2->isHiding()) {
                level2->exitMall();
                return;
            } else {
                level2->toggleHiding();
            }
        }

        if (level2->isHiding()) {
            gCurrentScene->getState().player->resetMovement();
            return;
        }
    }

    // Player movement for Level 3
    if (gCurrentScene == gLevels.at(LEVEL3)) {
        Entity *player = gCurrentScene->getState().player;

        player->resetMovement();

        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
            player->moveLeft();
        } else if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
            player->moveRight();
        }
    }

    // Player movement for Level 1 and Level 2
    if (gCurrentScene == gLevels.at(LEVEL1) ||
        gCurrentScene == gLevels.at(LEVEL2)) {

        Entity *player = gCurrentScene->getState().player;

        if (player != nullptr) {
            player->resetMovement();

            if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
                player->moveUp();
            }

            if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
                player->moveDown();
            }

            if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
                player->moveLeft();
            }

            if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
                player->moveRight();
            }

            if (GetLength(player->getMovement()) > 0.0f) {
                player->normaliseMovement();
            }
        }
    }
}

void update() {
    if (gCurrentScene == gLevels[MENU] || gCurrentScene == gLevels[INSTRUCTIONS]) {
        UpdateMusicStream(gMenuMusic);
    }

    float ticks = static_cast<float>(GetTime());
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks = ticks;

    if (gInstructionsPaused) {
        UpdateMusicStream(gCurrentScene->getState().bgm);

        gTimeAccumulator = 0.0f;
        return;
    }

    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP) {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP) {
        gCurrentScene->update(FIXED_TIMESTEP);
        deltaTime -= FIXED_TIMESTEP;

        updateCamera();

        if (gCurrentScene->getState().nextSceneID != NO_SCENE) {
            break;
        }
    }

    gTimeAccumulator = deltaTime;
}

bool isGameplayScene() {
    return gCurrentScene == gLevels.at(LEVEL1) ||
           gCurrentScene == gLevels.at(LEVEL2) ||
           gCurrentScene == gLevels.at(LEVEL3);
}

void clampCamera(float maxX) {
    if (gCamera.target.x < 400.0f) gCamera.target.x = 400.0f;
    if (gCamera.target.x > maxX) gCamera.target.x = maxX;
    if (gCamera.target.y < 225.0f) gCamera.target.y = 225.0f;
    if (gCamera.target.y > 1575.0f) gCamera.target.y = 1575.0f;
}

void updateCamera() {
    if (gCurrentScene->getState().player != nullptr &&
        gCurrentScene != gLevels.at(LEVEL3)) {
        Vector2 cameraPosition = gCurrentScene->getState().player->getPosition();
        panCamera(&gCamera, &cameraPosition);

        if (gCurrentScene == gLevels.at(LEVEL1)) {
            Level1 *level1 = static_cast<Level1 *>(gCurrentScene);
            if (level1->getCurrentArea() == TOWN) {
                clampCamera(2800.0f);
            }
        }
    }

    if (gCurrentScene == gLevels.at(LEVEL2)) {
        clampCamera(2000.0f);
    }
}

void renderGameplay() {
    float intensity = 0.0f;
    bool useCamera = gCurrentScene != gLevels.at(LEVEL3) &&
                     gCurrentScene->getState().player != nullptr;

    if (gCurrentScene == gLevels.at(LEVEL1)) {
        intensity = static_cast<Level1 *>(gCurrentScene)->getDamageIntensity();
    } else if (gCurrentScene == gLevels.at(LEVEL2)) {
        intensity = static_cast<Level2 *>(gCurrentScene)->getDamageIntensity();
    } else if (gCurrentScene == gLevels.at(LEVEL3)) {
        intensity = static_cast<Level3 *>(gCurrentScene)->getDamageIntensity();
    }

    if (useCamera) BeginMode2D(gCamera);

    if (intensity > 0.0f) {
        gDamageShader.begin();
        gDamageShader.setFloat("damageIntensity", intensity);
    }

    gCurrentScene->render();

    if (intensity > 0.0f) gDamageShader.end();
    if (useCamera) EndMode2D();

    if (gCurrentScene == gLevels.at(LEVEL1)) {
        Level1 *level1 = static_cast<Level1 *>(gCurrentScene);
        level1->renderFoodHUD();
        level1->renderObjectiveHUD();
    } else if (gCurrentScene == gLevels.at(LEVEL2)) {
        Level2 *level2 = static_cast<Level2 *>(gCurrentScene);
        level2->renderHidingBar();
        level2->renderObjectiveHUD();
    } else if (gCurrentScene == gLevels.at(LEVEL3)) {
        Level3 *level3 = static_cast<Level3 *>(gCurrentScene);
        level3->renderHearts();
        level3->renderProgressBar();
    }
}

void render() {
    BeginDrawing();

    if (gInstructionsPaused) {
        gLevels.at(INSTRUCTIONS)->render();
    } else if (isGameplayScene() || gCurrentScene->getState().player != nullptr) {
        renderGameplay();
    } else {
        gCurrentScene->render();
    }

    EndDrawing();
}

void shutdown() {
    for (std::pair<const SceneID, Scene *> &entry : gLevels) {
        delete entry.second;
    }

    gLevels.clear();
    gDamageShader.unload();

    UnloadMusicStream(gMenuMusic);
    CloseAudioDevice();
    CloseWindow();
}

int main(void) {
    initialise();

    while (gAppStatus == RUNNING) {
        processInput();
        update();

        if (gCurrentScene->getState().nextSceneID == MENU) {
            switchToScene(gLevels.at(MENU));
        } else if (gCurrentScene->getState().nextSceneID == INSTRUCTIONS) {
            switchToScene(gLevels.at(INSTRUCTIONS));
        } else if (gCurrentScene->getState().nextSceneID == INTRO) {
            switchToScene(gLevels.at(INTRO));
        } else if (gCurrentScene->getState().nextSceneID == LEVEL1) {
            switchToScene(gLevels.at(LEVEL1));
        } else if (gCurrentScene->getState().nextSceneID == STORYLINE1) {
            switchToScene(gLevels.at(STORYLINE1));
        } else if (gCurrentScene->getState().nextSceneID == LEVEL2) {
            switchToScene(gLevels.at(LEVEL2));
        } else if (gCurrentScene->getState().nextSceneID == STORYLINE2) {
            switchToScene(gLevels.at(STORYLINE2));
        } else if (gCurrentScene->getState().nextSceneID == LEVEL3) {
            switchToScene(gLevels.at(LEVEL3));
        } else if (gCurrentScene->getState().nextSceneID == ENDING) {
            switchToScene(gLevels.at(ENDING));
        } else if (gCurrentScene->getState().nextSceneID == LOSE) {

            Lose *lose = static_cast<Lose *>(gLevels.at(LOSE));

            if (gCurrentScene == gLevels[LEVEL1]) {
                lose->setRestartLevel(LEVEL1);
            } else if (gCurrentScene == gLevels[LEVEL2]) {
                lose->setRestartLevel(LEVEL2);
            } else if (gCurrentScene == gLevels[LEVEL3]) {
                lose->setRestartLevel(LEVEL3);
            }

            switchToScene(gLevels.at(LOSE));
        }

        render();
    }

    shutdown();
    return 0;
}
