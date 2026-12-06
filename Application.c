/*
 * Application.c
 *
 *  Created on: Nov 11, 2026
 *      Author: P14si Gen5
 */

#include <Application.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

extern const Graphics_Image wow8BPP_UNCOMP;
extern const Graphics_Image omg8BPP_UNCOMP;
extern const Graphics_Image fun8BPP_UNCOMP;

/**
 * The main constructor for the application. This function initializes
 * each of the FSMs which implement the application logic of the project.
 *
 * @return a completely initialized Application object
 */
Application Application_construct() {
  Application app;

  // Initialize local application state variables here!
  app.currentScreen = TITLE;
  app.cursor = CURSOR_0;
  app.gameCursor.xpos = INITIAL_CURSOR_POS;
  app.gameCursor.ypos = INITIAL_CURSOR_POS;
  app.hasRendered = false;
  app.timerConstructed = false;
  app.frameTimerConstructed = false;
  app.numMisses = 0;
  app.numHits = 0;
  app.lastDisplayedTime = FIFTY_SECONDS;
  app.lastDisplayedHits = 0;
  app.lastDisplayedMisses = 0;
  app.randomSeed = 0;
  app.difficulty = EASY;
  app.buzzerPlaying = false;
  app.lastDisplayedDifficulty = EASY;

  // Fill initial array with 0s
  int i;
  for (i = 0; i < NUM_SCORES; ++i) {
      app.highScores[i] = 0;
  }

  return app;
}

void Targets_construct(Application* app) {
    Target redCircle;
    Target greenSquare;
    Target cyanTriangle;
    Target yellowDiamond;
    Target purpleRectangle;
    Target blueTrapezoid;

    redCircle.xpos = INITIAL_CIRCLE_POS_X;
    redCircle.ypos = INITIAL_CIRCLE_POS_Y;
    redCircle.bounceFactorX = pow(-1, rand() % DIRECTION_CHOICES); // 1 or -1
    redCircle.bounceFactorY = pow(-1, rand() % DIRECTION_CHOICES); //
    redCircle.shape = CIRCLE;
    redCircle.respawnTimer = SWTimer_construct(THREE_SECONDS);

    greenSquare.xpos = INITIAL_SQUARE_POS_X;
    greenSquare.ypos = INITIAL_SQUARE_POS_Y;
    greenSquare.bounceFactorX = pow(-1, rand() % DIRECTION_CHOICES);
    greenSquare.bounceFactorY = pow(-1, rand() % DIRECTION_CHOICES);
    greenSquare.shape = SQUARE;
    greenSquare.respawnTimer = SWTimer_construct(THREE_SECONDS);

    cyanTriangle.xpos = INITIAL_TRIANGLE_POS;
    cyanTriangle.ypos = INITIAL_TRIANGLE_POS;
    cyanTriangle.bounceFactorX = pow(-1, rand() % DIRECTION_CHOICES);
    cyanTriangle.bounceFactorY = pow(-1, rand() % DIRECTION_CHOICES);
    cyanTriangle.shape = TRIANGLE;
    cyanTriangle.respawnTimer = SWTimer_construct(THREE_SECONDS);

    yellowDiamond.xpos = INITIAL_DIAMOND_POS_X;
    yellowDiamond.ypos = INITIAL_DIAMOND_POS_Y;
    yellowDiamond.bounceFactorX = pow(-1, rand() % DIRECTION_CHOICES);
    yellowDiamond.bounceFactorY = pow(-1, rand() % DIRECTION_CHOICES);
    yellowDiamond.shape = DIAMOND;
    yellowDiamond.respawnTimer = SWTimer_construct(THREE_SECONDS);

    purpleRectangle.xpos = INITIAL_RECTANGLE_POS_X;
    purpleRectangle.ypos = INITIAL_RECTANGLE_POS_Y;
    purpleRectangle.bounceFactorX = pow(-1, rand() % DIRECTION_CHOICES);
    purpleRectangle.bounceFactorY = pow(-1, rand() % DIRECTION_CHOICES);
    purpleRectangle.shape = RECTANGLE;
    purpleRectangle.respawnTimer = SWTimer_construct(THREE_SECONDS);

    blueTrapezoid.xpos = INITIAL_TRAPEZOID_POS_X;
    blueTrapezoid.ypos = INITIAL_TRAPEZOID_POS_Y;
    blueTrapezoid.bounceFactorX = pow(-1, rand() % DIRECTION_CHOICES);
    blueTrapezoid.bounceFactorY = pow(-1, rand() % DIRECTION_CHOICES);
    blueTrapezoid.shape = TRAPEZOID;
    blueTrapezoid.respawnTimer = SWTimer_construct(THREE_SECONDS);

    app->targets[CIRCLE] = redCircle;
    app->targets[SQUARE] = greenSquare;
    app->targets[TRIANGLE] = cyanTriangle;
    app->targets[DIAMOND] = yellowDiamond;
    app->targets[RECTANGLE] = purpleRectangle;
    app->targets[TRAPEZOID] = blueTrapezoid;
}


/**
 * The main super-loop function of the application. We place this inside of a
 * single infinite loop in main. In this way, we can model a polling system of
 * FSMs. Every cycle of this loop function, we poll each of the FSMs one time,
 * followed by refreshing all inputs to the system through a convenient
 * [HAL_refresh()] call.
 *
 * @param app_p:  A pointer to the main Application object.
 * @param hal_p:  A pointer to the main HAL object
 */
