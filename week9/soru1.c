#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNode(int key) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        fprintf(stderr, "Bellek ayirma hatasi!\n");
        exit(EXIT_FAILURE);
    }
    newNode->key = key;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

/* Bu fonksiyon normal BST eklemesi yapar; burada henuz dengeleme yoktur. */
Node* insertBST(Node* root, int key) {
    if (root == NULL)
        return createNode(key);

    if (key < root->key)
        root->left = insertBST(root->left, key);
    else if (key > root->key)
        root->right = insertBST(root->right, key);
    /* Tekrarlanan anahtarlar eklenmez. */

    return root;
}

int height(Node* root) {
    if (root == NULL)
        return 0;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

int balanceFactor(Node* root) {
    if (root == NULL)
        return 0;
    return height(root->left) - height(root->right);
}

Node* rotateLeft(Node* x) {
    if (x == NULL || x->right == NULL)
        return x;

    Node* y = x->right;
    Node* middleSubtree = y->left;

    y->left = x;
    x->right = middleSubtree;

    return y;
}

void inorder(Node* root) {
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}

void preorder(Node* root) {
    if (root == NULL)
        return;
    printf("%d ", root->key);
    preorder(root->left);
    preorder(root->right);
}

void freeTree(Node* root) {
    if (root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(void) {
    Node* root = NULL;
    int values[] = { 10, 20, 30 };
    int count = (int)(sizeof(values) / sizeof(values[0]));

    for (int i = 0; i < count; i++) {
        root = insertBST(root, values[i]);
        printf("%d eklendi. BF(kok) = %d\n", values[i], balanceFactor(root));
    }

    if (balanceFactor(root) < -1) {
        printf("RR dengesizligi: Sol rotasyon!\n");
        root = rotateLeft(root);
    }

    printf("Kok: %d\n", root->key);
    printf("Inorder: ");
    inorder(root);
    printf("\nPreorder: ");
    preorder(root);
    printf("\n");

    freeTree(root);
    return 0;
}