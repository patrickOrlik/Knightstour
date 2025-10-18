#include <stdio.h>
#define SIZE 8
typedef unsigned int board_t[SIZE][SIZE];

#define MOVE_COUNT 8 /**< Number of moves that a knight can make */
// 2d array that defines the possible moves
const int MOVES_X[MOVE_COUNT] = {2, 1, -1, -2, -2, -1, 1, 2};
const int MOVES_Y[MOVE_COUNT] = {1, 2, 2, 1, -1, -2, -2, -1};

bool move_is_possible(int move_id, int x, int y, board_t board) {
  // makes a move
  x += MOVES_X[move_id];
  y += MOVES_Y[move_id];
  // checks if the move is valid (if its out of bounds or the square has already
  // been visited) if its valid the function returns true
  if (x < SIZE && y < SIZE && x >= 0 && y >= 0 && board[x][y] == false)
    return true;
  else
    return false;
}

unsigned int tour_greedy(size_t start_x, size_t start_y) {
  // squares visited starts at 1 to mark starting position as visited
  unsigned int Squares_visited = 1;
  int x = start_x;
  int y = start_y;
  bool made_a_move;
  // clears the board and sets starting pos to true
  board_t board = {0};
  board[x][y] = true;
  do {
    made_a_move = false;
    // goes through all possible moves until it finds one that is possible
    // when none is possible it returns the amount of squares visited
    for (int move_id = 0; move_id < MOVE_COUNT; move_id++) {
      if (move_is_possible(move_id, x, y, board)) {
        x += MOVES_X[move_id];
        y += MOVES_Y[move_id];
        board[x][y] = true;
        Squares_visited++;
        made_a_move = true;
        break;
      }
    }
  } while (made_a_move);
  return Squares_visited;
}

void greedy_tour_from_each_square() {
  // defines a board with results
  board_t results;
  // goes through all possible starting coordinates on the board. and perfoms a
  // knightstour it then stores the amount of squares visited in the 2d results
  // array
  for (int start_x = 0; start_x < SIZE; start_x++) {
    for (int start_y = 0; start_y < SIZE; start_y++) {
      results[start_x][start_y] = tour_greedy(start_x, start_y);
    }
  }
  // prints the result array as a grid.
  printf("Greedy knights tour result:\n");
  for (int y = 0; y < SIZE; y++) {
    for (int x = 0; x < SIZE; x++) {
      printf("%d  ", results[x][y]);
    }
    printf("\n");
  }
}