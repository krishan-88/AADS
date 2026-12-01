//  NOTATION
//    n = number of keys in the tree      m = order (max children per node), m >= 3
//    t = ceil(m/2) (min children)        h = height = number of levels (root = level 1)
//    N = number of nodes                 w = maximum number of nodes on one level
//    h = O(log_t n),  N <= n
#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <sstream>
#include <iomanip>
#include <string>
using namespace std;

template <class T>
class BTree {
private:
    struct Node {
        bool leaf;
        vector<T> keys;
        vector<Node*> pointers;
        Node(bool isLeaf) : leaf(isLeaf) {}
        int keyTally() const { return (int)keys.size(); }
    };
    typedef pair<Node*, int> PathItem;

    int m;
    int maxKeys;
    int minKeys;
    Node* root;

    int findPos(const Node* node, const T& K) const {
        int i = 0;
        while (i < node->keyTally() && node->keys[i] < K) i++;
        return i;
    }

    bool isEqualAt(const Node* node, int i, const T& K) const {
        return i < node->keyTally() && !(K < node->keys[i]);
    }

    Node* splitNode(Node* node, int mid, T& up) {
        Node* right = new Node(node->leaf);
        up = node->keys[mid];
        right->keys.assign(node->keys.begin() + mid + 1, node->keys.end());
        node->keys.erase(node->keys.begin() + mid, node->keys.end());
        if (!node->leaf) {
            right->pointers.assign(node->pointers.begin() + mid + 1, node->pointers.end());
            node->pointers.erase(node->pointers.begin() + mid + 1, node->pointers.end());
        }
        return right;
    }

    void redistribute(Node* parent, int li) {
        Node* L = parent->pointers[li];
        Node* R = parent->pointers[li + 1];
        vector<T> allK(L->keys);
        allK.push_back(parent->keys[li]);
        allK.insert(allK.end(), R->keys.begin(), R->keys.end());
        vector<Node*> allP;
        if (!L->leaf) {
            allP = L->pointers;
            allP.insert(allP.end(), R->pointers.begin(), R->pointers.end());
        }
        int total = (int)allK.size();
        int mid = (total - 1) / 2;
        L->keys.assign(allK.begin(), allK.begin() + mid);
        parent->keys[li] = allK[mid];
        R->keys.assign(allK.begin() + mid + 1, allK.end());
        if (!L->leaf) {
            L->pointers.assign(allP.begin(), allP.begin() + mid + 1);
            R->pointers.assign(allP.begin() + mid + 1, allP.end());
        }
    }

    void mergeNodes(Node* parent, int li) {
        Node* L = parent->pointers[li];
        Node* R = parent->pointers[li + 1];
        L->keys.push_back(parent->keys[li]);
        L->keys.insert(L->keys.end(), R->keys.begin(), R->keys.end());
        if (!L->leaf)
            L->pointers.insert(L->pointers.end(), R->pointers.begin(), R->pointers.end());
        parent->keys.erase(parent->keys.begin() + li);
        parent->pointers.erase(parent->pointers.begin() + li + 1);
        delete R;
    }

    void destroy(Node* n) {
        if (!n) return;
        if (!n->leaf)
            for (size_t i = 0; i < n->pointers.size(); i++) destroy(n->pointers[i]);
        delete n;
    }

    static string keysStr(const Node* n) {
        ostringstream os;
        os << "[";
        for (int i = 0; i < n->keyTally(); i++) os << (i ? " " : "") << n->keys[i];
        os << "]";
        return os.str();
    }

    int countKeysRec(Node* n) const {
        if (!n) return 0;
        int c = n->keyTally();
        if (!n->leaf)
            for (size_t i = 0; i < n->pointers.size(); i++) c += countKeysRec(n->pointers[i]);
        return c;
    }

    int countNodesRec(Node* n) const {
        if (!n) return 0;
        int c = 1;
        if (!n->leaf)
            for (size_t i = 0; i < n->pointers.size(); i++) c += countNodesRec(n->pointers[i]);
        return c;
    }

    int countLeavesRec(Node* n) const {
        if (!n) return 0;
        if (n->leaf) return 1;
        int c = 0;
        for (size_t i = 0; i < n->pointers.size(); i++) c += countLeavesRec(n->pointers[i]);
        return c;
    }

