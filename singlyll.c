#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *head = NULL;
struct Node *head2 = NULL;

/* Insert at End */
void insert(struct Node **head, int value)
{
    struct Node *newNode, *temp;

    newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;

    if(*head == NULL)
    {
        *head = newNode;
        return;
    }

    temp = *head;

    while(temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
}

/* Display */
void display(struct Node *head)
{
    struct Node *temp = head;

    if(head == NULL)
    {
        printf("List Empty\n");
        return;
    }

    while(temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

/* Delete Node */
void deleteNode(int value)
{
    struct Node *temp = head;
    struct Node *prev = NULL;

    if(head == NULL)
    {
        printf("List Empty\n");
        return;
    }

    if(head->data == value)
    {
        head = head->next;
        free(temp);
        printf("Node Deleted\n");
        return;
    }

    while(temp != NULL && temp->data != value)
    {
        prev = temp;
        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("Element Not Found\n");
        return;
    }

    prev->next = temp->next;
    free(temp);

    printf("Node Deleted\n");
}

/* Delete Alternate Nodes */
void deleteAlternate()
{
    struct Node *temp = head;
    struct Node *nextNode;

    while(temp != NULL && temp->next != NULL)
    {
        nextNode = temp->next;
        temp->next = nextNode->next;

        free(nextNode);

        temp = temp->next;
    }

    printf("Alternate Nodes Deleted\n");
}

/* Sort Linked List */
void sortList()
{
    struct Node *current;
    struct Node *index;
    int temp;

    for(current = head; current != NULL; current = current->next)
    {
        for(index = current->next; index != NULL; index = index->next)
        {
            if(current->data > index->data)
            {
                temp = current->data;
                current->data = index->data;
                index->data = temp;
            }
        }
    }

    printf("List Sorted\n");
}

/* Reverse Linked List */
void reverseList()
{
    struct Node *prev = NULL;
    struct Node *current = head;
    struct Node *next = NULL;

    while(current != NULL)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    head = prev;

    printf("List Reversed\n");
}

/* Merge Two Sorted Lists */
struct Node* mergeLists(struct Node *list1, struct Node *list2)
{
    if(list1 == NULL)
        return list2;

    if(list2 == NULL)
        return list1;

    if(list1->data <= list2->data)
    {
        list1->next = mergeLists(list1->next, list2);
        return list1;
    }
    else
    {
        list2->next = mergeLists(list1, list2->next);
        return list2;
    }
}

int main()
{
    int choice, value, n, i;

    while(1)
    {
        printf("\n--- LINKED LIST MENU ---\n");
        printf("1. Insert\n");
        printf("2. Delete Node\n");
        printf("3. Display\n");
        printf("4. Delete Alternate Nodes\n");
        printf("5. Sort List\n");
        printf("6. Reverse List\n");
        printf("7. Merge Two Sorted Lists\n");
        printf("8. Exit\n");

        printf("Enter Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                printf("Enter Value: ");
                scanf("%d",&value);
                insert(&head,value);
                break;

            case 2:
                printf("Enter Value to Delete: ");
                scanf("%d",&value);
                deleteNode(value);
                break;

            case 3:
                display(head);
                break;

            case 4:
                deleteAlternate();
                break;

            case 5:
                sortList();
                break;

            case 6:
                reverseList();
                break;

            case 7:

                printf("How many elements in List 2? ");
                scanf("%d",&n);

                head2 = NULL;

                printf("Enter Sorted Elements:\n");

                for(i=0;i<n;i++)
                {
                    scanf("%d",&value);
                    insert(&head2,value);
                }

                head = mergeLists(head,head2);

                printf("Merged List:\n");
                display(head);

                break;

            case 8:
                return 0;

            default:
                printf("Invalid Choice\n");
        }
    }
}
