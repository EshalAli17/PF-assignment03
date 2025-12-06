#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct BookNode {
    int id;
    int popularity;
    struct BookNode *prev;
    struct BookNode *next;
};

struct LibraryShelf {
    int capacity;
    int count;
    struct BookNode *head;
    struct BookNode *tail;
    struct BookNode *lookup[10000];
};

struct BookNode* createNode(int id, int popularity) {
    struct BookNode* newNode = (struct BookNode*)malloc(sizeof(struct BookNode));
    if (newNode == NULL) {
        exit(EXIT_FAILURE);
    }
    newNode->id = id;
    newNode->popularity = popularity;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void moveToHead(struct LibraryShelf *shelf, struct BookNode *node) {
    if (node == shelf->head) {
        return;
    }

    if (node->prev != NULL) {
        node->prev->next = node->next;
    }
    if (node->next != NULL) {
        node->next->prev = node->prev;
    }

    if (node == shelf->tail) {
        shelf->tail = node->prev;
    }
    
    node->next = shelf->head;
    node->prev = NULL;

    if (shelf->head != NULL) {
        shelf->head->prev = node;
    }
    
    shelf->head = node;

    if (shelf->tail == NULL) {
        shelf->tail = node;
    }
}

void addBook(struct LibraryShelf *shelf, int id, int popularity) {
    struct BookNode *node = shelf->lookup[id];

    if (node != NULL) {
        node->popularity = popularity;
        moveToHead(shelf, node);
        return;
    }

    if (shelf->count == shelf->capacity) {
        struct BookNode *lraNode = shelf->tail;
        if (lraNode == NULL) return;

        shelf->lookup[lraNode->id] = NULL;

        shelf->tail = lraNode->prev;
        if (shelf->tail != NULL) {
            shelf->tail->next = NULL;
        } else {
            shelf->head = NULL;
        }
        
        free(lraNode);
        shelf->count--;
    }

    struct BookNode *newNode = createNode(id, popularity);
    
    newNode->next = shelf->head;
    if (shelf->head != NULL) {
        shelf->head->prev = newNode;
    }
    shelf->head = newNode;
    
    if (shelf->tail == NULL) {
        shelf->tail = newNode;
    }
    
    shelf->lookup[id] = newNode;
    shelf->count++;
}

int accessBook(struct LibraryShelf *shelf, int id) {
    struct BookNode *node = shelf->lookup[id];

    if (node == NULL) {
        return -1;
    }

    moveToHead(shelf, node);
    return node->popularity;
}

int main() {
    int capacity, Q;
    char operation[10];
    int x, y;

    struct LibraryShelf shelf = {0};
    shelf.head = NULL;
    shelf.tail = NULL;
    shelf.count = 0;
    int i;
    for (i = 0; i < 10000; i++) {
        shelf.lookup[i] = NULL;
    }

    if (scanf("%d %d", &capacity, &Q) != 2) return 1;
    shelf.capacity = capacity;
    int q;
    for (q = 0; q < Q; q++) {
        if (scanf("%s", operation) != 1) break;

        if (strcmp(operation, "ADD") == 0) {
            if (scanf("%d %d", &x, &y) == 2) {
                addBook(&shelf, x, y);
            }
        } else if (strcmp(operation, "ACCESS") == 0) {
            if (scanf("%d", &x) == 1) {
                int score = accessBook(&shelf, x);
                printf("%d\n", score);
            }
        }
    }

    struct BookNode *current = shelf.head;
    while (current != NULL) {
        struct BookNode *next = current->next;
        free(current);
        current = next;
    }

    return 0;
}
