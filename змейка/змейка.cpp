#include <iostream>
#include <string>
#include <deque>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Cell { int x, y; };

bool areCellsEqual(Cell first, Cell second) {
  return first.x == second.x && first.y == second.y;
}

int boardWidth = 10, boardHeight = 8;
int applesEaten = 0;

deque<Cell> snakeCells = { { 5, 4 },{ 4, 4 },{ 3, 4 } };
vector<Cell> obstacleCells;
Cell appleCell;
Cell moveDirection = { 1, 0 };

template <class Container>
bool contains(const Container& cells, Cell target) {
  for (Cell cell : cells)
    if (areCellsEqual(cell, target)) return true;
  return false;
}

vector<Cell> findFreeCells() {
  vector<Cell> freeCells;
  for (int row = 0; row < boardHeight; row++)
    for (int column = 0; column < boardWidth; column++) {
      Cell cell = { column, row };
      if (!contains(snakeCells, cell) && !contains(obstacleCells, cell))
        freeCells.push_back(cell);
    }
  return freeCells;
}

Cell chooseRandomCell(const vector<Cell>& availableCells) {
  return availableCells[rand() % availableCells.size()];
}

void printBoard() {
  cout << "\nApples eaten: " << applesEaten << "\n";
  for (int row = 0; row < boardHeight; row++) {
    for (int column = 0; column < boardWidth; column++) {
      Cell cell = { column, row };
      if (areCellsEqual(cell, snakeCells.front())) cout << '@';
      else if (contains(snakeCells, cell))         cout << 'o';
      else if (areCellsEqual(cell, appleCell))     cout << '*';
      else if (contains(obstacleCells, cell))      cout << '#';
      else                                         cout << '.';
    }
    cout << "\n";
  }
}

int main() {
  srand(time(0));
  appleCell = chooseRandomCell(findFreeCells());
  printBoard();

  while (true) {
    cout << "w/a/s/d, Enter - forward, q - quit: ";
    string command;
    getline(cin, command);
    if (command == "q") break;

    Cell requestedDirection = moveDirection;
    if (command == "w") requestedDirection = { 0, -1 };
    if (command == "s") requestedDirection = { 0, 1 };
    if (command == "a") requestedDirection = { -1, 0 };
    if (command == "d") requestedDirection = { 1, 0 };

    Cell headCell = snakeCells[0];
    Cell requestedHeadCell = { headCell.x + requestedDirection.x,
                               headCell.y + requestedDirection.y };
    if (!areCellsEqual(requestedHeadCell, snakeCells[1]))
      moveDirection = requestedDirection;

    Cell newHeadCell = { headCell.x + moveDirection.x,
                         headCell.y + moveDirection.y };

    if (newHeadCell.x < 0 || newHeadCell.x >= boardWidth ||
      newHeadCell.y < 0 || newHeadCell.y >= boardHeight) {
      cout << "You hit the wall. Game over!\n";
      break;
    }

    bool hasEatenApple = areCellsEqual(newHeadCell, appleCell);
    if (!hasEatenApple) snakeCells.pop_back();

    if (contains(snakeCells, newHeadCell)) {
      cout << "You hit your body. Game over!\n";
      break;
    }
    if (contains(obstacleCells, newHeadCell)) {
      cout << "You hit an obstacle. Game over!\n";
      break;
    }

    snakeCells.push_front(newHeadCell);

    if (hasEatenApple) {
      applesEaten++;

      vector<Cell> freeCells = findFreeCells();
      if (freeCells.empty()) {
        printBoard();
        cout << "No free cells left. You win!\n";
        break;
      }

      if (applesEaten % 5 == 0 && freeCells.size() > 1) {
        obstacleCells.push_back(chooseRandomCell(freeCells));
        freeCells = findFreeCells();
      }
      appleCell = chooseRandomCell(freeCells);
    }

    printBoard();
  }
}
