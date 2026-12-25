#define _CRT_SECURE_NO_WARNINGS
// Circuit Cascade - Phase 3 - Functions and high scores
#include<iostream>
#include<iomanip>
#include<cstring>
#include<cstdlib>
#include<ctime>
#include<fstream>
#include<cstdio>
using namespace std;
// ============================================================================
//  CIRCUIT CASCADE  -  STARTER DATA (constants and tables only, no logic)
//  Paste this above main(). Do not change the values.
// ============================================================================
// ---------- Board ----------
const int ROWS = 8;
const int COLS = 8;
const int CELLS = ROWS * COLS;          // 64
// ---------- Tile types ----------
const int STRAIGHT = 0;
const int CORNER = 1;
const int TEE = 2;                 // T-junction
const int CROSS = 3;
const int SOURCE = 4;                 // fixed
const int BATTERY = 5;                 // fixed
const int TILE_TYPES = 6;
const char TILE_CODE[TILE_TYPES] = { 'I', 'L', 'T', 'X', 'S', 'B' };
// ---------- Directions ----------
const int DIRS = 4;
const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;
const int ROW_STEP[DIRS] = { -1, 0, 1, 0 };
const int COL_STEP[DIRS] = { 0, 1, 0, -1 };
const char DIR_LETTER[DIRS] = { 'U', 'R', 'D', 'L' };
// Open sides of each tile at rotation 0, in the order UP, RIGHT, DOWN, LEFT.
// A tile with rotation rot is open toward dir when BASE_OPEN[type][(dir - rot + 4) % 4] is true.
const bool BASE_OPEN[TILE_TYPES][DIRS] = {
	{ true,  false, true,  false },   // STRAIGHT (rotation 0 = vertical)
	{ true,  true,  false, false },   // CORNER   (rotation 0 = up and right)
	{ true,  true,  true,  false },   // TEE      (rotation 0 = closed on the left)
	{ true,  true,  true,  true  },   // CROSS
	{ true,  true,  true,  true  },   // SOURCE
	{ true,  true,  true,  true  }    // BATTERY
};
// ---------- Random tiles: chance out of 100 for STRAIGHT, CORNER, TEE, CROSS ----------
const int GEN_WEIGHT[4] = { 30, 35, 25, 10 };
// ---------- Rules ----------
const int MAX_STAGES = 10;         // at most 10 cascade stages after one move
const int MAX_MULTIPLIER = 3;          // stage multiplier: 1, 2, then 3 at most
const int POINTS_PER_TILE = 10;
const int POINTS_BATTERY = 100;
const int BONUS_PER_MOVE = 10;         // victory bonus for each move left
const int START_TRIES = 500;        // attempts to build a start board with no circuit
// ---------- Levels ----------
const int LEVELS = 3;
const char LEVEL_NAME[LEVELS][20] = { "First Spark", "Twin Cells", "Power Grid" };
const int LEVEL_MOVES[LEVELS] = { 25, 22, 20 };
const int LEVEL_TARGET[LEVELS] = { 400, 1000, 1800 };
const int LEVEL_HINTS[LEVELS] = { 3, 3, 2 };
// '?' = random tile, 'S' = source, 'B' = battery
const char LEVEL_LAYOUT[LEVELS][ROWS][COLS + 1] = {
	{ "????????", "????????", "????????", "S??????B", "????????", "????????", "????????", "????????" },
	{ "???????B", "????????", "????????", "????????", "S???????", "????????", "????????", "???????B" },
	{ "B??????B", "????????", "????????", "???S????", "????????", "????????", "????????", "???B????" }
};
// ---------- High scores ----------
const int MAX_SCORES = 5;
const int NAME_SIZE = 21;              // 20 characters + '\0'
// ---------- Text input ----------
const int LINE_SIZE = 200;
const int MAX_TOKENS = 6;
const int TOKEN_SIZE = 20;
// ---------- Test boards (for testing only) ----------
// Set DEV_TEST to 1, 2, 3 or 4 to start every level with test board V1 to V4
// instead of random tiles. Set it back to 0 before you submit.
// Each cell is 2 characters: the tile code, then its rotation (0 to 3).
const int DEV_TEST = 0;
const char TEST_BOARD[4][ROWS][2 * COLS + 1] = {
	{ // V1
		"I0I2I2L1T0T1L3X2",
		"T3L2I0L3L3L1T1L1",
		"I1L1I2T1L3X2T2L3",
		"S0I1I1I0I1I1I1B0",
		"L1L1T2X3L2X3L1L2",
		"T0L0I0I0L1T0X1L1",
		"I0L0I2L1L0I0I0I0",
		"L2I1X1T0L0L1I0L0" },
	{ // V2
		"I0I2I2L1T0T1L3X2",
		"T3L2I0L3L3L1T1L1",
		"I1L1I2I1L3X2T2L3",
		"S0I1I1I0I1I1I1B0",
		"L1L1T2X3L2X3L1L2",
		"T0L0I0I0L1T0X1L1",
		"I0L0I2L1L0I0I0I0",
		"L2I1X1T0L0L1I0L0" },
	{ // V3
		"L3T3L3L3I1L3B0L1",
		"I3X3T1X3L1I2I0X3",
		"I3X3L0I1L3I1I0L3",
		"S0I1I1I0I1I1T2T3",
		"I3T1T3L0L1T2I0X1",
		"I1L0T3L2T0I1I0I0",
		"I1L2L1T0I2I3I0X1",
		"T1T1I0T3L2I0B0L1" },
	{ // V4
		"T0L3T0I3L2T1I3B0",
		"L2I3I2L3L2L1T2T2",
		"I3X1L3I0L1I2T2X1",
		"L3L3I2L1I3L0I3L0",
		"S0I1L1T1I0L1I2L3",
		"L1T2I0I2L2I1X1L2",
		"L3I1L3L2L0L3L1L3",
		"T1X2T3T3I1L3L1L2" }
};

// ---------- Phase 3 constants ----------
const char SCORE_FILE[] = "highscores.txt";
const int FREE_COMMAND = 0;
const int LEGAL_MOVE = 1;
const int QUIT_LEVEL = 2;
const int END_INPUT = 3;
const int LEVEL_WON = 1;
const int LEVEL_LOST = 0;
const int LEVEL_QUIT = -1;

// ===== Function prototypes (D1: input) =====
bool readLine(char line[], bool& tooLong);
void trimSpaces(char text[]);
void toUpperText(char text[]);
int splitTokens(const char line[], char tokens[][TOKEN_SIZE], bool& tooLong);
bool parseInt(const char text[], int& value);
bool isValidName(const char name[]);
bool readPlayerName(char name[]);
int readMenuChoice(int low, int high, bool levelMenu);
int parseDirection(const char token[]);

