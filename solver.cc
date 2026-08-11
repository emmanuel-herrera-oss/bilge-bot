#include "solver.h"

#include <array>

#include "board.h"

/**
 * @brief Finds matches and cascades the given board.
 * @returns Number of pieces that matched.
 */
int CalculateBoardScore(Board& board) {
  int totalScore = 0;
  int currentScore = 1;
  while (currentScore > 0) {
    auto matches = board.FindMatches();
    int sum = 0;
    for (int y = 0; y < Board::kHeight; y++) {
      for (int x = 0; x < Board::kWidth; x++) {
        if (matches[y][x] == 1) {
          sum++;
        }
      }
    }
    currentScore = sum;
    totalScore += currentScore;
    board.Cascade();
  }
  return totalScore;
}

/**
 * @brief Returns the move that makes the most points
 */
Move MonteCarloSolver::FindBestMove(const Board& board, int recurse) {
  Board board_copy = board;
  Move best_move, current_move;
  for (int row = 0; row < Board::kHeight; row++) {
    for (int col = 0; col < Board::kWidth - 1; col += 1) {
      int tmp = board_copy[row][col];
      board_copy[row][col] = board_copy[row][col + 1];
      board_copy[row][col + 1] = tmp;
      current_move.immediate_score = CalculateBoardScore(board_copy);
      double predicted_score = 0;
      if (recurse) {
        for (int i = 0; i < MonteCarloSolver::kMonteCarloIterations; i++) {
          Board tmp = board_copy;
          tmp.Fillvoids();
          auto predicted_best_move = FindBestMove(tmp, recurse - 1);
          predicted_score =
              predicted_score +
              (predicted_best_move.total_score - predicted_score) / (i + 1);
        }
      }
      current_move.predicted_score = predicted_score;
      current_move.total_score =
          current_move.immediate_score + current_move.predicted_score;
      if (current_move.total_score > best_move.total_score) {
        best_move = current_move;
        best_move.row = row;
        best_move.col = col;
      }
      board_copy = board;
    }
  }
  return best_move;
}
