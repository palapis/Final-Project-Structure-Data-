#ifndef BST_H
#define BST_H
#include <iosfwd>
struct Lagu;
struct BstNode {
    int albumId;
    int songId;
    Lagu* song;
    BstNode* left;
    BstNode* right;
};

enum class Traversal { InOrder, PreOrder, PostOrder, ReverseInOrder };
bool insertBST(BstNode*& root, int albumId, int songId, Lagu* song);
const BstNode* findBST(const BstNode* root, int albumId, int songId);
bool deleteBST(BstNode*& root, int albumId, int songId);
void clearBST(BstNode*& root);
const BstNode* minBST(const BstNode* root);
const BstNode* maxBST(const BstNode* root);
int countBST(const BstNode* root);
int heightBST(const BstNode* root);
void printBST(const BstNode* root, Traversal order, std::ostream& out);
#endif