void Application_loop(Application* app_p, HAL* hal_p) {
  if (app_p->buzzerPlaying && SWTimer_expired(&app_p->pitchTimer)) {
      stopBuzzer();
      app_p->buzzerPlaying = false;
  }

  FSM(app_p, hal_p);
}

// Helper functions

void clearScreen(HAL* hal) {
    // Creates a rectangle the size of the LCD screen and
    // fills it black to erase the elements on screen

    Graphics_Rectangle R;
    R.xMin = 0;
    R.xMax = 128;
    R.yMin = 0;
    R.yMax = 128;

    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_fillRectangle(&hal->g_sContext, &R);
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);
}

void clearCursors(HAL* hal) {
    // Erases all cursors by replacing each possible instance of '>' with ' '
    Graphics_drawString(&hal->g_sContext, (int8_t *)" ", -1, 20, MENU_OPTION_1_Y, true);
    Graphics_drawString(&hal->g_sContext, (int8_t *)" ", -1, 20, MENU_OPTION_2_Y, true);
    Graphics_drawString(&hal->g_sContext, (int8_t *)" ", -1, 20, MENU_OPTION_3_Y, true);
}

void clearGameCursor(Application* app, HAL* hal) {
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_fillCircle(&hal->g_sContext, app->gameCursor.xpos, app->gameCursor.ypos, CURSOR_RADIUS);
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);
}

void clearRedCircle(Application* app, HAL* hal) {
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_fillCircle(&hal->g_sContext, app->targets[CIRCLE].xpos, app->targets[CIRCLE].ypos, RED_CIRCLE_RADIUS);
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);
}

void clearGreenSquare(Application* app, HAL* hal) {
    Graphics_Rectangle R;
    R.xMin = app->targets[SQUARE].xpos - HITBOX_RADIUS + 1;
    R.xMax = app->targets[SQUARE].xpos + HITBOX_RADIUS - 1;
    R.yMin = app->targets[SQUARE].ypos - HITBOX_RADIUS + 1;
    R.yMax = app->targets[SQUARE].ypos + HITBOX_RADIUS - 1;

    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_fillRectangle(&hal->g_sContext, &R);
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);
}

void clearCyanTriangle(Application* app, HAL* hal) {
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[TRIANGLE].xpos - HITBOX_RADIUS + 1,
                      app->targets[TRIANGLE].ypos + HITBOX_RADIUS - 1,
                      app->targets[TRIANGLE].xpos,
                      app->targets[TRIANGLE].ypos - HITBOX_RADIUS + 1);
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[TRIANGLE].xpos - HITBOX_RADIUS + 1,
                      app->targets[TRIANGLE].ypos + HITBOX_RADIUS - 1,
                      app->targets[TRIANGLE].xpos + HITBOX_RADIUS - 1,
                      app->targets[TRIANGLE].ypos + HITBOX_RADIUS - 1);
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[TRIANGLE].xpos + HITBOX_RADIUS - 1,
                      app->targets[TRIANGLE].ypos + HITBOX_RADIUS - 1,
                      app->targets[TRIANGLE].xpos,
                      app->targets[TRIANGLE].ypos - HITBOX_RADIUS + 1);
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);
}

void clearYellowDiamond(Application* app, HAL* hal) {
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[DIAMOND].xpos - HITBOX_RADIUS + 1,
                      app->targets[DIAMOND].ypos,
                      app->targets[DIAMOND].xpos,
                      app->targets[DIAMOND].ypos - HITBOX_RADIUS + 1);
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[DIAMOND].xpos - HITBOX_RADIUS + 1,
                      app->targets[DIAMOND].ypos,
                      app->targets[DIAMOND].xpos,
                      app->targets[DIAMOND].ypos + HITBOX_RADIUS - 1);
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[DIAMOND].xpos + HITBOX_RADIUS - 1,
                      app->targets[DIAMOND].ypos,
                      app->targets[DIAMOND].xpos,
                      app->targets[DIAMOND].ypos - HITBOX_RADIUS + 1);
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[DIAMOND].xpos + HITBOX_RADIUS - 1,
                      app->targets[DIAMOND].ypos,
                      app->targets[DIAMOND].xpos,
                      app->targets[DIAMOND].ypos + HITBOX_RADIUS - 1);
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);
}

void clearPurpleRectangle(Application* app, HAL* hal) {
    Graphics_Rectangle R;
    R.xMin = app->targets[RECTANGLE].xpos - HITBOX_RADIUS + 1;
    R.xMax = app->targets[RECTANGLE].xpos + HITBOX_RADIUS - 1;
    R.yMin = app->targets[RECTANGLE].ypos - HALF_HITBOX_RADIUS;
    R.yMax = app->targets[RECTANGLE].ypos + HALF_HITBOX_RADIUS;

    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_fillRectangle(&hal->g_sContext, &R);
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);
}

