#ifndef OVERCOOKED_H_INCLUDED
#define OVERCOOKED_H_INCLUDED

#include <iostream>
using namespace std;

// Pointer untuk setiap elemen list
typedef struct ElmBahan* adrBahan;
typedef struct ElmResep* adrResep;
typedef struct ElmOrder* adrOrder;

// Struktur data untuk bahan resep
struct Bahan {
    string namaBahan;
    string proses;
};

struct ElmBahan {
    Bahan info;
    adrBahan next;
};

// Struktur data untuk resep
struct Resep {
    int idResep;
    string namaResep;
    int poin;
};

struct ElmResep {
    Resep info;
    adrResep next;
    adrBahan firstBahan;
};

struct ListResep {
    adrResep first;
};

// Struktur data untuk pesanan
struct Pesanan {
    int idOrder;
    string namaMenu;
    int sisaWaktu;
};

struct ElmOrder {
    Pesanan info;
    adrOrder next;
    adrOrder prev;
};

struct ListOrder {
    adrOrder first;
    adrOrder last;
};

// Operasi Multi Linked List (buku resep)
void createListResep(ListResep &LR);
adrResep createElmResep(int id, string nama, int poin);
adrBahan createElmBahan(string namaBahan, string proses);
void insertLastResep(ListResep &LR, adrResep P);
void insertLastBahan(adrResep R, adrBahan B);
adrResep findResep(ListResep LR, string namaResep);
void deleteResep(ListResep &LR, string namaResep);
void showAllResep(ListResep LR);
void showResepDetail(adrResep R);
void updateResep(ListResep &LR, string namaResep);

// Operasi Doubly Linked List (order bar)
void createListOrder(ListOrder &LO);
adrOrder createElmOrder(int idOrder, string namaMenu, int sisaWaktu);
void insertLastOrder(ListOrder &LO, adrOrder P);
void deleteFirstOrder(ListOrder &LO, adrOrder &P);
void deleteLastOrder(ListOrder &LO, adrOrder &P);
void deleteOrder(ListOrder &LO, adrOrder P);
void showAllOrder(ListOrder LO, adrOrder fokusOrder);
int countOrder(ListOrder LO);

// Mekanik permainan
bool validasiHidangan(ListResep LR, string namaMenu);
void updateWaktuPesanan(ListOrder &LO, int waktuAksi, int &skor, adrOrder &fokusOrder);
void sajikanPesanan(ListOrder &LO, ListResep LR, adrOrder &fokusOrder, int &skor);

// Menu dan inisialisasi aplikasi
void initResepBawaan(ListResep &LR);
void menuKelolaResep(ListResep &LR, int &nextResepId);
void jalankanAplikasi();

#endif // OVERCOOKED_H_INCLUDED
