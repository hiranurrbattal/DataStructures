if (node == NULL)
return 0;
return height(node->left) - height(node->right);
}

/* Sag rotasyon: LL durumunda kullanilir. */
Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* middleSubtree = x->right;

    x->right = y;
    y->left = middleSubtree;

    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));
    return x;
}

/* Sol rotasyon: RR durumunda kullanilir. */
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* middleSubtree = y->left;

    y->left = x;
    x->right = middleSubtree;

    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));
    return y;
}

Node* insertAVL(Node* node, int key) {
    /* 1. Normal BST eklemesi */
    if (node == NULL)
        return createNode(key);

    if (key < node->key)
        node->left = insertAVL(node->left, key);
    else if (key > node->key)
        node->right = insertAVL(node->right, key);
    else
        return node; /* Ayni anahtar eklenmez. */

    /* 2. Yuksekligi guncelle */
    node->height = 1 + max(height(node->left), height(node->right));

    /* 3. Denge faktorunu hesapla */
    int balance = balanceFactor(node);

    /* 4. Dort dengesizlik durumunu kontrol et */

    /* LL: sol cocugun soluna ekleme -> tek sag rotasyon */
    if (balance > 1 && key < node->left->key) {
        printf("LL dengesizligi: Sag rotasyon\n");
        return rotateRight(node);
    }

    /* RR: sag cocugun sagina ekleme -> tek sol rotasyon */
    if (balance < -1 && key > node->right->key) {
        printf("RR dengesizligi: Sol rotasyon\n");
        return rotateLeft(node);
    }

    /* LR: sol cocugun sagina ekleme -> once sol, sonra sag rotasyon */
    if (balance > 1 && key > node->left->key) {
        printf("LR dengesizligi: Sol-Sag rotasyon\n");
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    /* RL: sag cocugun soluna ekleme -> once sag, sonra sol rotasyon */
    if (balance < -1 && key < node->right->key) {
        printf("RL dengesizligi: Sag-Sol rotasyon\n");
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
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

void runTest(const char* testName, const int values[], int count) {
    Node* root = NULL;

    printf("\nTest %s\n", testName);
    for (int i = 0; i < count; i++) {
        printf("%d ekleniyor...\n", values[i]);
        root = insertAVL(root, values[i]);
    }

    printf("Son kok: %d\n", root->key);
    printf("Preorder: ");
    preorder(root);
    printf("\n");
    freeTree(root);
}

int main(void) {
    const int testA[] = { 30, 20, 10 }; /* LL */
    const int testB[] = { 10, 20, 30 }; /* RR */
    const int testC[] = { 30, 10, 20 }; /* LR */
    const int testD[] = { 10, 30, 20 }; /* RL */

    runTest("A (LL)", testA, 3);
    runTest("B (RR)", testB, 3);
    runTest("C (LR)", testC, 3);
    runTest("D (RL)", testD, 3);

    return 0;
}