void clearBlueTrapezoid(Application* app, HAL* hal) {
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[TRAPEZOID].xpos - HALF_HITBOX_RADIUS,
                      app->targets[TRAPEZOID].ypos - HITBOX_RADIUS + 1,
                      app->targets[TRAPEZOID].xpos + HALF_HITBOX_RADIUS,
                      app->targets[TRAPEZOID].ypos - HITBOX_RADIUS + 1);
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[TRAPEZOID].xpos - HITBOX_RADIUS + 1,
                      app->targets[TRAPEZOID].ypos + HITBOX_RADIUS - 1,
                      app->targets[TRAPEZOID].xpos + HITBOX_RADIUS - 1,
                      app->targets[TRAPEZOID].ypos + HITBOX_RADIUS - 1);
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[TRAPEZOID].xpos - HALF_HITBOX_RADIUS,
                      app->targets[TRAPEZOID].ypos - HITBOX_RADIUS + 1,
                      app->targets[TRAPEZOID].xpos - HITBOX_RADIUS + 1,
                      app->targets[TRAPEZOID].ypos + HITBOX_RADIUS - 1);
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[TRAPEZOID].xpos + HALF_HITBOX_RADIUS,
                      app->targets[TRAPEZOID].ypos - HITBOX_RADIUS + 1,
                      app->targets[TRAPEZOID].xpos + HITBOX_RADIUS - 1,
                      app->targets[TRAPEZOID].ypos + HITBOX_RADIUS - 1);
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);
}

void drawCenteredTextX(HAL* hal, char* str, int yPos) {
    int32_t strWidth = GrStringWidthGet(&hal->g_sContext, str, -1); // Calculate the total width of the pass string
    int32_t center = (LCDscreenLimit - strWidth) / 2;
    Graphics_drawString(&hal->g_sContext, (int8_t *)str, -1, center, yPos, true);
}

void drawGameCursor(Application* app, HAL* hal) {
    Graphics_fillCircle(&hal->g_sContext, app->gameCursor.xpos, app->gameCursor.ypos, CURSOR_RADIUS);
}

void drawRedCircle(Application* app, HAL* hal) {
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_RED);
    Graphics_fillCircle(&hal->g_sContext, app->targets[CIRCLE].xpos, app->targets[CIRCLE].ypos, RED_CIRCLE_RADIUS);
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);
}

void drawGreenSquare(Application* app, HAL* hal) {
    // Create a rectangle that is within the 9 pixel hitbox radius
    Graphics_Rectangle R;
    R.xMin = app->targets[SQUARE].xpos - HITBOX_RADIUS + 1; // Left
    R.xMax = app->targets[SQUARE].xpos + HITBOX_RADIUS - 1; // Right
    R.yMin = app->targets[SQUARE].ypos - HITBOX_RADIUS + 1; // Top
    R.yMax = app->targets[SQUARE].ypos + HITBOX_RADIUS - 1; // Bottom

    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_GREEN);
    Graphics_fillRectangle(&hal->g_sContext, &R);
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);
}

void drawCyanTriangle(Application* app, HAL* hal) {
    // Triangle has three points (left, right, top),
    // and each line is drawn from one point to another
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_CYAN);

    // From left point to top point
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[TRIANGLE].xpos - HITBOX_RADIUS + 1,
                      app->targets[TRIANGLE].ypos + HITBOX_RADIUS - 1,
                      app->targets[TRIANGLE].xpos,
                      app->targets[TRIANGLE].ypos - HITBOX_RADIUS + 1);

    // From left point to right point
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[TRIANGLE].xpos - HITBOX_RADIUS + 1,
                      app->targets[TRIANGLE].ypos + HITBOX_RADIUS - 1,
                      app->targets[TRIANGLE].xpos + HITBOX_RADIUS - 1,
                      app->targets[TRIANGLE].ypos + HITBOX_RADIUS - 1);

    // From right point to top point
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[TRIANGLE].xpos + HITBOX_RADIUS - 1,
                      app->targets[TRIANGLE].ypos + HITBOX_RADIUS - 1,
                      app->targets[TRIANGLE].xpos,
                      app->targets[TRIANGLE].ypos - HITBOX_RADIUS + 1);
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);
}

void drawYellowDiamond(Application* app, HAL* hal) {
    // Diamond has four points (left, right, top, bottom),
    // and each line is drawn from one point to another
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_YELLOW);

    // From left point to top point
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[DIAMOND].xpos - HITBOX_RADIUS + 1,
                      app->targets[DIAMOND].ypos,
                      app->targets[DIAMOND].xpos,
                      app->targets[DIAMOND].ypos - HITBOX_RADIUS + 1);

    // From left point to bottom point
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[DIAMOND].xpos - HITBOX_RADIUS + 1,
                      app->targets[DIAMOND].ypos,
                      app->targets[DIAMOND].xpos,
                      app->targets[DIAMOND].ypos + HITBOX_RADIUS - 1);

    // From right point to top point
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[DIAMOND].xpos + HITBOX_RADIUS - 1,
                      app->targets[DIAMOND].ypos,
                      app->targets[DIAMOND].xpos,
                      app->targets[DIAMOND].ypos - HITBOX_RADIUS + 1);

    // From right point to bottom point
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[DIAMOND].xpos + HITBOX_RADIUS - 1,
                      app->targets[DIAMOND].ypos,
                      app->targets[DIAMOND].xpos,
                      app->targets[DIAMOND].ypos + HITBOX_RADIUS - 1);

    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);
}

void drawPurpleRectangle(Application* app, HAL* hal) {
    // Create a rectangle that is within the 9 pixel
    // hitbox radius but half as tall than it is wide
    Graphics_Rectangle R;
    R.xMin = app->targets[RECTANGLE].xpos - HITBOX_RADIUS + 1; // Left
    R.xMax = app->targets[RECTANGLE].xpos + HITBOX_RADIUS - 1; // Right
    R.yMin = app->targets[RECTANGLE].ypos - HALF_HITBOX_RADIUS; // Top
    R.yMax = app->targets[RECTANGLE].ypos + HALF_HITBOX_RADIUS; // Bottom

    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_PURPLE);
    Graphics_fillRectangle(&hal->g_sContext, &R);
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);
}

