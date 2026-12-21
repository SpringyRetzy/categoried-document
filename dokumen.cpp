#include "dokumen.h"

void clearCLI() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// buat list
void createListDokumen(ListDokumen &L1) {
    first(L1) = nil;
    last(L1) = nil;
}

void createListKategori(ListKategori &L2) {
    first(L2) = nil;
}

// alokasi dan dealokasi dokumen, kategori, relasi
adrDokumen alokasiDokumen(infotypeDokumen x) {
    adrDokumen P = new elmDokumen;
    info(P) = x;
    next(P) = nil;
    prev(P) = nil;
    first(P->relasi) = nil;
    return P;
}

adrKategori alokasiKategori(infotypeKategori x) {
    adrKategori P = new elmKategori;
    info(P) = x;
    next(P) = nil;
    return P;
}

adrRelasi alokasiRelasi(adrKategori x) {
    adrRelasi P = new elmRelasi;
    to(P) = x;
    next(P) = nil;
    return P;
}

adrDokumen dealokasiDokumen(adrDokumen x) {
    delete x;
    return nil;
}

adrKategori dealokasiKategori(adrKategori x) {
    delete x;
    return nil;
}

adrRelasi dealokasiRelasi(adrRelasi x) {
    delete x;
    return nil;
}

// searching
adrDokumen findDokumen(ListDokumen L1, string idDokumen) {
    adrDokumen P = first(L1);
    while (P != nil && info(P).idDokumen != idDokumen) {
        P = next(P);
    }
    return P;
}

adrKategori findKategori(ListKategori L2, string idKategori) {
    adrKategori P = first(L2);
    while (P != nil && info(P).idKategori != idKategori) {
        P = next(P);
    }
    return P;
}

adrRelasi findRelasi(adrDokumen D, string idKategori) {
    if (D == nil) return nil;
    adrRelasi R = first(D->relasi);
    while (R != nil && info(to(R)).idKategori != idKategori) {
        R = next(R);
    }
    return R;
}

// hitung relasi
int countRelasi(adrDokumen D) {
    int n = 0;
    adrRelasi R = first(D->relasi);
    while (R != nil) {
        n++;
        R = next(R);
    }
    return n;
}

// a. Insert Last Dokumen (Doubly Linked List)
void insertLastDokumen(ListDokumen &L1, adrDokumen P) {
    if (P == nil) return;
    if (findDokumen(L1, info(P).idDokumen) != nil) {
        cout << "Gagal: ID Dokumen '" << info(P).idDokumen << "' sudah terdaftar!" << endl;
        dealokasiDokumen(P);
        return;
    }
    if (first(L1) == nil) {
        first(L1) = P;
        last(L1) = P;
    } else {
        next(last(L1)) = P;
        prev(P) = last(L1);
        last(L1) = P;
    }
    cout << "Dokumen '" << info(P).judul << "' berhasil ditambahkan." << endl;
}

// b. Insert First Kategori (Singly Linked List)
void insertFirstKategori(ListKategori &L2, adrKategori P) {
    if (P == nil) return;
    if (findKategori(L2, info(P).idKategori) != nil) {
        cout << "Gagal: ID Kategori '" << info(P).idKategori << "' sudah terdaftar!" << endl;
        dealokasiKategori(P);
        return;
    }
    if (first(L2) == nil) {
        first(L2) = P;
    } else {
        next(P) = first(L2);
        first(L2) = P;
    }
    cout << "Kategori '" << info(P).namaKategori << "' berhasil ditambahkan." << endl;
}

