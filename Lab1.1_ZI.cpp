#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

struct TrieNode {
    TrieNode* children[2];
    bool is_end;
    TrieNode() {
        children[0] = children[1] = nullptr;
        is_end = false;
    }
};

void insert(TrieNode* root, const string& code) {
    TrieNode* cur = root;
    for (char c : code) {
        int b = c - '0';
        if (cur->children[b] == nullptr) cur->children[b] = new TrieNode();
        cur = cur->children[b];
    }
    cur->is_end = true;
}

int main() {
    ifstream in("input.txt");
    ofstream out("output.txt");
    if (!in.is_open()) {
        cerr << "Cannot open input.txt" << endl;
        return 1;
    }
    if (!out.is_open()) {
        cerr << "Cannot open output.txt" << endl;
        return 1;
    }
    int k;
    in >> k;
    string s;
    in >> s;
    vector<string> codes(k);
    for (int i = 0; i < k; i++) {
        in >> codes[i];
    }
    string bitstr;
    bitstr.reserve(s.size() * 52);
    for (char ch : s) {
        int idx = ch - 'A';
        if (ch > 'Z') idx = 26 + ch - 'a';
        bitstr += codes[idx];
    }
    int n = bitstr.size();
    TrieNode* root = new TrieNode();
    for (const string& code : codes) {
        insert(root, code);
    }
    vector<int> dp(n + 1, -1);
    dp[n] = 0;
    vector<int> max_dp(n + 1, -1);
    max_dp[n] = 0;
    for (int pos = n - 1; pos >= 0; pos--) {
        if (max_dp[pos + 1] == -1) {
            dp[pos] = -1;
        }
        else {
            int current_max = -1;
            TrieNode* cur = root;
            int l = 0;
            while (true) {
                if (pos + l >= n) break;
                int bit = bitstr[pos + l] - '0';
                if (cur->children[bit] == nullptr) {
                    int from = pos + l + 1;
                    if (from <= n && max_dp[from] != -1) {
                        current_max = max(current_max, 1 + max_dp[from]);
                    }
                    break;
                }
                cur = cur->children[bit];
                l++;
                if (cur->is_end) {
                    cur = root;
                }
                if (cur != root) {
                    int next = pos + l;
                    if (dp[next] != -1) {
                        current_max = max(current_max, 1 + dp[next]);
                    }
                }
            }
            dp[pos] = current_max;
        }
        max_dp[pos] = max(dp[pos], max_dp[pos + 1]);
    }
    int ans = dp[0];
    if (ans <= 0) ans = -1;
    out << ans << endl;
    return 0;
}