void drawBlueTrapezoid(Application* app, HAL* hal) {
    // Each trapezoid has 4 points (bottom left and right, top left and right),
    // this implementation has a wide base and short top
    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_BLUE);

    // Top left point to top right point
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[TRAPEZOID].xpos - HALF_HITBOX_RADIUS,
                      app->targets[TRAPEZOID].ypos - HITBOX_RADIUS + 1,
                      app->targets[TRAPEZOID].xpos + HALF_HITBOX_RADIUS,
                      app->targets[TRAPEZOID].ypos - HITBOX_RADIUS + 1);

    // Bottom left point to bottom right point
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[TRAPEZOID].xpos - HITBOX_RADIUS + 1,
                      app->targets[TRAPEZOID].ypos + HITBOX_RADIUS - 1,
                      app->targets[TRAPEZOID].xpos + HITBOX_RADIUS - 1,
                      app->targets[TRAPEZOID].ypos + HITBOX_RADIUS - 1);

    // Top left point to bottom left point
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[TRAPEZOID].xpos - HALF_HITBOX_RADIUS,
                      app->targets[TRAPEZOID].ypos - HITBOX_RADIUS + 1,
                      app->targets[TRAPEZOID].xpos - HITBOX_RADIUS + 1,
                      app->targets[TRAPEZOID].ypos + HITBOX_RADIUS - 1);

    // Top right point to bottom right point
    Graphics_drawLine(&hal->g_sContext,
                      app->targets[TRAPEZOID].xpos + HALF_HITBOX_RADIUS,
                      app->targets[TRAPEZOID].ypos - HITBOX_RADIUS + 1,
                      app->targets[TRAPEZOID].xpos + HITBOX_RADIUS - 1,
                      app->targets[TRAPEZOID].ypos + HITBOX_RADIUS - 1);

    Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);
}

bool withinHitbox(Application* app, _shape shape) {
    // Checks if cursor's position is either on top of the shape
    // or within the 1px gap between the shape and its hitbox
    if (abs(app->gameCursor.xpos - app->targets[shape].xpos) <= HITBOX_RADIUS &&
        abs(app->gameCursor.ypos - app->targets[shape].ypos) <= HITBOX_RADIUS) {
        return true;
    }
    return false;
}

void checkHit(Application* app, HAL* hal) {

    // Check if BB2 was pressed within the red circle's hitbox gap
    if (Button_isTapped(&hal->boosterpackS2)) {
        if (withinHitbox(app, CIRCLE)) {
            clearRedCircle(app, hal);
            updateShapeHit(app, CIRCLE);
        } else {
            updateShapeMiss(app, CIRCLE);
        }
    }

    // Check if JSB was pressed within the green square's hitbox gap
    if (Button_isTapped(&hal->boosterpackJS)) {
        if (withinHitbox(app, SQUARE)) {
            clearGreenSquare(app, hal);
            updateShapeHit(app, SQUARE);
        } else {
            updateShapeMiss(app, SQUARE);
        }
    }

    // Check if BB1 was pressed within the cyan triangle's hitbox gap
    if (Button_isTapped(&hal->boosterpackS1) && !Joystick_isPressedToUp(&hal->joystick)) {
        if (withinHitbox(app, TRIANGLE)) {
            clearCyanTriangle(app, hal);
            updateShapeHit(app, TRIANGLE);
        } else {
            updateShapeMiss(app, TRIANGLE);
        }
    }

    // Check if LB1 was pressed within the yellow diamond's hitbox gap
    if (Button_isTapped(&hal->launchpadS1)) {
        if (withinHitbox(app, DIAMOND)) {
            clearYellowDiamond(app, hal);
            updateShapeHit(app, DIAMOND);
        } else {
            updateShapeMiss(app, DIAMOND);
        }
    }

    // Check if LB2 was pressed within the purple rectangle's hitbox gap
    if (Button_isTapped(&hal->launchpadS2)) {
        if (withinHitbox(app, RECTANGLE)) {
            clearPurpleRectangle(app, hal);
            updateShapeHit(app, RECTANGLE);
        } else {
            updateShapeMiss(app, RECTANGLE);
        }
    }

    // Check if BB1 was pressed while holding up on joystick within the blue trapezoid's hitbox gap
    if (Button_isTapped(&hal->boosterpackS1) && Joystick_isPressedToUp(&hal->joystick)) {
        if (withinHitbox(app, TRAPEZOID)) {
            clearBlueTrapezoid(app, hal);
            updateShapeHit(app, TRAPEZOID);
        } else {
            updateShapeMiss(app, TRAPEZOID);
        }
    }
}

// Called at the start of each game
void resetGame(Application* app) {
    Targets_construct(app);
    app->lastDisplayedHits = 0;
    app->numHits = 0;
    app->lastDisplayedMisses = 0;
    app->numMisses = 0;
    app->lastDisplayedTime = FIFTY_SECONDS;
    app->gameCursor.xpos = INITIAL_CURSOR_POS;
    app->gameCursor.ypos = INITIAL_CURSOR_POS;
    app->lastDisplayedDifficulty = -1;
    app->timerConstructed = false;
    app->frameTimerConstructed = false;
}

