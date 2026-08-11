#include "puzzle_window.h"

#include <tuple>

// Sometimes the colors are off by a little bit
static bool IsSameColor(const unsigned char* rgb, unsigned char r,
                        unsigned char g, unsigned char b) {
  unsigned char thresh = 5;
  return abs(rgb[0] - r) <= thresh && abs(rgb[1] - g) <= thresh &&
         abs(rgb[2] - b) <= thresh;
}

std::tuple<int, int> GetPieceScreenCoordinates(int row, int col) {
  return {345 + col * 45, 476 + row * 45};
}
// Map from pixel color to piece type
static int DetectPiece(int row, int col, const Image& screenshot) {
  auto [display_x, display_y] = GetPieceScreenCoordinates(row, col);
  auto rgb = screenshot.PixelAt(display_x, display_y);
  if (IsSameColor(rgb, 29, 151, 178) || IsSameColor(rgb, 13, 106, 169)) {
    return 0;
  }
  if (IsSameColor(rgb, 226, 243, 243) || IsSameColor(rgb, 91, 143, 194)) {
    return 1;
  }
  if (IsSameColor(rgb, 5, 132, 203) || IsSameColor(rgb, 3, 99, 178)) {
    return 2;
  }
  if (IsSameColor(rgb, 116, 224, 249) || IsSameColor(rgb, 47, 135, 196)) {
    return 3;
  }
  if (IsSameColor(rgb, 26, 88, 211) || IsSameColor(rgb, 11, 81, 181)) {
    return 4;
  }
  if (IsSameColor(rgb, 54, 213, 225) || IsSameColor(rgb, 22, 130, 187)) {
    return 5;
  }
  return -1;
}

/**
 * @brief Get a Board object from what's currently on screen.
 */
Board PuzzleWindow::GetBoard() {
  auto image = pc_.GrabScreen();
  Board board;
  for (int row = 0; row < Board::kHeight; row++) {
    for (int col = 0; col < Board::kWidth; col++) {
      board[row][col] = DetectPiece(row, col, image);
    }
  }
  return board;
}

/**
 * @brief Swap the given piece with its right neighbor
 */
void PuzzleWindow::SwapPiece(int row, int col) {
  auto image = pc_.GrabScreen();
  auto [display_x, display_y] = GetPieceScreenCoordinates(row, col);
  pc_.Click(display_x / 1.25 + 15, display_y / 1.25 + 15);
}
