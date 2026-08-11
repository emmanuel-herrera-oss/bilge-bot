#ifndef UTIL_H_
#define UTIL_H_

#include <random>

namespace bilge_bot {
/**
 * @brief Returns a random integer between min and max (inclusive)
 */
inline int GetRandomInt(int min, int max) {
  static thread_local std::mt19937 gen(std::random_device{}());

  std::uniform_int_distribution<int> distrib(min, max);

  return distrib(gen);
}
}  // namespace bilge_bot
#endif
