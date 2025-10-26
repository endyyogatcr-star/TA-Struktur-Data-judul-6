#include <iostream>
using namespace std;

const int SIZE = 10;

struct Node {
    int kode;
    string nama;
    Node* next;
};

void initTable(Node* table[]) {
    for (int i = 0; i < SIZE; i++) {
        table[i] = nullptr;
    }
}

int hashFunction(int kode) {
    return (kode % SIZE + SIZE) % SIZE;
}

void insert(Node* table[], int kode, string nama) {
    int index = hashFunction(kode);
    Node* cur = table[index];

    while (cur != nullptr) {
        if (cur->kode == kode) {
            cur->nama = nama;
            return;
        }
        cur = cur->next;
    }

    Node* baru = new Node;
    baru->kode = kode;
    baru->nama = nama;
    baru->next = table[index];
    table[index] = baru;
}

Node* search(Node* table[], int kode) {
    int index = hashFunction(kode);
    Node* cur = table[index];

    while (cur != nullptr) {
        if (cur->kode == kode)
            return cur;
        cur = cur->next;
    }
    return nullptr;
}

void removeKey(Node* table[], int kode) {
    int index = hashFunction(kode);
    Node* cur = table[index];
    Node* prev = nullptr;

    while (cur != nullptr) {
        if (cur->kode == kode) {
            if (prev == nullptr)
                table[index] = cur->next;
            else
                prev->next = cur->next;
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

void display(Node* table[]) {
    cout << "\nIsi Hash Table (Separate Chaining):\n";
    for (int i = 0; i < SIZE; i++) {
        cout << i << ": ";
        Node* tmp = table[i];
        while (tmp != nullptr) {
            cout << "(" << tmp->kode << ", " << tmp->nama << ") -> ";
            tmp = tmp->next;
        }
        cout << "NULL\n";
    }
}

int main() {
    Node* table[SIZE];
    initTable(table);

    insert(table, 1, "Pulpen");
    insert(table, 11, "Buku");
    insert(table, 21, "Pensil");
    insert(table, 2, "Penghapus");

    display(table);

    Node* hasil = search(table, 11);
    if (hasil != nullptr) {
        cout << "\nKode 11 ditemukan dengan nama = " << hasil->nama << endl;
    } else {
        cout << "\nKode 11 tidak ditemukan\n";
    }

    removeKey(table, 11);
    cout << "\nSetelah menghapus kode 11:\n";
    display(table);

    return 0;
}