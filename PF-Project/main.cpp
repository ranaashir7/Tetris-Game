// ============================================================
//  TETRIS IN C++ PF FINAL PROJECT
//  Organized by tasks guideline:
//    Feature 1  Game window and game loop
//    Feature 2  Board and pieces from a text file
//    Feature 3  Moving and rotating
//    Feature 4  Falling and locking
//    Feature 5  Clearing lines
//    Feature 6  Score, levels and game over
//    Feature 7  Menu and game states
//    Feature 8  Save and continue
//    Bonus      Shadow piece and hold
// ============================================================

#include <SFML/Graphics.hpp>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;
using namespace sf;


// ============================================================
// CONSTANTS AND VARIABLES 
// ============================================================

// ---- Feature 2: board and pieces ----
const int ROWS = 20;
const int COLS = 10;
const float CELL = 30.f;
const float BOARD_X = 20.f;
const float BOARD_Y = 20.f;

int board[ROWS][COLS];      // 0 = empty, 1..7 = colour of the piece that landed
char pieces[7][4][4];       // the 7 pieces, loaded from pieces.txt
bool piecesLoaded;

Color colors[8] = {
    Color(28, 28, 32),      // 0: empty
    Color(0, 255, 255),     // 1: I (cyan)
    Color(255, 255, 0),     // 2: O (yellow)
    Color(170, 90, 255),    // 3: T (purple)
    Color(0, 255, 0),       // 4: S (green)
    Color(255, 0, 0),       // 5: Z (red)
    Color(0, 0, 255),       // 6: J (blue)
    Color(255, 150, 0)      // 7: L (orange)
};

// ---- Feature 3: the falling piece ----
char shape[4][4];           // current shape of the falling piece (changes when it rotates)
int currentPiece;           // which piece is falling (0 to 6)
int pieceRow, pieceCol;     // position of the piece's 4x4 box on the board

// ---- Feature 4: falling ----
const int START_ROW = 0;    // a new piece starts here
const int START_COL = 3;
const int START_DELAY = 30; // frames per drop on level 1
int fallDelay;              // current frames per drop
int frameCounter;           // counts frames since the last drop

// ---- Feature 5: points for clearing rows ----
const int LINE_POINTS[5] = { 0, 100, 300, 500, 800 };

// ---- Feature 6: score, levels, side panel ----
const int LINES_PER_LEVEL = 10;
const int DELAY_STEP = 5;
const int MIN_DELAY = 5;
const float PANEL_X = 350.f;
int score, lines, level;
int nextPiece;

// ---- Feature 7: game states and keys ----
const int MENU = 0;
const int PLAYING = 1;
const int GAME_OVER = 2;
int gameState;
int menuChoice = 0;
bool showNoSave = false;

const int KEY_NONE = 0;
const int KEY_LEFT = 1;
const int KEY_RIGHT = 2;
const int KEY_DOWN = 3;
const int KEY_UP = 4;
const int KEY_DROP = 5;
const int KEY_HOLD = 6;
const int KEY_ESC = 7;
const int KEY_ENTER = 8;
int pressedKey = KEY_NONE;

// ---- Bonus: hold ----
int heldPiece = -1;         // -1 means the hold box is empty
bool canHold = true;        // only one hold per piece

// ---- Feature 1: font used for all text ----
Font font;
bool fontLoaded;


// ============================================================
// FUNCTION DECLARATIONS IN ORDER OF FEATURES
// ============================================================

// Feature 1
void setupGame();
void handleInput(RenderWindow& window);
void updateGame();
void drawGame(RenderWindow& window);
bool loadFont();
void drawText(RenderWindow& window, const string& words, float x, float y, int size, Color color = Color(255, 255, 255));

// Feature 2
bool loadPieces();
void drawCell(RenderWindow& window, float x, float y, Color color);
void drawBoard(RenderWindow& window);
void drawError(RenderWindow& window);

// Feature 3
void loadShape(int pieceNumber);
void drawPiece(RenderWindow& window);
bool canPlace(char s[4][4], int row, int col);
void moveLeft();
void moveRight();
void moveDown();
void rotatePiece();

// Feature 4
void spawnPiece();
void updateFalling();
void lockPiece();
void lockAndContinue();
void hardDrop();

