#include<bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

namespace IO {
    namespace Input {
        // Basic types
        void read(bool& x) { cin >> x; }
        void read(char& x) { cin >> x; }
        void read(int& x) { cin >> x; }
        void read(unsigned int& x) { cin >> x; }
        void read(long int& x) { cin >> x; }
        void read(unsigned long& x) { cin >> x; }
        void read(long long int& x) { cin >> x; }
        void read(unsigned long long& x) { cin >> x; }
        void read(float& x) { cin >> x; }
        void read(double& x) { cin >> x; }
        void read(long double& x) { cin >> x; }
        
        // String with whitespace handling
        void read(string& x) { 
            cin >> ws; 
            getline(cin, x); 
        }
        
        // Linked list
        void read(ListNode*& head) {
            int n; 
            cin >> n;
            if (n == 0) { 
                head = nullptr; 
                return; 
            }
            vector<int> values(n);
            for (int i = 0; i < n; i++) { 
                cin >> values[i]; 
            }
            head = new ListNode(values[0]);
            ListNode* current = head;
            for (int i = 1; i < n; i++) {
                current->next = new ListNode(values[i]);
                current = current->next;
            }
        }
        
        // Binary tree (level-order traversal format)
        void read(TreeNode*& root) {
            int n; 
            cin >> n;
            if (n == 0) { 
                root = nullptr; 
                return;
            }
            vector<string> values(n);
            for (int i = 0; i < n; i++) {
                cin >> values[i]; 
            }
            if (values[0] == "null") {
                root = nullptr; 
                return;
            }
            root = new TreeNode(stoi(values[0]));
            queue<TreeNode*> q;
            q.push(root);
            int i = 1;
            while (!q.empty() && i < n) {
                TreeNode* node = q.front();
                q.pop();
                if (i < n) {
                    if (values[i] != "null") {
                        node->left = new TreeNode(stoi(values[i]));
                        q.push(node->left);
                    }
                    i++;
                }
                if (i < n) {
                    if (values[i] != "null") {
                        node->right = new TreeNode(stoi(values[i]));
                        q.push(node->right);
                    }
                    i++;
                }
            }
        }

        template <typename T> void read(vector<T>& x);
        
        // Vector
        template <typename T>
        void read(vector<T>& x) {
            int n;
            cin >> n;
            x.resize(n);
            for (int i = 0; i < n; i++) {
                read(x[i]);
            }
        }
    } // namespace Input
    
    namespace Output {
        // Basic types
        void write(bool x) { cout << (x ? "true" : "false"); }
        void write(char x) { cout << "\"" << x << "\""; }
        void write(int x) { cout << x; }
        void write(unsigned int x) { cout << x; }
        void write(long int x) { cout << x; }
        void write(unsigned long x) { cout << x; }
        void write(long long int x) { cout << x; }
        void write(unsigned long long x) { cout << x; }
        void write(float x) { cout << x; }
        void write(double x) { cout << x; }
        void write(long double x) { cout << x; }
        void write(string x) { cout << "\"" << x << "\""; }
        void write(const char* x) { cout << "\"" << x << "\""; }
        
        // Linked list
        void write(ListNode* head) {
            cout << "[";
            bool first = true;
            while (head) {
                if (!first) cout << ",";
                first = false;
                cout << head->val;
                head = head->next;
            }
            cout << "]";
        }
        
        // Binary tree (level-order output)
        void write(TreeNode* root) {
            if (!root) {
                cout << "[]";
                return;
            }
            cout << "[";
            queue<TreeNode*> q;
            q.push(root);
            bool first = true;
            while (!q.empty()) {
                int levelSize = q.size();
                bool hasNextLevel = false;
                for (int i = 0; i < levelSize; i++) {
                    TreeNode* node = q.front();
                    q.pop();
                    if (!first) cout << ",";
                    first = false;
                    if (node) {
                        cout << node->val;
                        q.push(node->left);
                        q.push(node->right);
                        if (node->left || node->right) hasNextLevel = true;
                    } else {
                        cout << "null";
                    }
                }
                if (!hasNextLevel) break;
            }
            cout << "]";
        }
        
        template <typename T> void write(const vector<T>& x);
        
        // Vector
        template <typename T>
        void write(const vector<T>& x) {
            cout << "[";
            int n = x.size();
            for (int i = 0; i < n; i++) {
                write(x[i]);
                if (i < n - 1) cout << ",";
            }
            cout << "]";
        }
    } // namespace Output
    
    template <typename T>
    void input(T& x) {
        Input::read(x);
    }
    
    template <typename T>
    void output(T x) {
        Output::write(x);
    }
} 

using namespace IO;

 

/**
 *     author:  JiuR
 *     created: 2026-12-13 22:18:35
 *     problem: 146. LRU 缓存
 *     link:    https://leetcode.cn/problems/lru-cache/
**/
struct Node {
    int k, v;
    Node *pre, *next;
    Node(int k = 0, int v = 0, Node* p = nullptr, Node* n = nullptr) : k(k), v(v), pre(p), next(n) {}
};

class LRUCache {
private:
    int capacity;
    Node *head, *tail;
    unordered_map<int, Node*> cache;
    
    void move_node(Node* node) {
        node->pre->next = node->next;
        node->next->pre = node->pre;
    }

    void insert_to_head(Node* node) {
        node->pre = head, node->next = head->next;
        node->pre->next = node, node->next->pre = node;
    }

    void move_to_head(Node* node) {
        move_node(node);
        insert_to_head(node);
    }

public:
    LRUCache(int capacity) : capacity(capacity) {
        head = new Node();
        tail = new Node();
        head->next = tail;
        tail->pre = head;
    }
    
    int get(int key) {
        auto it = cache.find(key);
        if (it == cache.end()) return -1;

        auto node = it->second;
        move_to_head(node);
        return node->v;
    }
    
    void put(int key, int value) {
        auto it = cache.find(key);
        if (it != cache.end()) {
            auto node = it->second;
            node->v = value;
            move_to_head(node);
            return;
        }

        if (!capacity) {
            auto del_node = tail->pre;
            move_node(del_node);
            cache.erase(del_node->k);
            delete del_node;
            ++capacity;
        }
        auto new_node = new Node(key, value);
        insert_to_head(new_node);
        cache[key] = new_node;
        --capacity;
    }
};
    

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    input(t);
    while (t--) {
        int operations;
        input(operations);
        string operation;
        input(operation);
        int params;
        input(params);
        cout << "[null, ";
        int capacity;
        input(capacity);
        LRUCache* obj = new LRUCache(capacity);
        for (int op = 0; op < operations - 1; op++) {
            input(operation);
            input(params);
            if (operation == "LRUCache") {
                cout << "null ";
                continue;
            }
            if (operation == "get") {
                int key;
                input(key);
                output(obj->get(key));
                if(op < operations - 2) {
                    cout << ", ";
                }
                continue;
            }
            if (operation == "put") {
                int key;
                input(key);
                int value;
                input(value);
                obj->put(key, value);
                cout << "null";
                if(op < operations - 2) {
                    cout << ", ";
                }
                continue;
            }
        }
        cout << "]";
        cout << endl;

    }
    
    return 0;
}