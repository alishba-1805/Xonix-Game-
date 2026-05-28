/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef THEMETREE_H
#define THEMETREE_H

#include <string>
#include <SFML/Graphics.hpp>
using namespace std;

// Theme data structure for customization options
struct Theme {
    int id;
    string name;
    string description;
    sf::Color color;
    
    Theme() : id(0), name(""), description(""), color(sf::Color::White) {}
    Theme(int i, string n, string desc, sf::Color c) 
        : id(i), name(n), description(desc), color(c) {}
};

// AVL tree node - self-balancing BST for efficient theme searches
struct AVLNode {
    Theme data;
    AVLNode* left;
    AVLNode* right;
    int height;
    
    AVLNode(Theme t) : data(t), left(nullptr), right(nullptr), height(1) {}
};

// AVL tree implementation for theme storage and retrieval
// Self-balancing ensures O(log n) search, insert, delete operations
class ThemeTree {
private:
    AVLNode* root;
    
    static string toLower(const string& s) {
        string out = s;
        for (size_t i = 0; i < out.size(); i++) {
            char c = out[i];
            if (c >= 'A' && c <= 'Z') out[i] = c - 'A' + 'a';
        }
        return out;
    }
    
    int getHeight(AVLNode* node) {
        if (node == nullptr) return 0;
        return node->height;
    }
    
    // Balance factor = height(left) - height(right)
    // Used to detect imbalance and trigger rotations
    int getBalance(AVLNode* node) {
        if (node == nullptr) return 0;
        return getHeight(node->left) - getHeight(node->right);
    }
    
    void updateHeight(AVLNode* node) {
        if (node == nullptr) return;
        int leftHeight = getHeight(node->left);
        int rightHeight = getHeight(node->right);
        node->height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    }
    
    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        
        x->right = y;
        y->left = T2;
        
        updateHeight(y);
        updateHeight(x);
        
        return x;
    }
    
    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        
        y->left = x;
        x->right = T2;
        
        updateHeight(x);
        updateHeight(y);
        
        return y;
    }
    
    AVLNode* insertHelper(AVLNode* node, Theme t) {
        if (node == nullptr) {
            return new AVLNode(t);
        }
        
        if (t.id < node->data.id) {
            node->left = insertHelper(node->left, t);
        } else if (t.id > node->data.id) {
            node->right = insertHelper(node->right, t);
        } else {
            node->data = t;
            return node;
        }
        
        updateHeight(node);
        int balance = getBalance(node);
        
        if (balance > 1 && t.id < node->left->data.id) {
            return rightRotate(node);
        }
        
        if (balance < -1 && t.id > node->right->data.id) {
            return leftRotate(node);
        }
        
        if (balance > 1 && t.id > node->left->data.id) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        
        if (balance < -1 && t.id < node->right->data.id) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        
        return node;
    }
    
    Theme* searchHelper(AVLNode* node, int id) {
        if (node == nullptr) {
            return nullptr;
        }
        
        if (id == node->data.id) {
            return &(node->data);
        } else if (id < node->data.id) {
            return searchHelper(node->left, id);
        } else {
            return searchHelper(node->right, id);
        }
    }
    
    Theme* searchByNameHelper(AVLNode* node, const string& lname) {
        if (node == nullptr) return nullptr;
        Theme* leftRes = searchByNameHelper(node->left, lname);
        if (leftRes) return leftRes;
        if (toLower(node->data.name) == lname) return &(node->data);
        return searchByNameHelper(node->right, lname);
    }
    
    void inOrderHelper(AVLNode* node, Theme result[], int& count) {
        if (node == nullptr) return;
        
        inOrderHelper(node->left, result, count);
        result[count] = node->data;
        count++;
        inOrderHelper(node->right, result, count);
    }
    
    void destroyTree(AVLNode* node) {
        if (node == nullptr) return;
        
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    ThemeTree() : root(nullptr) {}
    
    ~ThemeTree() {
        destroyTree(root);
    }
    
    void insert(Theme t) {
        root = insertHelper(root, t);
    }
    
    Theme* search(int id) {
        return searchHelper(root, id);
    }
    
    Theme* searchByName(string name) {
        return searchByNameHelper(root, toLower(name));
    }
    
    void getThemesInOrder(Theme result[], int& count) {
        count = 0;
        inOrderHelper(root, result, count);
    }
};

#endif
