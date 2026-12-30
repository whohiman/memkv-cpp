#ifndef MEMKV_MIN_HEAP_HPP
#define MEMKV_MIN_HEAP_HPP
#include <functional>
#include <queue>
#include <vector>
namespace memkv {
template <typename T>
using MinHeap = std::priority_queue<T, std::vector<T>, std::greater<T>>;
}
#endif