// Feature 5
int clearLines();
void addScore(int cleared);

// Feature 6
void updateSpeed();
void endGame();
void drawMiniPiece(RenderWindow& window, int pieceNumber, float x, float y);
void drawSidePanel(RenderWindow& window);

// Feature 7
void startNewGame();
void handleMenuInput(RenderWindow& window);
void handlePlayingInput();
void handleGameOverInput();
void drawMenu(RenderWindow& window);
void drawPlaying(RenderWindow& window);
void drawGameOver(RenderWindow& window);

// Feature 8
void saveGame();
bool loadGame();
void clearSaveFile();

// Bonus
int getShadowRow();
void drawShadow(RenderWindow& window);
void drawHoldBox(RenderWindow& window);
void holdPiece();


// ============================================================
// FEATURE 1 - GAME WINDOW AND GAME LOOP
// ============================================================

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));
    RenderWindow window(VideoMode({ 520, 640 }), "Tetris by 2 Majors 1 Minor");
    window.setFramerateLimit(60);

    setupGame();

    // main loop: input -> update -> draw
    while (window.isOpen())
    {
        handleInput(window);
        updateGame();
        drawGame(window);
    }
    return 0;
}

void setupGame()
{
    piecesLoaded = loadPieces();
    fontLoaded = loadFont();
    gameState = MENU;
    menuChoice = 0;
    showNoSave = false;
}

// Reads keyboard events, maps to our KEY_ constants, and passes to active state
void handleInput(RenderWindow& window)
{
    while (const optional event = window.pollEvent())
    {
        if (event->is<Event::Closed>()) {
            window.close();
        }
        else if (const auto* key = event->getIf<Event::KeyPressed>())
        {
            switch (key->code)
            {
            case Keyboard::Key::Left:
            case Keyboard::Key::A:
                pressedKey = KEY_LEFT;
                break;
            case Keyboard::Key::Right:
            case Keyboard::Key::D:
                pressedKey = KEY_RIGHT;
                break;
            case Keyboard::Key::Down:
            case Keyboard::Key::S:
                pressedKey = KEY_DOWN;
                break;
            case Keyboard::Key::Up:
            case Keyboard::Key::W:
                pressedKey = KEY_UP;
                break;
            case Keyboard::Key::Space:
                pressedKey = KEY_DROP;
                break;
            case Keyboard::Key::Enter:
                pressedKey = KEY_ENTER;
                break;
            case Keyboard::Key::Escape:
                pressedKey = KEY_ESC;
                break;
            case Keyboard::Key::C:
                pressedKey = KEY_HOLD;
                break;
            default:
                pressedKey = KEY_NONE;
                break;
            }

            if (pressedKey != KEY_NONE)
            {
                switch (gameState)
                {
                case MENU:
                    handleMenuInput(window);
                    break;
                case PLAYING:
                    handlePlayingInput();
                    break;
                case GAME_OVER:
                    handleGameOverInput();
                    break;
                }
                pressedKey = KEY_NONE;    // clear key so one press doesn't repeat
            }
        }
    }
}

// Only PLAYING needs frame-by-frame gravity updates
void updateGame() {
    if (gameState == PLAYING) {
        updateFalling();
    }
}

// Clears frame and renders current screen
void drawGame(RenderWindow& window)
{
    window.clear(Color(10, 10, 14));

    if (!piecesLoaded) {
        drawError(window);
    }
    else {
        switch (gameState)
        {
        case MENU:
            drawMenu(window);
            break;
        case PLAYING:
            drawPlaying(window);
            break;
        case GAME_OVER:
            drawGameOver(window);
            break;
        }
    }

    window.display();
}

// Try system Arial first, then local fallback in project folder
bool loadFont() {
    if (font.openFromFile("C:/Windows/Fonts/arial.ttf"))
        return true;
    if (font.openFromFile("arial.ttf"))
        return true;
    return false;
}

// Shared text helper used across menus, HUD, and error screen
void drawText(RenderWindow& window, const string& words, float x, float y, int size, Color color)
{
    if (!fontLoaded) {
        return;
    }
    Text text(font, words, size);
    text.setFillColor(color);
    text.setPosition({ x, y });
    window.draw(text);
}


// ============================================================
// FEATURE 2 - BOARD AND PIECES FROM A TEXT FILE
// ============================================================

