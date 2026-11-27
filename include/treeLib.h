#pragma once
#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <limits.h>

typedef struct Node{
  int value;

  struct Node* right;
  struct Node* left;
} Node;

typedef struct QueueNode{
  Node* treeNode;
  struct QueueNode* next;
} QueueNode;

typedef struct Queue{
  QueueNode* front;
  QueueNode* rear;
} Queue;

int max(int a, int b);
int min(int a, int b);

Node *createNode(int value);
int isEmpty(Node *root);
int isLeaf(Node *node);
int countNodes(Node *root);
int countLeaves(Node *root);
void freeTree(Node *root);
int height(Node* root);

//parcourt

void preorder(Node *root);
void inorder(Node *root);
void postorder(Node *root);

//BFS parcourt en largeur

void initQueue(Queue* q);
int isQueueEmpty(Queue* q);
bool enqueue(Queue* q, Node* tree);
bool dequeue(Queue* q, Node** removedTree);
void levelOrder(Node* root);

//

int findMax(Node* root);
int findMin(Node* root);
bool search(Node* root, int value);
int sumTree(Node* root);
int countGreater(Node* root, int x);
int countLess(Node* root, int x);
void mirrorTree(Node* root);
bool areIdentical(Node* a, Node* b);
Node* copyTree(Node* root);

//BST

Node* insertBST(Node* root, int value);
Node* searchBST(Node* root, int value);
Node* findMinBST(Node* root);
Node* findMaxBST(Node* root);
Node* deleteBST(Node* root, int value);

#ifdef __cplusplus
}
#endif