// Helper for respawn logic
bool isSpotAvailable(Application* app, int x, int y) {
    if (x < SPAWN_LIMIT_X_MIN || // Respawn is out of x bounds,
        x > SPAWN_LIMIT_X_MAX) { // therefore it's unavailable
        return false;
    } else if (y < SPAWN_LIMIT_Y_MIN || // Respawn is out of y bounds,
               y > SPAWN_LIMIT_Y_MAX) { // therefore it's unavailable
        return false;
    } else if (abs(app->gameCursor.xpos - x) <= CURSOR_RADIUS + HITBOX_RADIUS && // Respawn is on top of cursor,
               abs(app->gameCursor.ypos - y) <= CURSOR_RADIUS + HITBOX_RADIUS) { // therefore it's unavailable
        return false;
    }

    int i;
    for (i = 0; i < NUM_SHAPES; ++i) {
        if (abs(x - app->targets[i].xpos) <= SHAPE_TO_SHAPE_DISTANCE && // Respawn is on top of a shape,
            abs(y - app->targets[i].ypos) <= SHAPE_TO_SHAPE_DISTANCE) { // therefore it's unavailable
            return false;
        }
    }

    return true;
}

void respawnShape(Application* app, _shape shape) {
    // Pick a random X and Y position between the available limits
    int respawnX = SPAWN_LIMIT_X_MIN + rand() % (SPAWN_LIMIT_X_MAX - SPAWN_LIMIT_X_MIN + 1);
    int respawnY = SPAWN_LIMIT_Y_MIN + rand() % (SPAWN_LIMIT_Y_MAX - SPAWN_LIMIT_Y_MIN + 1);

    if (!isSpotAvailable(app, respawnX, respawnY)){
        respawnShape(app, shape); // Recursive call until a valid coordinate pair is chosen
        return;
    }

    // Update the target's coordinates and randomize its initial movement direction
    app->targets[shape].xpos = respawnX;
    app->targets[shape].ypos = respawnY;
    app->targets[shape].bounceFactorX = pow(-1, rand() % DIRECTION_CHOICES); // 1 or -1
    app->targets[shape].bounceFactorY = pow(-1, rand() % DIRECTION_CHOICES); //
}

void sortHighScores(Application* app) {
    int i;
    int j;
    for (i = 0; i < NUM_SCORES; ++i){
        if (app->numHits > app->highScores[i]){ // Higher score found
            for (j = NUM_SCORES - 1; j > i; --j){
               app->highScores[j] = app->highScores[j - 1]; // Shift elements right
            }
            app->highScores[i] = app->numHits;
            break;
        }
    }
}

void playTone(Application* app, float freq) {
    initBuzzerTimer(freq);
    app->pitchTimer = SWTimer_construct(TWO_HUNDRED_MS);
    app->buzzerPlaying = true;
    SWTimer_start(&app->pitchTimer);
}

// Convert difficulty into a frame timer period
int getFramePeriod(_difficulty difficulty) {
    switch (difficulty) {
    case EASY:
        return THIRTY_MS;
    case MEDIUM:
        return FIFTEEN_MS;
    case HARD:
        return THREE_MS;
    default:
        return THREE_MS;
    }
}

// Convert difficulty into a string
char* getDifficulty(_difficulty difficulty) {
    switch (difficulty) {
    case EASY:
        return "Easy";
    case MEDIUM:
        return "Medium";
    case HARD:
        return "Hard";
    default:
        return "Hard";
    }
}

// Update functions
void updateTimer(Application* app, HAL* hal) {
    Graphics_Rectangle R;
    R.xMin = 100;
    R.xMax = 128;
    R.yMin = 17;
    R.yMax = 24;

    // Calculate remaining time
    int timeRemaining = FIFTY_SECONDS - SWTimer_elapsedTimeUS(&app->timer) / US_DIVISION_FACTOR;

    if (app->lastDisplayedTime != timeRemaining) {
        // Clear previously displayed time
        Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_BLACK);
        Graphics_fillRectangle(&hal->g_sContext, &R);
        Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);

        // Display remaining time
        snprintf(app->buffer,sizeof(app->buffer), "%d", timeRemaining);
        Graphics_drawString(&hal->g_sContext, (int8_t *)app->buffer, -1, 106, 17, true);
        app->lastDisplayedTime = timeRemaining;
    }
}

void updateHits(Application* app, HAL* hal) {
    Graphics_Rectangle R;
    R.xMin = 40;
    R.xMax = 50;
    R.yMin = 17;
    R.yMax = 24;

    if (app->numHits != app->lastDisplayedHits) {
        // Clear previously displayed number of hits
        Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_BLACK);
        Graphics_fillRectangle(&hal->g_sContext, &R);
        Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);

        // Display updated hit count
        snprintf(app->buffer,sizeof(app->buffer), "%d", app->numHits);
        Graphics_drawString(&hal->g_sContext, (int8_t *)app->buffer, -1, 41, 17, true);
        app->lastDisplayedHits = app->numHits;
    }
}

void updateMisses(Application* app, HAL* hal) {
    Graphics_Rectangle R;
    R.xMin = 50;
    R.xMax = 60;
    R.yMin = 27;
    R.yMax = 34;

    if (app->lastDisplayedMisses != app->numMisses) {
        // Clear previously displayed number of misses
        Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_BLACK);
        Graphics_fillRectangle(&hal->g_sContext, &R);
        Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);

        // Display updated miss count
        snprintf(app->buffer,sizeof(app->buffer), "%d", app->numMisses);
        Graphics_drawString(&hal->g_sContext, (int8_t *)app->buffer, -1, 53, 27, true);
        app->lastDisplayedMisses = app->numMisses;
    }
}