// File format: first number is 7 (how many pieces), then each piece
// as 4 lines of 4 characters ('#' = block, '.' = empty).
// Returns false if the file is missing or the count is wrong.
bool loadPieces()
{
    ifstream fin("pieces.txt");
    if (!fin)
        return false;

    int count;
    fin >> count;
    if (count != 7)
        return false;

    // three nested loops: piece, row, column
    for (int p = 0; p < 7; p++)
    {
        for (int r = 0; r < 4; r++)
        {
            for (int c = 0; c < 4; c++)
            {
                fin >> pieces[p][r][c];    // >> skips spaces/newlines automatically
            }
        }
    }

    fin.close();
    return true;
}

// Draws one square of the board at pixel position (x, y)
void drawCell(RenderWindow& window, float x, float y, Color color)
{
    RectangleShape block({ CELL - 2, CELL - 2 });   // 2 pixels smaller so the grid shows
    block.setFillColor(color);
    block.setPosition({ x + 1, y + 1 });
    window.draw(block);
}

// Draws every cell of the board using the colour of its number, plus a border
void drawBoard(RenderWindow& window)
{
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            drawCell(window, BOARD_X + c * CELL, BOARD_Y + r * CELL, colors[board[r][c]]);
        }
    }

    RectangleShape border({ COLS * CELL, ROWS * CELL });
    border.setPosition({ BOARD_X, BOARD_Y });
    border.setFillColor(Color(0, 0, 0, 0));          // transparent inside
    border.setOutlineColor(Color(200, 200, 200));
    border.setOutlineThickness(3.f);
    window.draw(border);
}

// Shown instead of the game when pieces.txt is missing
void drawError(RenderWindow& window)
{
    window.clear(Color(120, 0, 0));
    drawText(window, "ERROR: pieces.txt not found!", 40, 260, 28);
    drawText(window, "Put it in the project folder and restart.", 40, 310, 20);
}


// ============================================================
// FEATURE 3 - MOVING AND ROTATING
// ============================================================

// Copies one of the 7 pieces into shape[][] (the falling piece's own copy)
void loadShape(int pieceNumber)
{
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            shape[r][c] = pieces[pieceNumber][r][c];
        }
    }
}

// Draws the falling piece on the board in its own colour
void drawPiece(RenderWindow& window)
{
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (shape[r][c] == '#')
            {
                drawCell(window, BOARD_X + (pieceCol + c) * CELL, BOARD_Y + (pieceRow + r) * CELL, colors[currentPiece + 1]);
            }
        }
    }
}

// Collision / bounds check: can shape s sit with its 4x4 box at (row, col)?
// Shared by movement, rotation, gravity, spawning, hard drop, and shadow.
bool canPlace(char s[4][4], int row, int col)
{
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (s[r][c] == '#')
            {
                int boardRow = row + r;
                int boardCol = col + c;

                // outside the left wall, right wall or the floor
                if (boardCol < 0 || boardCol >= COLS || boardRow >= ROWS)
                {
                    return false;
                }
                // that cell is already taken by a landed block
                if (board[boardRow][boardCol] != 0)
                {
                    return false;
                }
            }
        }
    }
    return true;
}

// Each move: only do it if the new place fits, otherwise ignore the key
void moveLeft()
{
    if (canPlace(shape, pieceRow, pieceCol - 1))
        pieceCol--;
}

void moveRight()
{
    if (canPlace(shape, pieceRow, pieceCol + 1))
        pieceCol++;
}

void moveDown()
{
    if (canPlace(shape, pieceRow + 1, pieceCol))
        pieceRow++;
}

// Rotates 90 degrees clockwise into a temp array first,
// then commits only if the rotated piece fits in place.
void rotatePiece()
{
    char rotated[4][4];

    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            rotated[c][3 - r] = shape[r][c];    // clockwise 90-deg mapping
        }
    }

    if (canPlace(rotated, pieceRow, pieceCol))
    {
        for (int r = 0; r < 4; r++)
        {
            for (int c = 0; c < 4; c++)
            {
                shape[r][c] = rotated[r][c];
            }
        }
    }
}


// ============================================================
// FEATURE 4 - FALLING AND LOCKING
// ============================================================