    bool validateRec(Node* n, const T* lo, const T* hi, int depth, int& leafDepth,
                     bool isRoot, string& err) const {
        int k = n->keyTally();
        if (k > maxKeys)            { err = "node has more than m-1 keys"; return false; }
        if (!isRoot && k < minKeys) { err = "non-root node has fewer than ceil(m/2)-1 keys"; return false; }
        if (isRoot && k < 1)        { err = "root is empty"; return false; }
        for (int i = 0; i < k; i++) {
            if (i > 0 && !(n->keys[i - 1] < n->keys[i])) { err = "keys not strictly increasing"; return false; }
            if (lo && !(*lo < n->keys[i]))               { err = "key violates lower bound from ancestor"; return false; }
            if (hi && !(n->keys[i] < *hi))               { err = "key violates upper bound from ancestor"; return false; }
        }
        if (n->leaf) {
            if (!n->pointers.empty()) { err = "leaf has pointers"; return false; }
            if (leafDepth == -1) leafDepth = depth;
            else if (leafDepth != depth) { err = "leaves are not all on the same level"; return false; }
            return true;
        }
        if ((int)n->pointers.size() != k + 1) { err = "non-leaf must have keys+1 pointers"; return false; }
        if (isRoot && n->pointers.size() < 2) { err = "root has fewer than 2 subtrees"; return false; }
        for (int i = 0; i <= k; i++) {
            const T* l = (i == 0) ? lo : &n->keys[i - 1];
            const T* h2 = (i == k) ? hi : &n->keys[i];
            if (!n->pointers[i]) { err = "NULL child in non-leaf"; return false; }
            if (!validateRec(n->pointers[i], l, h2, depth + 1, leafDepth, false, err)) return false;
        }
        return true;
    }

public:
    BTree(int order) : root(NULL) {
        m = (order < 3) ? 3 : order;
        maxKeys = m - 1;
        minKeys = (m + 1) / 2 - 1;
    }
    ~BTree() { clear(); }

    BTree(const BTree&) = delete;
    BTree& operator=(const BTree&) = delete;

    void clear() { destroy(root); root = NULL; }

    int order() const { return m; }

    bool searchPrint(const T& K) const {
        Node* node = root;
        int level = 1;
        while (node) {
            int i = findPos(node, K);
            cout << "   level " << level << ": " << keysStr(node) << "\n";
            if (isEqualAt(node, i, K)) {
                cout << "   found at position " << i << " of this node (" << level << " node(s) read)\n";
                return true;
            }
            if (node->leaf) break;
            node = node->pointers[i];
            level++;
        }
        cout << "   not found (" << level << " node(s) read)\n";
        return false;
    }

    bool insert(const T& K) {
        if (root == NULL) {
            root = new Node(true);
            root->keys.push_back(K);
            return true;
        }
        vector<PathItem> path;
        Node* node = root;
        while (true) {
            int i = findPos(node, K);
            if (isEqualAt(node, i, K)) return false;
            if (node->leaf) break;
            path.push_back(PathItem(node, i));
            node = node->pointers[i];
        }

        T key = K;
        Node* rightChild = NULL;
        int pos = findPos(node, key);
        while (true) {
            node->keys.insert(node->keys.begin() + pos, key);
            if (rightChild)
                node->pointers.insert(node->pointers.begin() + pos + 1, rightChild);
            if (node->keyTally() <= maxKeys) break;

            T up;
            Node* right = splitNode(node, m / 2, up);
            if (path.empty()) {
                Node* newRoot = new Node(false);
                newRoot->keys.push_back(up);
                newRoot->pointers.push_back(node);
                newRoot->pointers.push_back(right);
                root = newRoot;
                break;
            }
            pos = path.back().second;
            node = path.back().first;
            path.pop_back();
            key = up;
            rightChild = right;
        }
        return true;
    }

    bool remove(const T& K) {
        if (root == NULL) return false;
        vector<PathItem> path;
        Node* node = root;
        int i;
        while (true) {
            i = findPos(node, K);
            if (isEqualAt(node, i, K)) break;
            if (node->leaf) return false;
            path.push_back(PathItem(node, i));
            node = node->pointers[i];
        }

        if (!node->leaf) {
            Node* target = node;
            int ti = i;
            path.push_back(PathItem(node, i));
            Node* cur = node->pointers[i];
            while (!cur->leaf) {
                path.push_back(PathItem(cur, cur->keyTally()));
                cur = cur->pointers[cur->keyTally()];
            }
            target->keys[ti] = cur->keys.back();
            cur->keys.pop_back();
            node = cur;
        } else {
            node->keys.erase(node->keys.begin() + i);
        }

        bool done = false;
        while (!done && !path.empty() && node->keyTally() < minKeys) {
            Node* parent = path.back().first;
            int idx = path.back().second;
            path.pop_back();
            Node* leftS  = (idx > 0) ? parent->pointers[idx - 1] : NULL;
            Node* rightS = (idx < parent->keyTally()) ? parent->pointers[idx + 1] : NULL;

            if (leftS && leftS->keyTally() > minKeys) {
                redistribute(parent, idx - 1);
                done = true;
            } else if (rightS && rightS->keyTally() > minKeys) {
                redistribute(parent, idx);
                done = true;
            } else {
                if (rightS) mergeNodes(parent, idx);
                else        mergeNodes(parent, idx - 1);
                node = parent;
            }
        }
        if (root->keyTally() == 0) {
            Node* old = root;
            if (root->leaf) root = NULL;
            else root = root->pointers[0];
            delete old;
        }
        return true;
    }

