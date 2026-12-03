// useful libraries
#include <iostream>
#include <vector>
#include <queue> // also has priority_queue
#include <stack>
#include <string>
#include <unordered_map>
#include <deque>
#include <functional> // for std::greater

using namespace std;

// Notes

// iostream: for input and output operations
/*
cout: standard output stream
cin: standard input stream
endl: manipulator to insert a newline and flush the output buffer
*/

void iostreamExample() {
    cout << "Hello, World!" << endl;
    int x;
    cout << "Enter a number: ";
    cin >> x;
    cout << "You entered: " << x << endl;
}

// vector: for dynamic array operations
/*
vector: a sequence container that encapsulates dynamic size arrays
Methods:
push_back(): adds an element to the end of the vector
size(): returns the number of elements in the vector
front(): returns a reference to the first element
back(): returns a reference to the last element
pop_back(): removes the last element
insert(): inserts elements at a specified position
erase(): removes elements from a specified position
*/

void vectorExample() {
    vector<int> vec;
    vec.push_back(10);
    vec.push_back(20);
    // [10, 20]
    cout << "Vector size: " << vec.size() << endl;
    cout << "First element: " << vec.front() << endl;
    cout << "Last element: " << vec.back() << endl;
    vec.pop_back();
    // [10]
    cout << "Vector size after pop_back: " << vec.size() << endl;
}

// queue: for FIFO data structure operations
/*
queue: a container adapter that gives FIFO (first-in, first-out) data structure
Methods:
push(): adds an element to the end of the queue
pop(): removes the first element from the queue
front(): returns a reference to the first element
back(): returns a reference to the last element
size(): returns the number of elements in the queue
*/

void queueExample() {
    queue<int> q;
    q.push(1); // [1]
    q.push(2); // [1, 2]
    cout << "Front element: " << q.front() << endl;
    cout << "Back element: " << q.back() << endl;
    q.pop(); // [2]
    cout << "Front element after pop: " << q.front() << endl;
}

// deque: a double-ended queue that allows insertion and deletion at both ends
/*
Methods:
push_front(): adds an element to the front of the deque
push_back(): adds an element to the back of the deque
pop_front(): removes the first element from the deque
pop_back(): removes the last element from the deque
front(): returns a reference to the first element
back(): returns a reference to the last element
size(): returns the number of elements in the deque
*/

void dequeExample() {
    deque<int> dq;
    dq.push_back(1); // [1]
    dq.push_front(2); // [2, 1]
    cout << "Front element: " << dq.front() << endl; // 2
    cout << "Back element: " << dq.back() << endl; // 1
    dq.pop_front(); // [1]
    cout << "Front element after pop_front: " << dq.front() << endl; // 1
}

// stack: for LIFO data structure operations
/*
stack: a container adapter that gives LIFO (last-in, first-out) data structure
Methods:
push(): adds an element to the top of the stack
pop(): removes the top element from the stack
top(): returns a reference to the top element
size(): returns the number of elements in the stack
*/

void stackExample() {
    stack<int> s;
    s.push(1);
    s.push(2);
    cout << "Top element: " << s.top() << endl; // 2
    s.pop(); // [1]
    cout << "Top element after pop: " << s.top() << endl; // 1
}

// string: for string operations
/*
string: a sequence of characters
Methods:
length(): returns the length of the string
substr(): returns a substring of the string
find(): finds the first occurrence of a substring
replace(): replaces a portion of the string with another string
*/

void stringExample() {
    string str = "Hello, World!";
    cout << "String length: " << str.length() << endl; // 13
    cout << "Substring (0, 5): " << str.substr(0, 5) << endl; // "Hello"
    size_t pos = str.find("World");
    if (pos != string::npos) {
        cout << "'World' found at position: " << pos << endl;
    }
    str.replace(pos, 5, "C++"); // 5 is number of characters from pos to replace
    cout << "After replace: " << str << endl;
}