// ===== D2 and D5: board and connected network =====
bool isInside(int row, int col);
bool opensToward(int tileType, int tileRotation, int direction);
bool isConnected(const int tileType[][COLS], const int tileRotation[][COLS], int row, int col, int direction);
void randomTile(int& tileType, int& tileRotation);
void copyBoard(const int tileType[][COLS], const int tileRotation[][COLS], int trialType[][COLS], int trialRot[][COLS]);
void fillBoard(int level, int testIndex, int tileType[][COLS], int tileRotation[][COLS]);
bool startLevel(int level, int tileType[][COLS], int tileRotation[][COLS]);
int findNetwork(const int tileType[][COLS], const int tileRotation[][COLS], bool powered[][COLS], int& poweredBatteries);

// ===== D4, D6 and D7: moves, cascades and hints =====
bool sameShape(int type1, int rot1, int type2, int rot2);
bool checkRotate(const int tileType[][COLS], int row, int col, char message[]);
bool checkSwap(const int tileType[][COLS], const int tileRotation[][COLS], int row, int col, int direction, char message[]);
void doRotate(int tileRotation[][COLS], int row, int col);
void doSwap(int tileType[][COLS], int tileRotation[][COLS], int row, int col, int direction);
void replacePowered(int tileType[][COLS], int tileRotation[][COLS], const bool powered[][COLS]);
void showStage(int stage, int poweredTiles, int multiplier, int poweredBatteries, int points, bool useColours);
int resolveCascades(int tileType[][COLS], int tileRotation[][COLS], int& score, int& bestStage, bool useColours);
int tryHintMove(const int tileType[][COLS], const int tileRotation[][COLS], int row, int col, int moveKind, int& poweredBatteries);
void formatHint(int row, int col, int moveKind, int size, bool circuit, char message[]);
bool findHint(const int tileType[][COLS], const int tileRotation[][COLS], char message[]);
bool applyMoveCommand(const char tokens[][TOKEN_SIZE], int count, bool tooLong, bool rotate, int tileType[][COLS], int tileRotation[][COLS], char message[]);
int confirmQuit(char message[]);
int handleCommand(const char line[], int tileType[][COLS], int tileRotation[][COLS], int& hintsLeft, char message[], bool& messageError, bool& hintMessage);

// ===== D3: console display =====
void setColour(bool enabled, const char colour[]);
void makeCellText(int tile, int rotation, bool powered, int part, char cell[]);
int armAt(int part, int position);
void colourCell(int tile, bool powered, int arm, bool connected, bool useColours);
void drawCell(const int tileType[][COLS], const int tileRotation[][COLS], const bool powered[][COLS], int row, int col, int part, bool useColours);
void showColumnNumbers(bool useColours);
void displayBoard(const int tileType[][COLS], const int tileRotation[][COLS], bool useColours);
void displayScreen(int level, const char name[], int movesLeft, int score, int hintsLeft,
	const int tileType[][COLS], const int tileRotation[][COLS], const char message[],
	bool messageError, bool hintMessage, bool useColours);
void showHelp(bool detailed);
void showHowToPlay();
void showMainMenu();
void showLevelMenu();
void showWelcome(bool useColours);

// ===== D7: high scores, and Phase 3 file handling =====
bool addHighScore(char highNames[][NAME_SIZE], int highScores[], int highLevels[], int& count,
	const char name[], int score, int level);
void showHighScores(const char highNames[][NAME_SIZE], const int highScores[], const int highLevels[], int count);
bool readScoreEntry(ifstream& in, char name[], int& score, int& level);
bool loadHighScores(char highNames[][NAME_SIZE], int highScores[], int highLevels[], int& count);
void saveHighScores(const char highNames[][NAME_SIZE], const int highScores[], const int highLevels[], int count);

// ===== D0: game control =====
int finishLevel(int level, int movesLeft, int score, int bestStage, int cascades,
	const int tileType[][COLS], const int tileRotation[][COLS], bool useColours, int& finalScore);
int playLevel(int level, const char name[], int& finalScore, bool useColours);
void runMainMenu(const char name[], char highNames[][NAME_SIZE], int highScores[], int highLevels[], int& count, bool useColours);

// Load scores, get the player name and open the menu. Return 0 on exit.
int main()
{
	srand((unsigned)time(0));
#ifdef _WIN32
	system("cls");
#endif
	bool useColours = true; // Set false if ANSI colours are not supported.
	char name[NAME_SIZE];
	char highNames[MAX_SCORES][NAME_SIZE];
	int highScores[MAX_SCORES], highLevels[MAX_SCORES];
	int count = 0;

	if (!loadHighScores(highNames, highScores, highLevels, count)) {
		cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table.\n";
	}

	showWelcome(useColours);
	if (!readPlayerName(name)) {
		return 0;
	}
	cout << "Welcome, " << name << "!\n";
	runMainMenu(name, highNames, highScores, highLevels, count, useColours);
	return 0;
}

// D1 - INPUT FUNCTIONS

// Reads a full input line. Returns false at EOF; tooLong reports overflow.
bool readLine(char line[], bool& tooLong) {
	tooLong = false;
	cin.getline(line, LINE_SIZE);
	if (cin.fail()) {
		if (cin.eof() || cin.bad()) {
			return false;
		}
		cin.clear();
		cin.ignore(1000, '\n');
		tooLong = true;
	}
	return true;
}

// Removes spaces at the beginning and end of text in place.
void trimSpaces(char text[]) {
	int start = 0;
	int end = (int)strlen(text) - 1;
	while (text[start] == ' ') {
		start++;
	}
	while (end >= start && text[end] == ' ') {
		end--;
	}
	int length = end - start + 1;
	for (int i = 0; i < length; i++) {
		text[i] = text[start + i];
	}
	text[length] = '\0';
}

// Changes lowercase English letters to uppercase in the given text.
void toUpperText(char text[]) {
	for (int i = 0; text[i] != '\0'; i++) {
		if (text[i] >= 'a' && text[i] <= 'z') {
			text[i] = (char)(text[i] - 'a' + 'A');
		}
	}
}

// Splits line into words; returns their count and reports long input.
int splitTokens(const char line[], char tokens[][TOKEN_SIZE], bool& tooLong) {
	int count = 0, pos = 0;
	tooLong = false;
	while (line[pos] != '\0') {
		while (line[pos] == ' ') {
			pos++;
		}
		if (line[pos] == '\0') {
			break;
		}
		int length = 0;
		while (line[pos] != '\0' && line[pos] != ' ') {
			if (count < MAX_TOKENS && length < TOKEN_SIZE - 1) {
				tokens[count][length] = line[pos];
			}
			else {
				tooLong = true;
			}
			length++;
			pos++;
		}
		if (count < MAX_TOKENS) {
			int end = length;
			if (end >= TOKEN_SIZE) {
				end = TOKEN_SIZE - 1;
			}
			tokens[count][end] = '\0';
		}
		count++;
	}
	return count;
}

