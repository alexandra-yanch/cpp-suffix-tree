#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct Node {
  int l, r;
  int link;
  int suffStart;
  unordered_map<int, int> next;
  Node(int left = 0, int right = -1)
      : l(left), r(right), link(0), suffStart(-1) {}
};

class SuffTree {
private:
  vector<int> t;
  vector<Node> ns;
  int actN = 0;
  int actEdge = -1;
  int actLen = 0;
  int rem = 0;
  int lastNN = -1;
  int edgeLen(int v, int pos) {
    int right = (ns[v].r == -1) ? pos : ns[v].r;
    return right - ns[v].l + 1;
  }
  int newN(int l, int r) {
    ns.emplace_back(l, r);
    return (int)ns.size() - 1;
  }
  void extend(int pos) {
    rem++;
    lastNN = -1;
    while (rem > 0) {
      if (actLen == 0) {
        actEdge = pos;
      }
      int sym = t[actEdge];
      if (ns[actN].next.find(sym) == ns[actN].next.end()) {
        int leaf = newN(pos, -1);
        ns[leaf].suffStart = pos - rem + 1;
        ns[actN].next[sym] = leaf;
        if (lastNN != -1) {
          ns[lastNN].link = actN;
          lastNN = -1;
        }
      } else {
        int nextN = ns[actN].next[sym];
        int len = edgeLen(nextN, pos);
        if (actLen >= len) {
          actEdge += len;
          actLen -= len;
          actN = nextN;
          continue;
        }
        if (t[ns[nextN].l + actLen] == t[pos]) {
          if (lastNN != -1 && actN != 0) {
            ns[lastNN].link = actN;
            lastNN = -1;
          }
          actLen++;
          break;
        }
        int split = newN(ns[nextN].l, ns[nextN].l + actLen - 1);
        ns[actN].next[sym] = split;
        int leaf = newN(pos, -1);
        ns[leaf].suffStart = pos - rem + 1;
        ns[split].next[t[pos]] = leaf;
        ns[nextN].l += actLen;
        ns[split].next[t[ns[nextN].l]] = nextN;
        if (lastNN != -1) {
          ns[lastNN].link = split;
        }
        lastNN = split;
      }
      rem--;
      if (actN == 0 && actLen > 0) {
        actLen--;
        actEdge = pos - rem + 1;
      } else if (actN != 0) {
        actN = ns[actN].link;
      }
    }
  }

  void collectPos(int v, vector<int> &res) {
    vector<int> st;
    st.push_back(v);
    while (!st.empty()) {
      int u = st.back();
      st.pop_back();
      if (ns[u].suffStart != -1) {
        int p = ns[u].suffStart;
        if (p < (int)t.size() - 1) {
          res.push_back(p + 1);
        }
      }
      for (const auto &edge : ns[u].next) {
        st.push_back(edge.second);
      }
    }
  }

public:
  SuffTree(const string &s) {
    t.reserve(s.size() + 1);
    for (unsigned char c : s) {
      t.push_back((int)c);
    }
    t.push_back(256);
    ns.reserve(2 * t.size() + 1);
    ns.emplace_back(0, -1);
    ns[0].link = 0;
    for (int i = 0; i < (int)t.size(); i++) {
      extend(i);
    }
  }
  vector<int> find(const string &patt) {
    vector<int> res;
    if (patt.empty()) {
      for (int i = 1; i <= (int)t.size(); i++) {
        res.push_back(i);
      }
      return res;
    }
    int v = 0;
    int j = 0;
    while (j < (int)patt.size()) {
      int sym = (unsigned char)patt[j];
      auto it = ns[v].next.find(sym);
      if (it == ns[v].next.end()) {
        return res;
      }
      int u = it->second;
      int edgePos = ns[u].l;
      int right = (ns[u].r == -1) ? (int)t.size() - 1 : ns[u].r;
      while (edgePos <= right && j < (int)patt.size()) {
        if (t[edgePos] != (unsigned char)patt[j]) {
          return res;
        }
        edgePos++;
        j++;
      }
      v = u;
    }
    collectPos(v, res);
    sort(res.begin(), res.end());
    return res;
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  string t;
  getline(cin, t);
  SuffTree tree(t);
  string patt;
  int num = 0;
  while (getline(cin, patt)) {
    num++;
    vector<int> poss = tree.find(patt);
    if (poss.empty()) {
      continue;
    }
    cout << num << ": ";
    for (int i = 0; i < (int)poss.size(); i++) {
      if (i > 0) {
        cout << ", ";
      }
      cout << poss[i];
    }
    cout << '\n';
  }
  return 0;
}
