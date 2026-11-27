#pragma once
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>

typedef struct List_Node {
    float value;
    struct List_Node* next;
} List_Node;

typedef List_Node* TList;

List_Node* createList();
void freeList(List_Node* L);
bool isListEmpty(List_Node* L);
int length(List_Node* L);
float getElement(List_Node* L, int pos);
List_Node* addAtBegin(List_Node* L, float x);
List_Node* addAtEnd(List_Node* L, float x);
void displayList(List_Node* L);
List_Node* insert(List_Node* L, int pos, float x);
List_Node* removeNode(List_Node* L, int pos);

#ifdef __cplusplus
}
#endif
