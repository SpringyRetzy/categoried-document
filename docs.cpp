#include "docs.h"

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