// Starts the next piece at the top. If it does not fit, the game is over.
void spawnPiece() {
    currentPiece = nextPiece;          // the NEXT piece starts falling
    nextPiece = rand() % 7;            // pick a new NEXT piece
    canHold = true;                    // a new piece may be held once
    frameCounter = 0;
    loadShape(currentPiece);
    pieceRow = START_ROW;
    pieceCol = START_COL;

    // if the new piece does not fit at the top, the pile has reached the top
    if (!canPlace(shape, pieceRow, pieceCol)) {
        endGame();                     // sets gameState = GAME_OVER and clears the save
    }
}

// Called every frame: the piece falls one row every fallDelay frames
void updateFalling() {
    frameCounter++;
    if (frameCounter >= fallDelay) {
        frameCounter = 0;

        if (canPlace(shape, pieceRow + 1, pieceCol)) {
            pieceRow++;
        }
        else {
            lockAndContinue();         // cannot go down any more
        }
    }
}

// Copies the falling piece's blocks into the board (piece number + 1)
void lockPiece() {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (shape[r][c] == '#') {
                board[pieceRow + r][pieceCol + c] = currentPiece + 1;
            }
        }
    }
}

// Lock the piece, clear full rows, add points, then start the next piece
void lockAndContinue() {
    lockPiece();
    int cleared = clearLines();
    addScore(cleared);
    spawnPiece();
}

// Space: drop straight down as far as possible, then lock at once
void hardDrop() {
    while (canPlace(shape, pieceRow + 1, pieceCol)) {
        pieceRow++;
    }
    lockAndContinue();
}


// ============================================================
// FEATURE 5 - CLEARING LINES
// ============================================================

// Removes every full row and returns how many were removed
int clearLines() {
    int cleared = 0;        // keeps track of how many rows are cleared
    int r = ROWS - 1;       // r starts from the very bottom row

    while (r >= 0) {
        // check if row r is full
        bool full = true;
        for (int c = 0; c < COLS; c++) {
            if (board[r][c] == 0) {
                full = false;
            }
        }

        if (full) {
            // move every row above it down by one
            for (int row = r; row > 0; row--) {
                for (int c = 0; c < COLS; c++) {
                    board[row][c] = board[row - 1][c];
                }
            }

            // top row becomes empty
            for (int c = 0; c < COLS; c++) {
                board[0][c] = 0;
            }

            cleared++;
            // no r-- here: the row that just moved down into r could be full too
        }
        else {
            r--;            // only move up when this row was not full
        }
    }

    return cleared;
}

// Gives points for the number of rows cleared at once (100/300/500/800)
// then updates lines, level and speed
void addScore(int cleared) {
    if (cleared == 0) {     // nothing cleared, nothing to do
        return;
    }

    score += LINE_POINTS[cleared];
    lines += cleared;
    level = lines / LINES_PER_LEVEL + 1;
    updateSpeed();
}


// ============================================================
// FEATURE 6 - SCORE, LEVELS AND GAME OVER
// ============================================================

// level 1 is 30 frames per drop, then 25, 20 and so on, but never below 5
void updateSpeed()
{
    fallDelay = START_DELAY - (level - 1) * DELAY_STEP;

    if (fallDelay < MIN_DELAY)
    {
        fallDelay = MIN_DELAY;
    }
}

void endGame()
{
    gameState = GAME_OVER;
    clearSaveFile();        // so a finished game can't be continued
}

// small version of a piece, used for the NEXT box (and the HOLD box)
void drawMiniPiece(RenderWindow& window, int pieceNumber, float x, float y)
{
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (pieces[pieceNumber][r][c] == '#')
            {
                RectangleShape square({ 18.f, 18.f });
                square.setFillColor(colors[pieceNumber + 1]);
                square.setPosition({ x + c * 20.f, y + r * 20.f });
                window.draw(square);
            }
        }
    }
}

// Score, lines, level and the next piece
void drawSidePanel(RenderWindow& window)
{
    drawText(window, "SCORE", PANEL_X, 30, 22);
    drawText(window, to_string(score), PANEL_X, 58, 28, Color(255, 255, 0));

    drawText(window, "LINES", PANEL_X, 110, 22);
    drawText(window, to_string(lines), PANEL_X, 138, 28, Color(255, 255, 0));

    drawText(window, "LEVEL", PANEL_X, 190, 22);
    drawText(window, to_string(level), PANEL_X, 218, 28, Color(255, 255, 0));

    drawText(window, "NEXT", PANEL_X, 275, 22);
    drawMiniPiece(window, nextPiece, PANEL_X, 310);
}


