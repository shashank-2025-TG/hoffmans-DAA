#include <iostream>
#include <queue>
#include <unordered_map>
using namespace std;

// Node structure
struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char c, int f) {
        ch = c;
        freq = f;
        left = right = NULL;
    }
};

// Comparator for priority queue
struct compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;
    }
};

// Function to print Huffman Codes
void printCodes(Node* root, string code) {
    if (!root)
        return;

    // If leaf node
    if (!root->left && !root->right) {
        cout << root->ch << ": " << code << endl;
    }

    printCodes(root->left, code + "0");
    printCodes(root->right, code + "1");
}

// Huffman Coding function
void huffmanCoding(string text) {
    unordered_map<char, int> freq;

    // Count frequency
    for (char ch : text)
        freq[ch]++;

    // Min heap
    priority_queue<Node*, vector<Node*>, compare> pq;

    // Create nodes
    for (auto pair : freq) {
        pq.push(new Node(pair.first, pair.second));
    }

    // Build tree
    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();

        Node* newNode = new Node('$', left->freq + right->freq);
        newNode->left = left;
        newNode->right = right;

        pq.push(newNode);
    }

    Node* root = pq.top();

    // Print codes
    printCodes(root, "");
}

// Main function
int main() {
    string text;
    cout << "Enter text: ";
    cin >> text;

    huffmanCoding(text);

    return 0;
}