// c. Tentukan Relasi Dokumen - Kategori (Insert Last pada List Relasi)
void connectRelasi(ListDokumen &L1, ListKategori &L2, string idDokumen, string idKategori) {
    adrDokumen D = findDokumen(L1, idDokumen);
    adrKategori K = findKategori(L2, idKategori);

    if (D == nil) {
        cout << "Gagal: Dokumen dengan ID '" << idDokumen << "' tidak ditemukan." << endl;
        return;
    }
    if (K == nil) {
        cout << "Gagal: Kategori dengan ID '" << idKategori << "' tidak ditemukan." << endl;
        return;
    }
    if (findRelasi(D, idKategori) != nil) {
        cout << "Gagal: Dokumen '" << info(D).judul << "' sudah memiliki kategori '" << info(K).namaKategori << "'." << endl;
        return;
    }

    adrRelasi R = alokasiRelasi(K);
    if (first(D->relasi) == nil) {
        first(D->relasi) = R;
    } else {
        adrRelasi Q = first(D->relasi);
        while (next(Q) != nil) {
            Q = next(Q);
        }
        next(Q) = R;
    }
    cout << "Relasi berhasil dibuat: [" << info(D).judul << "] <-> [" << info(K).namaKategori << "]" << endl;
}

// d. Hapus Dokumen beserta seluruh elemen relasinya
void deleteDokumen(ListDokumen &L1, string idDokumen) {
    adrDokumen D = findDokumen(L1, idDokumen);
    if (D == nil) {
        cout << "Dokumen dengan ID '" << idDokumen << "' tidak ditemukan." << endl;
        return;
    }

    // Hapus seluruh list relasi milik dokumen D terlebih dahulu
    adrRelasi R = first(D->relasi);
    while (R != nil) {
        adrRelasi hapusR = R;
        R = next(R);
        dealokasiRelasi(hapusR);
    }
    first(D->relasi) = nil;

    // Lepas node D dari Doubly Linked List L1
    if (D == first(L1) && D == last(L1)) {
        first(L1) = nil;
        last(L1) = nil;
    } else if (D == first(L1)) {
        first(L1) = next(D);
        prev(first(L1)) = nil;
    } else if (D == last(L1)) {
        last(L1) = prev(D);
        next(last(L1)) = nil;
    } else {
        next(prev(D)) = next(D);
        prev(next(D)) = prev(D);
    }

    cout << "Dokumen '" << info(D).judul << "' beserta seluruh relasinya berhasil dihapus." << endl;
    dealokasiDokumen(D);
}

// e. Hapus Kategori beserta seluruh relasi yang menunjuk ke kategori tersebut
void deleteKategori(ListDokumen &L1, ListKategori &L2, string idKategori) {
    adrKategori K = findKategori(L2, idKategori);
    if (K == nil) {
        cout << "Kategori dengan ID '" << idKategori << "' tidak ditemukan." << endl;
        return;
    }

    // Bersihkan elemen relasi yang menunjuk ke K pada setiap dokumen di L1
    adrDokumen D = first(L1);
    while (D != nil) {
        adrRelasi R = first(D->relasi);
        adrRelasi prec = nil;
        while (R != nil) {
            if (to(R) == K) {
                adrRelasi hapusR = R;
                if (prec == nil) {
                    first(D->relasi) = next(R);
                    R = first(D->relasi);
                } else {
                    next(prec) = next(R);
                    R = next(prec);
                }
                dealokasiRelasi(hapusR);
            } else {
                prec = R;
                R = next(R);
            }
        }
        D = next(D);
    }

    // Lepas node K dari Singly Linked List L2
    if (K == first(L2)) {
        first(L2) = next(K);
    } else {
        adrKategori precK = first(L2);
        while (precK != nil && next(precK) != K) {
            precK = next(precK);
        }
        if (precK != nil) {
            next(precK) = next(K);
        }
    }

    cout << "Kategori '" << info(K).namaKategori << "' beserta seluruh relasi terkait berhasil dihapus." << endl;
    dealokasiKategori(K);
}

// P R O C E D U R E    S H O W
// Tampilkan semua list dokumen saja
void showListDokumenOnly(ListDokumen L1) {
    if (first(L1) == nil) {
        cout << "Belum ada data dokumen." << endl;
        return;
    }
    adrDokumen D = first(L1);
    int no = 1;
    while (D != nil) {
        cout << no++ << ". [" << info(D).idDokumen << "] " << info(D).judul
             << " | Penulis: " << info(D).penulis << " (" << info(D).tahun << ")" << endl;
        D = next(D);
    }
}