// Converts digits to a nonnegative int. Rejects letters and overflow.
bool parseInt(const char text[], int& value) {
	const int maxInt = 2147483647; // Largest 32-bit signed int in Visual Studio.
	value = 0;
	if (text[0] == '\0') {
		return false;
	}
	for (int i = 0; text[i] != '\0'; i++) {
		if (text[i] < '0' || text[i] > '9') {
			return false;
		}
		int digit = text[i] - '0';
		if (value > (maxInt - digit) / 10) {
			return false;
		}
		value = value * 10 + digit;
	}
	return true;
}

// Checks length, letters, special characters and spaces using Phase 2 rules.
bool isValidName(const char name[]) {
	int length = (int)strlen(name);
	if (length < 1 || length >= NAME_SIZE) {
		return false;
	}
	if (name[0] == ' ' || name[length - 1] == ' ') {
		return false;
	}

	int letters = 0;
	for (int i = 0; i < length; i++) {
		char ch = name[i];
		if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')) {
			letters++;
		}
		else if (ch != ' ' && (ch < '0' || ch > '9')) {
			return false;
		}
	}
	return letters > 0;
}

// Repeats the name prompt; copies a valid name and returns true.
bool readPlayerName(char name[]) {
	char line[LINE_SIZE];
	bool tooLong;
	do {
		cout << "Enter your name: ";
		if (!readLine(line, tooLong)) {
			return false;
		}
		if (!tooLong && isValidName(line)) {
			strcpy(name, line);
			return true;
		}
		cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter.\n";
	} while (true);
}

// Reads a menu number in the given range; returns -1 at EOF.
int readMenuChoice(int low, int high, bool levelMenu) {
	char line[LINE_SIZE];
	bool tooLong;
	int choice;
	while (true) {
		if (levelMenu) {
			showLevelMenu();
		}
		else {
			showMainMenu();
		}
		cout << "Choice: ";
		if (!readLine(line, tooLong)) {
			return -1;
		}
		trimSpaces(line);
		if (tooLong || !parseInt(line, choice)) {
			cout << "Please type a number.\n";
		}
		else if (choice < low || choice > high) {
			cout << "Please choose a number from " << low << " to " << high << ".\n";
		}
		else {
			return choice;
		}
	}
}

// Converts the uppercase direction token to its direction index, or -1.
int parseDirection(const char token[]) {
	if (strcmp(token, "U") == 0 || strcmp(token, "UP") == 0) {
		return UP;
	}
	if (strcmp(token, "R") == 0 || strcmp(token, "RIGHT") == 0) {
		return RIGHT;
	}
	if (strcmp(token, "D") == 0 || strcmp(token, "DOWN") == 0) {
		return DOWN;
	}
	if (strcmp(token, "L") == 0 || strcmp(token, "LEFT") == 0) {
		return LEFT;
	}
	return -1;
}

// D2, D5 - BOARD AND NETWORK

// Returns true when the zero-based row and column are inside the board.
bool isInside(int row, int col) {
	return row >= 0 && row < ROWS && col >= 0 && col < COLS;
}

// Returns whether a rotated tile has an arm in the given direction.
bool opensToward(int tileType, int tileRotation, int direction) {
	return BASE_OPEN[tileType][(direction - tileRotation + DIRS) % DIRS];
}

// Checks the shared side of a cell and its neighbour; board is read-only.
bool isConnected(const int tileType[][COLS], const int tileRotation[][COLS], int row, int col, int direction) {
	int nextRow = row + ROW_STEP[direction];
	int nextCol = col + COL_STEP[direction];
	if (!isInside(row, col) || !isInside(nextRow, nextCol)) {
		return false;
	}
	int opposite = (direction + 2) % DIRS;
	return opensToward(tileType[row][col], tileRotation[row][col], direction) &&
		opensToward(tileType[nextRow][nextCol], tileRotation[nextRow][nextCol], opposite);
}

// Generates one wire and its rotation according to the starter weights.
void randomTile(int& tileType, int& tileRotation) {
	const int straightLimit = GEN_WEIGHT[STRAIGHT];
	const int cornerLimit = straightLimit + GEN_WEIGHT[CORNER];
	const int teeLimit = cornerLimit + GEN_WEIGHT[TEE];

	int pick = rand() % 100;
	if (pick < straightLimit) {
		tileType = STRAIGHT;
	}
	else if (pick < cornerLimit) {
		tileType = CORNER;
	}
	else if (pick < teeLimit) {
		tileType = TEE;
	}
	else {
		tileType = CROSS;
	}
	tileRotation = rand() % DIRS;
}

// Copies both arrays to a temporary board without changing the original.
void copyBoard(const int tileType[][COLS], const int tileRotation[][COLS], int trialType[][COLS], int trialRot[][COLS]) {
	for (int row = 0; row < ROWS; row++) {
		for (int col = 0; col < COLS; col++) {
			trialType[row][col] = tileType[row][col];
			trialRot[row][col] = tileRotation[row][col];
		}
	}
}

// Fills a board from the selected level or a fixed test board (index 0-3).
void fillBoard(int level, int testIndex, int tileType[][COLS], int tileRotation[][COLS]) {
	for (int row = 0; row < ROWS; row++) {
		for (int col = 0; col < COLS; col++) {
			if (testIndex >= 0 && testIndex < 4) {
				tileType[row][col] = STRAIGHT;
				for (int t = 0; t < TILE_TYPES; t++) {
					if (TEST_BOARD[testIndex][row][2 * col] == TILE_CODE[t]) {
						tileType[row][col] = t;
						break;
					}
				}
				tileRotation[row][col] = TEST_BOARD[testIndex][row][2 * col + 1] - '0';
			}
			else if (LEVEL_LAYOUT[level][row][col] == 'S') {
				tileType[row][col] = SOURCE;
				tileRotation[row][col] = 0;
			}
			else if (LEVEL_LAYOUT[level][row][col] == 'B') {
				tileType[row][col] = BATTERY;
				tileRotation[row][col] = 0;
			}
			else {
				randomTile(tileType[row][col], tileRotation[row][col]);
			}
		}
	}
}

