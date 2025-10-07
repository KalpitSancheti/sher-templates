#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>
using namespace std;

struct TrieNode {
    unordered_map<char, TrieNode*> children;
    int wordCount;
    int prefixCount;
    TrieNode() : wordCount(0), prefixCount(0) {}
};

class Trie {
public:
    Trie() { root = new TrieNode(); }

    void insert(const string &word) {
        TrieNode* node = root;
        for (char c : word) {
            node->prefixCount++;
            if (!node->children.count(c))
                node->children[c] = new TrieNode();
            node = node->children[c];
        }
        node->prefixCount++;
        node->wordCount++;
    }

    bool find(const string &word) {
        TrieNode* node = root;
        for (char c : word) {
            if (!node->children.count(c))
                return false;
            node = node->children[c];
        }
        return node->wordCount > 0;
    }

    int countWord(const string &word) {
        TrieNode* node = root;
        for (char c : word) {
            if (!node->children.count(c))
                return 0;
            node = node->children[c];
        }
        return node->wordCount;
    }

    int countPrefix(const string &prefix) {
        TrieNode* node = root;
        for (char c : prefix) {
            if (!node->children.count(c))
                return 0;
            node = node->children[c];
        }
        return node->prefixCount;
    }

    bool remove(const string &word) {
        return removeHelper(root, word, 0);
    }

    vector<string> listWords() {
        vector<string> words;
        string current;
        dfs(root, current, words);
        return words;
    }

private:
    TrieNode* root;

    bool removeHelper(TrieNode* node, const string &word, int index) {
        if (index == word.size()) {
            if (node->wordCount == 0)
                return false;
            node->wordCount--;
            node->prefixCount--;
            return node->children.empty() && node->wordCount == 0;
        }
        char c = word[index];
        if (!node->children.count(c))
            return false;
        bool shouldDelete = removeHelper(node->children[c], word, index + 1);
        node->prefixCount--;
        if (shouldDelete) {
            delete node->children[c];
            node->children.erase(c);
            return node->children.empty() && node->wordCount == 0;
        }
        return false;
    }

    void dfs(TrieNode* node, string &current, vector<string> &words) {
        if (node->wordCount > 0)
            words.push_back(current);
        for (auto &p : node->children) {
            current.push_back(p.first);
            dfs(p.second, current, words);
            current.pop_back();
        }
    }
};

int main() {
    Trie trie;
    trie.insert("apple");
    trie.insert("app");
    cout << trie.find("app") << endl;        // 1
    cout << trie.countWord("app") << endl;     // 1
    cout << trie.countPrefix("app") << endl;   // 2
    vector<string> words = trie.listWords();
    for (const string &w : words)
        cout << w << " ";
    cout << endl;
    trie.remove("app");
    cout << trie.find("app") << endl;          // 0
    return 0;
}
