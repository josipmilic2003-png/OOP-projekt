#include "Maze.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <random>
#include <utility>
#include <vector>
#include <cmath>
#include <iostream>
#include <queue>
#include <numeric>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

Maze::Maze() : grid(HEIGHT, std::vector<Cell>(WIDTH, Cell(CellType::Normal))),
startX(1), startY(1),
exitX(0), exitY(0),
path(HEIGHT, std::vector<bool>(WIDTH, false)) {
	generateRandomLayout();
	placeRandomExit();
	placeDangerTiles();
	placeHintSources();
}

int Maze::getStartX() const {
	return startX;
}

int Maze::getStartY() const {
	return startY;
}

bool Maze::isInside(int x, int y) const {
	return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

bool Maze::canMoveTo(int x, int y) const {
	if (!isInside(x, y)) {
		return false;
	}
	return !grid[y][x].isWall();
}

bool Maze::isExit(int x, int y) const {
	return x == exitX && y == exitY;
}

bool Maze::isDanger(int x, int y) const {
	if (!isInside(x, y)) {
		return false;
	}
	return grid[y][x].isDanger();
}

void Maze::generateRandomLayout() {
	std::random_device rd;
	std::mt19937 rng(rd());
	std::uniform_int_distribution<int> dirDist(0, 3);
	std::uniform_int_distribution<int> wallDist(0, 99);

	const int maxRegenerationAttempts = 10;
	int regenerationAttempts = 0;

	while (regenerationAttempts < maxRegenerationAttempts) {
		for (int y = 0; y < HEIGHT; ++y) {
			for (int x = 0; x < WIDTH; ++x) {
				grid[y][x] = Cell(CellType::Normal);
			}
		}

		for (int y = 0; y < HEIGHT; ++y) {
			grid[y][0].setType(CellType::Wall);
			grid[y][WIDTH - 1].setType(CellType::Wall);
		}
		for (int x = 0; x < WIDTH; ++x) {
			grid[0][x].setType(CellType::Wall);
			grid[HEIGHT - 1][x].setType(CellType::Wall);
		}

		for (int y = 0; y < HEIGHT; ++y) {
			for (int x = 0; x < WIDTH; ++x) {
				path[y][x] = false;
			}
		}

		path[startY][startX] = true;

		std::uniform_int_distribution<int> segmentCountDist(20, 40);
		std::uniform_int_distribution<int> segmentLengthDist(5, 25);
		std::uniform_int_distribution<int> orientationDist(0, 1);

		int numSegments = segmentCountDist(rng);

		for (int seg = 0; seg < numSegments; ++seg) {
			bool isHorizontal = (orientationDist(rng) == 0);
			int length = segmentLengthDist(rng);
			int startXSeg, startYSeg;

			if (isHorizontal) {
				startXSeg = std::uniform_int_distribution<int>(1, WIDTH - 2)(rng);
				startYSeg = std::uniform_int_distribution<int>(1, HEIGHT - 2)(rng);

				for (int i = 0; i < length && startXSeg + i < WIDTH - 1; ++i) {
					int x = startXSeg + i;
					int y = startYSeg;

					if (!path[y][x] && !(x == startX && y == startY)) {
						grid[y][x].setType(CellType::Wall);
					}
				}
			}
			else {
				startXSeg = std::uniform_int_distribution<int>(1, WIDTH - 2)(rng);
				startYSeg = std::uniform_int_distribution<int>(1, HEIGHT - 2)(rng);

				for (int i = 0; i < length && startYSeg + i < HEIGHT - 1; ++i) {
					int x = startXSeg;
					int y = startYSeg + i;

					if (!path[y][x] && !(x == startX && y == startY)) {
						grid[y][x].setType(CellType::Wall);
					}
				}
			}
		}

		if (ensureConnectivity()) {
			break;
		}

		regenerationAttempts++;
	}

	if (!ensureConnectivity()) {
		std::vector<std::pair<int, int>> isolatedWalls;
		for (int y = 1; y < HEIGHT - 1; ++y) {
			for (int x = 1; x < WIDTH - 1; ++x) {
				if (grid[y][x].isWall() && !(x == startX && y == startY)) {
					int wallNeighbors = 0;
					Direction dirs[] = { Direction::North, Direction::South, Direction::East, Direction::West };
					for (int i = 0; i < 4; ++i) {
						std::pair<int, int> offset = getDirectionOffset(dirs[i]);
						int nx = x + offset.first;
						int ny = y + offset.second;
						if (isInside(nx, ny) && grid[ny][nx].isWall()) {
							wallNeighbors++;
						}
					}
					if (wallNeighbors <= 2) {
						isolatedWalls.push_back(std::make_pair(x, y));
					}
				}
			}
		}

		std::shuffle(isolatedWalls.begin(), isolatedWalls.end(), rng);
		int toRemove = std::min(static_cast<int>(isolatedWalls.size()),
			static_cast<int>(isolatedWalls.size() * 0.2));
		for (int i = 0; i < toRemove; ++i) {
			grid[isolatedWalls[i].second][isolatedWalls[i].first].setType(CellType::Normal);
		}
	}
}

int Maze::countReachableFromStart() const {
	std::queue<std::pair<int, int>> q;
	std::vector<std::vector<bool>> visited(HEIGHT, std::vector<bool>(WIDTH, false));

	q.push(std::make_pair(startX, startY));
	visited[startY][startX] = true;
	int count = 1;

	Direction directions[] = { Direction::North, Direction::South, Direction::East, Direction::West };

	while (!q.empty()) {
		auto current = q.front();
		q.pop();

		int x = current.first;
		int y = current.second;

		for (int i = 0; i < 4; ++i) {
			std::pair<int, int> offset = getDirectionOffset(directions[i]);
			int nextX = x + offset.first;
			int nextY = y + offset.second;

			if (isInside(nextX, nextY) && !visited[nextY][nextX]) {
				if (!grid[nextY][nextX].isWall()) {
					visited[nextY][nextX] = true;
					q.push(std::make_pair(nextX, nextY));
					count++;
				}
			}
		}
	}

	return count;
}

bool Maze::isReachableFromStart(int targetX, int targetY) const {
	std::queue<std::pair<int, int>> q;
	std::vector<std::vector<bool>> visited(HEIGHT, std::vector<bool>(WIDTH, false));

	q.push(std::make_pair(startX, startY));
	visited[startY][startX] = true;

	Direction directions[] = { Direction::North, Direction::South, Direction::East, Direction::West };

	while (!q.empty()) {
		auto current = q.front();
		q.pop();

		int x = current.first;
		int y = current.second;

		if (x == targetX && y == targetY) {
			return true;
		}

		for (int i = 0; i < 4; ++i) {
			std::pair<int, int> offset = getDirectionOffset(directions[i]);
			int nextX = x + offset.first;
			int nextY = y + offset.second;

			if (isInside(nextX, nextY) && !visited[nextY][nextX]) {
				if (!grid[nextY][nextX].isWall()) {
					visited[nextY][nextX] = true;
					q.push(std::make_pair(nextX, nextY));
				}
			}
		}
	}

	return false;
}

bool Maze::ensureConnectivity() {
	int totalTraversable = 0;
	for (int y = 0; y < HEIGHT; ++y) {
		for (int x = 0; x < WIDTH; ++x) {
			if (!grid[y][x].isWall()) {
				totalTraversable++;
			}
		}
	}

	if (totalTraversable == 0) {
		return false;
	}

	int reachable = countReachableFromStart();
	double connectivityRatio = static_cast<double>(reachable) / totalTraversable;
	return connectivityRatio >= 0.90;
}

bool Maze::pathExistsToExit() const {
	std::queue<std::pair<int, int>> q;
	std::vector<std::vector<bool>> visited(HEIGHT, std::vector<bool>(WIDTH, false));

	q.push(std::make_pair(startX, startY));
	visited[startY][startX] = true;

	Direction directions[] = { Direction::North, Direction::South, Direction::East, Direction::West };

	while (!q.empty()) {
		auto current = q.front();
		q.pop();

		int x = current.first;
		int y = current.second;

		if (x == exitX && y == exitY) {
			return true;
		}

		for (int i = 0; i < 4; ++i) {
			std::pair<int, int> offset = getDirectionOffset(directions[i]);
			int nextX = x + offset.first;
			int nextY = y + offset.second;

			if (isInside(nextX, nextY) && !visited[nextY][nextX]) {
				if (!grid[nextY][nextX].isWall()) {
					visited[nextY][nextX] = true;
					q.push(std::make_pair(nextX, nextY));
				}
			}
		}
	}

	return false;
}

void Maze::placeRandomExit() {
	std::random_device rd;
	std::mt19937 rng(rd());
	std::uniform_int_distribution<int> xDist(1, WIDTH - 2);
	std::uniform_int_distribution<int> yDist(1, HEIGHT - 2);

	const int minDistanceFromStart = 20;
	const int maxAttempts = 500;
	int attempts = 0;

	std::vector<std::pair<int, int>> reachablePositions;
	for (int y = 1; y < HEIGHT - 1; ++y) {
		for (int x = 1; x < WIDTH - 1; ++x) {
			if (!grid[y][x].isWall() &&
				!(x == startX && y == startY) &&
				isReachableFromStart(x, y)) {
				int dist = manhattanDistance(startX, startY, x, y);
				if (dist >= minDistanceFromStart) {
					reachablePositions.push_back(std::make_pair(x, y));
				}
			}
		}
	}

	if (!reachablePositions.empty()) {
		std::shuffle(reachablePositions.begin(), reachablePositions.end(), rng);
		for (const auto& pos : reachablePositions) {
			exitX = pos.first;
			exitY = pos.second;
			grid[exitY][exitX].setType(CellType::Exit);

			if (pathExistsToExit()) {
				return;
			}
		}
	}

	while (attempts < maxAttempts) {
		int candidateX = xDist(rng);
		int candidateY = yDist(rng);

		if (candidateX == startX && candidateY == startY) {
			attempts++;
			continue;
		}

		if (grid[candidateY][candidateX].isWall()) {
			attempts++;
			continue;
		}

		if (!isReachableFromStart(candidateX, candidateY)) {
			attempts++;
			continue;
		}

		int distFromStart = manhattanDistance(startX, startY, candidateX, candidateY);
		if (distFromStart < minDistanceFromStart && attempts < maxAttempts - 100) {
			attempts++;
			continue;
		}

		int oldExitX = exitX;
		int oldExitY = exitY;
		if (oldExitX != 0 || oldExitY != 0) {
			grid[oldExitY][oldExitX].setType(CellType::Normal);
		}

		exitX = candidateX;
		exitY = candidateY;
		grid[exitY][exitX].setType(CellType::Exit);

		if (pathExistsToExit()) {
			bool exitAccessible = false;
			Direction exitDirs[] = { Direction::North, Direction::South, Direction::East, Direction::West };
			for (int i = 0; i < 4; ++i) {
				std::pair<int, int> offset = getDirectionOffset(exitDirs[i]);
				int neighborX = exitX + offset.first;
				int neighborY = exitY + offset.second;

				if (isInside(neighborX, neighborY) && !grid[neighborY][neighborX].isWall()) {
					exitAccessible = true;
					break;
				}
			}

			if (exitAccessible) {
				return;
			}
			else {
				for (int i = 0; i < 4; ++i) {
					std::pair<int, int> offset = getDirectionOffset(exitDirs[i]);
					int neighborX = exitX + offset.first;
					int neighborY = exitY + offset.second;

					if (isInside(neighborX, neighborY)) {
						grid[neighborY][neighborX].setType(CellType::Normal);
						break;
					}
				}
				return;
			}
		}
		else {
			exitX = oldExitX;
			exitY = oldExitY;
			if (exitX != 0 || exitY != 0) {
				grid[exitY][exitX].setType(CellType::Exit);
			}
			grid[candidateY][candidateX].setType(CellType::Normal);
		}

		attempts++;
	}

	if (exitX == 0 && exitY == 0) {
		exitX = WIDTH - 2;
		exitY = HEIGHT - 2;
		grid[exitY][exitX].setType(CellType::Exit);
	}

	if (!pathExistsToExit()) {
		int currentX = startX;
		int currentY = startY;

		while (currentX != exitX || currentY != exitY) {
			int dx = 0;
			int dy = 0;

			if (currentX < exitX) {
				dx = 1;
			}
			else if (currentX > exitX) {
				dx = -1;
			}

			if (dx == 0) {
				if (currentY < exitY) {
					dy = 1;
				}
				else if (currentY > exitY) {
					dy = -1;
				}
			}

			if (dx != 0 || dy != 0) {
				currentX += dx;
				currentY += dy;

				if (isInside(currentX, currentY)) {
					grid[currentY][currentX].setType(CellType::Normal);
				}
			}
			else {
				break;
			}
		}

		if (!pathExistsToExit()) {
			for (int y = 1; y < HEIGHT - 1; ++y) {
				for (int x = 1; x < WIDTH - 1; ++x) {
					if (!grid[y][x].isWall() &&
						!(x == startX && y == startY) &&
						isReachableFromStart(x, y)) {
						grid[exitY][exitX].setType(CellType::Normal);
						exitX = x;
						exitY = y;
						grid[exitY][exitX].setType(CellType::Exit);
						if (pathExistsToExit()) {
							return;
						}
					}
				}
			}
		}
	}
}

bool Maze::pathExistsAvoidingDangers() const {
	std::queue<std::pair<int, int>> q;
	std::vector<std::vector<bool>> visited(HEIGHT, std::vector<bool>(WIDTH, false));

	q.push(std::make_pair(startX, startY));
	visited[startY][startX] = true;

	Direction directions[] = { Direction::North, Direction::South, Direction::East, Direction::West };

	while (!q.empty()) {
		auto current = q.front();
		q.pop();

		int x = current.first;
		int y = current.second;

		if (x == exitX && y == exitY) {
			return true;
		}

		for (int i = 0; i < 4; ++i) {
			std::pair<int, int> offset = getDirectionOffset(directions[i]);
			int nextX = x + offset.first;
			int nextY = y + offset.second;

			if (isInside(nextX, nextY) && !visited[nextY][nextX]) {
				if (!grid[nextY][nextX].isWall() && !grid[nextY][nextX].isDanger()) {
					visited[nextY][nextX] = true;
					q.push(std::make_pair(nextX, nextY));
				}
			}
		}
	}

	return false;
}

void Maze::placeDangerTiles() {
	std::random_device rd;
	std::mt19937 rng(rd());
	std::uniform_int_distribution<int> xDist(1, WIDTH - 2);
	std::uniform_int_distribution<int> yDist(1, HEIGHT - 2);
	std::uniform_int_distribution<int> countDist(6, 7);

	int dangerCount = countDist(rng);
	const int maxRegenerationAttempts = 30;
	int regenerationAttempts = 0;

	while (regenerationAttempts < maxRegenerationAttempts) {
		for (const auto& danger : dangerTiles) {
			grid[danger.second][danger.first].setType(CellType::Normal);
		}
		dangerTiles.clear();

		auto isValidDangerPosition = [this](int x, int y) -> bool {
			if (!isInside(x, y)) return false;
			if (grid[y][x].isWall()) return false;
			if (x == startX && y == startY) return false;
			if (x == exitX && y == exitY) return false;
			if (!isReachableFromStart(x, y)) return false;
			if (path[y][x]) return false;
			return true;
		};

		auto isPositionTaken = [this](int x, int y) -> bool {
			for (const auto& danger : dangerTiles) {
				if (danger.first == x && danger.second == y) return true;
			}
			return false;
		};

		std::vector<std::pair<int, int>> validPositions;
		for (int y = 1; y < HEIGHT - 1; ++y) {
			for (int x = 1; x < WIDTH - 1; ++x) {
				if (isValidDangerPosition(x, y)) {
					validPositions.push_back(std::make_pair(x, y));
				}
			}
		}

		std::shuffle(validPositions.begin(), validPositions.end(), rng);

		int placed = 0;
		for (const auto& pos : validPositions) {
			if (placed >= dangerCount) break;
			grid[pos.second][pos.first].setType(CellType::Danger);
			dangerTiles.push_back(pos);
			placed++;
		}

		if (placed < dangerCount) {
			for (int y = 1; y < HEIGHT - 1; ++y) {
				for (int x = 1; x < WIDTH - 1; ++x) {
					if (placed >= dangerCount) break;
					if (!grid[y][x].isWall() &&
						!grid[y][x].isExit() &&
						!grid[y][x].isDanger() &&
						(x != startX || y != startY) &&
						isReachableFromStart(x, y) &&
						!isPositionTaken(x, y)) {
						grid[y][x].setType(CellType::Danger);
						dangerTiles.push_back(std::make_pair(x, y));
						placed++;
					}
				}
				if (placed >= dangerCount) break;
			}
		}

		bool allReachable = true;
		for (const auto& danger : dangerTiles) {
			if (!isReachableFromStart(danger.first, danger.second)) {
				allReachable = false;
				break;
			}
		}

		if (allReachable && pathExistsAvoidingDangers()) {
			break;
		}

		regenerationAttempts++;
	}

	if (!pathExistsAvoidingDangers()) {
		while (!dangerTiles.empty() && !pathExistsAvoidingDangers()) {
			auto danger = dangerTiles.back();
			dangerTiles.pop_back();
			grid[danger.second][danger.first].setType(CellType::Normal);
		}
	}

	std::vector<std::pair<int, int>> unreachableDangers;
	for (const auto& danger : dangerTiles) {
		if (!isReachableFromStart(danger.first, danger.second)) {
			unreachableDangers.push_back(danger);
		}
	}
	for (const auto& danger : unreachableDangers) {
		auto it = std::find(dangerTiles.begin(), dangerTiles.end(), danger);
		if (it != dangerTiles.end()) {
			dangerTiles.erase(it);
			grid[danger.second][danger.first].setType(CellType::Normal);
		}
	}
}

void Maze::placeHintSources() {
	std::random_device rd;
	std::mt19937 rng(rd());
	std::uniform_int_distribution<int> xDist(1, WIDTH - 2);
	std::uniform_int_distribution<int> yDist(1, HEIGHT - 2);
	std::uniform_int_distribution<int> countDist(3, 5);

	int hintCount = countDist(rng);
	std::vector<std::string> types = { "water", "wind", "light" };

	hintSources.clear();
	hintTypes.clear();

	for (int i = 0; i < hintCount; ++i) {
		int attempts = 0;
		const int maxAttempts = 100;

		while (attempts < maxAttempts) {
			int x = xDist(rng);
			int y = yDist(rng);

			if (!grid[y][x].isWall() &&
				!(x == startX && y == startY) &&
				!(x == exitX && y == exitY) &&
				!grid[y][x].isDanger() &&
				isReachableFromStart(x, y)) {

				bool taken = false;
				for (const auto& source : hintSources) {
					if (source.first == x && source.second == y) {
						taken = true;
						break;
					}
				}

				if (!taken) {
					hintSources.push_back(std::make_pair(x, y));
					hintTypes.push_back(types[i % types.size()]);
					break;
				}
			}
			attempts++;
		}
	}
}

int Maze::getConsoleWidth() const {
#ifdef _WIN32
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	if (hConsole != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hConsole, &csbi)) {
		return csbi.dwSize.X;
	}
#endif
	return 120;
}

