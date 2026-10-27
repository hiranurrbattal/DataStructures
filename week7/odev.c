#include <stdio.h>
#include <stdlib.h>

// Düðüm (Node) yapýsý: Aðaçtaki her bir hazine sandýðýný temsil eder.
// key: Hazine deðeri, left: Sol alt aðaç, right: Sað alt aðaç
struct Node {
    int key;
    struct Node* left;
    struct Node* right;
};

// Yeni bir hazine düðümü (sandýðý) oluþturma fonksiyonu
struct Node* createNode(int key) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->key = key;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// BST'ye yeni bir hazine eklemek için yardýmcý fonksiyon (Ýkili Arama Aðacý kuralýna göre)
struct Node* insert(struct Node* root, int key) {
    // Aðaç boþsa yeni düðümü kök veya yaprak olarak ekle
    if (root == NULL) {
        return createNode(key);
    }
    // Küçük deðerler sola eklenir
    if (key < root->key) {
        root->left = insert(root->left, key);
    }
    // Büyük deðerler saða eklenir
    else if (key > root->key) {
        root->right = insert(root->right, key);
    }
    return root;
}

// --- BONUS 1: Rekürsif Hazine Arama ve Her Adýmda Ziyaret Edilen Düðümü Yazdýrma ---
int treasureSearch(struct Node* root, int sayi) {
    // Aðacýn sonuna gelindiyse (yaprak düðümün altý) hazine bulunamamýþtýr.
    if (root == NULL) {
        return 0; // 0: Bulunamadý (False)
    }

    // BONUS 1 GÖREVÝ: Her adýmda ziyaret edilen düðümün deðerini ekrana yazdýrýyoruz.
    printf("-> Ziyaret edilen dugum: %d\n", root->key);

    // Aranan hazine (sayi) mevcut düðümün deðerine eþit mi?
    if (root->key == sayi) {
        return 1; // 1: Bulundu (True)
    }

    // Aranan sayý mevcut düðümden küçükse, sol alt aðaca (sol dala) git
    else if (sayi < root->key) {
        return treasureSearch(root->left, sayi);
    }

    // Aranan sayý mevcut düðümden büyükse, sað alt aðaca (sað dala) git
    else {
        return treasureSearch(root->right, sayi);
    }
}

/*
 * --- BONUS 2 AÇIKLAMASI (En Kötü Durum Analizi) ---
 * Soru: Hazineyi bulmak için en kötü durumda kaç adým gerekir?
 * Cevap: Aðacýn yüksekliði (h) kadar adým gerekir.
 *
 * 1. Dengeli (Balanced) bir BST'de:
 *    - Yükseklik O(log n) mertebesindedir. Örneðin 7 elemanlý örnek aðacýmýzda en fazla 3 adým sürer.
 * 2. Çarpýk (Skewed / Düz bir liste gibi tek tarafa uzamýþ) bir BST'de:
 *    - Aðaç düz bir zincir gibidir ve yükseklik toplam düðüm sayýsý olan n kadar olur.
 *    - Bu durumda en kötü ihtimalle n adým (tüm düðümleri tek tek gezmek) gerekir.
 */

int main() {
    // Örnek Hazine Aðacýmýzý kuralým (Kök: 50)
    struct Node* root = NULL;
    int treasure_values[] = { 50, 30, 70, 20, 40, 60, 80 };
    int n = sizeof(treasure_values) / sizeof(treasure_values[0]);

    // Dizi elemanlarýný sýrayla BST'ye ekle
    for (int i = 0; i < n; i++) {
        root = insert(root, treasure_values[i]);
    }

    printf("--- Hazine Agaci Oyunu Basladi! ---\n");
    printf("Agactaki hazine sandiklari (degerler): 20, 30, 40, 50, 60, 70, 80\n\n");

    int sayi;
    printf("Aradiginiz hazine sayisini girin: ");
    if (scanf("%d", &sayi) != 1) {
        printf("Lutfen gecerli bir sayi girin!\n");
        return 1;
    }

    printf("\nArama adimlari:\n");
    // Rekürsif arama fonksiyonunu çaðýr ve sonucu al (1 veya 0 döner)
    int found = treasureSearch(root, sayi);

    printf("------------------------------\n");
    // Sonuca göre istenen mesajlarý yazdýr
    if (found) {
        printf("Hazine bulundu!\n");
    }
    else {
        printf("Bosuna kazdin!\n");
    }

    return 0;
}