// Creates a starting board with no circuit; returns false after START_TRIES.
bool startLevel(int level, int tileType[][COLS], int tileRotation[][COLS]) {
	int testIndex = DEV_TEST;
	if (testIndex >= 1 && testIndex <= 4) {
		testIndex--;
		fillBoard(level, testIndex, tileType, tileRotation);
		return true;
	}
	bool powered[ROWS][COLS];
	int poweredBatteries;
	for (int attempt = 0; attempt < START_TRIES; attempt++) {
		fillBoard(level, -1, tileType, tileRotation);
		findNetwork(tileType, tileRotation, powered, poweredBatteries);
		if (poweredBatteries == 0) {
			return true;
		}
	}
	return false;
}

// Follows connected wires using two queue arrays.
// Returns powered wire count; sets powered cells and battery count by reference.
int findNetwork(const int tileType[][COLS], const int tileRotation[][COLS], bool powered[][COLS], int& poweredBatteries) {
	int queueRow[CELLS], queueCol[CELLS];
	int front = 0, rear = 0, poweredTiles = 0;
	poweredBatteries = 0;

	for (int row = 0; row < ROWS; row++) {
		for (int col = 0; col < COLS; col++) {
			powered[row][col] = false;
			if (tileType[row][col] == SOURCE) {
				powered[row][col] = true;
				queueRow[rear] = row;
				queueCol[rear] = col;
				rear++;
			}
		}
	}
	while (front < rear) {
		int row = queueRow[front];
		int col = queueCol[front];
		front++;
		if (tileType[row][col] == BATTERY) {
			poweredBatteries++;
		}
		else if (tileType[row][col] != SOURCE) {
			poweredTiles++;
		}
		for (int direction = 0; direction < DIRS; direction++) {
			if (!isConnected(tileType, tileRotation, row, col, direction)) {
				continue;
			}
			int nextRow = row + ROW_STEP[direction];
			int nextCol = col + COL_STEP[direction];
			if (!powered[nextRow][nextCol]) {
				powered[nextRow][nextCol] = true; // Mark before adding to the queue.
				queueRow[rear] = nextRow;
				queueCol[rear] = nextCol;
				rear++;
			}
		}
	}
	return poweredTiles;
}

// D4 - VALIDATING AND APPLYING MOVES

// Returns true if two rotated tiles have the same four open sides.
bool sameShape(int type1, int rot1, int type2, int rot2) {
	for (int direction = 0; direction < DIRS; direction++) {
		if (opensToward(type1, rot1, direction) != opensToward(type2, rot2, direction)) {
			return false;
		}
	}
	return true;
}

// Validates a rotation; on failure puts the reason in message.
bool checkRotate(const int tileType[][COLS], int row, int col, char message[]) {
	if (!isInside(row, col)) {
		strcpy(message, "Row and column must be 1 to 8.");
	}
	else if (tileType[row][col] == SOURCE || tileType[row][col] == BATTERY) {
		strcpy(message, "That tile is fixed and cannot be rotated.");
	}
	else if (tileType[row][col] == CROSS) {
		strcpy(message, "A cross looks the same in every direction.");
	}
	else {
		return true;
	}
	return false;
}

// Validates an adjacent swap; on failure puts the reason in message.
bool checkSwap(const int tileType[][COLS], const int tileRotation[][COLS], int row, int col, int direction, char message[]) {
	if (direction < 0 || direction >= DIRS) {
		strcpy(message, "Usage: S row col U/D/L/R");
		return false;
	}
	int nextRow = row + ROW_STEP[direction];
	int nextCol = col + COL_STEP[direction];
	if (!isInside(row, col) || !isInside(nextRow, nextCol)) {
		strcpy(message, "Both tiles must be on the board.");
	}
	else if (tileType[row][col] >= SOURCE || tileType[nextRow][nextCol] >= SOURCE) {
		strcpy(message, "Fixed tiles (S and B) cannot be swapped.");
	}
	else if (sameShape(tileType[row][col], tileRotation[row][col], tileType[nextRow][nextCol], tileRotation[nextRow][nextCol])) {
		strcpy(message, "The two tiles are identical.");
	}
	else {
		return true;
	}
	return false;
}

// Turns an already-validated tile clockwise by one quarter turn.
void doRotate(int tileRotation[][COLS], int row, int col) {
	tileRotation[row][col] = (tileRotation[row][col] + 1) % DIRS;
}

// Swaps type and rotation of an already-validated pair of neighbours.
void doSwap(int tileType[][COLS], int tileRotation[][COLS], int row, int col, int direction) {
	int nextRow = row + ROW_STEP[direction];
	int nextCol = col + COL_STEP[direction];
	int temp = tileType[row][col];
	tileType[row][col] = tileType[nextRow][nextCol];
	tileType[nextRow][nextCol] = temp;

	temp = tileRotation[row][col];
	tileRotation[row][col] = tileRotation[nextRow][nextCol];
	tileRotation[nextRow][nextCol] = temp;
}

// Checks and performs R/S commands. Returns true only for an accepted move.
bool applyMoveCommand(const char tokens[][TOKEN_SIZE], int count, bool tooLong, bool rotate,
	int tileType[][COLS], int tileRotation[][COLS], char message[]) {
	int row = 0, col = 0, direction = -1;
	if (!tooLong && count == 4) {
		direction = parseDirection(tokens[3]);
	}
	if (tooLong || (rotate && count != 3) || (!rotate && (count != 4 || direction < 0)) ||
		!parseInt(tokens[1], row) || !parseInt(tokens[2], col)) {
		if (rotate) {
			strcpy(message, "Usage: R row col");
		}
		else {
			strcpy(message, "Usage: S row col U/D/L/R");
		}
		return false;
	}
	row--;
	col--;
	if (rotate) {
		if (!checkRotate(tileType, row, col, message)) {
			return false;
		}
		doRotate(tileRotation, row, col);
		snprintf(message, LINE_SIZE, "OK. Rotated the tile at row %d, column %d.", row + 1, col + 1);
	}
	else {
		if (!checkSwap(tileType, tileRotation, row, col, direction, message)) {
			return false;
		}
		doSwap(tileType, tileRotation, row, col, direction);
		snprintf(message, LINE_SIZE, "OK. Swapped row %d, column %d with its neighbour %c.", row + 1, col + 1, DIR_LETTER[direction]);
	}
	return true;
}

// Reads quit confirmation; returns QUIT_LEVEL, FREE_COMMAND or END_INPUT.
int confirmQuit(char message[]) {
	char line[LINE_SIZE];
	bool tooLong;
	cout << "Quit this level? Your score will not be saved. (Y/N): ";
	if (!readLine(line, tooLong)) {
		return END_INPUT;
	}
	trimSpaces(line);
	toUpperText(line);
	if (!tooLong && (strcmp(line, "Y") == 0 || strcmp(line, "YES") == 0)) {
		return QUIT_LEVEL;
	}
	strcpy(message, "OK. Back to the game.");
	return FREE_COMMAND;
}