std::vector<std::string> Maze::renderHidden(int playerX, int playerY) const {
	std::vector<std::string> result;

	int mazeDisplayWidth = WIDTH + 2;
	int consoleWidth = getConsoleWidth();
	int leftPadding = (consoleWidth > mazeDisplayWidth) ? (consoleWidth - mazeDisplayWidth) / 2 : 0;
	std::string padding(leftPadding, ' ');

	for (int y = 0; y < HEIGHT; ++y) {
		std::string line = padding + "#";

		for (int x = 0; x < WIDTH; ++x) {
			if (x == playerX && y == playerY) {
				line += '@';
			}
			else if (grid[y][x].isWall() && (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1)) {
				line += '#';
			}
			else {
				line += ' ';
			}
		}

		line += "#";
		result.push_back(line);
	}

	return result;
}

int Maze::manhattanDistance(int ax, int ay, int bx, int by) {
	return std::abs(ax - bx) + std::abs(ay - by);
}

static std::string capitalizeFirst(std::string str) {
	if (!str.empty()) {
		str[0] = std::toupper(str[0]);
	}
	return str;
}

Direction Maze::directionFromPlayerToTarget(int playerX, int playerY, int targetX, int targetY) {
	int dx = targetX - playerX;
	int dy = targetY - playerY;

	if (std::abs(dx) >= std::abs(dy)) {
		return dx > 0 ? Direction::East : Direction::West;
	}
	else {
		return dy > 0 ? Direction::South : Direction::North;
	}
}