// unordered_map: for key-value pair operations
/*
unordered_map: a hash table-based associative container that stores key-value pairs
Methods:
insert(): adds a key-value pair to the map
find(): finds an element with a specific key (iterator/address*)
erase(): removes an element with a specific key
operator[]: accesses the value associated with a key
.end() returns the value for out of bounds / not in unordered_map
size(): returns the number of elements in the unordered_map
*/

void hashMapExample() {
    unordered_map<string, int> umap;
    umap.insert({"apple", 1});
    umap.insert({"banana", 2});
    cout << "Value for 'apple': " << umap["apple"] << endl;
    auto it = umap.find("banana");
    if (it != umap.end()) {
        cout << "'banana' found with value: " << it->second << endl;
    }
    umap.erase("apple");
    cout << "After erasing 'apple', size: " << umap.size() << endl;
}

// priority_queue: for max-heap or min-heap operations
/*
priority_queue: a container adapter that provides constant time lookup of the largest (by default) element
Methods:
push(): adds an element to the priority queue
pop(): removes the top element from the priority queue
top(): returns a reference to the top element
size(): returns the number of elements in the priority queue
*/

void priorityQueueExample() {
    priority_queue<int> pq;
    pq.push(3);
    pq.push(1);
    pq.push(4);
    cout << "Top element: " << pq.top() << endl;
    pq.pop();
    cout << "Top element after pop: " << pq.top() << endl;
    pq.push(5);
    pq.push(0);
    cout << "Top element after more pushes: " << pq.top() << endl;
}

// Things you have to build yourself (or understand the implementation of):
// Trees
/*
Create a node structure for a tree, where each node contains data and pointers to its children. 
Implement functions for inserting nodes, traversing the tree (pre-order, in-order, post-order), 
and searching for a specific value.
*/

void treeExample() {
    struct TreeNode {
        int data;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int val) : data(val), left(nullptr), right(nullptr) {}
    };

    // Example of creating a simple binary tree
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);

    // Pre-order traversal
    function<void(TreeNode*)> preOrder = [&](TreeNode* node) {
        if (!node) return;
        cout << node->data << " ";
        preOrder(node->left);
        preOrder(node->right);
    };

    cout << "Pre-order traversal: ";
    preOrder(root);
    cout << endl;

    // Clean up memory
    delete root->left;
    delete root->right;
    delete root;
}

// Linked Lists
/*
Create a node structure for a linked list, where each node contains data and a pointer to the
next node. Implement functions for inserting nodes at the beginning, end, and a specific position,
as well as functions for deleting nodes and traversing the list.
*/

void linkedListExample() {
    struct ListNode {
        int data;
        ListNode* next;
        ListNode(int val) : data(val), next(nullptr) {}
    };

    // Example of creating a simple linked list
    ListNode* head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(3);

    // Traversing the linked list
    cout << "Linked list elements: ";
    ListNode* current = head;
    while (current) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;

    // Clean up memory
    current = head;
    while (current) {
        ListNode* temp = current;
        current = current->next;
        delete temp;
    }
}

// Graphs
/*
Create a graph structure using an adjacency list or adjacency matrix representation. Implement
functions for adding and removing vertices and edges, as well as functions for traversing the graph 
(BFS, DFS).
*/

void graphExample() {
    int V = 5; // Number of vertices
    vector<vector<int>> adj(V); // Adjacency list representation

    // Adding edges
    adj[0].push_back(1);
    adj[0].push_back(4);
    adj[1].push_back(0);
    adj[1].push_back(2);
    adj[1].push_back(3);
    adj[2].push_back(1);
    adj[3].push_back(1);
    adj[4].push_back(0);

    // BFS traversal
    vector<bool> visited(V, false);
    queue<int> q;
    q.push(0);
    visited[0] = true;

    cout << "BFS traversal starting from vertex 0: ";
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << u << " ";

        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    cout << endl;
}

// bringing it all together
int main() {
    // iostreamExample();
    // vectorExample();
    // queueExample();
    // dequeExample();
    // stackExample();
    // stringExample();
    // hashMapExample();
    // priorityQueueExample(); 
    // treeExample();
    // linkedListExample();
    // graphExample();

    return 0;
}