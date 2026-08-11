#ifndef SOLVER_H_
#define SOLVER_H_

#include "board.h"

struct Move {
  int row;
  int col;
  int total_score = {0};
  int immediate_score = {0};
  int predicted_score = {0};
};

/**
 * @brief Finds the move that makes the most points this round. Doesn't take
 * into account how it leaves the board state for the next move or anything like
 * that
 */
class MonteCarloSolver {
 public:
  Move FindBestMove(const Board& board, int recurse);

 private:
  static constexpr int kMonteCarloIterations = 100;
};
#endif