// Routes a command, updates hints if needed, and returns the command result.
int handleCommand(const char line[], int tileType[][COLS], int tileRotation[][COLS], int& hintsLeft,
	char message[], bool& messageError, bool& hintMessage) {
	char tokens[MAX_TOKENS][TOKEN_SIZE] = {};
	bool tooLong;
	int count = splitTokens(line, tokens, tooLong);
	for (int i = 0; i < count && i < MAX_TOKENS; i++) {
		toUpperText(tokens[i]);
	}
	messageError = true;
	hintMessage = false;
	bool rotate = strcmp(tokens[0], "R") == 0 || strcmp(tokens[0], "ROTATE") == 0;
	bool swap = strcmp(tokens[0], "S") == 0 || strcmp(tokens[0], "SWAP") == 0;
	bool hint = strcmp(tokens[0], "H") == 0 || strcmp(tokens[0], "HINT") == 0;
	bool help = strcmp(tokens[0], "HELP") == 0;
	bool quit = strcmp(tokens[0], "Q") == 0 || strcmp(tokens[0], "QUIT") == 0;
	if (rotate || swap) {
		if (applyMoveCommand(tokens, count, tooLong, rotate, tileType, tileRotation, message)) {
			messageError = false;
			return LEGAL_MOVE;
		}
	}
	else if (hint || help || quit) {
		if (tooLong || count != 1) {
			if (hint) {
				strcpy(message, "Usage: H");
			}
			else if (help) {
				strcpy(message, "Usage: HELP");
			}
			else {
				strcpy(message, "Usage: Q");
			}
		}
		else if (quit) {
			messageError = false;
			return confirmQuit(message);
		}
		else if (help) {
			showHelp(false);
			strcpy(message, "OK. Back to the game.");
			messageError = false;
		}
		else if (hintsLeft == 0) {
			strcpy(message, "No hints left in this level.");
		}
		else {
			hintsLeft--;
			hintMessage = findHint(tileType, tileRotation, message);
			messageError = false;
		}
	}
	else if (count == 0) {
		strcpy(message, "Type a command. HELP shows the list.");
	}
	else {
		strcpy(message, "Unknown command. Type HELP for the list.");
	}
	return FREE_COMMAND;
}

// D6 - CIRCUITS, CASCADES AND POINTS

// Replaces only the powered movable wires; source and batteries stay.
void replacePowered(int tileType[][COLS], int tileRotation[][COLS], const bool powered[][COLS]) {
	for (int row = 0; row < ROWS; row++) {
		for (int col = 0; col < COLS; col++) {
			if (powered[row][col] && tileType[row][col] < SOURCE) {
				randomTile(tileType[row][col], tileRotation[row][col]);
			}
		}
	}
}

// Prints one stage and its complete points calculation.
void showStage(int stage, int poweredTiles, int multiplier, int poweredBatteries, int points, bool useColours) {
	if (stage == 1) {
		setColour(useColours, "\033[1;92m");
		cout << "  CIRCUIT! ";
	}
	else {
		setColour(useColours, "\033[1;95m");
		cout << "  CASCADE! ";
	}
	cout << "Stage " << stage << ": " << poweredTiles << " tiles x "
		<< POINTS_PER_TILE << " x" << multiplier << " + " << poweredBatteries;
	if (poweredBatteries == 1) {
		cout << " battery";
	}
	else {
		cout << " batteries";
	}
	cout << " x " << POINTS_BATTERY << " = " << points << " points";
	setColour(useColours, "\033[0m");
	cout << '\n';
}

// Resolves up to MAX_STAGES; updates score and bestStage, returns stage count.
int resolveCascades(int tileType[][COLS], int tileRotation[][COLS], int& score, int& bestStage, bool useColours) {
	bool powered[ROWS][COLS];
	int poweredBatteries = 0, stage = 0;
	int poweredTiles = findNetwork(tileType, tileRotation, powered, poweredBatteries);
	while (poweredBatteries > 0 && stage < MAX_STAGES) {
		stage++;
		int multiplier = stage;
		if (multiplier > MAX_MULTIPLIER) {
			multiplier = MAX_MULTIPLIER;
		}
		int tilePoints = poweredTiles * POINTS_PER_TILE * multiplier;
		int batteryPoints = poweredBatteries * POINTS_BATTERY;
		int points = tilePoints + batteryPoints;
		score += points;
		if (points > bestStage) {
			bestStage = points;
		}
		showStage(stage, poweredTiles, multiplier, poweredBatteries, points, useColours);
		replacePowered(tileType, tileRotation, powered);
		poweredTiles = findNetwork(tileType, tileRotation, powered, poweredBatteries);
	}
	return stage;
}

// D7 - HINTS

// Tries one legal candidate on a copy. Returns -1 if illegal, else powered tiles.
int tryHintMove(const int tileType[][COLS], const int tileRotation[][COLS], int row, int col, int moveKind, int& poweredBatteries) {
	int direction = RIGHT;
	if (moveKind == 3) {
		direction = DOWN;
	}
	char message[LINE_SIZE];
	if (moveKind == 1) {
		if (!checkRotate(tileType, row, col, message)) {
			return -1;
		}
	}
	else if (!checkSwap(tileType, tileRotation, row, col, direction, message)) {
		return -1;
	}

	int trialType[ROWS][COLS], trialRot[ROWS][COLS];
	bool trialPowered[ROWS][COLS];
	copyBoard(tileType, tileRotation, trialType, trialRot);
	if (moveKind == 1) {
		doRotate(trialRot, row, col);
	}
	else {
		doSwap(trialType, trialRot, row, col, direction);
	}
	return findNetwork(trialType, trialRot, trialPowered, poweredBatteries);
}

// Builds a hint text from a candidate's coordinates and result.
void formatHint(int row, int col, int moveKind, int size, bool circuit, char message[]) {
	char move[2 * TOKEN_SIZE];
	if (moveKind == 1) {
		snprintf(move, sizeof(move), "R %d %d", row + 1, col + 1);
	}
	else {
		char direction = 'R';
		if (moveKind == 3) {
			direction = 'D';
		}
		snprintf(move, sizeof(move), "S %d %d %c", row + 1, col + 1, direction);
	}
	if (circuit) {
		snprintf(message, LINE_SIZE, "Hint: %s completes a circuit.", move);
	}
	else {
		snprintf(message, LINE_SIZE, "Hint: %s grows the powered network to %d tiles.", move, size);
	}
}

