/*
 * @file Game.cpp
 * @brief Implements turn execution, player/enemy movement, A* enemy pathfinding, and game summaries.
 * @author Roel Kuipers
 */

#include "Game.h"

// ======================
// Initialization & Setup
// ======================

Game::Game(){
	message = "";
	turns = 0;
	won = false;
}

void Game::load(const string& filename){
	maze.load(filename);
	player.setPosition(maze.getPlayerStart());
	for(int i=0; i<NUM_ENEMIES; i++){
		enemies[i].setPosition(maze.getEnemyStart(i));
	}
	message = "";
}

void Game::generate(){
	maze.generate();
	player.setPosition(maze.getPlayerStart());
	for(int i=0; i<NUM_ENEMIES; i++){
		enemies[i].setPosition(maze.getEnemyStart(i));
	}
	message = "";
}

// =======================
// Turns & Player Movement
// =======================

bool Game::playTurn(char direction){
	message = "";

	// Invalid moves do not cause a turn or trigger enemy movement.
	if(!movePlayer(direction)){
		message = "Invalid move, you stay where you are!";
		return false;
	}

	collectTreasure();
	checkCollision();
	checkExit();

	// Enemies only move if the player hasn't already won.
	if(!won){
		for(int i=0; i<NUM_ENEMIES; i++){
			// Enemmy 0 acts as a 'hunter', the remaining enemies remain random.
			bool isSmart = (i==0);
			moveEnemy(enemies[i], isSmart);
			checkCollision();
		}
	}

	turns++;
	return true;
}

Position Game::nextPosition(char direction){
	Position next = player.getPosition();
	if(direction == 'w' || direction == 'W'){
		next.row--;
	}else if(direction == 'a' || direction == 'A'){
		next.col--;
	}else if(direction == 'd' || direction == 'D'){
		next.col++;
	}else if(direction == 's' || direction == 'S'){
		next.row++;
	}
	return next;
}

bool Game::movePlayer(char direction){
	Position current = player.getPosition();
	Position next = nextPosition(direction);

	// Reject unrecognized keys where nextPosition remains the same.
	if(next.row == current.row && next.col == current.col){
		return false;
	}

	// Check bounds fore isWall() to avoid out of bounds array acces.
	if(!maze.isInside(next) || maze.isWall(next)){
		return false;
	}
	player.setPosition(next);
	return true;
}

// ==========================
// Board Queries & Game Rules
// ==========================

char Game::getSymbol(int row, int col) const{
	Position here = {row, col};
	Position position = player.getPosition();
	if(row == position.row && col == position.col){
		return 'P';
	}
	if(isEnemyAt(here)){
		return 'E';
	}
	return maze.getSymbol(row, col);
}

char Game::getMazeSymbol(int row, int col) const{
	return maze.getSymbol(row, col);
}

void Game::collectTreasure(){
	Position position = player.getPosition();
	if(maze.isTreasure(position)){
		maze.removeTreasure(position);
		player.collectTreasure();
		message = "Treasure collected, 10 points for you!";
	}
}

void Game::checkCollision(){
	if(isEnemyAt(player.getPosition())){
		player.loseLife();
		player.setPosition(maze.getPlayerStart());
		message = "You're hit, get back to start!";
	}
}

void Game::checkExit(){
	if(!maze.isExit(player.getPosition())){
		return;
	}
	if(maze.countTreasures() == 0){
		won = true;
		message = "You did it!";
	}else{
		message = "Please collect all the treasure!";
	}
}

bool Game::isEnemyAt(Position position) const{
	for(int i=0; i<NUM_ENEMIES; i++){
		Position enemy = enemies[i].getPosition();
		if(enemy.row == position.row && enemy.col == position.col){
			return true;
		}
	}
	return false;
}

bool Game::canEnemyMoveTo(Position position){
	if(!maze.isInside(position) || maze.isWall(position)){
		return false;
	}

	// Keep the player's starting cell safe so respawns don't trigger a collision.
	Position start = maze.getPlayerStart();
	if(position.row == start.row && position.col == start.col){
		return false;
	}

	// Prevent enemies from stacking on top of each other.
	return !isEnemyAt(position);
}

// =========================
// Enemy AI & A* Pathfinding
// =========================

namespace{
	struct Node{
		Position pos;
		int fScore;

