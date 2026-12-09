#include "bst.h"
#include "album_mll.h"
#include <ostream>

namespace {
bool lessKey(int album, int song, const BstNode* node) {
    return album < node->albumId || (album == node->albumId && song < node->songId);
}
void printEntry(const BstNode* node, std::ostream& out) {
    out << "Album " << node->albumId << " | [" << node->songId << "] "
        << node->song->data.judul << " - " << formatDuration(node->song->data.durasiDetik) << '\n';
}
}

bool insertBST(BstNode*& root, int albumId, int songId, Lagu* song) {
    if (albumId <= 0 || songId <= 0 || song == nullptr || song->data.id != songId) return false;
    BstNode** link = &root;
    while (*link != nullptr) {
        if ((*link)->albumId == albumId && (*link)->songId == songId) return false;
        link = lessKey(albumId, songId, *link) ? &(*link)->left : &(*link)->right;
    }
    *link = new BstNode{albumId, songId, song, nullptr, nullptr};
    return true;
}

const BstNode* findBST(const BstNode* root, int albumId, int songId) {
    while (root != nullptr) {
        if (root->albumId == albumId && root->songId == songId) return root;
        root = lessKey(albumId, songId, root) ? root->left : root->right;
    }
    return nullptr;
}

bool deleteBST(BstNode*& root, int albumId, int songId) {
    BstNode** link = &root;
    while (*link != nullptr && ((*link)->albumId != albumId || (*link)->songId != songId)) {
        link = lessKey(albumId, songId, *link) ? &(*link)->left : &(*link)->right;
    }
    if (*link == nullptr) return false;
    BstNode* removed = *link;
    if (removed->left != nullptr && removed->right != nullptr) {
        // Copy the successor entry, then unlink only its index node, not the borrowed song.
        BstNode** successor = &removed->right;
        while ((*successor)->left != nullptr) successor = &(*successor)->left;
        BstNode* next = *successor;
        removed->albumId = next->albumId;
        removed->songId = next->songId;
        removed->song = next->song;
        *successor = next->right;
        delete next;
    } else {
        *link = removed->left != nullptr ? removed->left : removed->right;
        delete removed;
    }
    return true;
}

void clearBST(BstNode*& root) {
    if (root != nullptr) {
        clearBST(root->left);
        clearBST(root->right);
        delete root;
        root = nullptr;
    }
}

const BstNode* minBST(const BstNode* root) {
    if (root != nullptr) while (root->left != nullptr) root = root->left;
    return root;
}
const BstNode* maxBST(const BstNode* root) {
    if (root != nullptr) while (root->right != nullptr) root = root->right;
    return root;
}
int countBST(const BstNode* root) {
    return root == nullptr ? 0 : 1 + countBST(root->left) + countBST(root->right);
}
int heightBST(const BstNode* root) {
    if (root == nullptr) return 0;
    int left = heightBST(root->left);
    int right = heightBST(root->right);
    return 1 + (left > right ? left : right);
}
void printBST(const BstNode* root, Traversal order, std::ostream& out) {
    if (root == nullptr) return;
    if (order == Traversal::PreOrder) printEntry(root, out);
    printBST(order == Traversal::ReverseInOrder ? root->right : root->left, order, out);
    if (order == Traversal::InOrder || order == Traversal::ReverseInOrder) printEntry(root, out);
    printBST(order == Traversal::ReverseInOrder ? root->left : root->right, order, out);
    if (order == Traversal::PostOrder) printEntry(root, out);
}