// Tests R, right swap, down swap in row-major order, without changing the board.
bool findHint(const int tileType[][COLS], const int tileRotation[][COLS], char message[]) {
	bool powered[ROWS][COLS];
	int poweredBatteries, bestRow = -1, bestCol = -1, bestMoveKind = -1;
	int bestSize = findNetwork(tileType, tileRotation, powered, poweredBatteries);
	for (int row = 0; row < ROWS; row++) {
		for (int col = 0; col < COLS; col++) {
			for (int moveKind = 1; moveKind <= 3; moveKind++) {
				int size = tryHintMove(tileType, tileRotation, row, col, moveKind, poweredBatteries);
				if (size == -1) {
					continue;
				}
				if (poweredBatteries > 0) {
					formatHint(row, col, moveKind, size, true, message);
					return true;
				}
				if (size > bestSize) {
					bestSize = size;
					bestRow = row;
					bestCol = col;
					bestMoveKind = moveKind;
				}
			}
		}
	}
	if (bestMoveKind != -1) {
		formatHint(bestRow, bestCol, bestMoveKind, bestSize, false, message);
		return true;
	}
	strcpy(message, "Hint: no single move helps. Try to build a path toward a battery.");
	return false;
}

// D3 - SCREENS AND COLOURS

// Prints an ANSI code only when colours are enabled.
void setColour(bool enabled, const char colour[]) {
	if (enabled) {
		cout << colour;
	}
}

// Builds the five characters of one tile's top, middle or bottom line.
void makeCellText(int tile, int rotation, bool powered, int part, char cell[]) {
	strcpy(cell, "     ");
	if (part == 0 && opensToward(tile, rotation, UP)) {
		cell[2] = '|';
	}
	else if (part == 2 && opensToward(tile, rotation, DOWN)) {
		cell[2] = '|';
	}
	else if (part == 1) {
		if (tile == SOURCE || tile == BATTERY) {
			cell[2] = TILE_CODE[tile];
		}
		else if (powered) {
			cell[2] = '*';
		}
		else if (tile == STRAIGHT) {
			if (opensToward(tile, rotation, UP)) {
				cell[2] = '|';
			}
			else {
				cell[2] = '-';
			}
		}
		else {
			cell[2] = '+';
		}
		if (opensToward(tile, rotation, LEFT)) {
			cell[0] = cell[1] = '-';
		}
		if (opensToward(tile, rotation, RIGHT)) {
			cell[3] = cell[4] = '-';
		}
	}
}

// Returns the arm drawn at a character position, or -1 for a tile's centre.
int armAt(int part, int position) {
	if (part == 0) {
		return UP;
	}
	if (part == 2) {
		return DOWN;
	}
	if (position < 2) {
		return LEFT;
	}
	if (position > 2) {
		return RIGHT;
	}
	return -1;
}

// Selects a character colour from the tile, power and connection status.
void colourCell(int tile, bool powered, int arm, bool connected, bool useColours) {
	if (arm == -1 && tile == SOURCE) {
		setColour(useColours, "\033[1;97;45m");
	}
	else if (arm == -1 && tile == BATTERY) {
		if (powered) {
			setColour(useColours, "\033[1;30;42m");
		}
		else {
			setColour(useColours, "\033[1;30;46m");
		}
	}
	else if (arm != -1 && !connected) {
		if (powered && tile < SOURCE) {
			setColour(useColours, "\033[1;91m");
		}
		else {
			setColour(useColours, "\033[90m");
		}
	}
	else if (powered) {
		setColour(useColours, "\033[1;93m");
	}
	else {
		setColour(useColours, "\033[97m");
	}
}

// Draws a single five-character line of a tile with its connection colours.
void drawCell(const int tileType[][COLS], const int tileRotation[][COLS], const bool powered[][COLS],
	int row, int col, int part, bool useColours) {
	char cell[6];
	int tile = tileType[row][col];
	makeCellText(tile, tileRotation[row][col], powered[row][col], part, cell);
	for (int k = 0; k < 5; k++) {
		if (cell[k] == ' ' || !useColours) {
			cout << cell[k];
		}
		else {
			int arm = armAt(part, k);
			bool connected = false;
			if (arm != -1) {
				connected = isConnected(tileType, tileRotation, row, col, arm);
			}
			colourCell(tile, powered[row][col], arm, connected, useColours);
			cout << cell[k];
			setColour(useColours, "\033[0m");
		}
	}
}

// Draws the column numbers at the top or bottom of a board.
void showColumnNumbers(bool useColours) {
	cout << "      ";
	setColour(useColours, "\033[1;96m");
	for (int col = 0; col < COLS; col++) {
		cout << "  " << col + 1 << "  ";
	}
	setColour(useColours, "\033[0m");
	cout << '\n';
}

// Finds the powered network and draws all rows and columns of the board.
void displayBoard(const int tileType[][COLS], const int tileRotation[][COLS], bool useColours) {
	bool powered[ROWS][COLS];
	int poweredBatteries;
	findNetwork(tileType, tileRotation, powered, poweredBatteries);
	cout << '\n';
	showColumnNumbers(useColours);
	for (int row = 0; row < ROWS; row++) {
		for (int part = 0; part < 3; part++) {
			if (part == 1) {
				cout << "   ";
				setColour(useColours, "\033[1;96m");
				cout << row + 1;
				setColour(useColours, "\033[0m");
				cout << "  ";
			}
			else {
				cout << "      ";
			}
			for (int col = 0; col < COLS; col++) {
				drawCell(tileType, tileRotation, powered, row, col, part, useColours);
			}
			if (part == 1) {
				cout << "  ";
				setColour(useColours, "\033[1;96m");
				cout << row + 1;
				setColour(useColours, "\033[0m");
			}
			cout << '\n';
		}
	}
	showColumnNumbers(useColours);
	cout << '\n';
}

// Shows the header, board, result of the last command and command prompt.
void displayScreen(int level, const char name[], int movesLeft, int score, int hintsLeft,
	const int tileType[][COLS], const int tileRotation[][COLS], const char message[],
	bool messageError, bool hintMessage, bool useColours) {
	cout << "\n==============================================================\n";
	cout << " LEVEL " << level + 1 << ": " << left << setw(20)
		<< LEVEL_NAME[level] << right << "Player: " << name << '\n';
	cout << " Moves left: " << movesLeft << "/" << LEVEL_MOVES[level] << "    Score: ";
	setColour(useColours, "\033[1;93m");
	cout << score << " / " << LEVEL_TARGET[level];
	setColour(useColours, "\033[0m");
	cout << "    Hints: " << hintsLeft << '\n';
	cout << "==============================================================\n";
	displayBoard(tileType, tileRotation, useColours);

	if (hintMessage) {
		setColour(useColours, "\033[1;96m");
	}
	else if (messageError) {
		setColour(useColours, "\033[1;91m");
	}
	else {
		setColour(useColours, "\033[1;97m");
	}
	cout << " " << message;
	setColour(useColours, "\033[0m");
	cout << "\n\n";
	cout << " Commands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit\n";
	cout << " > ";
}

