#ifndef MEMKV_SORTED_SET_HPP
#define MEMKV_SORTED_SET_HPP

#include <cstddef>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace memkv {

class SortedSet {
 public:
  bool add(const std::string& member, double score);
  bool remove(const std::string& member);
  bool get_score(const std::string& member, double& out) const;
  int64_t rank(const std::string& member) const;
  double incr_by(const std::string& member, double delta);
  std::vector<std::pair<std::string, double>> range(int64_t start, int64_t stop) const;
  std::vector<std::pair<std::string, double>> items() const;
  size_t size() const { return scores_.size(); }
  bool empty() const { return scores_.empty(); }

 private:
  std::unordered_map<std::string, double> scores_;
};

}  // namespace memkv

#endif