// ============================================================
// FEATURE 7 - MENU AND GAME STATES
// (the switch(gameState) blocks are in handleInput and drawGame above)
// ============================================================

// New Game always starts fresh
void startNewGame() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            board[r][c] = 0;
        }
    }

    score = 0;
    lines = 0;
    level = 1;
    heldPiece = -1;
    canHold = true;
    updateSpeed();
    nextPiece = rand() % 7;
    gameState = PLAYING;
    spawnPiece();
}

// Menu: Up/Down move the choice, Enter selects it
void handleMenuInput(RenderWindow& window) {
    switch (pressedKey) {
    case KEY_UP:
        menuChoice = (menuChoice + 2) % 3;   // 0 wraps to 2
        showNoSave = false;
        break;

    case KEY_DOWN:
        menuChoice = (menuChoice + 1) % 3;   // 2 wraps to 0
        showNoSave = false;
        break;

    case KEY_ENTER:
        if (menuChoice == 0) {
            startNewGame();
        }
        else if (menuChoice == 1) {
            if (loadGame()) {
                heldPiece = -1;
                canHold = true;
                gameState = PLAYING;
                spawnPiece();                // saved NEXT piece starts falling
            }
            else {
                showNoSave = true;           // stay on the menu
            }
        }
        else {
            window.close();
        }
        break;
    }
}

// While playing: each key calls the matching function
void handlePlayingInput() {
    switch (pressedKey) {
    case KEY_LEFT:  moveLeft();   break;
    case KEY_RIGHT: moveRight();  break;
    case KEY_DOWN:  moveDown();   break;
    case KEY_UP:    rotatePiece(); break;
    case KEY_DROP:  hardDrop();   break;
    case KEY_HOLD:  holdPiece();  break;
    case KEY_ESC:
        saveGame();                          // Feature 8
        gameState = MENU;
        menuChoice = 0;
        showNoSave = false;
        break;
    }
}

// Game over screen: Enter deletes the save and goes back to the menu
void handleGameOverInput() {
    if (pressedKey == KEY_ENTER) {
        clearSaveFile();
        gameState = MENU;
        menuChoice = 0;
        showNoSave = false;
    }
}

// Draws text centred horizontally on centerX (used for the menu)
void drawCenteredText(RenderWindow& window, const string& words, float centerX, float y, int size, Color color) {
    if (!fontLoaded) {
        return;
    }
    Text text(font, words, size);
    text.setFillColor(color);
    FloatRect bounds = text.getLocalBounds();
    text.setPosition({ centerX - bounds.position.x - bounds.size.x / 2.f, y });
    window.draw(text);
}

