#include <stdio.h>
#include <stdlib.h>

// Linked list node yapısı
struct Node {
    int data;               // Her düğümde saklanacak veri
    struct Node* next;      // Sonraki düğümün adresini tutar
};

// Yeni bir node oluşturur ve bellekte yer ayırır
struct Node* newNode(int data) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->next = NULL;
    return node;
}

// Dosyadan bir satır okuyarak o satırdaki verilerle linked list oluşturur
struct Node* readListFromFile(FILE* fp) {
    struct Node* head = NULL;
    struct Node* tail = NULL;
    int num;

    char line[256];
    if (fgets(line, sizeof(line), fp) == NULL)
        return NULL; // Dosya sonuna gelindiyse NULL döner

    char* ptr = line;
    // Satırdaki her sayıyı sırayla oku
    while (sscanf(ptr, "%d", &num) == 1) {
        struct Node* temp = newNode(num);
        if (head == NULL)
            head = tail = temp;
        else {
            tail->next = temp;
            tail = temp;
        }

        // Sayının sonuna kadar ilerle
        while (*ptr != '\0' && *ptr != ',' && *ptr != ' ')
            ptr++;
        // Virgül ve boşlukları atla
        while (*ptr == ',' || *ptr == ' ')
            ptr++;
    }

    return head;
}

// İki sıralı linked list'i yeni liste oluşturmadan birleştirir (merge)
struct Node* mergeLists(struct Node* a, struct Node* b) {
    struct Node *r = NULL, *s = NULL; // Ekstra iki pointer: r (başlangıç), s (gezici)

    if (a == NULL) return b;
    if (b == NULL) return a;

    // Başlangıç düğümünü belirle
    if (a->data <= b->data) {
        r = a;
        a = a->next;
    } else {
        r = b;
        b = b->next;
    }

    s = r; // s, r'nin gösterdiği düğümden başlar

    // İki listeyi sıralı şekilde birleştir
    while (a != NULL && b != NULL) {
        if (a->data <= b->data) {
            s->next = a;
            a = a->next;
        } else {
            s->next = b;
            b = b->next;
        }
        s = s->next;
    }

    // Kalan düğümleri bağla
    if (a != NULL)
        s->next = a;
    else
        s->next = b;

    return r; // Birleştirilmiş listenin başını döndür
}

// Listeyi ekrana yazdırma
void printList(struct Node* head) {
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d", temp->data);
        if (temp->next != NULL)
            printf(",");
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    // input.txt dosyasını okuma modunda aç
    FILE* fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Dosya açılamadı!\n");
        return 1;
    }

    // İki satırdan iki ayrı linked list oluştur
    struct Node* list1 = readListFromFile(fp);
    struct Node* list2 = readListFromFile(fp);
    fclose(fp);

    // İki listeyi birleştir
    struct Node* merged = mergeLists(list1, list2);

    // Birleştirilmiş listeyi ekrana yazdır
    printf("Birleştirilmiş Liste:\n");
    printList(merged);

    return 0;
}
