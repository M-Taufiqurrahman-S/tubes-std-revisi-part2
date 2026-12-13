#include "overcooked.h"

void createListResep(ListResep &LR) {
    LR.first = nullptr;
}

adrResep createElmResep(int id, string nama, int poin) {
    adrResep P          = new ElmResep;
    P->info.idResep     = id;
    P->info.namaResep   = nama;
    P->info.poin        = poin;
    P->next             = nullptr;
    P->firstBahan       = nullptr;

    return P;
}

adrBahan createElmBahan(string namaBahan, string proses) {
    adrBahan B          = new ElmBahan;
    B->info.namaBahan   = namaBahan;
    B->info.proses      = proses;
    B->next             = nullptr;

    return B;
}

void insertLastResep(ListResep &LR, adrResep P) {
    if (LR.first == nullptr) {
        LR.first = P;
    } else {
        adrResep Q = LR.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void insertLastBahan(adrResep R, adrBahan B) {
    if (R != nullptr) {
        if (R->firstBahan == nullptr) {
            R->firstBahan = B;
        } else {
            adrBahan Q = R->firstBahan;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = B;
        }
    }
}

adrResep findResep(ListResep LR, string namaResep) {
    adrResep P = LR.first;
    while (P != nullptr) {
        if (P->info.namaResep == namaResep) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

void deleteResep(ListResep &LR, string namaResep) {
    adrResep P = LR.first;
    adrResep prev = nullptr;

    while (P != nullptr && P->info.namaResep != namaResep) {
        prev = P;
        P = P->next;
    }

    if (P == nullptr) {
        cout << "Resep tidak ditemukan." << endl;
    } else {
        // Putuskan list bahan dari resep
        P->firstBahan = nullptr;

        // Putuskan node resep dari ListResep
        if (prev == nullptr) {
            LR.first = P->next;
        } else {
            prev->next = P->next;
        }
        P->next = nullptr;

        cout << "Resep '" << namaResep << "' berhasil dihapus." << endl;
    }
}

void showResepDetail(adrResep R) {
    if (R == nullptr) {
        cout << "Resep tidak ditemukan." << endl;
    } else {
        cout << "[" << R->info.idResep << "] " << R->info.namaResep
             << " (Poin: " << R->info.poin << ")" << endl;
        adrBahan B = R->firstBahan;
        int no = 1;
        while (B != nullptr) {
            cout << "    " << no << ". " << B->info.namaBahan
                 << " [" << B->info.proses << "]" << endl;
            B = B->next;
            no++;
        }
    }
}

void showAllResep(ListResep LR) {
    if (LR.first == nullptr) {
        cout << "Buku resep masih kosong." << endl;
    } else {
        adrResep P = LR.first;
        cout << "\n=== BUKU RESEP DAPUR ===" << endl;
        while (P != nullptr) {
            showResepDetail(P);
            P = P->next;
        }
    }
}

void updateResep(ListResep &LR, string namaResep) {
    adrResep R = findResep(LR, namaResep);

    if (R == nullptr) {
        cout << "Resep tidak ditemukan." << endl;
    } else {
        int pilUpdate;
        cout << "\n--- UPDATE RESEP: " << R->info.namaResep << " ---" << endl;
        showResepDetail(R);
        cout << "\nApa yang ingin diubah?" << endl;
        cout << "1. Ubah Nama & Poin Resep" << endl;
        cout << "2. Ubah Bahan & Proses Tertentu" << endl;
        cout << "3. Tambah Bahan Baru ke Resep Ini" << endl;
        cout << "0. Batal" << endl;
        cout << "Pilihan: ";
        cin >> pilUpdate;

        if (pilUpdate == 1) {
            string namaBaru;
            int poinBaru;
            cout << "Nama Resep Baru (gunakan _): ";
            cin >> namaBaru;
            cout << "Poin Resep Baru: ";
            cin >> poinBaru;

            R->info.namaResep = namaBaru;
            R->info.poin = poinBaru;
            cout << "Data resep berhasil diperbarui." << endl;

        } else if (pilUpdate == 2) {
            if (R->firstBahan == nullptr) {
                cout << "Resep ini belum memiliki bahan." << endl;
            } else {
                int targetNo;
                cout << "Nomor urut bahan yang ingin diubah: ";
                cin >> targetNo;

                adrBahan B = R->firstBahan;
                int no = 1;
                while (B != nullptr && no < targetNo) {
                    B = B->next;
                    no = no + 1;
                }

                if (B == nullptr || targetNo <= 0) {
                    cout << "Nomor bahan tidak valid." << endl;
                } else {
                    string bahanBaru, prosesBaru;
                    cout << "Nama Bahan Baru: ";
                    cin >> bahanBaru;
                    cout << "Proses Olah Baru: ";
                    cin >> prosesBaru;

                    B->info.namaBahan = bahanBaru;
                    B->info.proses = prosesBaru;
                    cout << "Bahan ke-" << targetNo << " berhasil diperbarui." << endl;
                }
            }

        } else if (pilUpdate == 3) {
            string bahanBaru, prosesBaru;
            cout << "Nama Bahan Tambahan: ";
            cin >> bahanBaru;
            cout << "Proses Olah: ";
            cin >> prosesBaru;

            adrBahan B = createElmBahan(bahanBaru, prosesBaru);
            insertLastBahan(R, B);
            cout << "Bahan baru berhasil ditambahkan ke resep." << endl;
        }
    }
}

void createListOrder(ListOrder &LO) {
    LO.first = nullptr;
    LO.last = nullptr;
}

adrOrder createElmOrder(int idOrder, string namaMenu, int sisaWaktu) {
    adrOrder P          = new ElmOrder;
    P->info.idOrder     = idOrder;
    P->info.namaMenu    = namaMenu;
    P->info.sisaWaktu   = sisaWaktu;
    P->next             = nullptr;
    P->prev             = nullptr;

    return P;
}

void insertLastOrder(ListOrder &LO, adrOrder P) {
    if (LO.first == nullptr) {
        LO.first = P;
        LO.last = P;
    } else {
        P->prev = LO.last;
        LO.last->next = P;
        LO.last = P;
    }
}

void deleteFirstOrder(ListOrder &LO, adrOrder &P) {
    if (LO.first == nullptr) {
        P = nullptr;
    } else if (LO.first == LO.last) {
        P = LO.first;
        LO.first = nullptr;
        LO.last = nullptr;
    } else {
        P = LO.first;
        LO.first = P->next;
        LO.first->prev = nullptr;
        P->next = nullptr;
    }
}

void deleteLastOrder(ListOrder &LO, adrOrder &P) {
    if (LO.first == nullptr) {
        P = nullptr;
    } else if (LO.first == LO.last) {
        P = LO.last;
        LO.first = nullptr;
        LO.last = nullptr;
    } else {
        P = LO.last;
        LO.last = P->prev;
        LO.last->next = nullptr;
        P->prev = nullptr;
    }
}

void deleteOrder(ListOrder &LO, adrOrder P) {
    if (P != nullptr && LO.first != nullptr) {
        adrOrder temp = nullptr;
        if (P == LO.first) {
            deleteFirstOrder(LO, temp);
        } else if (P == LO.last) {
            deleteLastOrder(LO, temp);
        } else {
            P->prev->next = P->next;
            P->next->prev = P->prev;
            P->next = nullptr;
            P->prev = nullptr;
        }
    }
}

void showAllOrder(ListOrder LO, adrOrder fokusOrder) {
    if (LO.first == nullptr) {
        cout << "Tidak ada pesanan aktif saat ini." << endl;
    } else {
        adrOrder P = LO.first;
        cout << "\n=== DAFTAR PESANAN AKTIF (ORDER BAR) ===" << endl;
        while (P != nullptr) {
            if (P == fokusOrder) {
                cout << " -> ";
            } else {
                cout << "    ";
            }
            cout << "[ID: " << P->info.idOrder
                 << " | Menu: " << P->info.namaMenu
                 << " | Sisa Waktu: " << P->info.sisaWaktu << "s]" << endl;
            P = P->next;
        }
    }
}

int countOrder(ListOrder LO) {
    int total = 0;
    adrOrder P = LO.first;
    while (P != nullptr) {
        total++;
        P = P->next;
    }
    return total;
}

bool validasiHidangan(ListResep LR, string namaMenu) {
    adrResep R = findResep(LR, namaMenu);
    if (R == nullptr) {
        cout << "Resep untuk menu ini tidak ditemukan di buku resep." << endl;
        return false;
    }

    cout << "\n--- Proses Memasak: " << namaMenu << " ---" << endl;
    cout << "Masukkan bahan dan proses olah sesuai urutan resep:" << endl;

    adrBahan B = R->firstBahan;
    int step = 1;
    bool semuaCocok = true;

    while (B != nullptr) {
        string inputBahan, inputProses;
        cout << "Bahan ke-" << step << " (Nama Bahan): ";
        cin >> inputBahan;
        cout << "Bahan ke-" << step << " (Proses Olah): ";
        cin >> inputProses;

        if (inputBahan != B->info.namaBahan || inputProses != B->info.proses) {
            semuaCocok = false;
        }
        B = B->next;
        step++;
    }
    return semuaCocok;
}

void updateWaktuPesanan(ListOrder &LO, int waktuAksi, int &skor, adrOrder &fokusOrder) {
    adrOrder P = LO.first;
    while (P != nullptr) {
        adrOrder nextNode = P->next;
        P->info.sisaWaktu -= waktuAksi;

        if (P->info.sisaWaktu <= 0) {
            cout << "[TIMEOUT] Pesanan ID " << P->info.idOrder
                 << " (" << P->info.namaMenu << ") hangus! Skor -20." << endl;
            skor -= 20;

            if (P == fokusOrder) {
                if (P->next != nullptr) {
                    fokusOrder = P->next;
                } else if (P->prev != nullptr) {
                    fokusOrder = P->prev;
                } else {
                    fokusOrder = nullptr;
                }
            }
            deleteOrder(LO, P);
        }
        P = nextNode;
    }
}

void sajikanPesanan(ListOrder &LO, ListResep LR, adrOrder &fokusOrder, int &skor) {
    if (fokusOrder == nullptr) {
        cout << "Tidak ada pesanan yang sedang dipilih." << endl;
    } else {
        string targetMenu = fokusOrder->info.namaMenu;
        int targetId = fokusOrder->info.idOrder;

        bool valid = validasiHidangan(LR, targetMenu);

        if (valid) {
            adrResep R = findResep(LR, targetMenu);
            int poin = R->info.poin;
            skor += poin;
            cout << "\n[BERHASIL] Pesanan ID " << targetId << " (" << targetMenu
                 << ") disajikan! Skor +" << poin << "." << endl;

            adrOrder targetHapus = fokusOrder;
            if (fokusOrder->next != nullptr) {
                fokusOrder = fokusOrder->next;
            } else if (fokusOrder->prev != nullptr) {
                fokusOrder = fokusOrder->prev;
            } else {
                fokusOrder = nullptr;
            }
            deleteOrder(LO, targetHapus);
        } else {
            cout << "\n[GAGAL] Bahan atau proses olah tidak sesuai resep! Pesanan belum selesai." << endl;
        }

        updateWaktuPesanan(LO, 15, skor, fokusOrder);
    }
}

void initResepBawaan(ListResep &LR) {
    adrResep r1 = createElmResep(1, "Classic_Burger", 50);
    insertLastBahan(r1, createElmBahan("Roti", "Siap"));
    insertLastBahan(r1, createElmBahan("Daging", "Goreng"));
    insertLastBahan(r1, createElmBahan("Selada", "Potong"));
    insertLastResep(LR, r1);

    adrResep r2 = createElmResep(2, "Fresh_Salad", 30);
    insertLastBahan(r2, createElmBahan("Selada", "Potong"));
    insertLastBahan(r2, createElmBahan("Tomat", "Potong"));
    insertLastResep(LR, r2);

    adrResep r3 = createElmResep(3, "Tomato_Soup", 40);
    insertLastBahan(r3, createElmBahan("Tomat", "Potong"));
    insertLastBahan(r3, createElmBahan("Tomat", "Rebus"));
    insertLastResep(LR, r3);
}

void menuKelolaResep(ListResep &LR, int &nextResepId) {
    int pil = -1;
    while (pil != 0) {
        cout << "\n--- KELOLA BUKU RESEP (MLL) ---" << endl;
        cout << "1. Lihat Semua Resep" << endl;
        cout << "2. Tambah Resep Baru" << endl;
        cout << "3. Hapus Resep" << endl;
        cout << "4. Update Resep / Bahan" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilihan: ";
        cin >> pil;

        if (pil == 1) {
            showAllResep(LR);
        } else if (pil == 2) {
            // ... kode tambah resep tetap sama ...
        } else if (pil == 3) {
            string nama;
            cout << "Nama Resep yang akan dihapus: ";
            cin >> nama;
            deleteResep(LR, nama);
        } else if (pil == 4) {
            string nama;
            cout << "Nama Resep yang akan diupdate: ";
            cin >> nama;
            updateResep(LR, nama);
        }
    }
}

void jalankanAplikasi() {
    ListResep LR;
    ListOrder LO;
    createListResep(LR);
    createListOrder(LO);
    initResepBawaan(LR);

    int skor = 0;
    int nextOrderId = 1;
    int nextResepId = 4;
    adrOrder fokusOrder = nullptr;

    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n=========================================" << endl;
        cout << "      OVERCOOKED CONSOLE SIMULATOR       " << endl;
        cout << "=========================================" << endl;
        cout << "Skor: " << skor << " | Pesanan Aktif: " << countOrder(LO) << endl;
        if (fokusOrder != nullptr) {
            cout << "Fokus Saat Ini: [ID: " << fokusOrder->info.idOrder
                 << " | " << fokusOrder->info.namaMenu
                 << " | Sisa Waktu: " << fokusOrder->info.sisaWaktu << "s]" << endl;
        } else {
            cout << "Fokus Saat Ini: (Kosong)" << endl;
        }
        cout << "-----------------------------------------" << endl;
        cout << "1. Tambah Pesanan Masuk" << endl;
        cout << "2. Lihat Semua Pesanan Aktif" << endl;
        cout << "3. Geser Fokus ke Pesanan Sebelumnya (Prev)" << endl;
        cout << "4. Geser Fokus ke Pesanan Berikutnya (Next)" << endl;
        cout << "5. Cek Resep Pesanan Fokus" << endl;
        cout << "6. Masak & Sajikan Pesanan Fokus" << endl;
        cout << "7. Kelola Buku Resep" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        if (pilihan == 1) {
            showAllResep(LR);
            string menu;
            int waktu;
            cout << "\nMasukkan Nama Menu Pesanan: ";
            cin >> menu;

            if (findResep(LR, menu) == nullptr) {
                cout << "Menu tidak tersedia di Buku Resep." << endl;
            } else {
                cout << "Batas Waktu Pesanan (detik, misal 60): ";
                cin >> waktu;
                adrOrder O = createElmOrder(nextOrderId++, menu, waktu);
                insertLastOrder(LO, O);
                if (fokusOrder == nullptr) {
                    fokusOrder = LO.first;
                }
                cout << "Pesanan berhasil masuk ke Order Bar." << endl;
            }
        } else if (pilihan == 2) {
            showAllOrder(LO, fokusOrder);
        } else if (pilihan == 3) {
            if (fokusOrder != nullptr && fokusOrder->prev != nullptr) {
                fokusOrder = fokusOrder->prev;
                cout << "Fokus digeser ke pesanan sebelumnya." << endl;
            } else {
                cout << "Sudah berada di pesanan paling depan atau list kosong." << endl;
            }
        } else if (pilihan == 4) {
            if (fokusOrder != nullptr && fokusOrder->next != nullptr) {
                fokusOrder = fokusOrder->next;
                cout << "Fokus digeser ke pesanan berikutnya." << endl;
            } else {
                cout << "Sudah berada di pesanan paling belakang atau list kosong." << endl;
            }
        } else if (pilihan == 5) {
            if (fokusOrder == nullptr) {
                cout << "Tidak ada pesanan yang sedang dipilih." << endl;
            } else {
                adrResep R = findResep(LR, fokusOrder->info.namaMenu);
                cout << "\n--- RESEP UNTUK PESANAN ID " << fokusOrder->info.idOrder << " ---" << endl;
                showResepDetail(R);
            }
        } else if (pilihan == 6) {
            sajikanPesanan(LO, LR, fokusOrder, skor);
        } else if (pilihan == 7) {
            menuKelolaResep(LR, nextResepId);
        } else if (pilihan == 0) {
            cout << "Terima kasih telah bermain! Skor Akhir: " << skor << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}