// Background for the menu: purple gradient, warm glow, sparkles and faded blocks
void drawMenuBackground(RenderWindow& window) {
    // vertical gradient: dark plum at the top, deep indigo at the bottom
    const int BANDS = 64;
    float bandHeight = 640.f / BANDS;
    for (int i = 0; i < BANDS; i++) {
        float t = static_cast<float>(i) / (BANDS - 1);
        Color c(static_cast<unsigned char>(48 - 12 * t),
            static_cast<unsigned char>(14 + 6 * t),
            static_cast<unsigned char>(62 + 10 * t));
        RectangleShape band({ 520.f, bandHeight + 1.f });
        band.setFillColor(c);
        band.setPosition({ 0.f, i * bandHeight });
        window.draw(band);
    }

    // soft orange glow in the centre: stacked circles with low opacity
    for (int i = 0; i < 10; i++) {
        float radius = 260.f - i * 24.f;
        CircleShape glow(radius);
        glow.setOrigin({ radius, radius });
        glow.setPosition({ 260.f, 300.f });
        glow.setFillColor(Color(255, 140, 60, 14));
        window.draw(glow);
    }

    // faint grid lines
    for (int x = 0; x <= 520; x += 40) {
        RectangleShape line({ 1.f, 640.f });
        line.setFillColor(Color(255, 255, 255, 12));
        line.setPosition({ static_cast<float>(x), 0.f });
        window.draw(line);
    }
    for (int y = 0; y <= 640; y += 40) {
        RectangleShape line({ 520.f, 1.f });
        line.setFillColor(Color(255, 255, 255, 12));
        line.setPosition({ 0.f, static_cast<float>(y) });
        window.draw(line);
    }

    // small gold sparkles
    float sparkX[8] = { 90.f, 210.f, 330.f, 440.f, 60.f, 395.f, 150.f, 300.f };
    float sparkY[8] = { 60.f, 40.f, 90.f, 150.f, 380.f, 420.f, 560.f, 610.f };
    for (int i = 0; i < 8; i++) {
        RectangleShape spark({ 4.f, 4.f });
        spark.setFillColor(Color(255, 210, 90, 200));
        spark.setPosition({ sparkX[i], sparkY[i] });
        window.draw(spark);
    }

    // faded tetromino blocks in the corners
    float decoX[10] = { 28.f, 436.f, 56.f, 412.f, 18.f, 470.f, 440.f, 30.f, 400.f, 470.f };
    float decoY[10] = { 470.f, 110.f, 540.f, 520.f, 250.f, 330.f, 210.f, 380.f, 60.f, 560.f };
    int decoPiece[10] = { 1, 3, 5, 2, 4, 6, 7, 1, 3, 4 };
    for (int i = 0; i < 10; i++) {
        Color c = colors[decoPiece[i]];
        c.a = 60;                              // faded so the menu text stands out
        RectangleShape block({ 22.f, 22.f });
        block.setFillColor(c);
        block.setPosition({ decoX[i], decoY[i] });
        window.draw(block);
    }
}

// Main menu: title, team line, a panel with the three options, and a footer
void drawMenu(RenderWindow& window) {
    drawMenuBackground(window);

    // title with a dark shadow behind it
    drawCenteredText(window, "TETRIS", 263.f, 73.f, 64, Color(0, 0, 0, 180));
    drawCenteredText(window, "TETRIS", 260.f, 70.f, 64, Color(255, 190, 50));

    drawCenteredText(window, "Project by the goats", 260.f, 165.f, 18, Color(150, 150, 160));
    drawCenteredText(window, "Team Name: 2 Majors 1 Minor", 260.f, 192.f, 16, Color(255, 220, 60));

    // thin cyan line under the title
    RectangleShape accent({ 200.f, 2.f });
    accent.setFillColor(Color(255, 190, 50));
    accent.setPosition({ 160.f, 224.f });
    window.draw(accent);

    // panel shadow, then the panel
    RectangleShape panelShadow({ 260.f, 200.f });
    panelShadow.setFillColor(Color(0, 0, 0, 120));
    panelShadow.setPosition({ 136.f, 262.f });
    window.draw(panelShadow);

    RectangleShape panel({ 260.f, 200.f });
    panel.setFillColor(Color(28, 30, 42, 235));
    panel.setOutlineColor(Color(90, 200, 220));
    panel.setOutlineThickness(2.f);
    panel.setPosition({ 130.f, 256.f });
    window.draw(panel);

    // the three options, with a highlight behind the selected one
    string options[3] = { "New Game", "Continue", "Exit" };
    for (int i = 0; i < 3; i++) {
        float y = 284.f + i * 60.f;

        if (i == menuChoice) {
            RectangleShape highlight({ 220.f, 44.f });
            highlight.setFillColor(Color(255, 220, 60, 45));
            highlight.setOutlineColor(Color(255, 220, 60));
            highlight.setOutlineThickness(1.f);
            highlight.setPosition({ 150.f, y - 8.f });
            window.draw(highlight);

            drawCenteredText(window, options[i], 260.f, y, 28, Color(255, 220, 60));
        }
        else {
            drawCenteredText(window, options[i], 260.f, y, 28, Color(230, 230, 235));
        }
    }

    // message under the panel
    if (showNoSave) {
        drawCenteredText(window, "No saved game", 260.f, 470.f, 18, Color(255, 80, 80));
    }

    // footer hint
    drawCenteredText(window, "Up/Down: choose    Enter: select", 260.f, 600.f, 14, Color(120, 120, 130));
}

void drawPlaying(RenderWindow& window) {
    drawBoard(window);
    drawShadow(window);       // Bonus: outline goes under the piece
    drawPiece(window);
    drawSidePanel(window);
    drawHoldBox(window);      // Bonus: the held piece box
}

