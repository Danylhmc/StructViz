#include "listLib.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

List_Node* createList(){
    return NULL;
}

void freeList(List_Node* L) {
    while (L != NULL) {
        List_Node* next = L->next;
        free(L);
        L = next;
    }
}

bool isListEmpty(List_Node* L) {
    return (L == NULL);
}

int length(List_Node* L) {
    int c = 0;
    List_Node* current = L;
    while (current != NULL) { 
        c++;
        current = current->next;
    }
    return c;
}

float getElement(List_Node* L, int pos) {
    if (pos < 0) {
        printf("Error: position incorrect\n");
        return 0;
    }
    List_Node* current = L;
    for (int i = 0; i < pos && current != NULL; i++) {
        current = current->next;
    }
    if (current == NULL) {
        printf("Error: position incorrect\n");
        return 0;
    }
    return current->value;
}

List_Node* addAtBegin(List_Node* L, float x) {
    List_Node* p = malloc(sizeof(List_Node));
    if (p == NULL) return L;
    p->value = x;
    p->next = L;
    return p;
}

List_Node* addAtEnd(List_Node* L, float x) {
    List_Node* p = malloc(sizeof(List_Node));
    if (p == NULL) return L;
    p->value = x;
    p->next = NULL;

    if (L == NULL) return p;

    List_Node* current = L;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = p;
    return L;
}

void displayList(List_Node* L) {
    List_Node* current = L;
    if (current == NULL) {
        printf("Liste vide\n");
        return;
    }
    while (current != NULL) {
        printf("%.2f -> ", current->value);
        current = current->next;
    }
    printf("NULL\n");
}


List_Node* insert(List_Node* L, int pos, float x) {
    if (pos < 0) return L;
    if (pos == 0) return addAtBegin(L, x);

    List_Node* current = L;
    for (int i = 0; i < pos - 1 && current != NULL; i++) {
        current = current->next;
    }

    if (current != NULL) {
        List_Node* p = malloc(sizeof(List_Node));
        if (p == NULL) return L;
        p->value = x;
        p->next = current->next;
        current->next = p;
    }
    return L;
}

List_Node* removeNode(List_Node* L, int pos) {
    if (pos < 0) return L;
    if (L == NULL) return NULL;

    if (pos == 0) {
        List_Node* temp = L->next;
        free(L);
        return temp;
    }

    List_Node* current = L;
    for (int i = 0; i < pos - 1 && current->next != NULL; i++) {
        current = current->next;
    }

    if (current->next != NULL) {
        List_Node* temp = current->next;
        current->next = temp->next;
        free(temp);
    }
    return L;
}
