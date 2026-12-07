#include <stdio.h>
#include <stdlib.h>
typedef struct Node {
    int data;
    struct Node *left, *right;
} Node;

Node *newNode(int value) {
    Node *n = (Node *)malloc(sizeof(Node));

    if (n == NULL) {
        printf("Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    n->data = value;
    n->left = n->right = NULL;

    return n;
}

Node *insert(Node *root, int value) {
    if (root == NULL)
        return newNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    else
        printf("Duplicate values are not inserted.\n");

    return root;
}

void inorder(Node *root) {
    if (root == NULL)
        return;

    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(Node *root) {
    if (root == NULL)
        return;

    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node *root) {
    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

Node *search(Node *root, int key) {
    while (root != NULL) {
        if (key == root->data)
            return root;

        root = (key < root->data)? root->left: root->right;
    }
    return NULL;
}

Node *minimumNode(Node *root) {
    if (root == NULL)
        return NULL;
    while (root->left != NULL)
        root = root->left;
    return root;
}

Node *maximumNode(Node *root) {
    if (root == NULL)
        return NULL;
    while (root->right != NULL)
        root = root->right;

    return root;
}

Node *deleteNode(Node *root, int key) {

    if (root == NULL)
        return NULL;

    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    }

    else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    }

    else {

        if (root->left == NULL) {
            Node *temp = root->right;
            free(root);
            return temp;
        }

        if (root->right == NULL) {
            Node *temp = root->left;
            free(root);
            return temp;
        }

        Node *successor = minimumNode(root->right);

        root->data = successor->data;

        root->right =
            deleteNode(root->right,
                       successor->data);
    }

    return root;
}

void freeTree(Node *root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {

    Node *root = NULL;
    int choice, value;
    Node *result;

    for (;;) {

        printf("\n--- BST Menu ---\n");
        printf("1. Insert\n");
        printf("2. Inorder\n");
        printf("3. Preorder\n");
        printf("4. Postorder\n");
        printf("5. Search\n");
        printf("6. Delete\n");
        printf("7. Minimum and Maximum\n");
        printf("8. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:

                printf("Enter value: ");
                scanf("%d", &value);

                root = insert(root, value);
                break;
            case 2:
                if (!root)
                    printf("Tree is empty.\n");
                else {
                    printf("Inorder: ");
                    inorder(root);
                    printf("\n");
                }
                break;
            case 3:
                if (!root)
                    printf("Tree is empty.\n");
                else {
                    printf("Preorder: ");
                    preorder(root);
                    printf("\n");
                }
                break;
            case 4:

                if (!root)
                    printf("Tree is empty.\n");
                else {
                    printf("Postorder: ");
                    postorder(root);
                    printf("\n");
                }

                break;

            case 5:

                printf("Enter key to search: ");
                scanf("%d", &value);

                result = search(root, value);

                if (result)
                    printf("Element found.\n");
                else
                    printf("Element not found.\n");

                break;

            case 6:

                printf("Enter key to delete: ");
                scanf("%d", &value);

                if (search(root, value) == NULL)
                    printf("Element not found.\n");
                else {
                    root = deleteNode(root, value);
                    printf("Element deleted.\n");
                }

                break;

            case 7: {

                Node *mn = minimumNode(root);
                Node *mx = maximumNode(root);

                if (root == NULL)
                    printf("Tree is empty.\n");
                else {
                    printf("Minimum = %d\n", mn->data);
                    printf("Maximum = %d\n", mx->data);
                }

                break;
            }

            case 8:

                freeTree(root);
                return 0;

            default:

                printf("Invalid choice.\n");
        }
    }
}