		// Reversed comparision so priority_queue with greater pops the lowest f-score first.
		bool operator>(const Node& other) const{
			return fScore > other.fScore;
		}
	};
}

int Game::getDistance(Position a, Position b){
	return abs(a.row - b.row) + abs(a.col - b.col);
}

Position Game::findNextStepAStar(Position start, Position target){
	if(start.row == target.row && start.col == target.col) return start;

	priority_queue<Node, vector<Node>, greater<Node>> openSet;
	int gScore[SIZE][SIZE];
	Position cameFrom[SIZE][SIZE];
	bool closed[SIZE][SIZE];

	for(int r=0; r<SIZE; r++){
		for(int c=0; c<SIZE; c++){
			gScore[r][c] = 9999;
			cameFrom[r][c] = {-1, -1};
			closed[r][c] = false;
		}
	}

	gScore[start.row][start.col] = 0;
	openSet.push({start, getDistance(start, target)});

	int dRow[4] = {-1, 1, 0, 0};
	int dCol[4] = {0, 0, -1, 1};
	bool found = false;

	while(!openSet.empty()){
		Node current = openSet.top();
		openSet.pop();

		int r = current.pos.row;
		int c = current.pos.col;

		// Ignore stale queue entries for cells already finalized with a better score.
		if(closed[r][c]) continue;
		closed[r][c] = true;

		if(r == target.row && c == target.col){
			found = true;
			break;
		}

		for(int i=0; i<4; i++){
			Position next = {r + dRow[i], c + dCol[i]};

			if(next.row < 0 || next.row >= SIZE || next.col < 0 || next.col >= SIZE) continue;
			if(closed[next.row][next.col]) continue;
			if(!canEnemyMoveTo(next)) continue;


			int tentativeG = gScore[r][c] + 1;
			if(tentativeG < gScore[next.row][next.col]){
				gScore[next.row][next.col] = tentativeG;
				cameFrom[next.row][next.col] = current.pos;
				int f = tentativeG + getDistance(next, target);
				openSet.push({next, f});
			}
		}
	}

	if(!found){
		return start;
	}

	// Trace back to the cell directly adjacent to start.
	Position step = target;
		while(!(cameFrom[step.row][step.col].row == start.row && cameFrom[step.row][step.col].col == start.col)){
			step = cameFrom[step.row][step.col];
		}

	return step;
}

void Game::moveEnemy(Enemy& enemy, bool isSmart){
	int rowSteps[4] = {-1, 1, 0, 0};
	int colSteps[4] = {0, 0, -1, 1};
	Position options[4];
	int count = 0;

	for(int i=0; i<4; i++){
		Position next = enemy.getPosition();
		next.row += rowSteps[i];
		next.col += colSteps[i];
		if(canEnemyMoveTo(next)){
			options[count] = next;
			count++;
		}
	}

	if(count>0){
		// Smart enemy pursues via A* 85% of the time, else random behaviour to keep it fair and avoid stalemates.
		if(isSmart && (rand() % 100 < 85)){
			Position nextStep = findNextStepAStar(enemy.getPosition(), player.getPosition());
			enemy.setPosition(nextStep);
		}else{
			enemy.setPosition(options[rand() % count]);
		}
	}
}

// =======================
// State Getters & Summary
// =======================

Player& Game::getPlayer() {
    return player;
}

string Game::getMessage() {
    return message;
}

int Game::getTurns(){
	return turns;
}
int Game::getTreasuresLeft(){
	return maze.countTreasures();
}

bool Game::isOver() {
    return won || player.getLives() <= 0;
}

bool Game::hasWon(){
	return won;
}

void Game::writeSummary(ostream& out, string mode){
	string result = "STOPPED";
	if(won){
		result = "YOU WON";
	}else if(player.getLives() <= 0){
		result = "YOU LOST";
	}
	out << "        GAME OVER" << endl;
	out << endl;
	out << "Mode: " << mode << endl;
	out << "Result: " << result << endl;
	out << endl;
	out << "Score: " << player.getScore() << endl;
	out << "Treasure collected: " << player.getTreasuresCollected() << "/" << NUM_TREASURES << endl;
	out << "Lives remaining: " << player.getLives() << endl;
	out << "Turns: " << turns << endl;
}

