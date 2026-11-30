#include <stdio.h>
#include <stdlib.h>

/* Node of a doubly linked list */
struct Node {
    struct Node *prev;
    int data;
    struct Node *next;
};

/* Insert a node at the end (used to create the list) */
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

/* 2. Insert a new node to the LEFT of the node containing 'key' */
void insertLeft(struct Node **head, int key, int value)
{
    struct Node *temp = *head;
    struct Node *newNode;

    if (*head == NULL) {
        printf("List is empty\n");
        return;
    }

    /* Find the node that contains 'key' */
    while (temp != NULL && temp->data != key)
        temp = temp->next;

    if (temp == NULL) {
        printf("%d not found in the list\n", key);
        return;
    }

    newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    newNode->data = value;

    /* Connect new node between temp->prev and temp */
    newNode->next = temp;
    newNode->prev = temp->prev;

    if (temp->prev != NULL)
        temp->prev->next = newNode;   /* node before temp now points to new node */
    else
        *head = newNode;              /* temp was the first node, so head changes */

    temp->prev = newNode;

    printf("%d inserted to the left of %d\n", value, key);
}

/* 3. Delete the node that contains the given value */
void deleteValue(struct Node **head, int value)
{
    struct Node *temp = *head;

    if (*head == NULL) {
        printf("List is empty\n");
        return;
    }

    /* Find the node to delete */
    while (temp != NULL && temp->data != value)
        temp = temp->next;

    if (temp == NULL) {
        printf("%d not found in the list\n", value);
        return;
    }

    /* Link the previous node to the next node */
    if (temp->prev != NULL)
        temp->prev->next = temp->next;
    else
        *head = temp->next;           /* deleting the first node */

    if (temp->next != NULL)
        temp->next->prev = temp->prev;

    printf("Deleted element: %d\n", temp->data);
    free(temp);
}

/* 4. Display the contents of the list */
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
    struct Node *head = NULL;
    int choice, key, value;

    while (1) {
        printf("\n--- Doubly Linked List ---\n");
        printf("1. Create list\n");
        printf("2. Insert to the left of a node\n");
        printf("3. Delete a node by value\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            createList(&head);
            break;
        case 2:
            printf("Enter the node value to insert to the left of: ");
            scanf("%d", &key);
            printf("Enter the new value: ");
            scanf("%d", &value);
            insertLeft(&head, key, value);
            break;
        case 3:
            printf("Enter the value to delete: ");
            scanf("%d", &value);
            deleteValue(&head, value);
            break;
        case 4:
            display(head);
            break;
        case 5:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
