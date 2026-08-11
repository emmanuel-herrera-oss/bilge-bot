#include "board.h"

#include <iostream>

#include "util.h"

Board::Board() {
  for (int row = 0; row < kHeight; row++) {
    for (int col = 0; col < kWidth; col++) {
      pieces_[row][col] = -1;
    }
  }
}
std::ostream& operator<<(std::ostream& os, const Board& board) {
  for (int row = 0; row < Board::kHeight; row++) {
    for (int col = 0; col < Board::kWidth; col++) {
      os << board[row][col] << ' ';
    }
    if (row != Board::kHeight - 1) {
      os << std::endl;
    }
  }
  return os;
}

bool Board::operator==(const Board& other) const {
  for (int row = 0; row < kHeight; row++) {
    for (int col = 0; col < kWidth; col++) {
      if (pieces_[row][col] != other[row][col]) {
        return false;
      }
    }
  }
  return true;
}

bool Board::IsValid() const {
  for (int row = 0; row < kHeight; row++) {
    for (int col = 0; col < kWidth; col++) {
      if (pieces_[row][col] < 0 || pieces_[row][col] > kNumberOfPieceTypes) {
        return false;
      }
    }
  }
  return true;
}

void Board::Randomize() {
  for (int row = 0; row < kHeight; row++) {
    for (int col = 0; col < kWidth; col++) {
      pieces_[row][col] = bilge_bot::GetRandomInt(0, kNumberOfPieceTypes);
    }
  }
}

void Board::Fillvoids() {
  for (int row = 0; row < kHeight; row++) {
    for (int col = 0; col < kWidth; col++) {
      if (pieces_[row][col] == -1) {
        pieces_[row][col] = bilge_bot::GetRandomInt(0, 5);
      }
    }
  }
}

void Board::Cascade() {
  auto matches = FindMatches();
  for (int col = 0; col < Board::kWidth; col++) {
    int write = 0, read = 0;
    while (write < Board::kHeight) {
      if (read >= Board::kHeight) {
        pieces_[write][col] = -1;
        write++;
      } else if (matches[read][col] == 0) {
        pieces_[write][col] = pieces_[read][col];
        read++;
        write++;
      } else {
        read++;
      }
    }
  }
}

std::array<std::array<int, Board::kWidth>, Board::kHeight>
Board::FindMatches() {
  std::array<std::array<int, Board::kWidth>, Board::kHeight> matches{};

  // Horizontal scan for groups of 3+
  for (int row = 0; row < Board::kHeight; row++) {
    int count = 0, current = -1;
    for (int col = 0; col < Board::kWidth; col++) {
      if (pieces_[row][col] == current) {
        count++;
        continue;
      }
      // Current piece different from last piece - count length of last sequence
      if (count >= 3) {
        for (int i = 0; i < count; i++) {
          if (current != -1) {
            matches[row][col - count + i] = 1;
          }
        }
      }
      count = 1;
      current = pieces_[row][col];
    }
    // Reached end of row
    if (count >= 3) {
      for (int i = 0; i < count; i++) {
        if (pieces_[row][Board::kWidth - 1] != -1) {
          matches[row][Board::kWidth - count + i] = 1;
        }
      }
    }
  }

  // Vertical scan for groups of 3+
  for (int col = 0; col < Board::kWidth; col++) {
    int count = 0, current = -1;
    for (int row = 0; row < Board::kHeight; row++) {
      if (pieces_[row][col] == current) {
        count++;
        continue;
      }
      // Current piece different from last piece - count last sequence
      if (count >= 3) {
        for (int i = 0; i < count; i++) {
          if (current != -1) {
            matches[row - count + i][col] = 1;
          }
        }
      }
      count = 1;
      current = pieces_[row][col];
    }
    // Reached bottom of column
    if (count >= 3) {
      for (int i = 0; i < count; i++) {
        if (pieces_[Board::kHeight - 1][col] != -1) {
          matches[Board::kHeight - count + i][col] = 1;
        }
      }
    }
  }
  return matches;
}

std::array<int, Board::kWidth>& Board::operator[](size_t row) {
  return pieces_[row];
}

const std::array<int, Board::kWidth>& Board::operator[](size_t row) const {
  return pieces_[row];
}
