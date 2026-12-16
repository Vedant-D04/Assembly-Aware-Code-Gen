#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int value;
    struct node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
} LinkedList;

void initList(LinkedList *list) {
    list->head = NULL;
    list->tail = NULL;
}

void append(LinkedList *list, int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;

    if (list->tail == NULL) {
        list->head = newNode;
        list->tail = newNode;
    } else {
        list->tail->next = newNode;
        list->tail = newNode;
    }
}

void moveToFront(LinkedList *list, int value) {
    if (list->head == NULL) return;

    Node *current = list->head;
    Node *prev = NULL;

    while (current != NULL && current->value != value) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) return; // Value not found

    if (prev == NULL) {
        // The value is already at the front
        return;
    }

    // Remove the node from its current position
    prev->next = current->next;
    if (current == list->tail) {
        list->tail = prev;
    }

    // Move the node to the front
    current->next = list->head;
    list->head = current;
}

void printList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d\n", current->value);
        current = current->next;
    }
}

void freeList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
    list->head = NULL;
    list->tail = NULL;
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    LinkedList list;
    initList(&list);

    for (int i = 1; i <= n; i++) {
        append(&list, i);
    }

    for (int i = 0; i < m; i++) {
        int e;
        scanf("%d", &e);
        moveToFront(&list, e);
    }

    printList(&list);
    freeList(&list);

    return 0;
}
