#include <iostream>
using namespace std;

const int SIZE = 10;
enum SlotState { EMPTY, OCCUPIED, DELETED };

struct Barang {
    int kode;
    string nama;
    SlotState state;
};

int hashFunction(int kode) {
    return (kode % SIZE + SIZE) % SIZE;
}
void initTable(Barang table[]) {
    for (int i = 0; i < SIZE; ++i) {
        table[i].state = EMPTY;
    }
}
bool insert(Barang table[], int kode, string nama) {
    int idx = hashFunction(kode);
    int firstDeleted = -1;

    for (int step = 0; step < SIZE; ++step) {
        int i = (idx + step) % SIZE;

        if (table[i].state == OCCUPIED) {
            if (table[i].kode == kode) {
                table[i].nama = nama;
                return true;
            }
        } else if (table[i].state == DELETED) {
            if (firstDeleted == -1) firstDeleted = i;
        } else {
            if (firstDeleted != -1) i = firstDeleted;
            table[i].kode = kode;
            table[i].nama = nama;
            table[i].state = OCCUPIED;
            return true;
        }
    }
    return false;
}
Barang* search(Barang table[], int kode) {
    int idx = hashFunction(kode);

    for (int step = 0; step < SIZE; ++step) {
        int i = (idx + step) % SIZE;
        if (table[i].state == EMPTY) return nullptr;
        if (table[i].state == OCCUPIED && table[i].kode == kode)
            return &table[i];
    }
    return nullptr;
}
bool removeBarang(Barang table[], int kode) {
    Barang* b = search(table, kode);
    if (!b) return false;
    b->state = DELETED;
    return true;
}
void display(Barang table[]) {
    cout << "\n=== DAFTAR INVENTORI BARANG ===\n";
    for (int i = 0; i < SIZE; ++i) {
        cout << i << ": ";
        if (table[i].state == EMPTY) cout << "EMPTY\n";
        else if (table[i].state == DELETED) cout << "DELETED\n";
        else cout << "Kode: " << table[i].kode << " | Nama: " << table[i].nama << endl;
    }
}
int main() {
    Barang table[SIZE];
    initTable(table);

    int pilihan;
    do {
        cout << "\n=== MENU INVENTORI SEDERHANA ===\n";
        cout << "1. Tambah Barang\n";
        cout << "2. Cari Barang\n";
        cout << "3. Hapus Barang\n";
        cout << "4. Tampilkan Inventori\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            int kode;
            string nama;
            cout << "Masukkan kode barang: ";
            cin >> kode;
            cout << "Masukkan nama barang: ";
            cin.ignore();
            getline(cin, nama);
            if (insert(table, kode, nama))
                cout << "Barang berhasil ditambahkan!\n";
            else
                cout << "Tabel penuh, gagal menambah barang!\n";
        } 
        else if (pilihan == 2) {
            int kode;
            cout << "Masukkan kode barang yang dicari: ";
            cin >> kode;
            Barang* hasil = search(table, kode);
            if (hasil)
                cout << "Barang ditemukan → Nama: " << hasil->nama << endl;
            else
                cout << "Barang tidak ditemukan!\n";
        } 
        else if (pilihan == 3) {
            int kode;
            cout << "Masukkan kode barang yang akan dihapus: ";
            cin >> kode;
            if (removeBarang(table, kode))
                cout << "Barang berhasil dihapus.\n";
            else
                cout << "Barang tidak ditemukan!\n";
        } 
        else if (pilihan == 4) {
            display(table);
        }

    } while (pilihan != 0);

    cout << "\nProgram selesai. Terima kasih!\n";
    return 0;
}
