#include <stdio.h>
#include <stdlib.h>
#include <conio.h>   // for kbhit() and getch()
#include <windows.h> // for Sleep()

typedef struct Node {
    int x, y;
    struct Node* next;
} Node;

Node* head = NULL;
int foodX = 10, foodY = 10; // food position
int dirX = 1, dirY = 0;     // initial direction (right)

// Add new node at tail
void addNode() {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->x = head->x;
    newNode->y = head->y;

    Node* temp = head;
    while (temp->next != head) temp = temp->next;
    temp->next = newNode;
    newNode->next = head;
}

// Initialize snake with 3 nodes
void initSnake() {
    Node* n1 = (Node*)malloc(sizeof(Node));
    Node* n2 = (Node*)malloc(sizeof(Node));
    Node* n3 = (Node*)malloc(sizeof(Node));

    n1->x = 5; n1->y = 5;
    n2->x = 4; n2->y = 5;
    n3->x = 3; n3->y = 5;

    head = n1;
    n1->next = n2;
    n2->next = n3;
    n3->next = n1;  // circular link
}

// Move snake in current direction
void moveSnake() {
    int prevX = head->x, prevY = head->y;
    head->x += dirX;
    head->y += dirY;

    Node* temp = head->next;
    while (temp != head) {
        int tmpX = temp->x, tmpY = temp->y;
        temp->x = prevX; temp->y = prevY;
        prevX = tmpX; prevY = tmpY;
        temp = temp->next;
    }
}

// Check collision with food
void checkFood() {
    if (head->x == foodX && head->y == foodY) {
        addNode();
        foodX = rand() % 20;
        foodY = rand() % 20;
    }
}

// Draw snake and food
void draw() {
    system("cls");
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            int isSnake = 0;
            Node* temp = head;
            do {
                if (temp->x == j && temp->y == i) { isSnake = 1; break; }
                temp = temp->next;
            } while (temp != head);

            if (isSnake) printf("O");
            else if (i == foodY && j == foodX) printf("*");
            else printf(".");
        }
        printf("\n");
    }
}

int main() {
    initSnake();
    while (1) {
        if (_kbhit()) {
            char c = _getch();
            if (c == 'w') { dirX = 0; dirY = -1; }
            else if (c == 's') { dirX = 0; dirY = 1; }
            else if (c == 'a') { dirX = -1; dirY = 0; }
            else if (c == 'd') { dirX = 1; dirY = 0; }
        }
        moveSnake();
        checkFood();
        draw();
        Sleep(200);
    }
    return 0;
}
