#include <SDL3/SDL.h>
#include <string>
#include <SDL3/SDL_main.h>
#include <cassert>

#include "InputHandler.h"
#include "SoundMixer.h"
#include "FileSave.h"
#include "Menu.h"
#include "GameScreen.h"
#include "PauseScreen.h"

/*
This is the main class that handles the overall game application. 
Creates the window, renderer, and the game loop.
Credit goes to Mike Shah for his SDL3 tutorial. 
*/
class GameApplication {
private:
    SDL_Window* window;
    SDL_Renderer* mRenderer;

    const int WIDTH = 256;
    const int HEIGHT = 224;

    bool mFullScreen = true;
    bool running = true;

    Player player;

    InputHandler inputs;
    SoundMixer mixer;

    int pointsCounter = 0;  // Counts the number of points earned per round.
    std::vector<int> highScores{ 0, 0, 0, 0, 0 };

    // For invincibility frames
    bool invincibilityFrames = false;    // When a player gets hit, temporary invincibility frames.
    const Uint32 INV_FRAMES_DURATION = 1000;    // One second. 
    Uint64 invulnerabilityTimer = 0;

    GameScreen game;
    Menu gameMenu;
    PauseScreen pauseScreen;

public:
    /**
    This constructor sets the title, renderer, and window proportions. 

    @author Shane T. Vest
    @date   12/16/2026
    @param  title   The title of the game. 
    */
    GameApplication(const char* title) {
        SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
        window = SDL_CreateWindow(title, WIDTH * 3, HEIGHT * 3, 0);
        SDL_SetWindowResizable(window, true);
        //SDL_SetWindowFullscreen(window, true);

        mRenderer = SDL_CreateRenderer(window, "opengl");
        if (mRenderer == nullptr) {
            assert(0 && "Not able to create the renderer.");
        }
        else {
            SDL_SetRenderLogicalPresentation(mRenderer, WIDTH, HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);
        }
        setupSceneData();
    }

    ~GameApplication() {
        SDL_DestroyRenderer(mRenderer);
        SDL_DestroyWindow(window);
    }

    void setupSceneData() {
        game.setClassParameters(mRenderer, WIDTH, HEIGHT);
        game.setScreens(pauseScreen, gameMenu);
        gameMenu.setClassParameters(mRenderer, WIDTH, HEIGHT);
        gameMenu.setScreens(game);
        pauseScreen.setClassParameters(mRenderer, WIDTH, HEIGHT);
        pauseScreen.setScreens(game, gameMenu);   // Screens will be set inside game.
    }

    void tick() {
        input();
        update();
        render();
    }

    /**
     * Renders the entire project.
     */
    void render() {
        SDL_RenderClear(mRenderer);
        
        if (gameMenu.isRunning())
            gameMenu.render();
        else if (game.isRunning())
            game.render();
        SDL_RenderPresent(mRenderer);
    }

    /*
    Handles user input depending on whether you are running the game's main menu screen
    or the gameplay itself. 
    */
    void input() {
        if (gameMenu.isRunning())
            gameMenu.input();
        else if (game.isRunning())
            game.input();
        
    }

    /**
     * Updates the game logic, such as menu selection, enemy movement, etc.
     */
    void update() {
        if (gameMenu.isRunning())
            gameMenu.update();
        else if (game.isRunning())
            game.update(running);
        SDL_SetWindowSize(window, WIDTH * 3, HEIGHT * 3);
        mFullScreen = gameMenu.getFullScreenStatus();
        SDL_SetWindowFullscreen(window, mFullScreen);
    }

    /**
     * Runs a loop of the program at 60 FPS.
     */
    void mainLoop() {
        Uint64 fps = 0;
        Uint64 lastTime = 0;
        
        // Allows for running control.
        running = inputs.getRunning();

        while (running) {
            Uint64 currentTick = SDL_GetTicks();
            tick();
            SDL_Delay(16);
            fps++;

            Uint64 deltaTime = SDL_GetTicks() - currentTick;

            if (currentTick > lastTime + 1000) {
                lastTime = currentTick;
                std::string title;
                title = "Space Raiders EXTREME: " + std::to_string(fps) + " FPS";
                SDL_SetWindowTitle(window, title.c_str());
                fps = 0;
            }
            if (!game.isRunning() && !gameMenu.isRunning()) {
                running = false;
            }

            if (game.isRunning()) {
                game.handleInvincibilityFrames();
                game.addEnemies(currentTick);
                game.passInTime(currentTick);
            }
        }
    }
};

/**
 * The main execution program
 */
int main(int argc, char* argv[]) {
    std::string title = "Space Raiders EXTREME";
    GameApplication app(title.c_str());
    app.mainLoop();
    return 0;
}