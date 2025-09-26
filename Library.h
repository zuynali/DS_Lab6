#pragma once
#include <string>
#include <cstdlib>
#include <iostream>
#include <filesystem>
using namespace std;

class Library {
private:
    struct Node {
        int bookID;
        std::string title;
        std::string filePath;
        Node* left;
        Node* right;
        Node(int id, const std::string& t, const std::string& path) : bookID(id), title(t), filePath(path), left(nullptr), right(nullptr) {}
    };

    Node* root;
    std::string libraryPath;

    Node* insert(Node* node, int id, const std::string& title, const std::string& path) {
        if (node == nullptr) {
            return new Node(id, title, path);
        }
        if (id < node->bookID) {
            node->left = insert(node->left, id, title, path);
        } else if (id > node->bookID) {
            node->right = insert(node->right, id, title, path);
        }
        return node;
    }

    bool search(Node* node, int id) {
        if (node == nullptr) return false;
        if (node->bookID == id) return true;
        if (id < node->bookID) return search(node->left, id);
        return search(node->right, id);
    }

    Node* findNode(Node* node, int id) {
        if (node == nullptr) return nullptr;
        if (node->bookID == id) return node;
        if (id < node->bookID) return findNode(node->left, id);
        return findNode(node->right, id);
    }

    void inorderTraversal(Node* node) {
        if (node == nullptr) return;
        inorderTraversal(node->left);
        cout << node->bookID << "\t" << node->title << "\n\n\n";
        inorderTraversal(node->right);
    }

    int findMin(Node* node) {
        if (node == nullptr) throw runtime_error("Library is empty");
        while (node->left) node = node->left;
        return node->bookID;
    }

    int findMax(Node* node) {
        if (node == nullptr) throw runtime_error("Library is empty");
        while (node->right) node = node->right;
        return node->bookID;
    }

    void open_pdf(const std::string& path) {
        std::string command = "xdg-open \"" + path + "\"";
        system(command.c_str());
    }

public:
    Library(const std::string& lib_path) : root(nullptr), libraryPath(lib_path) {}

    void insertBook(int id, const std::string& title, const std::string& path) {
        std::string dest = libraryPath + "/" + std::to_string(id) + ".pdf";
        std::filesystem::copy(path, dest, std::filesystem::copy_options::overwrite_existing);
        root = insert(root, id, title, dest);
    }

    bool searchBook(int id) {
        return search(root, id);
    }

    std::string getBookPath(int id) {
        Node* node = findNode(root, id);
        if (node) return node->filePath;
        throw runtime_error("Book does not exist");
    }

    void displayBook(int id) {
        Node* node = findNode(root, id);
        if (node) {
            cout << node->bookID << "\t" << node->title << "\t" << node->filePath << "\n\n\n";
        } else {
            throw runtime_error("Book does not exist");
        }
    }

    void displayBooks() {
        inorderTraversal(root);
    }

    int getSmallestBookID() {
        return findMin(root);
    }

    int getLargestBookID() {
        return findMax(root);
    }

    void openBook(int id) {
        Node* node = findNode(root, id);
        if (!node) throw runtime_error("Book not found");
        open_pdf(node->filePath);
    }
};