// Prints the commands and tile symbols for both HELP and How to play.
void showHelp(bool detailed) {
	if (!detailed) {
		const char helpText[] =
			"\nCOMMANDS (capital or small letters both work)\n"
			"  R row col          Rotate clockwise. Example: R 4 2\n"
			"  S row col dir      Swap with a neighbour U, D, L or R. Example: S 4 2 R\n"
			"  H                  Suggest a good move (limited, free)\n"
			"  HELP               Show this list\n"
			"  Q                  Quit the level (asks to confirm)\n"
			"\nSYMBOLS\n"
			"  S = source, B = battery, * = powered wire\n"
			"  | and - = straight wire, + = corner, T-junction or cross\n"
			"  Yellow = powered; white = connected but unpowered; red = dead end.\n"
			"  Two tiles connect only when both have an arm on the shared side.\n";
		cout << helpText;
		return;
	}
	cout << "\nCOMMANDS (capital or small letters both work)\n";
	cout << "  R row col          Rotate a tile a quarter turn clockwise. Example: R 4 2\n";
	cout << "  S row col dir      Swap a tile with its neighbour U, D, L or R. Example: S 4 2 R\n";
	cout << "  H                  Hint: suggests a good move (limited, does not use a move)\n";
	cout << "  HELP               Show this list\n";
	cout << "  Q                  Quit the level (asks to confirm)\n";
	cout << "\nSYMBOLS\n";
	cout << "  S = source (energy starts here)     B = battery (connect it to score)\n";
	cout << "  | and - = straight wire   + = corner, T-junction or cross   * = powered wire\n";
	cout << "  Yellow = powered. White = connected, no power. Red arm = powered but leads nowhere.\n";
	cout << "  Two tiles connect only when BOTH have an arm on the side they share.\n";
}

// Explains the rules and calls the same help screen used during a level.
void showHowToPlay() {
	cout << "\nHOW TO PLAY\n";
	cout << "  The board is an 8 x 8 grid of wire tiles. Energy leaves the source S and\n";
	cout << "  flows along wires. Two tiles connect only when both have an arm on the shared side.\n";
	cout << "  Rotate or swap tiles to build a path from S to a battery B.\n\n";
	cout << "  When a battery is powered you complete a CIRCUIT:\n";
	cout << "    - every powered wire tile is removed and replaced by a new random tile;\n";
	cout << "    - points = tiles x 10 x stage multiplier + 100 for each powered battery;\n";
	cout << "    - if the new tiles form another circuit, it is a CASCADE: the next stage\n";
	cout << "      scores again with a bigger multiplier (x2, then x3 at most), up to 10 stages.\n\n";
	cout << "  Each rotate or swap uses one move. Hints and help are free.\n";
	cout << "  Reach the target score before your moves run out to win the level.\n";
	cout << "  Moves you have left give a bonus of 10 points each.\n";
	showHelp(true);
}

// Displays the main menu without reading any input.
void showMainMenu() {
	cout << "\nMAIN MENU\n";
	cout << "  1  Play a level\n";
	cout << "  2  How to play\n";
	cout << "  3  High scores\n";
	cout << "  0  Exit\n";
}

// Displays the three level choices using the starter data.
void showLevelMenu() {
	cout << "\nCHOOSE A LEVEL\n";
	for (int i = 0; i < LEVELS; i++) {
		cout << "  " << i + 1 << "  " << left << setw(14) << LEVEL_NAME[i]
			<< right << " moves " << setw(2) << LEVEL_MOVES[i]
			<< "  target " << setw(4) << LEVEL_TARGET[i]
			<< "  hints " << LEVEL_HINTS[i] << '\n';
	}
	cout << "  0  Back\n";
}

// Prints the startup title and the objective.
void showWelcome(bool useColours) {
	cout << "==============================================================\n";
	setColour(useColours, "\033[1;93m");
	cout << "   C I R C U I T   C A S C A D E";
	setColour(useColours, "\033[0m");
	cout << "\nConnect the source to the batteries. Trigger cascades.\n";
	cout << "==============================================================\n";
}

// D7 - HIGH SCORES AND PHASE 3 FILE HANDLING

// Inserts a score after equal scores, keeps the highest five, returns true if added.
bool addHighScore(char highNames[][NAME_SIZE], int highScores[], int highLevels[], int& count,
	const char name[], int score, int level) {
	int pos = 0;
	while (pos < count && highScores[pos] >= score) {
		pos++;
	}
	if (pos >= MAX_SCORES) {
		return false;
	}
	if (count < MAX_SCORES) {
		count++;
	}
	for (int i = count - 1; i > pos; i--) {
		strcpy(highNames[i], highNames[i - 1]);
		highScores[i] = highScores[i - 1];
		highLevels[i] = highLevels[i - 1];
	}
	strcpy(highNames[pos], name);
	highScores[pos] = score;
	highLevels[pos] = level;
	return true;
}

// Prints the sorted score table. All three arrays are read-only.
void showHighScores(const char highNames[][NAME_SIZE], const int highScores[], const int highLevels[], int count) {
	cout << "\nHIGH SCORES\n";
	if (count == 0) {
		cout << "No levels completed yet.\n";
		return;
	}
	cout << "\n" << left << setw(6) << "Rank" << setw(NAME_SIZE + 2)
		<< "Name" << setw(10) << "Score" << "Level\n";
	for (int i = 0; i < count; i++)
		cout << left << setw(6) << i + 1 << setw(NAME_SIZE + 2) << highNames[i]
		<< setw(10) << highScores[i] << highLevels[i] << '\n';
	cout << right;
}

// Reads and validates one name line and one score/level line from a file.
bool readScoreEntry(ifstream& in, char name[], int& score, int& level) {
	char line[LINE_SIZE];
	if (!in.getline(line, LINE_SIZE) || !isValidName(line)) {
		return false;
	}
	strcpy(name, line);
	if (!in.getline(line, LINE_SIZE)) {
		return false;
	}

	char tokens[MAX_TOKENS][TOKEN_SIZE] = {};
	bool tooLong;
	int count = splitTokens(line, tokens, tooLong);
	return !tooLong && count == 2 &&
		parseInt(tokens[0], score) && parseInt(tokens[1], level) &&
		level >= 1 && level <= LEVELS;
}

