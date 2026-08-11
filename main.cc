#include <chrono>
#include <iostream>
#include <thread>

#include "board.h"
#include "puzzle_window.h"
#include "solver.h"

int main() {
  PuzzleWindow puzzle_window;
  Board board, previous_board;
  MonteCarloSolver solver;
  int round = 0, points = 0;
  while (true) {
    std::cout << "Waiting for new board..." << std::endl;
    while (board == previous_board || !board.IsValid()) {
      board = puzzle_window.GetBoard();
      std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
    previous_board = board;
    std::cout << board << std::endl << "---------------" << std::endl;
    auto best_move = solver.FindBestMove(board, 1);
    std::cout << "Immediate Score: " << best_move.immediate_score
              << "\nPredicted Score: " << best_move.predicted_score
              << "\nRow: " << best_move.row << "\nCol: " << best_move.col
              << std::endl;
    round++;
    points += best_move.immediate_score;
    std::cout << points << " points (" << 1.0 * points / round << " per round)"
              << std::endl;
    // puzzle_window.SwapPiece(best_move.row, best_move.col);
  }
  return 0;
}
