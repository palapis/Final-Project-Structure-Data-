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
// I.S.: root valid; song is a live, borrowed MLL node. F.S.: unique key indexed on success.
bool insertBST(BstNode*& root, int albumId, int songId, Lagu* song);
// I.S.: valid BST. F.S.: matching index entry or nullptr; no mutation.
const BstNode* findBST(const BstNode* root, int albumId, int songId);
// I.S.: valid BST. F.S.: index entry removed if found; borrowed song is NOT freed.
bool deleteBST(BstNode*& root, int albumId, int songId);
void clearBST(BstNode*& root);
const BstNode* minBST(const BstNode* root);
const BstNode* maxBST(const BstNode* root);
int countBST(const BstNode* root);
int heightBST(const BstNode* root);
void printBST(const BstNode* root, Traversal order, std::ostream& out);
#endif
