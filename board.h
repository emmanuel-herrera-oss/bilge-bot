#ifndef BOARD_H_
#define BOARD_H_

#include <array>
#include <iostream>

class Board {
 public:
  Board();
  static constexpr int kWidth = 6;
  static constexpr int kHeight = 12;
  static constexpr int kNumberOfPieceTypes = 5;

  bool operator==(const Board& other) const;
  std::array<int, kWidth>& operator[](std::size_t row);
  const std::array<int, kWidth>& operator[](std::size_t index) const;

  bool IsValid() const;
  void Randomize();
  void Fillvoids();
  void Cascade();
  std::array<std::array<int, Board::kWidth>, Board::kHeight> FindMatches();

 private:
  std::array<std::array<int, kWidth>, kHeight> pieces_;
};
std::ostream& operator<<(std::ostream& os, const Board& board);
#endif
