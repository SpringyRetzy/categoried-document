#ifndef DOKUMEN_H_INCLUDED
#define DOKUMEN_H_INCLUDED
#include <iostream>
using namespace std;

#define first(Q) (Q).first
#define last(Q) (Q).last
#define info(P) (P)->info
#define next(P) (P)->next
#define prev(P) (P)->prev
#define to(P) (P)->toKategori
#define nil NULL

struct dokumen {
    string idDokumen, judul, penulis;
    int tahun;
};
struct kategori {
    string idKategori, namaKategori;
};

typedef struct elmDokumen *adrDokumen;
typedef struct elmKategori *adrKategori;
typedef struct elmRelasi *adrRelasi;
typedef dokumen infotypeDokumen;
typedef kategori infotypeKategori;

struct elmRelasi {
    adrKategori toKategori;
    adrRelasi next;
};
struct ListRelasi {
    adrRelasi first;
};
struct elmDokumen {
    infotypeDokumen info;
    adrDokumen next, prev;
    ListRelasi relasi;
};
struct elmKategori {
    infotypeKategori info;
    adrKategori next;
};
struct ListDokumen {
    adrDokumen first, last;
};
struct ListKategori {
    adrKategori first;
};

void createListDokumen(ListDokumen &L1);
void createListKategori(ListKategori &L2);

adrDokumen alokasiDokumen(infotypeDokumen x);
adrKategori alokasiKategori(infotypeKategori x);
adrRelasi alokasiRelasi(adrKategori x);

adrDokumen dealokasiDokumen(adrDokumen x);
adrKategori dealokasiKategori(adrKategori x);
adrRelasi dealokasiRelasi(adrRelasi x);

adrDokumen findDokumen(ListDokumen L1, string idDokumen);
adrKategori findKategori(ListKategori L2, string idKategori);
adrRelasi findRelasi(ListRelasi D, string idKategori);
int countRelasi(adrDokumen D);

void insertLastDokumen(ListDokumen &L1, adrDokumen P);
void insertFirstKategori(ListKategori &L2, adrKategori P);
void connectRelasi(ListDokumen &L1, ListKategori &L2, string idDokumen, string idKategori);

void deleteDokumen(ListDokumen &L1, string idDokumen);
void deleteKategori(ListDokumen &L1, ListKategori &L2, string idKategori);

void showListDokumenOnly(ListDokumen L1);
void showListKategoriOnly(ListKategori L2);
void showAllData(ListDokumen L1);
void showDokumenByKategori(ListDokumen L1, ListKategori L2, string idKategori);
void showKategoriByDokumen(ListDokumen L1, string idDokumen);
void showMinMaxKategori(ListDokumen L1);

void clearCLI();

#endif // DOKUMEN_H_INCLUDED