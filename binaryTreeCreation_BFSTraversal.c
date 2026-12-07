#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *left, *right;
};

struct Node* createTree()
{
    int x;

    printf("Enter data (-1 for NULL): ");
    scanf("%d", &x);

    if(x == -1)
        return NULL;

    struct Node* newNode =
        (struct Node*)malloc(sizeof(struct Node));

    newNode->data = x;

    printf("Enter left child of %d\n", x);
    newNode->left = createTree();

    printf("Enter right child of %d\n", x);
    newNode->right = createTree();

    return newNode;
}

// Level Order Traversal
void levelOrder(struct Node* root)
{
    if(root == NULL)
        return;

    struct Node* queue[100];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while(front < rear)
    {
        struct Node* temp = queue[front++];

        printf("%d ", temp->data);

        if(temp->left)
            queue[rear++] = temp->left;

        if(temp->right)
            queue[rear++] = temp->right;
    }
}

int main()
{
    struct Node* root;

    printf("Create Binary Tree\n");
    root = createTree();

    printf("\nLevel Order Traversal:\n");
    levelOrder(root);

    return 0;
}
