#include "treeLib.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

int max(int a, int b){
  return (a > b) ? a : b;
}

int min(int a, int b){
  return (a < b) ? a : b;
}

Node *createNode(int value){
  Node* n = malloc(sizeof(Node));

  if(n == NULL){
    return NULL;
  }

  n->value = value;
  n->right = NULL;
  n->left = NULL;

  return n;
}

int isEmpty(Node *root){
  return root == NULL;
}

int isLeaf(Node *node){
  if(node == NULL)
    return 0;

  return (node->left == NULL && node->right == NULL);
}

int countNodes(Node *root){
  if(root == NULL)
    return 0;

  return 1 + countNodes(root->left) + countNodes(root->right);
}

int countLeaves(Node *root){
  if(root == NULL)
    return 0;

  if(isLeaf(root))
    return 1;

  return countLeaves(root->left) + countLeaves(root->right);
}

void freeTree(Node *root){
  if(root == NULL){
    return;
  }

  freeTree(root->right);
  freeTree(root->left);
  free(root);
}

int height(Node* root){
  if(root == NULL)
    return 0;

  return 1 + max(height(root->left), height(root->right));
}

//parcourt

void preorder(Node *root){
  if(root == NULL)
    return;

  printf("%d ", root->value);
  preorder(root->left);
  preorder(root->right);
}

void inorder(Node *root){
  if(root == NULL)
    return;

  inorder(root->left);
  printf("%d ", root->value);
  inorder(root->right);
}

void postorder(Node *root){
  if(root == NULL)
    return;

  postorder(root->left);
  postorder(root->right);
  printf("%d ", root->value);
}

//BFS parcourt en largeur

void initQueue(Queue* q){
  if (q == NULL) return;
  q-> front = NULL;
  q-> rear = NULL;
}

int isQueueEmpty(Queue* q){
  return q == NULL || q->front == NULL;
}

bool enqueue(Queue* q, Node* tree){
  if(q == NULL || tree == NULL)
    return false;

  QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
  if(newNode == NULL)
    return false;

  newNode->treeNode = tree;
  newNode->next = NULL;

  if(isQueueEmpty(q)){
    q->front = newNode;
    q->rear = newNode;
  }else{
    q->rear->next = newNode;
    q->rear = newNode;
  }
  return true;
}

bool dequeue(Queue* q, Node** removedTree){
  if(q == NULL || q->front == NULL)
    return false;

  QueueNode* temp = q->front;
  if (removedTree != NULL)
    *removedTree = temp->treeNode;
  q->front = q->front->next;

  if (q->front == NULL)
    q->rear = NULL;

  free(temp);
  return true;
}

void levelOrder(Node* root){
  if(root == NULL)
    return;

  Queue queue;
  initQueue(&queue);
  if (!enqueue(&queue, root))
    return;

  while (!isQueueEmpty(&queue)) {
    Node* current = NULL;
    if (!dequeue(&queue, &current))
      break;

    printf("%d ", current->value);
    if (current->left != NULL && !enqueue(&queue, current->left))
      break;
    if (current->right != NULL && !enqueue(&queue, current->right))
      break;
  }
  while (!isQueueEmpty(&queue))
    dequeue(&queue, NULL);
}

//

int findMax(Node* root){
  if(root == NULL)
    return INT_MIN;

  int leftMax = (root->left != NULL)
    ? findMax(root->left)
    : root->value;

  int rightMax = (root->right != NULL)
    ? findMax(root->right)
    : root->value;

  return max(root->value, max(leftMax, rightMax));
}

int findMin(Node* root){
  if(root == NULL)
    return INT_MAX;

  int leftMin = (root->left != NULL)
    ? findMin(root->left)
    : root->value;

  int rightMin = (root->right != NULL)
    ? findMin(root->right)
    : root->value;

  return min(root->value, min(leftMin, rightMin));

}

bool search(Node* root, int value){
  if(root == NULL)
    return false;

  if(root->value == value)
    return true;

  return search(root->left, value) || search(root->right, value);
}

int sumTree(Node* root){
  if(root == NULL)
    return 0;

  return root->value + sumTree(root->left) + sumTree(root->right);
}

int countGreater(Node* root, int x){
  if(root == NULL)
    return 0;

  return (root->value > x) + countGreater(root->left, x) + countGreater(root->right, x);
}

int countLess(Node* root, int x){
 if(root == NULL)
    return 0;

  return (root->value < x) + countLess(root->left, x) + countLess(root->right, x);
}

void mirrorTree(Node* root){
  if(root == NULL)
    return;

  mirrorTree(root->left);
  mirrorTree(root->right);

  Node* temp = root->left;
  root->left = root->right;
  root->right = temp;
}

bool areIdentical(Node* a, Node* b){
  if(a == NULL && b == NULL)
    return true;

  if(a == NULL || b == NULL)
    return false;

  return  (a->value == b->value) && areIdentical(a->left, b->left) && areIdentical(a->right, b->right);
}

Node* copyTree(Node* root){
  if(root == NULL)
    return NULL;

  Node* copy = (Node*)malloc(sizeof(Node));
  if (copy == NULL)
    return NULL;

  copy->value = root->value;

  copy->left = copyTree(root->left);
  if (root->left != NULL && copy->left == NULL) {
    free(copy);
    return NULL;
  }
  copy->right = copyTree(root->right);
  if (root->right != NULL && copy->right == NULL) {
    freeTree(copy->left);
    free(copy);
    return NULL;
  }

  return copy;
}

//BST 

Node* insertBST(Node* root, int value){
  if(root == NULL){
    Node* newNode = (Node*)malloc(sizeof(Node));
    if(newNode == NULL)
      return NULL;

    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
  }

  if(root->value > value)
    root->left = insertBST(root->left, value);
  else if(root->value < value)
    root->right = insertBST(root->right, value);

  return root;
}

Node* searchBST(Node* root, int value){
  if(root == NULL)
    return NULL;
  
  if(root->value == value)
    return root;

  return (root->value > value) ? searchBST(root->left, value) : searchBST(root->right, value);
}

Node* findMinBST(Node* root){
  if(root == NULL)
    return NULL;

  if(root->left == NULL)
    return root;

  return findMinBST(root->left);
}

Node* findMaxBST(Node* root){
  if(root == NULL)
    return NULL;

  if(root->right == NULL)
    return root;

  return findMaxBST(root->right);
}

Node* deleteBST(Node* root, int value){
  if(root == NULL)
    return NULL;

  if(value < root->value)
    root->left = deleteBST(root->left, value);

  else if(value > root->value)
    root->right = deleteBST(root->right, value);

  else {
    if(root->left == NULL && root->right == NULL){
      free(root);
      return NULL;
    }

    if(root->left == NULL){
      Node* temp = root->right;
      free(root);
      return temp;
    }

    if(root->right == NULL){
      Node* temp = root->left;
      free(root);
      return temp;
    }

    Node* successor = findMinBST(root->right);

    root->value = successor->value;
    root->right = deleteBST(root->right, successor->value);
  }
  return root;
}
