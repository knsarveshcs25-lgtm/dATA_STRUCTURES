#include <stdio.h>
#include <stdlib.h>

/* Node of a doubly linked list */
struct Node {
    struct Node *prev;
    int data;
    struct Node *next;
};
void insertEnd(struct Node **head, int value)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    struct Node *temp;

    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    newNode->data = value;
    newNode->next = NULL;

    /* If list is empty, new node becomes the first node */
    if (*head == NULL) {
        newNode->prev = NULL;
        *head = newNode;
        return;
    }

    /* Otherwise go to the last node */
    temp = *head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
    newNode->prev = temp;
}

/* 1. Create a doubly linked list with n nodes */
void createList(struct Node **head)
{
    int n, i, value;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (i = 1; i <= n; i++) {
        printf("Enter data for node %d: ", i);
        scanf("%d", &value);
        insertEnd(head, value);
    }
}

int isSorted(struct Node *head) {
    if (head == NULL || head->next == NULL) {
        return 1;
    }
    struct Node *curr = head;
    while (curr->next != NULL) {
        if (curr->data > curr->next->data) {
            return 0; // Not sorted
        }
        curr = curr->next;
    }
    return 1; // Sorted
}

int sort(struct Node **head) {
    if (*head == NULL || (*head)->next == NULL) {
        return 0;
    }

    int count = 0;

    // Keep merging until the list is non-decreasing
    while (!isSorted(*head)) {
        struct Node *curr = *head;
        struct Node *minNode = curr;
        int minSum = curr->data + curr->next->data;

        // Find the adjacent pair with the minimum sum
        while (curr->next != NULL) {
            int pairSum = curr->data + curr->next->data;
            if (pairSum < minSum) {
                minSum = pairSum;
                minNode = curr;
            }
            curr = curr->next;
        }

        // Merge minNode and minNode->next
        struct Node *toDelete = minNode->next;
        minNode->data = minSum;
        minNode->next = toDelete->next;

        if (toDelete->next != NULL) {
            toDelete->next->prev = minNode;
        }

        free(toDelete);
        count++;
    }

    return count;
}

void display(struct Node *head)
{
    struct Node *temp = head;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    printf("List: NULL <-> ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main()
{
    struct Node * head=NULL;
    createList(&head);
    printf("%d",sort(&head));
    display(head);

}