void updateDifficulty(Application* app, HAL* hal) {
    Graphics_Rectangle R;
    R.xMin = 64;
    R.xMax = 104;
    R.yMin = 27;
    R.yMax = 34;

    if (app->lastDisplayedDifficulty != app->difficulty) {
         // Clear previously displayed difficulty
         Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_BLACK);
         Graphics_fillRectangle(&hal->g_sContext, &R);
         Graphics_setForegroundColor(&hal->g_sContext, GRAPHICS_COLOR_WHITE);

         // Display updated difficulty
         Graphics_drawString(&hal->g_sContext, (int8_t *)getDifficulty(app->difficulty), -1, 64, 27, true);
         app->lastDisplayedDifficulty = app->difficulty;
     }
}

void updateGameCursor(Application* app, HAL* hal) {
    if (Joystick_isPressedToUp(&hal->joystick) && app->gameCursor.ypos - CURSOR_RADIUS - 1 > DIVIDER_TWO) {
        --app->gameCursor.ypos;
    }

    if (Joystick_isPressedToDown(&hal->joystick) && app->gameCursor.ypos + CURSOR_RADIUS + 1 < LCDscreenLimit) {
        ++app->gameCursor.ypos;
    }

    if (Joystick_isPressedToLeft(&hal->joystick) && app->gameCursor.xpos - CURSOR_RADIUS - 1 > 0) {
        --app->gameCursor.xpos;
    }

    if (Joystick_isPressedToRight(&hal->joystick) && app->gameCursor.xpos + CURSOR_RADIUS + 1 < LCDscreenLimit) {
        ++app->gameCursor.xpos;
    }
}

void updateTarget(Application* app, _shape shape) {
    // Shape touches an X boundary, so reverse its direction
    if (app->targets[shape].xpos + HITBOX_RADIUS + 1 >= LCDscreenLimit ||
        app->targets[shape].xpos - HITBOX_RADIUS - 1 <= 0){
        app->targets[shape].bounceFactorX *= -1;
    }

    // Shape touches a Y boundary, so reverse its direction
    if (app->targets[shape].ypos + HITBOX_RADIUS + 1 >= LCDscreenLimit ||
        app->targets[shape].ypos - HITBOX_RADIUS - 1 <= DIVIDER_TWO) {
        app->targets[shape].bounceFactorY *= -1;
    }

    // Update positions
    app->targets[shape].ypos += app->targets[shape].bounceFactorY;
    app->targets[shape].xpos += app->targets[shape].bounceFactorX;
}

// If a shape is hit, increment hit counter, update its
// coordinates, start its respawn timer, and play a hit sound
void updateShapeHit(Application* app, _shape shape) {
    ++app->numHits;
    if (app->numHits % DIFFICULTY_INCREASE_THRESHOLD == 0 && app->difficulty < HIGHEST_DIFFICULTY) {
        ++app->difficulty;
    }
    respawnShape(app, shape);
    app->targets[shape].respawnTimer = SWTimer_construct(THREE_SECONDS);
    SWTimer_start(&app->targets[shape].respawnTimer);
    playTone(app, HIT_FREQ);
}

// If the player misses, increment miss
// counter and play a miss sound
void updateShapeMiss(Application* app, _shape shape) {
    ++app->numMisses;
    playTone(app, MISS_FREQ);
}

void updateMenu(Application* app, HAL* hal) {
    clearCursors(hal);

    // Display cursor
    Graphics_drawString(&hal->g_sContext, (int8_t *)">", -1, 20, app->cursor, true);
}

void updateGame(Application* app, HAL* hal) {
    clearGameCursor(app, hal);
    clearRedCircle(app, hal);
    clearGreenSquare(app, hal);
    clearCyanTriangle(app, hal);
    clearYellowDiamond(app, hal);
    clearPurpleRectangle(app, hal);
    clearBlueTrapezoid(app, hal);

    int i;
    for (i = 0; i < NUM_SHAPES; ++i) {
        if (SWTimer_expired(&app->targets[i].respawnTimer)) {
            respawnShape(app, app->targets[i].shape);
            app->targets[i].respawnTimer = SWTimer_construct(THREE_SECONDS);
            SWTimer_start(&app->targets[i].respawnTimer);
        }
    }

    updateGameCursor(app, hal);
    updateTarget(app, CIRCLE);
    updateTarget(app, SQUARE);
    updateTarget(app, TRIANGLE);
    updateTarget(app, DIAMOND);
    updateTarget(app, RECTANGLE);
    updateTarget(app, TRAPEZOID);

    drawRedCircle(app, hal);
    drawGreenSquare(app, hal);
    drawCyanTriangle(app, hal);
    drawYellowDiamond(app, hal);
    drawPurpleRectangle(app, hal);
    drawBlueTrapezoid(app, hal);
    drawGameCursor(app, hal); // Draw cursor last to ensure no shapes overlap and hide it
}

void Application_renderTitle(HAL* hal) {
    clearScreen(hal);

    // Display title
    drawCenteredTextX(hal, "Geometry Attack", 40);

    // Display author name centered
    drawCenteredTextX(hal, "By: Michael Luong", 50);

    // Display custom images
    Graphics_drawImage(&hal->g_sContext, &fun8BPP_UNCOMP, 0, 75);
    Graphics_drawImage(&hal->g_sContext, &omg8BPP_UNCOMP, 48, 75);
    Graphics_drawImage(&hal->g_sContext, &wow8BPP_UNCOMP, 96, 75);
}

