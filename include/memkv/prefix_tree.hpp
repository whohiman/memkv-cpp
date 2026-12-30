#ifndef MEMKV_PREFIX_TREE_HPP
#define MEMKV_PREFIX_TREE_HPP
#include <map>
#include <string>
#include <vector>
namespace memkv {
class PrefixTree {
 public:
  void insert(const std::string& word) {
    Node* cur = &root_;
    for (char c : word) cur = &cur->children[c];
    cur->terminal = true;
  }
  bool contains(const std::string& word) const {
    const Node* cur = &root_;
    for (char c : word) { auto it = cur->children.find(c); if (it == cur->children.end()) return false; cur = &it->second; }
    return cur->terminal;
  }
  std::vector<std::string> with_prefix(const std::string& prefix) const {
    const Node* cur = &root_;
    for (char c : prefix) { auto it = cur->children.find(c); if (it == cur->children.end()) return {}; cur = &it->second; }
    std::vector<std::string> out;
    collect(cur, prefix, out);
    return out;
  }
 private:
  struct Node { bool terminal = false; std::map<char, Node> children; };
  static void collect(const Node* n, const std::string& path, std::vector<std::string>& out) {
    if (n->terminal) out.push_back(path);
    for (const auto& kv : n->children) collect(&kv.second, path + kv.first, out);
  }
  Node root_;
};
}
#endif