void drawGameOver(RenderWindow& window) {
    drawBoard(window);
    drawSidePanel(window);

    // dark see-through layer over the board
    RectangleShape shade({ 520.f, 640.f });
    shade.setPosition({ 0.f, 0.f });
    shade.setFillColor(Color(0, 0, 0, 180));
    window.draw(shade);

    drawText(window, "GAME OVER", 130, 240, 44, Color(255, 0, 0));
    drawText(window, "Final score: " + to_string(score), 150, 310, 26);
    drawText(window, "Press Enter", 170, 360, 22, Color(200, 200, 200));
}


// ============================================================
// FEATURE 8 - SAVE AND CONTINUE
// ============================================================

// File format:
// line 1: score lines level
// line 2: next piece (0 to 6)
// lines 3-22: the 20 board rows, 10 numbers each
// (the falling piece is NOT saved)
void saveGame()
{
    ofstream fout("savegame.txt");
    if (!fout)
        return;

    fout << score << " " << lines << " " << level << "\n";
    fout << nextPiece << "\n";

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            fout << board[r][c] << " ";
        }
        fout << "\n";
    }

    fout.close();
}

// Returns false if there is no saved game (file missing or damaged)
bool loadGame()
{
    ifstream fin("savegame.txt");
    if (!fin)
        return false;

    int tScore, tLines, tLevel, tNext;
    if (!(fin >> tScore >> tLines >> tLevel))
        return false;               // empty or damaged file
    if (!(fin >> tNext) || tNext < 0 || tNext > 6)
        return false;

    // read into temporary variables first
    int tBoard[ROWS][COLS];
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            fin >> tBoard[r][c];
        }
    }
    if (fin.fail())
        return false;               // board was cut short

    // only copy into the game after everything has been read successfully
    score = tScore;
    lines = tLines;
    level = tLevel;
    nextPiece = tNext;
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            board[r][c] = tBoard[r][c];
        }
    }

    updateSpeed();                  // fall speed matches the loaded level
    fin.close();
    return true;
}

// Empties savegame.txt (opening with ofstream wipes the file)
void clearSaveFile()
{
    ofstream fout("savegame.txt");
    fout.close();
}


// ============================================================
// BONUS - SHADOW AND HOLD
// ============================================================

// Finds the row where the falling piece would land if dropped straight down
int getShadowRow() {
    int row = pieceRow;                              // copy so pieceRow stays untouched
    while (canPlace(shape, row + 1, pieceCol)) {
        row++;
    }
    return row;
}

// Draws an outline of the piece at its landing spot
void drawShadow(RenderWindow& window) {
    int shadowRow = getShadowRow();

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (shape[r][c] == '#') {
                RectangleShape outline({ CELL - 2, CELL - 2 });
                outline.setFillColor(Color(0, 0, 0, 0));
                outline.setOutlineColor(colors[currentPiece + 1]);
                outline.setOutlineThickness(2.f);
                outline.setPosition({ BOARD_X + (pieceCol + c) * CELL + 1,
                                      BOARD_Y + (shadowRow + r) * CELL + 1 });
                window.draw(outline);
            }
        }
    }
}

// Shows the held piece in the side panel
void drawHoldBox(RenderWindow& window) {
    drawText(window, "HOLD", PANEL_X, 400, 22);
    if (heldPiece != -1) {
        drawMiniPiece(window, heldPiece, PANEL_X, 435);
    }
}

// Swaps the falling piece with the held piece (or stores it if the hold is empty).
// Only once per piece: canHold is set back to true when the next piece spawns.
void holdPiece() {
    if (!canHold) {
        return;
    }

    if (heldPiece == -1) {
        heldPiece = currentPiece;
        spawnPiece();                  // starts a new piece from the NEXT slot
    }
    else {
        int temp = currentPiece;
        currentPiece = heldPiece;
        heldPiece = temp;

        loadShape(currentPiece);
        pieceRow = START_ROW;
        pieceCol = START_COL;
        frameCounter = 0;

        if (!canPlace(shape, pieceRow, pieceCol)) {
            endGame();
            return;
        }
    }

    canHold = false;                   // no more holds until the next piece
}