void Application_handleTitle(Application* app, HAL* hal) {

    // Render title screen
    if (!app->hasRendered) {
        Application_renderTitle(hal);
        app->hasRendered = true;
    }

    // Construct 5 second timer
    if (!app->timerConstructed){
        app->timer = SWTimer_construct(FIVE_SECONDS);
        SWTimer_start(&app->timer);
        app->timerConstructed = true;
    }

    if (SWTimer_expired(&app->timer)){
        app->hasRendered = false;
        app->timerConstructed = false;
        app->currentScreen = MENU;
    }
}

void Application_renderMenu(Application* app, HAL* hal) {
    clearScreen(hal);

    // Display screen label
    drawCenteredTextX(hal, "Main Menu", 5);

    // Display menu options
    drawCenteredTextX(hal, "Play", CURSOR_0);
    drawCenteredTextX(hal, "Instructions", CURSOR_1);
    drawCenteredTextX(hal, "Scoreboard", CURSOR_2);

    // Display cursor
    Graphics_drawString(&hal->g_sContext, (int8_t *)">", -1, 20, app->cursor, true);
}

void Application_handleMenu(Application* app, HAL* hal) {
    // Change the direction of shape movement based
    // on time user spends on the menu screen
    ++app->randomSeed;

    // Render menu screen
    if (!app->hasRendered) {
        Application_renderMenu(app, hal);
        app->hasRendered = true;
    }

    // If joystick is pressed to up position, decrement the cursor
    // and circle it around to the bottom if it reaches the top
    if (Joystick_isTappedToUp(&hal->joystick)){
        if (app->cursor == CURSOR_0){
            app->cursor = CURSOR_2;
        } else {
            app->cursor -= MENU_OPTION_1_Y;
        }
        updateMenu(app, hal);
    }

    // If joystick is pressed to down position, increment the cursor
    // and circle it around to the top if it reaches the bottom
    if (Joystick_isTappedToDown(&hal->joystick)){
        if (app->cursor == CURSOR_2){
            app->cursor = CURSOR_0;
        } else {
            app->cursor += MENU_OPTION_1_Y;
        }
        updateMenu(app, hal);
    }

    if (Button_isTapped(&hal->boosterpackJS)) {
        app->hasRendered = false;
        switch (app->cursor) {
            case CURSOR_0:
                app->currentScreen = DIFFICULTY;
                srand(app->randomSeed);
                break;
            case CURSOR_1:
                app->currentScreen = INSTRUCTIONS;
                break;
            case CURSOR_2:
                app->currentScreen = HIGH_SCORE;
                break;
        }
    }
}

void Application_renderInstructions(HAL* hal) {
    clearScreen(hal);

    // Display label text
    drawCenteredTextX(hal, "Controls:", 5);

    // Display body text
    drawCenteredTextX(hal, "BB1 for triangles", 15);
    drawCenteredTextX(hal, "BB2 for circles", 25);
    drawCenteredTextX(hal, "JSB for squares", 35);
    drawCenteredTextX(hal, "LB1 for diamonds", 45);
    drawCenteredTextX(hal, "LB2 for rectangles", 55);
    drawCenteredTextX(hal, "Up + BB1 for", 65);
    drawCenteredTextX(hal, "trapezoids", 75);
    drawCenteredTextX(hal, "Move using joystick", 85);
    drawCenteredTextX(hal, "5 misses will result", 95);
    drawCenteredTextX(hal, "in game over.", 105);
    drawCenteredTextX(hal, "Press BB2 to return", 115);
}

void Application_handleInstructions(Application* app, HAL* hal) {
    // Render instructions screen
    if (!app->hasRendered){
        Application_renderInstructions(hal);
        app->hasRendered = true;
    }

    if (Button_isTapped(&hal->boosterpackS2)) {
        app->hasRendered = false;
        app->currentScreen = MENU;
    }
}

void Application_renderGame(Application* app, HAL* hal) {
    clearScreen(hal);

    // Display label text
    drawCenteredTextX(hal, "Game", 5);

    // Draw section divider
    Graphics_drawLine(&hal->g_sContext,0,14,128,14);

    // Draw statistics field
    Graphics_drawString(&hal->g_sContext, (int8_t *)"Hits: 0", -1, 5, 17, true);
    Graphics_drawString(&hal->g_sContext, (int8_t *)"Misses: 0", -1, 5, 27, true);
    Graphics_drawString(&hal->g_sContext, (int8_t *)"Timer: 50", -1, 64, 17, true);

    // Draw section divider
    Graphics_drawLine(&hal->g_sContext,0,DIVIDER_TWO,128,DIVIDER_TWO);

    // Draw cursor
    drawGameCursor(app, hal);
}

void Application_handleGame(Application* app, HAL* hal) {
    // Render game screen
    if (!app->hasRendered) {
        resetGame(app);
        Application_renderGame(app, hal);
        app->hasRendered = true;
    }

    // Start 50 second game timer and 3 second respawn timers
    if (!app->timerConstructed) {
        app->timer = SWTimer_construct(FIFTY_SECONDS_MS);
        SWTimer_start(&app->timer);
        int i;
        for (i = 0; i < NUM_SHAPES; ++i) {
            SWTimer_start(&app->targets[i].respawnTimer);
        }
        app->timerConstructed = true;
    }

    // Start frame timer based on player selected difficulty
    if (!app->frameTimerConstructed) {
        app->frameTimer = SWTimer_construct(getFramePeriod(app->difficulty));
        SWTimer_start(&app->frameTimer);
        app->frameTimerConstructed = true;
    }

    checkHit(app,hal);
    updateTimer(app, hal);
    updateHits(app, hal);
    updateMisses(app, hal);
    updateDifficulty(app, hal);

    // Check for game ending conditions
    if (SWTimer_expired(&app->timer) || app->numMisses >= MAX_NUM_MISSES) {
        app->currentScreen = GAME_OVER;
        app->hasRendered = false;
        app->timerConstructed = false;
        app->frameTimerConstructed = false;
        sortHighScores(app);
        return;
    }

    if (SWTimer_expired(&app->frameTimer)) {
        app->frameTimerConstructed = false;
        updateGame(app, hal);
    }
}

