/*
 * Application.h
 *
 *  Created on: Dec 29, 2019
 *      Author: Matthew Zhong
 *  Supervisor: Leyla Nazhand-Ali
 */

#ifndef APPLICATION_H_
#define APPLICATION_H_

#define FIVE_SECONDS 5000
#define FIFTY_SECONDS_MS 50000
#define FIFTY_SECONDS 50
#define BUFFER_SIZE 10
#define CURSOR_RADIUS 2
#define DIVIDER_TWO 36
#define THIRTY_MS 30
#define FIFTEEN_MS 15
#define TEN_MS 10
#define THREE_MS 3
#define RED_CIRCLE_RADIUS 8
#define HITBOX_RADIUS 9
#define HALF_HITBOX_RADIUS 4
#define NUM_SHAPES 6
#define THREE_SECONDS 3000
#define MENU_OPTION_1_Y 30
#define MENU_OPTION_2_Y 60
#define MENU_OPTION_3_Y 90
#define INITIAL_CURSOR_POS 64
#define INITIAL_CIRCLE_POS_X 20
#define INITIAL_CIRCLE_POS_Y 74
#define INITIAL_SQUARE_POS_X 20
#define INITIAL_SQUARE_POS_Y 110
#define INITIAL_TRIANGLE_POS 100
#define INITIAL_DIAMOND_POS_X 100
#define INITIAL_DIAMOND_POS_Y 55
#define INITIAL_RECTANGLE_POS_X 64
#define INITIAL_RECTANGLE_POS_Y 100
#define INITIAL_TRAPEZOID_POS_X 20
#define INITIAL_TRAPEZOID_POS_Y 52
#define SPAWN_LIMIT_X_MIN 11
#define SPAWN_LIMIT_X_MAX 117
#define SPAWN_LIMIT_Y_MIN 47
#define SPAWN_LIMIT_Y_MAX 117
#define SHAPE_TO_SHAPE_DISTANCE (2 * HITBOX_RADIUS)
#define DIRECTION_CHOICES 2
#define NUM_SCORES 5
#define HIT_FREQ 220
#define MISS_FREQ 55
#define TWO_HUNDRED_MS 200
#define LCDscreenLimit 128
#define MAX_NUM_MISSES 5
#define DIFFICULTY_INCREASE_THRESHOLD 10
#define HIGHEST_DIFFICULTY 2


#include <HAL/HAL.h>

typedef enum { TITLE, MENU, INSTRUCTIONS, HIGH_SCORE, GAME, GAME_OVER, DIFFICULTY} _gameScreens;

typedef enum { CURSOR_0 = MENU_OPTION_1_Y, CURSOR_1 = MENU_OPTION_2_Y, CURSOR_2 = MENU_OPTION_3_Y } _menuCursor;

typedef enum { CIRCLE, SQUARE, TRIANGLE, DIAMOND, RECTANGLE, TRAPEZOID} _shape;

typedef enum { EASY, MEDIUM, HARD } _difficulty;

struct _GameCursor {
    int xpos;
    int ypos;
};
typedef struct _GameCursor GameCursor;

struct _Target {
    int xpos;
    int ypos;
    int bounceFactorX; // Used to determine if the object will move
    int bounceFactorY; // in the positive or negative X/Y direction
    _shape shape;
    SWTimer respawnTimer;
};
typedef struct _Target Target;

struct _Application {
  // Put your application members and FSM state variables here!
  // =========================================================================
  _gameScreens currentScreen;
  _menuCursor cursor;
  _difficulty difficulty;
  GameCursor gameCursor;
  Target targets[NUM_SHAPES];
  bool hasRendered;
  bool timerConstructed;
  bool frameTimerConstructed;
  bool buzzerPlaying;
  SWTimer timer;
  SWTimer frameTimer;
  SWTimer pitchTimer;
  int numHits;
  int numMisses;
  int lastDisplayedTime;
  int lastDisplayedHits;
  int lastDisplayedMisses;
  int lastDisplayedDifficulty;
  int randomSeed;
  int highScores[NUM_SCORES];
  char buffer[BUFFER_SIZE];
};
typedef struct _Application Application;

// Called only a single time - inside of main(), where the application is
// constructed
Application Application_construct();

void Targets_construct(Application* app);

// Called once per super-loop of the main application.
void Application_loop(Application* app, HAL* hal);

// Helper functions
void clearScreen(HAL* hal);
void clearCursors(HAL* hal);
void clearGameCursor(Application* app, HAL* hal);
void clearRedCircle(Application* app, HAL* hal);
void clearGreenSquare(Application* app, HAL* hal);
void clearCyanTriangle(Application* app, HAL* hal);
void clearYellowDiamond(Application* app, HAL* hal);
void clearPurpleRectangle(Application* app, HAL* hal);
void clearBlueTrapezoid(Application* app, HAL* hal);
void drawCenteredTextX(HAL* hal, char* str, int yPos);
void drawGameCursor(Application* app, HAL* hal);
void drawRedCircle(Application* app, HAL* hal);
void drawGreenSquare(Application* app, HAL* hal);
void drawCyanTriangle(Application* app, HAL* hal);
void drawYellowDiamond(Application* app, HAL* hal);
void drawPurpleRectangle(Application* app, HAL* hal);
void drawBlueTrapezoid(Application* app, HAL* hal);
bool withinHitbox(Application* app, _shape shape);
void checkHit(Application* app, HAL* hal);
void resetGame(Application* app);
bool isSpotAvailable(Application* app, int x, int y);
void respawnShape(Application* app, _shape shape);
void sortHighScores(Application* app);
void playTone(Application* app, float freq);
int getFramePeriod(_difficulty difficulty);
char* getDifficulty(_difficulty difficulty);

// Update functions
void updateTimer(Application* app, HAL* hal);
void updateHits(Application* app, HAL* hal);
void updateMisses(Application* app, HAL* hal);
void updateDifficulty(Application* app, HAL* hal);
void updateGameCursor(Application* app, HAL* hal);
void updateTarget(Application* app, _shape shape);
void updateShapeHit(Application* app, _shape shape);
void updateShapeMiss(Application* app, _shape shape);
void updateMenu(Application* app, HAL* hal);
void updateGame(Application* app, HAL* hal);

// Screen functions
void Application_renderTitle(HAL* hal);
void Application_handleTitle(Application* app, HAL* hal);
void Application_renderMenu(Application* app, HAL* hal);
void Application_handleMenu(Application* app, HAL* hal);
void Application_renderInstructions(HAL* hal);
void Application_handleInstructions(Application* app, HAL* hal);
void Application_renderHighScore(Application* app, HAL* hal);
void Application_handleHighScore(Application* app, HAL* hal);
void Application_renderGame(Application* app, HAL* hal);
void Application_handleGame(Application* app, HAL* hal);
void Application_renderGameOver(Application* app, HAL* hal);
void Application_handleGameOver(Application* app, HAL* hal);
void Application_renderDifficulty(Application* app, HAL* hal);
void Application_handleDifficulty(Application* app, HAL* hal);

void FSM(Application* app, HAL* hal);

#endif /* APPLICATION_H_ */
