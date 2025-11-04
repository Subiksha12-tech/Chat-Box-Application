#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 10
#define MSG_LEN 100

struct Message {
    char sender[20];
    char text[MSG_LEN];
};

struct Queue {
    struct Message messages[SIZE];
    int front, rear;
};

void initQueue(struct Queue *q) {
    q->front = -1;
    q->rear = -1;
}

int isFull(struct Queue *q) {
    return q->rear == SIZE - 1;
}

int isEmpty(struct Queue *q) {
    return q->front == -1 || q->front > q->rear;
}

void enqueue(struct Queue *q, struct Message msg) {
    if (isFull(q)) {
        printf("\nQueue is full! Message not sent.\n");
        return;
    }
    if (q->front == -1) q->front = 0;
    q->messages[++q->rear] = msg;
}

struct Message dequeue(struct Queue *q) {
    struct Message msg = {"", ""};
    if (isEmpty(q)) {
        printf("\nNo new messages.\n");
        return msg;
    }
    msg = q->messages[q->front++];
    if (q->front > q->rear) q->front = q->rear = -1;
    return msg;
}

void displayChat(struct Queue *q) {
    if (isEmpty(q)) {
        printf("\nNo messages yet.\n");
        return;
    }
    printf("\n--- Chat History ---\n");
    for (int i = q->front; i <= q->rear; i++) {
        printf("%s: %s\n", q->messages[i].sender, q->messages[i].text);
    }
}

int main() {
    struct Queue chatQueue;
    struct Message msg;
    initQueue(&chatQueue);
    int choice;

    while (1) {
        printf("\n--- Chat Menu ---\n");
        printf("1. Send Message\n");
        printf("2. Receive Message\n");
        printf("3. Show Chat History\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline

        switch (choice) {
            case 1:
                printf("Enter sender name: ");
                fgets(msg.sender, 20, stdin);
                msg.sender[strcspn(msg.sender, "\n")] = '\0';
                printf("Enter message: ");
                fgets(msg.text, MSG_LEN, stdin);
                msg.text[strcspn(msg.text, "\n")] = '\0';
                enqueue(&chatQueue, msg);
                break;

            case 2:
                msg = dequeue(&chatQueue);
                if (strlen(msg.text) > 0)
                    printf("\nMessage Received -> %s: %s\n", msg.sender, msg.text);
                break;

            case 3:
                displayChat(&chatQueue);
                break;

            case 4:
                printf("\nExiting chat...\n");
                exit(0);

            default:
                printf("\nInvalid choice!\n");
        }
    }
    return 0;
}