    void levelOrder() const {
        if (!root) { cout << "(empty tree)\n"; return; }
        queue<Node*> q;
        q.push(root);
        int level = 1;
        while (!q.empty()) {
            int cnt = (int)q.size();
            cout << "Level " << level++ << ": ";
            while (cnt--) {
                Node* n = q.front(); q.pop();
                cout << keysStr(n) << " ";
                if (!n->leaf)
                    for (size_t i = 0; i < n->pointers.size(); i++) q.push(n->pointers[i]);
            }
            cout << "\n";
        }
    }

    int height() const {
        int h = 0;
        for (Node* n = root; n; n = n->leaf ? NULL : n->pointers[0]) h++;
        return h;
    }

    int countKeys()   const { return countKeysRec(root); }
    int countNodes()  const { return countNodesRec(root); }
    int countLeaves() const { return countLeavesRec(root); }

    double utilization() const {
        int N = countNodes();
        if (N == 0) return 0.0;
        return 100.0 * countKeys() / ((double)N * maxKeys);
    }

    bool validate(string& err) const {
        if (!root) { err = "ok (empty)"; return true; }
        int leafDepth = -1;
        bool ok = validateRec(root, NULL, NULL, 1, leafDepth, true, err);
        if (ok) err = "ok";
        return ok;
    }
};

static bool parseWholeInt(const string& s, int& v) {
    istringstream is(s);
    char extra;
    return (is >> v) && !(is >> extra);
}

static bool readInt(const string& prompt, int& v) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return false;
        if (parseWholeInt(line, v)) return true;
        cout << "  please type a whole number\n";
    }
}

int main() {
    int order;
    if (!readInt("Enter order m (>= 3): ", order)) return 0;
    if (order < 3) { cout << "order too small, using 3\n"; order = 3; }
    BTree<int> tree(order);

    while (true) {
        cout << "\n====== B-TREE MENU ======\n"
             << "1. Insert (one or many keys, space separated)\n"
             << "2. Delete\n"
             << "3. Search\n"
             << "4. Display\n"
             << "5. Statistics\n"
             << "6. Validate\n"
             << "0. Exit\n"
             << "Choice: ";
        string line;
        int ch;
        if (!getline(cin, line)) break;
        if (!parseWholeInt(line, ch)) { cout << "invalid choice\n"; continue; }
        if (ch == 0) break;

        int x;
        switch (ch) {
        case 1: {
            cout << "Keys: ";
            if (!getline(cin, line)) return 0;
            vector<int> keys;
            string tok;
            bool bad = false;
            istringstream is(line);
            while (is >> tok) {
                int v;
                if (parseWholeInt(tok, v)) keys.push_back(v);
                else { cout << "  invalid key '" << tok << "', nothing inserted\n"; bad = true; break; }
            }
            if (bad) break;
            if (keys.empty()) { cout << "  no keys entered\n"; break; }
            for (size_t i = 0; i < keys.size(); i++)
                if (!tree.insert(keys[i])) cout << "  duplicate key " << keys[i] << ", skipped\n";
            break;
        }
        case 2:
            if (!readInt("Key to delete: ", x)) return 0;
            if (tree.remove(x)) cout << "  deleted " << x << "\n";
            else cout << "  key not found\n";
            break;
        case 3:
            if (!readInt("Key to search: ", x)) return 0;
            tree.searchPrint(x);
            break;
        case 4:
            tree.levelOrder();
            break;
        case 5:
            cout << "Order        : " << tree.order() << "\n"
                 << "Height       : " << tree.height() << "\n"
                 << "Keys         : " << tree.countKeys() << "\n"
                 << "Nodes        : " << tree.countNodes() << "\n"
                 << "Leaves       : " << tree.countLeaves() << "\n"
                 << "Utilization  : " << fixed << setprecision(1) << tree.utilization() << " %\n";
            cout.unsetf(ios::floatfield);
            break;
        case 6: {
            string err;
            bool ok = tree.validate(err);
            cout << (ok ? "VALID B-tree: " : "INVALID B-tree: ") << err << "\n";
            break;
        }
        default:
            cout << "invalid choice\n";
        }
    }
    return 0;
}
