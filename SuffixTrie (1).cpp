#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;

struct TrieNode {
    map<char, int> next;
};

class SuffixTrie {
public:
    SuffixTrie(const string& text) : T(text) {
        nodes.push_back(TrieNode());
        build();
    }

    int nodeCount() const {
        return nodes.size();
    }

    bool containsSubstring(const string& p) const {
        int node = 0;
        for (size_t i = 0; i < p.size(); i++) {
            map<char, int>::const_iterator it = nodes[node].next.find(p[i]);
            if (it == nodes[node].next.end())
                return false;
            node = it->second;
        }
        return true;
    }

    void printEdges() const {
        for (size_t u = 0; u < nodes.size(); u++)
            for (map<char, int>::const_iterator it = nodes[u].next.begin();
                 it != nodes[u].next.end(); ++it)
                cout << "  " << u << " --" << it->first << "--> " << it->second << "\n";
    }

    void printTree() const {
        printTree(0, 0);
    }

private:
    string T;
    vector<TrieNode> nodes;

    int newNode() {
        nodes.push_back(TrieNode());
        return nodes.size() - 1;
    }

    void build() {
        int n = T.size();
        for (int i = n - 1; i >= 0; i--) {
            int node = 0;
            int j = i;
            while (j < n) {
                map<char, int>::iterator it = nodes[node].next.find(T[j]);
                if (it == nodes[node].next.end())
                    break;
                node = it->second;
                j++;
            }
            for (int k = j; k < n; k++) {
                int created = newNode();
                nodes[node].next[T[k]] = created;
                node = created;
            }
        }
    }

    void printTree(int u, int depth) const {
        for (int i = 0; i < depth; i++)
            cout << "    ";
        cout << u << "\n";
        for (map<char, int>::const_iterator it = nodes[u].next.begin();
             it != nodes[u].next.end(); ++it) {
            for (int i = 0; i <= depth; i++)
                cout << "    ";
            cout << "[" << it->first << "]\n";
            printTree(it->second, depth + 2);
        }
    }
};

int main() {
    string text;
    cout << "Enter text: ";
    getline(cin, text);

    if (text.empty()) {
        cout << "Empty text\n";
        return 0;
    }

    SuffixTrie trie(text);

    cout << "\nNumber of nodes: " << trie.nodeCount() << "\n";
    cout << "\nEdges (parent --char--> child):\n";
    trie.printEdges();
    cout << "\nTrie structure:\n";
    trie.printTree();

    int q;
    cout << "\nNumber of substring queries: ";
    if (!(cin >> q))
        return 0;
    for (int i = 0; i < q; i++) {
        string p;
        cout << "Enter pattern: ";
        cin >> p;
        cout << "\"" << p << "\" is "
             << (trie.containsSubstring(p) ? "a substring" : "not a substring")
             << " of the text\n";
    }
    return 0;
}
