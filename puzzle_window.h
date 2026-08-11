#ifndef PUZZLE_WINDOW_H_
#define PUZZLE_WINDOW_H_

#include "board.h"
#include "portal_client.h"

class PuzzleWindow {
 public:
  Board GetBoard();
  void SwapPiece(int row, int col);

 private:
  PortalClient pc_;
};

#endif
