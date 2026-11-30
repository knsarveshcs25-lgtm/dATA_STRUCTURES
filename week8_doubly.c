#include <stdio.h>
#include <stdlib.h>

/* Node structure (slide 12) */
struct Node
{
    struct Node *prev;
    int data;
    struct Node *next;
};

/* ---------- Insertion at beginning (slide 15) ---------- */
void insertBeginning(struct Node **head, int value)
{
    // Allocate memory for the new node
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    // Check whether memory allocation is successful
    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    // Store the given value in the new node
    newNode->data = value;

    // The previous pointer of the first node is NULL
    newNode->prev = NULL;

    // Link the new node to the current first node
    newNode->next = *head;

    // If the list is not empty, update the previous pointer of the old first node
    if (*head != NULL)
    {
        (*head)->prev = newNode;
    }

    // Update head to point to the new first node
    *head = newNode;

    printf("%d inserted at the beginning\n", value);
}

/* ---------- Insertion at end (slide 16) ---------- */
void insertEnd(struct Node **head, int data)
{
    // allocate memory for node
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    // assign data to newNode
    newNode->data = data;

    // assign null to next of newNode
    newNode->next = NULL;

    // store the head node temporarily (for later use)
    struct Node *temp = *head;

    // if the linked list is empty, make the newNode as head node
    if (*head == NULL)
    {
        newNode->prev = NULL;
        *head = newNode;
        printf("%d inserted at the end\n", data);
        return;
    }

    // if the linked list is not empty, traverse to the end of the linked list
    while (temp->next != NULL)
        temp = temp->next;

    // now, the last node of the linked list is temp
    // assign next of the last node (temp) to newNode
    temp->next = newNode;

    // assign previous of newNode to temp
    newNode->prev = temp;

    printf("%d inserted at the end\n", data);
}

/* ---------- Insertion at a specified position (slide 18) ---------- */
void insertPosition(struct Node **head, int value, int position)
{
    // Declare temporary pointers for traversal
    struct Node *temp;
    struct Node *newNode;

    // Declare a variable for counting positions
    int i;

    // Check whether the specified position is valid
    if (position < 1)
    {
        printf("Invalid position\n");
        return;
    }

    // Insert at the beginning if position is 1
    if (position == 1)
    {
        insertBeginning(head, value);
        return;
    }

    // Initialize temp to the first node
    temp = *head;

    // Traverse until the node before the specified position is reached
    for (i = 1; i < position - 1 && temp != NULL; i++)
    {
        // Move temp to the next node
        temp = temp->next;
    }

    // Check whether the specified position is beyond the list
    if (temp == NULL)
    {
        printf("Invalid position\n");
        return;
    }

    // Allocate memory for the new node
    newNode = (struct Node *)malloc(sizeof(struct Node));

    // Check whether memory allocation is successful
    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    // Store the given value in the new node
    newNode->data = value;

    // Link the new node to the node after temp
    newNode->next = temp->next;

    // Link the new node back to temp
    newNode->prev = temp;

    // If temp is not the last node, update the next node's previous pointer
    if (temp->next != NULL)
    {
        temp->next->prev = newNode;
    }

    // Link temp to the new node
    temp->next = newNode;

    // Display the insertion message
    printf("%d inserted at position %d\n", value, position);
}

/* ---------- Deletion at beginning (slide 19) ---------- */
void deleteBeginning(struct Node **head)
{
    // Declare a temporary pointer
    struct Node *temp;

    // Check whether the list is empty
    if (*head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    // Store the address of the first node
    temp = *head;

    // Update head to point to the second node
    *head = (*head)->next;

    // If another node exists, set its previous pointer to NULL
    if (*head != NULL)
    {
        (*head)->prev = NULL;
    }

    // Display the deleted element
    printf("Deleted element: %d\n", temp->data);

    // Release the memory occupied by the deleted node
    free(temp);
}

/* ---------- Deletion at end (slide 20) ---------- */
void deleteEnd(struct Node **head)
{
    // Declare a temporary pointer
    struct Node *temp;

    // Check whether the list is empty
    if (*head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    // Initialize temp to the first node
    temp = *head;

    // If only one node exists, update head to NULL
    if (temp->next == NULL)
    {
        // Display the deleted element
        printf("Deleted element: %d\n", temp->data);

        // Release the memory occupied by the node
        free(temp);

        // Make the list empty
        *head = NULL;
        return;
    }

    // Traverse until the last node is reached
    while (temp->next != NULL)
    {
        // Move temp to the next node
        temp = temp->next;
    }

    // Set the next pointer of the second-last node to NULL
    temp->prev->next = NULL;

    // Display the deleted element
    printf("Deleted element: %d\n", temp->data);

    // Release the memory occupied by the last node
    free(temp);
}

/* ---------- Deletion of a specified node/position (slide 21) ---------- */
void deletePosition(struct Node **head, int position)
{
    // Declare a temporary pointer
    struct Node *temp = *head;
    int i;

    // Check whether the list is empty
    if (*head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    // Check whether the specified position is valid
    if (position < 1)
    {
        printf("Invalid position\n");
        return;
    }

    // Delete the first node if position is 1
    if (position == 1)
    {
        deleteBeginning(head);
        return;
    }

    // Traverse until the specified position is reached
    for (i = 1; i < position && temp != NULL; i++)
    {
        // Move temp to the next node
        temp = temp->next;
    }

    // Check whether the specified position exists
    if (temp == NULL)
    {
        printf("Invalid position\n");
        return;
    }

    // Link the previous node to the next node
    temp->prev->next = temp->next;

    // If the node is not the last node, update the next node's previous pointer
    if (temp->next != NULL)
    {
        temp->next->prev = temp->prev;
    }

    // Display the deleted element
    printf("Deleted element: %d\n", temp->data);

    // Release the memory occupied by the deleted node
    free(temp);
}

/* ---------- Display / forward traversal (slide 23) ---------- */
void display(struct Node *head)
{
    struct Node *curr = head;

    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    printf("Doubly Linked List: ");
    while (curr != NULL)
    {
        printf("%d ", curr->data);
        curr = curr->next;
    }
    printf("\n");
}

/* ---------- Main: menu driven program ---------- */
int main()
{
    struct Node *head = NULL;
    int choice, value, position;

    while (1)
    {
        printf("\n===== DOUBLY LINKED LIST MENU =====\n");
        printf("1. Insert at beginning\n");
        printf("2. Insert at end\n");
        printf("3. Insert at a specified position\n");
        printf("4. Delete at beginning\n");
        printf("5. Delete at end\n");
        printf("6. Delete at a specified position\n");
        printf("7. Display\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Exiting.\n");
            break;
        }

        switch (choice)
        {
        case 1:
            printf("Enter value to insert: ");
            scanf("%d", &value);
            insertBeginning(&head, value);
            break;

        case 2:
            printf("Enter value to insert: ");
            scanf("%d", &value);
            insertEnd(&head, value);
            break;

        case 3:
            printf("Enter value to insert: ");
            scanf("%d", &value);
            printf("Enter position: ");
            scanf("%d", &position);
            insertPosition(&head, value, position);
            break;

        case 4:
            deleteBeginning(&head);
            break;

        case 5:
            deleteEnd(&head);
            break;

        case 6:
            printf("Enter position to delete: ");
            scanf("%d", &position);
            deletePosition(&head, position);
            break;

        case 7:
            display(head);
            break;

        case 8:
            printf("Exiting program...\n");
            exit(0);

        default:
            printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
