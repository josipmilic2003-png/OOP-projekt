#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <random>
#include <cstdlib>
#include <chrono>
#include <thread>
#include <atomic>
#include <mutex>
#include "Maze.h"
#include "Player.h"

Direction charToDirection(char c) {
	switch (c) {
	case 'N': return Direction::North;
	case 'S': return Direction::South;
	case 'E': return Direction::East;
	case 'W': return Direction::West;
	default: return Direction::North;
	}
}

void clearScreen() {
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

void renderMaze(const Maze& maze, int playerX, int playerY) {
	for (const auto& line : maze.renderHidden(playerX, playerY)) {
		std::cout << line << "\n";
	}
	std::cout << "\n";
}

int getElapsedSeconds(const std::chrono::steady_clock::time_point& start) {
	auto now = std::chrono::steady_clock::now();
	return std::chrono::duration_cast<std::chrono::seconds>(now - start).count();
}

int main() {
	Maze maze;
	Player player(maze.getStartX(), maze.getStartY());

	int lives = 3;
	bool gameOver = false;

	std::vector<std::string> dangerMessages = {
		"You stepped on poisonous ivy!",
		"A small creature attacked you!",
		"A hidden trap snapped shut!",
		"You inhaled toxic fumes!",
		"Sharp thorns cut into your legs!"
	};

	std::random_device rd;
	std::mt19937 rng(rd());
	std::uniform_int_distribution<size_t> messageDist(0, dangerMessages.size() - 1);

	std::vector<std::string> atmosphericMessages = {
		"Time seems to move strangely here.",
		"It feels like someone is watching you.",
		"A whisper speaks your name — or so it seems.",
		"Your heart beats a little faster than before.",
		"Fatigue slowly creeps into your legs.",
		"Only walls. And you.",
		"You hear a distant voice whisper: 'You will never leave this place.'",
		"The silence lasts too long.",
		"Your thoughts begin to drift.",
		"Directions are starting to lose meaning."
	};
	std::uniform_int_distribution<size_t> atmosphericDist(0, atmosphericMessages.size() - 1);

	std::string lastMessage = "";
	int totalMoves = 0;
	int movesSinceLastAtmosphere = 0;

	std::atomic<bool> timerStarted(false);
	std::chrono::steady_clock::time_point timerStart;
	std::atomic<bool> warned1min(false);
	bool startMessageShown = false;

	std::atomic<bool> inputReady(false);
	std::string inputString = "";
	std::mutex inputMutex;
	std::atomic<bool> shouldStop(false);

	std::thread inputThread([&]() {
		std::string line;
		while (!shouldStop.load()) {
			if (std::getline(std::cin, line)) {
				std::lock_guard<std::mutex> lock(inputMutex);
				inputString = line;
				inputReady.store(true);
			}
		}
	});

	while (!gameOver) {
		int elapsed = 0;

		if (timerStarted.load()) {
			elapsed = getElapsedSeconds(timerStart);

			if (elapsed >= 120) {
				clearScreen();
				renderMaze(maze, player.getX(), player.getY());
				std::cout << "The air was full of toxins. You didn't find the exit fast enough. Game over.\n";
				gameOver = true;
				shouldStop.store(true);
				break;
			}

			if (elapsed >= 60 && !warned1min.load()) {
				warned1min.store(true);
			}
		}

		clearScreen();
		renderMaze(maze, player.getX(), player.getY());

		if (!lastMessage.empty()) {
			std::cout << lastMessage << "\n";
			lastMessage = "";
		}

		if (!timerStarted.load() && !startMessageShown) {
			std::cout << "Air feels funny here, better get out quick.\n";
			startMessageShown = true;
		}

		static bool warningShown = false;
		if (timerStarted.load() && warned1min.load() && !warningShown) {
			std::cout << "Only 1 minute left, time is running out\n";
			warningShown = true;
		}

		std::vector<std::string> hints = player.getPerception(maze);
		bool hasHints = !hints.empty();

		if (!hasHints) {
			if (movesSinceLastAtmosphere >= 10 && totalMoves > 0) {
				hints.push_back(atmosphericMessages[atmosphericDist(rng)]);
				movesSinceLastAtmosphere = 0;
			}
		}
		else {
			movesSinceLastAtmosphere = 0;
		}

		for (const auto& hint : hints) {
			std::cout << hint << "\n";
		}

		if (maze.isExit(player.getX(), player.getY())) {
			std::cout << "Good job, you've found the exit\n";
			gameOver = true;
			shouldStop.store(true);
			break;
		}

		if (lives <= 0) {
			std::cout << "Game over. You have no lives left.\n";
			gameOver = true;
			shouldStop.store(true);
			break;
		}

		std::cout << "Move (N/S/E/W) or Q to quit: ";
		std::cout.flush();

		while (!inputReady.load() && !gameOver && !shouldStop.load()) {
			if (timerStarted.load() && getElapsedSeconds(timerStart) >= 120) {
				break;
			}
			std::this_thread::sleep_for(std::chrono::milliseconds(50));
		}

		if (inputReady.load()) {
			std::string input;
			{
				std::lock_guard<std::mutex> lock(inputMutex);
				input = inputString;
				inputString = "";
			}
			inputReady.store(false);

			if (!input.empty()) {
				char firstChar = std::toupper(input[0]);

				if (firstChar == 'Q') {
					shouldStop.store(true);
					break;
				}

				if (firstChar == 'N' || firstChar == 'S' || firstChar == 'E' || firstChar == 'W') {
					Direction dir = charToDirection(firstChar);
					if (player.move(dir, maze)) {
						if (!timerStarted.load()) {
							timerStarted.store(true);
							timerStart = std::chrono::steady_clock::now();
						}

						totalMoves++;
						movesSinceLastAtmosphere++;

						if (maze.isDanger(player.getX(), player.getY())) {
							lives--;
							lastMessage = dangerMessages[messageDist(rng)] +
								"\nYou lost 1 life.\nLives remaining: " +
								std::to_string(lives);
							movesSinceLastAtmosphere = 0;
						}
					}
					else {
						lastMessage = "There's a wall there.";
					}
				}
				else {
					lastMessage = "Invalid input.";
				}
			}
		}
	}

	shouldStop.store(true);
	if (inputThread.joinable()) {
		inputThread.join();
	}

	return 0;
}