std::vector<std::string> Maze::getPerceptionHints(int playerX, int playerY) const {
	std::vector<std::string> perceptions;

	int exitDist = manhattanDistance(playerX, playerY, exitX, exitY);

	if (exitDist <= 5) {
		Direction exitDir = directionFromPlayerToTarget(playerX, playerY, exitX, exitY);
		std::string directionStr = capitalizeFirst(directionToString(exitDir));
		perceptions.push_back("You see a faint light to the " + directionStr + ".");
	}
	else if (exitDist <= 8) {
		Direction exitDir = directionFromPlayerToTarget(playerX, playerY, exitX, exitY);
		std::string directionStr = capitalizeFirst(directionToString(exitDir));

		bool useWater = ((playerX + playerY) % 2 == 0);
		perceptions.push_back(useWater
			? "You hear water dripping to the " + directionStr + "."
			: "A cold wind comes from the " + directionStr + ".");
	}

	const int dangerRadius = 5;
	int nearestDangerDist = dangerRadius + 1;
	std::pair<int, int> nearestDanger(-1, -1);

	for (const auto& danger : dangerTiles) {
		int dangerDist = manhattanDistance(playerX, playerY, danger.first, danger.second);
		if (dangerDist >= 1 && dangerDist <= dangerRadius && dangerDist < nearestDangerDist) {
			nearestDangerDist = dangerDist;
			nearestDanger = danger;
		}
	}

	if (nearestDanger.first != -1) {
		Direction dangerDir = directionFromPlayerToTarget(playerX, playerY, nearestDanger.first, nearestDanger.second);
		std::string dangerDirectionStr = capitalizeFirst(directionToString(dangerDir));
		perceptions.push_back("Danger sensed to the " + dangerDirectionStr + " (" + std::to_string(nearestDangerDist) + " steps).");
	}

	return perceptions;
}
