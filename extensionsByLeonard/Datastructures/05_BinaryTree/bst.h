#ifndef BST_H
#define BST_H

typedef struct TreeNode {
    int data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

typedef struct {
    TreeNode* root;
} BST;

BST* create_bst();
void insert(BST* tree, int value);
int search(BST* tree, int value);
void delete_node(BST* tree, int value);
int find_min(BST* tree, int* success);
int find_max(BST* tree, int* success);
void inorder_traversal(BST* tree, int* arr, int* index);
void preorder_traversal(BST* tree, int* arr, int* index);
void postorder_traversal(BST* tree, int* arr, int* index);
int height(BST* tree);
void destroy_bst(BST* tree);

#endif