// Tampilkan semua list kategori saja
void showListKategoriOnly(ListKategori L2) {
    if (first(L2) == nil) {
        cout << "Belum ada data kategori." << endl;
        return;
    }
    adrKategori K = first(L2);
    int no = 1;
    while (K != nil) {
        cout << no++ << ". [" << info(K).idKategori << "] " << info(K).namaKategori << endl;
        K = next(K);
    }
}

// f. Tampilkan semua dokumen beserta kategorinya
void showAllData(ListDokumen L1) {
    if (first(L1) == nil) {
        cout << "Belum ada data dokumen." << endl;
        return;
    }
    adrDokumen D = first(L1);
    int no = 1;
    while (D != nil) {
        cout << no++ << ". [" << info(D).idDokumen << "] " << info(D).judul
             << " | Penulis: " << info(D).penulis << " (" << info(D).tahun << ")" << endl;
        cout << "   Kategori: ";
        adrRelasi R = first(D->relasi);
        if (R == nil) {
            cout << "(Belum ada kategori)";
        } else {
            while (R != nil) {
                cout << info(to(R)).namaKategori << " [" << info(to(R)).idKategori << "]";
                if (next(R) != nil) cout << ", ";
                R = next(R);
            }
        }
        cout << endl;
        D = next(D);
    }
}

// g. Tampilkan dokumen berkategori tertentu
void showDokumenByKategori(ListDokumen L1, ListKategori L2, string idKategori) {
    adrKategori K = findKategori(L2, idKategori);
    if (K == nil) {
        cout << "Kategori dengan ID '" << idKategori << "' tidak ditemukan." << endl;
        return;
    }

    cout << "Daftar Dokumen dengan Kategori '" << info(K).namaKategori << "':" << endl;
    adrDokumen D = first(L1);
    int count = 0;
    while (D != nil) {
        if (findRelasi(D, idKategori) != nil) {
            count++;
            cout << count << ". [" << info(D).idDokumen << "] " << info(D).judul
                 << " - " << info(D).penulis << " (" << info(D).tahun << ")" << endl;
        }
        D = next(D);
    }
    if (count == 0) {
        cout << "(Tidak ada dokumen yang terhubung dengan kategori ini)" << endl;
    }
}

// h. Tampilkan kategori milik dokumen tertentu
void showKategoriByDokumen(ListDokumen L1, string idDokumen) {
    adrDokumen D = findDokumen(L1, idDokumen);
    if (D == nil) {
        cout << "Dokumen dengan ID '" << idDokumen << "' tidak ditemukan." << endl;
        return;
    }

    cout << "Daftar Kategori pada Dokumen '" << info(D).judul << "':" << endl;
    adrRelasi R = first(D->relasi);
    if (R == nil) {
        cout << "(Dokumen ini belum memiliki kategori)" << endl;
        return;
    }
    int no = 1;
    while (R != nil) {
        cout << no++ << ". [" << info(to(R)).idKategori << "] " << info(to(R)).namaKategori << endl;
        R = next(R);
    }
}

// i. Dokumen dengan kategori terbanyak dan tersedikit
void showMinMaxKategori(ListDokumen L1) {
    if (first(L1) == nil) {
        cout << "Belum ada data dokumen." << endl;
        return;
    }

    adrDokumen D = first(L1);
    int maxKat = countRelasi(D);
    int minKat = maxKat;

    while (D != nil) {
        int c = countRelasi(D);
        if (c > maxKat) maxKat = c;
        if (c < minKat) minKat = c;
        D = next(D);
    }

    cout << "--- Dokumen dengan Kategori Terbanyak (" << maxKat << " kategori) ---" << endl;
    D = first(L1);
    while (D != nil) {
        if (countRelasi(D) == maxKat) {
            cout << "- [" << info(D).idDokumen << "] " << info(D).judul
                 << " (" << info(D).penulis << ", " << info(D).tahun << ")" << endl;
        }
        D = next(D);
    }

    cout << "\n--- Dokumen dengan Kategori Tersedikit (" << minKat << " kategori) ---" << endl;
    D = first(L1);
    while (D != nil) {
        if (countRelasi(D) == minKat) {
            cout << "- [" << info(D).idDokumen << "] " << info(D).judul
                 << " (" << info(D).penulis << ", " << info(D).tahun << ")" << endl;
        }
        D = next(D);
    }
}