// Loads and sorts scores into temporary arrays first.
// Returns true for a valid or missing file, false for damage (count stays zero).
bool loadHighScores(char highNames[][NAME_SIZE], int highScores[], int highLevels[], int& count) {
	count = 0;
	ifstream in(SCORE_FILE);
	if (!in) {
		return true;
	}

	char line[LINE_SIZE];
	int entries = 0;
	if (!in.getline(line, LINE_SIZE)) {
		return false;
	}
	trimSpaces(line);
	if (!parseInt(line, entries) || entries > MAX_SCORES) {
		return false;
	}

	char tempNames[MAX_SCORES][NAME_SIZE];
	int tempScores[MAX_SCORES], tempLevels[MAX_SCORES], tempCount = 0;
	for (int i = 0; i < entries; i++) {
		char name[NAME_SIZE];
		int score, level;
		if (!readScoreEntry(in, name, score, level)) {
			return false;
		}
		addHighScore(tempNames, tempScores, tempLevels, tempCount, name, score, level);
	}
	// Reject extra non-empty lines rather than accepting a mismatched count.
	while (in.getline(line, LINE_SIZE)) {
		trimSpaces(line);
		if (line[0] != '\0') {
			return false;
		}
	}
	if (!in.eof() || in.bad()) {
		return false;
	}

	// Commit to the actual table only after every check succeeds.
	for (int i = 0; i < tempCount; i++) {
		strcpy(highNames[i], tempNames[i]);
		highScores[i] = tempScores[i];
		highLevels[i] = tempLevels[i];
	}
	count = tempCount;
	return true;
}

// Rewrites the entire score table in the required count/name/score-level format.
void saveHighScores(const char highNames[][NAME_SIZE], const int highScores[], const int highLevels[], int count) {
	ofstream out(SCORE_FILE);
	if (!out) {
		cout << "Warning: could not save highscores.txt.\n";
		return;
	}
	out << count << '\n';
	for (int i = 0; i < count; i++) {
		out << highNames[i] << '\n';
		out << highScores[i] << ' ' << highLevels[i] << '\n';
	}
	out.close();
	if (!out) {
		cout << "Warning: could not save highscores.txt.\n";
	}
}

// D0 - PLAY A LEVEL AND CONTROL THE MENUS

// Shows the final board and summary; assigns finalScore and returns win or loss.
int finishLevel(int level, int movesLeft, int score, int bestStage, int cascades,
	const int tileType[][COLS], const int tileRotation[][COLS], bool useColours, int& finalScore) {
	displayBoard(tileType, tileRotation, useColours);
	if (score >= LEVEL_TARGET[level]) {
		int bonus = movesLeft * BONUS_PER_MOVE;
		cout << " *** LEVEL COMPLETE! ***\n";
		cout << " Score " << score << " + bonus " << bonus << " (" << movesLeft
			<< " moves left x " << BONUS_PER_MOVE << ") = " << score + bonus << '\n';
		cout << " Moves used: " << LEVEL_MOVES[level] - movesLeft
			<< "   Best stage: " << bestStage << " points"
			<< "   Cascades: " << cascades << '\n';
		finalScore = score + bonus;
		return LEVEL_WON;
	}
	cout << " *** OUT OF MOVES ***\n";
	cout << " Final score: " << score << " (target was " << LEVEL_TARGET[level] << ")\n";
	cout << " Best stage: " << bestStage << " points   Cascades: " << cascades << '\n';
	finalScore = score;
	return LEVEL_LOST;
}

// Runs one level; accepted moves alone consume moves and resolve cascades.
// Returns LEVEL_WON, LEVEL_LOST, LEVEL_QUIT or END_INPUT.
int playLevel(int level, const char name[], int& finalScore, bool useColours) {
	int tileType[ROWS][COLS], tileRotation[ROWS][COLS];
	int movesLeft = LEVEL_MOVES[level], hintsLeft = LEVEL_HINTS[level];
	int score = 0, bestStage = 0, cascades = 0;
	finalScore = 0;
	if (!startLevel(level, tileType, tileRotation)) {
		cout << "Could not generate a circuit-free board. Please try again.\n";
		return LEVEL_QUIT;
	}
	char line[LINE_SIZE], message[LINE_SIZE] = "OK. Build a path from S to a battery B.";
	bool messageError = false, hintMessage = false, tooLong;
	while (movesLeft > 0 && score < LEVEL_TARGET[level]) {
		displayScreen(level, name, movesLeft, score, hintsLeft, tileType, tileRotation,
			message, messageError, hintMessage, useColours);
		if (!readLine(line, tooLong)) {
			return END_INPUT;
		}
		if (tooLong) {
			strcpy(message, "Command too long. Try again.");
			messageError = true;
			hintMessage = false;
			continue;
		}
		int result = handleCommand(line, tileType, tileRotation, hintsLeft, message, messageError, hintMessage);
		if (result == END_INPUT) {
			return END_INPUT;
		}
		if (result == QUIT_LEVEL) {
			return LEVEL_QUIT;
		}
		if (result != LEGAL_MOVE) {
			continue;
		}

		movesLeft--;
		int stages = resolveCascades(tileType, tileRotation, score, bestStage, useColours);
		if (stages == 0) {
			strcat(message, " No circuit yet.");
		}
		if (stages >= 2) {
			cascades++;
		}
	}
	return finishLevel(level, movesLeft, score, bestStage, cascades, tileType, tileRotation, useColours, finalScore);
}

// Opens menus, runs levels and saves a high score after each successful insertion.
void runMainMenu(const char name[], char highNames[][NAME_SIZE], int highScores[], int highLevels[], int& count, bool useColours) {
	while (true) {
		int choice = readMenuChoice(0, 3, false);
		switch (choice) {
		case -1:
			return;
		case 0:
			cout << "Goodbye, " << name << "!\n";
			return;
		case 1: {
			int level = readMenuChoice(0, LEVELS, true);
			if (level < 0) {
				return;
			}
			if (level == 0) {
				break;
			}
			int score;
			int result = playLevel(level - 1, name, score, useColours);
			if (result == END_INPUT) {
				return;
			}
			if (result == LEVEL_WON && addHighScore(highNames, highScores, highLevels, count, name, score, level)) {
				cout << " Your score is in the high-score table!\n";
				saveHighScores(highNames, highScores, highLevels, count);
			}
			break;
		}
		case 2:
			showHowToPlay();
			break;
		case 3:
			showHighScores(highNames, highScores, highLevels, count);
			break;
		}
	}
}
