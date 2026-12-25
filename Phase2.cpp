#define _CRT_SECURE_NO_WARNINGS
// Circuit Cascade - Phase 2
#include<iostream>
#include<iomanip>
#include<cstring>
#include<cstdlib>
#include<ctime>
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
int main()
{
	srand((unsigned)time(0));
	// Clear the Windows console once at the start.
#ifdef _WIN32
	system("cls");
#endif
	bool useColours = true; // Set false if the console does not support colours.
	int testIndex = 0;
	bool useTestBoard = false;
	if (DEV_TEST >= 1 && DEV_TEST <= 4) {
		useTestBoard = true;
		testIndex = DEV_TEST - 1;
	}
	// Player and high scores
	char name[NAME_SIZE];
	char line[LINE_SIZE];
	char highNames[MAX_SCORES][NAME_SIZE];
	int highScores[MAX_SCORES], highLevels[MAX_SCORES];
	int scoreCount = 0;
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
	// Name input (D1)
	cout << "==============================================================" << endl;
	if (useColours) {
		cout << "\033[1;93m";
	}
	cout << "   C I R C U I T   C A S C A D E";
	if (useColours) {
		cout << "\033[0m";
	}
	cout << '\n';
	cout << "Connect the source to the batteries. Trigger cascades." << endl;
	cout << "==============================================================" << endl;
	bool validName;
	do {
		int letters = 0, length = 0;
		validName = true;
		cout << "Enter your name: ";
		cin.getline(name, NAME_SIZE);
		if (cin.fail()) {
			if (cin.eof()) {
				return 0;
			}
			// DUPLICATE 1 of 4: discard the rest of the input
			cin.clear();
			cin.ignore(1000, '\n');
			validName = false;
		}
		else {
			for (int i = 0; name[i] != '\0'; i++) {
				char ch = name[i];
				length++;
				if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')) {
					letters++;
				}
				else if (ch != ' ' && (ch < '0' || ch > '9')) {
					validName = false;
				}
			}
			if (length == 0 || letters == 0 || name[0] == ' ' || name[length - 1] == ' ') {
				validName = false;
			}
		}
		if (!validName) {
			cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter.\n";
		}
	} while (!validName);
	cout << "Welcome, " << name << "!\n";
	// Main menu and level menu (D0, D1)
	const int straightLimit = GEN_WEIGHT[STRAIGHT];
	const int cornerLimit = straightLimit + GEN_WEIGHT[CORNER];
	const int teeLimit = cornerLimit + GEN_WEIGHT[TEE];
	bool levelMenu = false;
	while (true) {
		if (!levelMenu) {
			cout << "\nMAIN MENU\n";
			cout << "  1  Play a level\n";
			cout << "  2  How to play\n";
			cout << "  3  High scores\n";
			cout << "  0  Exit\n";
		}
		else {
			cout << "\nCHOOSE A LEVEL\n";
			for (int i = 0; i < LEVELS; i++) {
				cout << "  " << i + 1 << "  " << left << setw(14) << LEVEL_NAME[i]
					<< right << " moves " << setw(2) << LEVEL_MOVES[i]
					<< "  target " << setw(4) << LEVEL_TARGET[i]
					<< "  hints " << LEVEL_HINTS[i] << '\n';
			}
			cout << "  0  Back\n";
		}
		cout << "Choice: ";
		cin.getline(line, LINE_SIZE);
		if (cin.fail()) {
			if (cin.eof()) {
				return 0;
			}
			// DUPLICATE 2 of 4: recover from an overlong line.
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Please type a number.\n";
			continue;
		}
		int i = 0;
		while (line[i] == ' ') {
			i++;
		}
		int choice = 0;
		bool digits = false;
		while (line[i] >= '0' && line[i] <= '9') {
			digits = true;
			// Stop the number growing before it can overflow.
			if (choice <= LEVELS) {
				choice = choice * 10 + line[i] - '0';
			}
			i++;
		}
		while (line[i] == ' ') {
			i++;
		}
		if (!digits || line[i] != '\0') {
			cout << "Please type a number.\n";
			continue;
		}
		if (choice > LEVELS) {
			cout << "Please choose a number from 0 to 3.\n";
			continue;
		}
		if (!levelMenu) {
			switch (choice) {
			case 0:
				cout << "Goodbye, " << name << "!\n";
				return 0;
			case 1:
				levelMenu = true;
				break;
			case 2:
				// How to play (D3)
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
				break;
			case 3:
				// Show high scores (D7)
				cout << "\nHIGH SCORES\n";
				if (scoreCount == 0) {
					cout << "No levels completed yet.\n";
				}
				else {
					cout << "\n" << left << setw(6) << "Rank" << setw(NAME_SIZE + 2)
						<< "Name" << setw(10) << "Score" << "Level\n";
					for (int j = 0; j < scoreCount; j++)
						cout << left << setw(6) << j + 1 << setw(NAME_SIZE + 2) << highNames[j]
						<< setw(10) << highScores[j] << highLevels[j] << '\n';
					cout << right;
				}
				break;
			}
			continue;
		}
		levelMenu = false;
		if (choice == 0) {
			continue;
		}
		// Start a level (D2)
		int level = choice - 1;
		int movesLeft = LEVEL_MOVES[level];
		int target = LEVEL_TARGET[level];
		int hintsLeft = LEVEL_HINTS[level];
		int score = 0, bestStage = 0, cascades = 0;
		// Each square stores its tile type and clockwise rotation separately.
		int tileType[ROWS][COLS], tileRotation[ROWS][COLS];
		bool powered[ROWS][COLS];
		int poweredTiles = 0, poweredBatteries = 0;
		bool won = false;
		char message[LINE_SIZE] = "OK. Build a path from S to a battery B.";
		int messageType = 0; // 0 = text, 1 = rotation, 2 = swap, 3 = hint
		int messageRow = 0, messageCol = 0, messageDirection = RIGHT;
		int hintSize = 0, hintType = 0;
		bool messageCircuit = false, messageError = false;
		int attempts = 0;
		do {
			attempts++;
			for (int row = 0; row < ROWS; row++) {
				for (int col = 0; col < COLS; col++) {
					if (useTestBoard) {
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
						// DUPLICATE 1 of 2: random tile (D2.2)
						int pick = rand() % 100;
						if (pick < straightLimit) {
							tileType[row][col] = STRAIGHT;
						}
						else if (pick < cornerLimit) {
							tileType[row][col] = CORNER;
						}
						else if (pick < teeLimit) {
							tileType[row][col] = TEE;
						}
						else {
							tileType[row][col] = CROSS;
						}
						tileRotation[row][col] = rand() % DIRS;
					}
				}
			}
			// DUPLICATE 1 of 5: network search (D5)
			{
				int queueRow[CELLS], queueCol[CELLS];
				int front = 0, rear = 0;
				poweredTiles = 0;
				poweredBatteries = 0;
				for (int i = 0; i < ROWS; i++) {
					for (int j = 0; j < COLS; j++) {
						powered[i][j] = false;
						if (tileType[i][j] == SOURCE) {
							powered[i][j] = true;
							queueRow[rear] = i;
							queueCol[rear] = j;
							rear++;
						}
					}
				}
				while (front < rear) {
					int row = queueRow[front], col = queueCol[front];
					front++;
					for (int d = 0; d < DIRS; d++) {
						int nextRow = row + ROW_STEP[d];
						int nextCol = col + COL_STEP[d];
						if (nextRow < 0 || nextRow >= ROWS || nextCol < 0 || nextCol >= COLS) {
							continue;
						}
						if (powered[nextRow][nextCol]) {
							continue;
						}
						// Both tiles need an opening on the shared side.
						int opposite = (d + 2) % DIRS;
						int side1 = (d - tileRotation[row][col] + DIRS) % DIRS;
						int side2 = (opposite - tileRotation[nextRow][nextCol] + DIRS) % DIRS;
						int firstTile = tileType[row][col];
						int secondTile = tileType[nextRow][nextCol];
						if (BASE_OPEN[firstTile][side1] && BASE_OPEN[secondTile][side2]) {
							powered[nextRow][nextCol] = true;
							queueRow[rear] = nextRow;
							queueCol[rear] = nextCol;
							rear++;
							if (secondTile == BATTERY) {
								poweredBatteries++;
							}
							else {
								poweredTiles++;
							}
						}
					}
				}
			}
		} while (!useTestBoard && poweredBatteries > 0 && attempts < START_TRIES);
		// Do not start an already-completed board if generation fails.
		if (!useTestBoard && poweredBatteries > 0) {
			cout << "Could not generate a circuit-free board. Please try again.\n";
			continue;
		}
		// Level loop (D0)
		while (true) {
			// DUPLICATE 2 of 5: network search (D5)
			{
				int queueRow[CELLS], queueCol[CELLS];
				int front = 0, rear = 0;
				poweredTiles = 0;
				poweredBatteries = 0;
				for (int i = 0; i < ROWS; i++) {
					for (int j = 0; j < COLS; j++) {
						powered[i][j] = false;
						if (tileType[i][j] == SOURCE) {
							powered[i][j] = true;
							queueRow[rear] = i;
							queueCol[rear] = j;
							rear++;
						}
					}
				}
				while (front < rear) {
					int row = queueRow[front], col = queueCol[front];
					front++;
					for (int d = 0; d < DIRS; d++) {
						int nextRow = row + ROW_STEP[d];
						int nextCol = col + COL_STEP[d];
						if (nextRow < 0 || nextRow >= ROWS || nextCol < 0 || nextCol >= COLS) {
							continue;
						}
						if (powered[nextRow][nextCol]) {
							continue;
						}
						// Both tiles need an opening on the shared side.
						int opposite = (d + 2) % DIRS;
						int side1 = (d - tileRotation[row][col] + DIRS) % DIRS;
						int side2 = (opposite - tileRotation[nextRow][nextCol] + DIRS) % DIRS;
						int firstTile = tileType[row][col];
						int secondTile = tileType[nextRow][nextCol];

						if (BASE_OPEN[firstTile][side1] && BASE_OPEN[secondTile][side2]) {
							powered[nextRow][nextCol] = true;
							queueRow[rear] = nextRow;
							queueCol[rear] = nextCol;
							rear++;

							if (secondTile == BATTERY) {
								poweredBatteries++;
							}
							else {
								poweredTiles++;
							}
						}
					}
				}
			}
			// Display board (D3)
			bool levelFinished = score >= target || movesLeft == 0;
			if (!levelFinished) {
				cout << "\n==============================================================\n";
				cout << " LEVEL " << level + 1 << ": " << left << setw(20)
					<< LEVEL_NAME[level] << right << "Player: " << name << '\n';
				cout << " Moves left: " << movesLeft << "/" << LEVEL_MOVES[level]
					<< "    Score: ";
				if (useColours) {
					cout << "\033[1;93m";
				}
				cout << score << " / " << target;
				if (useColours) {
					cout << "\033[0m";
				}
				cout << "    Hints: " << hintsLeft << '\n';
				cout << "==============================================================\n";
			}
			cout << '\n' << "      ";
			if (useColours) {
				cout << "\033[1;96m";
			}
			for (int col = 0; col < COLS; col++) {
				cout << "  " << col + 1 << "  ";
			}
			if (useColours) {
				cout << "\033[0m";
			}
			cout << '\n';
			// Draw each row in three lines: top, middle and bottom.
			for (int row = 0; row < ROWS; row++) {
				for (int part = 0; part < 3; part++) {
					if (part == 1) {
						cout << "   ";
						if (useColours) {
							cout << "\033[1;96m";
						}
						cout << row + 1;
						if (useColours) {
							cout << "\033[0m";
						}
						cout << "  ";
					}
					else {
						cout << "      ";
					}
					for (int col = 0; col < COLS; col++) {
						char cell[6] = "     ";
						int tile = tileType[row][col];
						int rotation = tileRotation[row][col];
						bool up = BASE_OPEN[tile][(UP - rotation + DIRS) % DIRS];
						bool down = BASE_OPEN[tile][(DOWN - rotation + DIRS) % DIRS];
						bool leftSide = BASE_OPEN[tile][(LEFT - rotation + DIRS) % DIRS];
						bool rightSide = BASE_OPEN[tile][(RIGHT - rotation + DIRS) % DIRS];
						if (part == 0 && up) {
							cell[2] = '|';
						}
						else if (part == 2 && down) {
							cell[2] = '|';
						}
						else if (part == 1) {
							if (tile == SOURCE || tile == BATTERY) {
								cell[2] = TILE_CODE[tile];
							}
							else if (powered[row][col]) {
								cell[2] = '*';
							}
							else if (tile == STRAIGHT) {
								if (up) {
									cell[2] = '|';
								}
								else {
									cell[2] = '-';
								}
							}
							else {
								cell[2] = '+';
							}
							if (leftSide) {
								cell[0] = cell[1] = '-';
							}
							if (rightSide) {
								cell[3] = cell[4] = '-';
							}
						}
						// D3: Check which arms actually join another tile.
						bool connected[DIRS] = {};
						for (int d = 0; d < DIRS; d++) {
							int nextRow = row + ROW_STEP[d];
							int nextCol = col + COL_STEP[d];
							if (nextRow >= 0 && nextRow < ROWS && nextCol >= 0 && nextCol < COLS) {
								bool openHere = BASE_OPEN[tile][(d - rotation + DIRS) % DIRS];
								int opposite = (d + 2) % DIRS;
								bool openThere = BASE_OPEN[tileType[nextRow][nextCol]][(opposite - tileRotation[nextRow][nextCol] + DIRS) % DIRS];
								connected[d] = openHere && openThere;
							}
						}
						// Print each character so disconnected arms can be red.
						for (int k = 0; k < 5; k++) {
							if (!useColours || cell[k] == ' ') {
								cout << cell[k];
								continue;
							}

							int arm = -1; // -1 means the centre of the tile.
							if (part == 0) {
								arm = UP;
							}
							else if (part == 2) {
								arm = DOWN;
							}
							else if (k < 2) {
								arm = LEFT;
							}
							else if (k > 2) {
								arm = RIGHT;
							}

							if (arm == -1 && tile == SOURCE) {
								cout << "\033[1;97;45m"; // Magenta source
							}
							else if (arm == -1 && tile == BATTERY) {
								if (powered[row][col]) {
									cout << "\033[1;30;42m"; // Green powered battery
								}
								else {
									cout << "\033[1;30;46m"; // Cyan battery
								}
							}
							else if (arm != -1 && !connected[arm]) {
								if (powered[row][col] && tile < SOURCE) {
									cout << "\033[1;91m"; // Red powered wire with a loose end
								}
								else {
									cout << "\033[90m"; // Unconnected, unpowered arm
								}
							}
							else if (powered[row][col]) {
								cout << "\033[1;93m"; // Yellow: powered
							}
							else {
								cout << "\033[97m"; // White: unpowered
							}

							cout << cell[k] << "\033[0m";
						}
					}
					if (part == 1) {
						cout << "  ";
						if (useColours) {
							cout << "\033[1;96m";
						}
						cout << row + 1;
						if (useColours) {
							cout << "\033[0m";
						}
					}
					cout << '\n';
				}
			}
			cout << "      ";
			if (useColours) {
				cout << "\033[1;96m";
			}
			for (int col = 0; col < COLS; col++) {
				cout << "  " << col + 1 << "  ";
			}
			if (useColours) {
				cout << "\033[0m";
			}
			cout << "\n\n";
			// Win or lose (D6.2)
			// Check the result only after displaying the final board.
			if (score >= target) {
				int bonus = movesLeft * BONUS_PER_MOVE;
				cout << " *** LEVEL COMPLETE! ***\n";
				cout << " Score " << score << " + bonus " << bonus
					<< " (" << movesLeft << " moves left x " << BONUS_PER_MOVE
					<< ") = " << score + bonus << '\n';
				cout << " Moves used: " << LEVEL_MOVES[level] - movesLeft
					<< "   Best stage: " << bestStage << " points"
					<< "   Cascades: " << cascades << '\n';
				score += bonus;
				won = true;
				break;
			}
			if (movesLeft == 0) {
				cout << " *** OUT OF MOVES ***\n";
				cout << " Final score: " << score << " (target was " << target << ")\n";
				cout << " Best stage: " << bestStage << " points"
					<< "   Cascades: " << cascades << '\n';
				break;
			}
			// Show the last command's result below the board.
			if (useColours) {
				if (messageType == 3) {
					cout << "\033[1;96m";
				}
				else if (messageError) {
					cout << "\033[1;91m";
				}
				else {
					cout << "\033[1;97m";
				}
			}
			if (messageType == 1) {
				cout << " OK. Rotated the tile at row " << messageRow
					<< ", column " << messageCol << ".";
				if (!messageCircuit) {
					cout << " No circuit yet.";
				}
			}
			else if (messageType == 2) {
				cout << " OK. Swapped row " << messageRow << ", column " << messageCol
					<< " with its neighbour " << DIR_LETTER[messageDirection] << ".";
				if (!messageCircuit) {
					cout << " No circuit yet.";
				}
			}
			else if (messageType == 3) {
				cout << " Hint: ";
				if (hintType == 1) {
					cout << "R " << messageRow << " " << messageCol;
				}
				else {
					cout << "S " << messageRow << " " << messageCol << " ";
					if (hintType == 2) {
						cout << 'R';
					}
					else {
						cout << 'D';
					}
				}
				if (messageCircuit) {
					cout << " completes a circuit.";
				}
				else {
					cout << " grows the powered network to " << hintSize << " tiles.";
				}
			}
			else {
				cout << " " << message;
			}
			if (useColours) {
				cout << "\033[0m";
			}
			cout << "\n\n";
			cout << " Commands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit\n";

			// Read and split command (D4)
			cout << " > ";
			messageType = 0;
			messageError = true;
			cin.getline(line, LINE_SIZE);
			if (cin.fail()) {
				if (cin.eof()) {
					return 0;
				}
				// DUPLICATE 3 of 4: recover from an overlong line.
				cin.clear();
				cin.ignore(1000, '\n');
				strcpy(message, "Command too long. Try again.");
				continue;
			}
			char tokens[MAX_TOKENS][TOKEN_SIZE] = {};
			int tokenCount = 0;
			bool tooLong = false;
			int pos = 0;
			while (line[pos] != '\0') {
				while (line[pos] == ' ') {
					pos++;
				}
				if (line[pos] == '\0') {
					break;
				}
				int length = 0;
				while (line[pos] != '\0' && line[pos] != ' ') {
					char ch = line[pos];
					if (ch >= 'a' && ch <= 'z') {
						ch = char(ch - 'a' + 'A');
					}
					if (tokenCount < MAX_TOKENS && length < TOKEN_SIZE - 1) {
						tokens[tokenCount][length] = ch;
					}
					else {
						tooLong = true;
					}
					length++;
					pos++;
				}
				tokenCount++;
			}
			if (tokenCount == 0) {
				strcpy(message, "Type a command. HELP shows the list.");
				continue;
			}
			bool rotate = strcmp(tokens[0], "R") == 0 || strcmp(tokens[0], "ROTATE") == 0;
			bool swap = strcmp(tokens[0], "S") == 0 || strcmp(tokens[0], "SWAP") == 0;
			bool hint = strcmp(tokens[0], "H") == 0 || strcmp(tokens[0], "HINT") == 0;
			bool help = strcmp(tokens[0], "HELP") == 0;
			bool quit = strcmp(tokens[0], "Q") == 0 || strcmp(tokens[0], "QUIT") == 0;

			if (rotate || swap) {
				// Validate the form before looking at board coordinates.
				int numbers[2] = {};
				bool validNumbers = true;
				for (int j = 0; j < 2; j++) {
					if (tokens[j + 1][0] == '\0') {
						validNumbers = false;
					}
					for (int k = 0; tokens[j + 1][k] != '\0'; k++) {
						char ch = tokens[j + 1][k];
						if (ch < '0' || ch > '9') {
							validNumbers = false;
						}
						else if (numbers[j] <= ROWS + COLS) {
							numbers[j] = numbers[j] * 10 + ch - '0';
						}
					}
				}
				int direction = -1;
				if (strcmp(tokens[3], "U") == 0 || strcmp(tokens[3], "UP") == 0) {
					direction = UP;
				}
				else if (strcmp(tokens[3], "R") == 0 || strcmp(tokens[3], "RIGHT") == 0) {
					direction = RIGHT;
				}
				else if (strcmp(tokens[3], "D") == 0 || strcmp(tokens[3], "DOWN") == 0) {
					direction = DOWN;
				}
				else if (strcmp(tokens[3], "L") == 0 || strcmp(tokens[3], "LEFT") == 0) {
					direction = LEFT;
				}

				if (rotate && (tokenCount != 3 || !validNumbers || tooLong)) {
					strcpy(message, "Usage: R row col");
					continue;
				}
				if (swap && (tokenCount != 4 || !validNumbers || direction == -1 || tooLong)) {
					strcpy(message, "Usage: S row col U/D/L/R");
					continue;
				}
				int row = numbers[0] - 1;
				int col = numbers[1] - 1;
				// Rotate (D4.2)
				if (rotate) {
					if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
						strcpy(message, "Row and column must be 1 to 8.");
						continue;
					}
					if (tileType[row][col] == SOURCE || tileType[row][col] == BATTERY) {
						strcpy(message, "That tile is fixed and cannot be rotated.");
						continue;
					}
					if (tileType[row][col] == CROSS) {
						strcpy(message, "A cross looks the same in every direction.");
						continue;
					}
					// DUPLICATE 1 of 2: rotate.
					tileRotation[row][col] = (tileRotation[row][col] + 1) % DIRS;
					messageType = 1;
					messageRow = row + 1;
					messageCol = col + 1;
					messageError = false;
				}
				// Swap (D4.3)
				else {
					int nextRow = row + ROW_STEP[direction];
					int nextCol = col + COL_STEP[direction];
					if (row < 0 || row >= ROWS || col < 0 || col >= COLS ||
						nextRow < 0 || nextRow >= ROWS || nextCol < 0 || nextCol >= COLS) {
						strcpy(message, "Both tiles must be on the board.");
						continue;
					}
					if (tileType[row][col] >= SOURCE || tileType[nextRow][nextCol] >= SOURCE) {
						strcpy(message, "Fixed tiles (S and B) cannot be swapped.");
						continue;
					}
					// DUPLICATE 1 of 2: compare open sides.
					bool same = true;
					for (int d = 0; d < DIRS; d++) {
						if (BASE_OPEN[tileType[row][col]][(d - tileRotation[row][col] + DIRS) % DIRS] !=
							BASE_OPEN[tileType[nextRow][nextCol]][(d - tileRotation[nextRow][nextCol] + DIRS) % DIRS])
							same = false;
					}
					if (same) {
						strcpy(message, "The two tiles are identical.");
						continue;
					}
					// DUPLICATE 1 of 2: swap tileType and rotation.
					int temp = tileType[row][col];
					tileType[row][col] = tileType[nextRow][nextCol];
					tileType[nextRow][nextCol] = temp;
					temp = tileRotation[row][col];
					tileRotation[row][col] = tileRotation[nextRow][nextCol];
					tileRotation[nextRow][nextCol] = temp;
					messageType = 2;
					messageRow = row + 1;
					messageCol = col + 1;
					messageDirection = direction;
					messageError = false;
				}
			}
			else if (hint || help || quit) {
				if (tokenCount != 1 || tooLong) {
					if (hint) {
						strcpy(message, "Usage: H");
					}
					else if (help) {
						strcpy(message, "Usage: HELP");
					}
					else {
						strcpy(message, "Usage: Q");
					}
					continue;
				}
				if (help) {
					cout << helpText;
					strcpy(message, "OK. Back to the game.");
					messageError = false;
					continue;
				}
				if (quit) {
					cout << "Quit this level? Your score will not be saved. (Y/N): ";
					cin.getline(line, LINE_SIZE);
					if (cin.fail()) {
						if (cin.eof()) {
							return 0;
						}
						// DUPLICATE 4 of 4: recover from an overlong line.
						cin.clear();
						cin.ignore(1000, '\n');
						strcpy(message, "OK. Back to the game.");
						messageError = false;
						continue;
					}
					// Ignore spaces around the quit confirmation.
					int start = 0, end = (int)strlen(line) - 1;
					while (line[start] == ' ') {
						start++;
					}
					while (end >= start && line[end] == ' ') {
						end--;
					}
					line[end + 1] = '\0';
					for (int j = start; j <= end; j++)
						if (line[j] >= 'a' && line[j] <= 'z') {
							line[j] = line[j] - 'a' + 'A';
						}
					if ((end - start + 1 == 1 && line[start] == 'Y') ||
						(end - start + 1 == 3 && line[start] == 'Y' &&
							line[start + 1] == 'E' && line[start + 2] == 'S'))
						break;
					strcpy(message, "OK. Back to the game.");
					messageError = false;
					continue;
				}
				// Hint search (D7.1, D7.2)
				if (hintsLeft == 0) {
					strcpy(message, "No hints left in this level.");
					continue;
				}
				hintsLeft--;
				int bestSize = poweredTiles;
				int bestRow = -1, bestCol = -1, bestMoveKind = -1;
				bool foundCircuit = false;
				// Try rotation, right swap and down swap for each cell.
				// Down/Right are enough because swapping works both ways.
				for (int hintRow = 0; hintRow < ROWS && !foundCircuit; hintRow++) {
					for (int hintCol = 0; hintCol < COLS && !foundCircuit; hintCol++) {
						for (int moveKind = 1; moveKind <= 3 && !foundCircuit; moveKind++) {
							if (tileType[hintRow][hintCol] >= SOURCE) {
								continue;
							}
							int nextRow = hintRow, nextCol = hintCol;
							if (moveKind == 1) {
								if (tileType[hintRow][hintCol] == CROSS) {
									continue;
								}
							}
							else {
								if (moveKind == 2) {
									nextCol++;
								}
								else {
									nextRow++;
								}
								if (nextRow >= ROWS || nextCol >= COLS || tileType[nextRow][nextCol] >= SOURCE) {
									continue;
								}
								// DUPLICATE 2 of 2: compare open sides.
								bool same = true;
								for (int d = 0; d < DIRS; d++) {
									if (BASE_OPEN[tileType[hintRow][hintCol]][(d - tileRotation[hintRow][hintCol] + DIRS) % DIRS] !=
										BASE_OPEN[tileType[nextRow][nextCol]][(d - tileRotation[nextRow][nextCol] + DIRS) % DIRS])
										same = false;
								}
								if (same) {
									continue;
								}
							}
							int trialType[ROWS][COLS], trialRot[ROWS][COLS];
							bool trialPowered[ROWS][COLS];
							int trialTiles = 0, trialBatteries = 0;
							for (int row = 0; row < ROWS; row++) {
								for (int col = 0; col < COLS; col++) {
									trialType[row][col] = tileType[row][col];
									trialRot[row][col] = tileRotation[row][col];
								}
							}
							// DUPLICATE 2 of 2: rotate (trial board).
							if (moveKind == 1) {
								trialRot[hintRow][hintCol] = (trialRot[hintRow][hintCol] + 1) % DIRS;
							}
							else {
								// DUPLICATE 2 of 2: swap tileType and rotation.
								int temp = trialType[hintRow][hintCol];
								trialType[hintRow][hintCol] = trialType[nextRow][nextCol];
								trialType[nextRow][nextCol] = temp;
								temp = trialRot[hintRow][hintCol];
								trialRot[hintRow][hintCol] = trialRot[nextRow][nextCol];
								trialRot[nextRow][nextCol] = temp;
							}
							// DUPLICATE 3 of 5: network search (D5)
							{
								int queueRow[CELLS], queueCol[CELLS];
								int front = 0, rear = 0;
								trialTiles = 0;
								trialBatteries = 0;
								for (int i = 0; i < ROWS; i++) {
									for (int j = 0; j < COLS; j++) {
										trialPowered[i][j] = false;
										if (trialType[i][j] == SOURCE) {
											trialPowered[i][j] = true;
											queueRow[rear] = i;
											queueCol[rear] = j;
											rear++;
										}
									}
								}
								while (front < rear) {
									int row = queueRow[front], col = queueCol[front];
									front++;
									for (int d = 0; d < DIRS; d++) {
										int nextRow = row + ROW_STEP[d];
										int nextCol = col + COL_STEP[d];
										if (nextRow < 0 || nextRow >= ROWS || nextCol < 0 || nextCol >= COLS) {
											continue;
										}
										if (trialPowered[nextRow][nextCol]) {
											continue;
										}
										// Both tiles need an opening on the shared side.
										int opposite = (d + 2) % DIRS;
										int side1 = (d - trialRot[row][col] + DIRS) % DIRS;
										int side2 = (opposite - trialRot[nextRow][nextCol] + DIRS) % DIRS;
										int firstTile = trialType[row][col];
										int secondTile = trialType[nextRow][nextCol];
										if (BASE_OPEN[firstTile][side1] && BASE_OPEN[secondTile][side2]) {
											trialPowered[nextRow][nextCol] = true;
											queueRow[rear] = nextRow;
											queueCol[rear] = nextCol;
											rear++;
											if (secondTile == BATTERY) {
												trialBatteries++;
											}
											else {
												trialTiles++;
											}
										}
									}
								}
							}
							if (trialBatteries > 0 || trialTiles > bestSize) {
								bestSize = trialTiles;
								bestRow = hintRow;
								bestCol = hintCol;
								bestMoveKind = moveKind;
								if (trialBatteries > 0) {
									foundCircuit = true;
								}
							}
						}
					}
				}
				messageError = false;
				if (bestMoveKind == -1) {
					strcpy(message, "Hint: no single move helps. Try to build a path toward a battery.");
				}
				else {
					messageType = 3;
					hintType = bestMoveKind;
					messageRow = bestRow + 1;
					messageCol = bestCol + 1;
					hintSize = bestSize;
					messageCircuit = foundCircuit;
				}
				continue;
				}
			else {
					strcpy(message, "Unknown command. Type HELP for the list.");
					continue;
					}
					// Accepted move and cascades (D6)
		// Only legal rotate and swap commands reach here.
		movesLeft--;
		int stage = 0;
		// DUPLICATE 4 of 5: network search (D5)
		{
			int queueRow[CELLS], queueCol[CELLS];
			int front = 0, rear = 0;
			poweredTiles = 0;
			poweredBatteries = 0;
			for (int i = 0; i < ROWS; i++) {
				for (int j = 0; j < COLS; j++) {
					powered[i][j] = false;
					if (tileType[i][j] == SOURCE) {
						powered[i][j] = true;
						queueRow[rear] = i;
						queueCol[rear] = j;
						rear++;
					}
				}
			}
			while (front < rear) {
				int row = queueRow[front], col = queueCol[front];
				front++;

				for (int d = 0; d < DIRS; d++) {
					int nextRow = row + ROW_STEP[d];
					int nextCol = col + COL_STEP[d];
					if (nextRow < 0 || nextRow >= ROWS || nextCol < 0 || nextCol >= COLS) {
						continue;
					}
					if (powered[nextRow][nextCol]) {
						continue;
					}
					// Both tiles need an opening on the shared side.
					int opposite = (d + 2) % DIRS;
					int side1 = (d - tileRotation[row][col] + DIRS) % DIRS;
					int side2 = (opposite - tileRotation[nextRow][nextCol] + DIRS) % DIRS;
					int firstTile = tileType[row][col];
					int secondTile = tileType[nextRow][nextCol];

					if (BASE_OPEN[firstTile][side1] && BASE_OPEN[secondTile][side2]) {
						powered[nextRow][nextCol] = true;
						queueRow[rear] = nextRow;
						queueCol[rear] = nextCol;
						rear++;

						if (secondTile == BATTERY) {
							poweredBatteries++;
						}
						else {
							poweredTiles++;
						}
					}
				}
			}
		}
		messageCircuit = poweredBatteries > 0;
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
			if (useColours) {
				if (stage == 1) {
					cout << "\033[1;92m";
				}
				else {
					cout << "\033[1;95m";
				}
			}
			if (stage == 1) {
				cout << "  CIRCUIT! ";
			}
			else {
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
			if (useColours) {
				cout << "\033[0m";
			}
			cout << '\n';
			for (int row = 0; row < ROWS; row++) {
				for (int col = 0; col < COLS; col++) {
					if (powered[row][col] && tileType[row][col] < SOURCE) {
						// DUPLICATE 2 of 2: random tile (D2.2)
						int pick = rand() % 100;
						if (pick < straightLimit) {
							tileType[row][col] = STRAIGHT;
						}
						else if (pick < cornerLimit) {
							tileType[row][col] = CORNER;
						}
						else if (pick < teeLimit) {
							tileType[row][col] = TEE;
						}
						else {
							tileType[row][col] = CROSS;
						}
						tileRotation[row][col] = rand() % DIRS;
					}
				}
			}
			// DUPLICATE 5 of 5: network search (D5)
			{
				int queueRow[CELLS], queueCol[CELLS];
				int front = 0, rear = 0;
				poweredTiles = 0;
				poweredBatteries = 0;
				for (int i = 0; i < ROWS; i++) {
					for (int j = 0; j < COLS; j++) {
						powered[i][j] = false;
						if (tileType[i][j] == SOURCE) {
							powered[i][j] = true;
							queueRow[rear] = i;
							queueCol[rear] = j;
							rear++;
						}
					}
				}
				while (front < rear) {
					int row = queueRow[front], col = queueCol[front];
					front++;
					for (int d = 0; d < DIRS; d++) {
						int nextRow = row + ROW_STEP[d];
						int nextCol = col + COL_STEP[d];
						if (nextRow < 0 || nextRow >= ROWS || nextCol < 0 || nextCol >= COLS) {
							continue;
						}
						if (powered[nextRow][nextCol]) {
							continue;
						}
						// Both tiles need an opening on the shared side.
						int opposite = (d + 2) % DIRS;
						int side1 = (d - tileRotation[row][col] + DIRS) % DIRS;
						int side2 = (opposite - tileRotation[nextRow][nextCol] + DIRS) % DIRS;
						int firstTile = tileType[row][col];
						int secondTile = tileType[nextRow][nextCol];
						if (BASE_OPEN[firstTile][side1] && BASE_OPEN[secondTile][side2]) {
							powered[nextRow][nextCol] = true;
							queueRow[rear] = nextRow;
							queueCol[rear] = nextCol;
							rear++;
							if (secondTile == BATTERY) {
								poweredBatteries++;
							}
							else {
								poweredTiles++;
							}
						}
					}
				}
			}
		}
		if (stage >= 2) {
			cascades++;
		}
		// The next loop displays the result board before checking win/loss.
		}
		// Insert high score (D7.3)
		if (won) {
			int position = 0;
			while (position < scoreCount && highScores[position] >= score) {
				position++;
			}
			if (position < MAX_SCORES) {
				if (scoreCount < MAX_SCORES) {
					scoreCount++;
				}
				for (int j = scoreCount - 1; j > position; j--) {
					strcpy(highNames[j], highNames[j - 1]);
					highScores[j] = highScores[j - 1];
					highLevels[j] = highLevels[j - 1];
				}
				strcpy(highNames[position], name);
				highScores[position] = score;
				highLevels[position] = level + 1;
				cout << " Your score is in the high-score table!\n";
			}
		}
	}
	return 0;
}