void Application_renderHighScore(Application* app, HAL* hal) {
    clearScreen(hal);
    drawCenteredTextX(hal, "High Scores", 6);
    Graphics_drawLine(&hal->g_sContext,0,17,128,17);

    // Print scoreboard
    int i;
    int yOffset = 25;
    for (i = 0; i < NUM_SCORES; ++i) {
        snprintf(app->buffer,sizeof(app->buffer), "%d", app->highScores[i]);
        drawCenteredTextX(hal,app->buffer,yOffset);
        yOffset += 15;
    }

    drawCenteredTextX(hal, "Press BB2 to return", 100);
}

void Application_handleHighScore(Application* app, HAL* hal) {
    // Render leaderboard screen
    if (!app->hasRendered) {
        Application_renderHighScore(app, hal);
        app->hasRendered = true;
    }

    if (Button_isTapped(&hal->boosterpackS2)) {
        app->currentScreen = MENU;
        app->hasRendered = false;
    }
}

void Application_renderGameOver(Application* app, HAL* hal) {
    clearScreen(hal);

    drawCenteredTextX(hal, "Game Over", 18);

    if (app->numMisses >= MAX_NUM_MISSES) {
        drawCenteredTextX(hal, "Too many misses!", 36);
    } else {
        drawCenteredTextX(hal, "Timer expired!", 36);
    }

    snprintf(app->buffer,sizeof(app->buffer), "Hits: %d", app->numHits);
    drawCenteredTextX(hal,app->buffer,54);

    drawCenteredTextX(hal,"Press JSB to", 92);
    drawCenteredTextX(hal,"return to menu",102);
}

void Application_handleGameOver(Application* app, HAL* hal) {
    // Render game over screen
    if (!app->hasRendered){
        Application_renderGameOver(app, hal);
        app->hasRendered = true;
    }

    if (Button_isTapped(&hal->boosterpackJS)) {
        app->currentScreen = MENU;
        app->hasRendered = false;
    }
}

void Application_renderDifficulty(Application* app, HAL* hal) {
    clearScreen(hal);

    // Display screen label
    drawCenteredTextX(hal, "Difficulty Select", 5);

    // Display menu options
    drawCenteredTextX(hal, "Easy", CURSOR_0);
    drawCenteredTextX(hal, "Medium", CURSOR_1);
    drawCenteredTextX(hal, "Hard", CURSOR_2);

    // Display cursor
    Graphics_drawString(&hal->g_sContext, (int8_t *)">", -1, 20, app->cursor, true);
}

void Application_handleDifficulty(Application* app, HAL* hal) {
    // Render difficulty screen
    if (!app->hasRendered) {
        Application_renderDifficulty(app, hal);
        app->hasRendered = true;
    }

    // If joystick is pressed to up position, decrement the cursor
    // and circle it around to the bottom if it reaches the top
    if (Joystick_isTappedToUp(&hal->joystick)){
        if (app->cursor == CURSOR_0){
            app->cursor = CURSOR_2;
        } else {
            app->cursor -= MENU_OPTION_1_Y;
        }
        updateMenu(app, hal);
    }

    // If joystick is pressed to down position, increment the cursor
    // and circle it around to the top if it reaches the bottom
    if (Joystick_isTappedToDown(&hal->joystick)){
        if (app->cursor == CURSOR_2){
            app->cursor = CURSOR_0;
        } else {
            app->cursor += MENU_OPTION_1_Y;
        }
        updateMenu(app, hal);
    }

    // Each difficulty setting changes the overall
    // frame timing, which either slows/speeds up
    // both the shapes and the player cursor
    if (Button_isTapped(&hal->boosterpackJS)) {
        app->hasRendered = false;
        switch (app->cursor) {
            case CURSOR_0:
                app->currentScreen = GAME;
                app->difficulty = EASY;
                break;
            case CURSOR_1:
                app->currentScreen = GAME;
                app->difficulty = MEDIUM;
                break;
            case CURSOR_2:
                app->currentScreen = GAME;
                app->difficulty = HARD;
                break;
        }
    }
}

void FSM(Application* app, HAL* hal) {
    _gameScreens screen = app->currentScreen;

    switch (screen) {
    case (TITLE):
            Application_handleTitle(app,hal);
            break;
    case (MENU):
            Application_handleMenu(app,hal);
            break;
    case (INSTRUCTIONS):
            Application_handleInstructions(app,hal);
            break;
    case (HIGH_SCORE):
            Application_handleHighScore(app,hal);
            break;
    case (GAME):
            Application_handleGame(app,hal);
            break;
    case (GAME_OVER):
            Application_handleGameOver(app,hal);
            break;
    case (DIFFICULTY):
            Application_handleDifficulty(app,hal);
    }
}
