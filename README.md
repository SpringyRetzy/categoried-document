# Aplikasi Pengelolaan Data Dokumen

![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=flat-square&logo=c%2B%2B)
![Data Structure](https://img.shields.io/badge/Data%20Structure-Multi%20Linked%20List%20Model%201-2EA44F?style=flat-square)
![Institution](https://img.shields.io/badge/Telkom%20University-Surabaya-E31E24?style=flat-square)

## Deskripsi Proyek

Aplikasi berbasis konsol (_Command-Line Interface_) berbahasa C++ untuk mengelola arsip data dokumen, daftar kategori, serta relasi pengelompokan dokumen dengan hubungan _Many-to-Many_ (`N to M`). Satu dokumen dapat masuk ke dalam beberapa kategori sekaligus, dan satu kategori dapat menampung banyak dokumen. Proyek ini dikembangkan untuk memenuhi Tugas Besar Mata Kuliah **Struktur Data** (Program Studi S1 Teknologi Informasi, Telkom University Surabaya) dengan menerapkan konsep _Abstract Data Type_ (ADT) dan alokasi memori dinamis berbasis pointer tanpa menggunakan container pustaka standar (`vector` atau `list`).

---

## Fitur Program

1. **Tambah Data Dokumen** — Menyisipkan data dokumen baru di akhir _list_ (`Insert Last`) pada `L1` dengan validasi keunikan `idDokumen`.
2. **Tambah Data Kategori** — Menyisipkan data kategori baru di awal _list_ (`Insert First`) pada `L2` dengan validasi keunikan `idKategori`.
3. **Tentukan Relasi Dokumen–Kategori** — Menghubungkan dokumen dan kategori tertentu (`Insert Last` pada _list_ relasi dokumen) dengan validasi keberadaan ID dokumen maupun kategori serta pencegahan relasi ganda.
4. **Hapus Data Dokumen** — Menghapus data dokumen tertentu dari `L1` beserta seluruh elemen relasi yang melekat padanya secara berantai (_cascade delete_) agar tidak terjadi _memory leak_.
5. **Hapus Data Kategori** — Menghapus data kategori tertentu dari `L2` setelah membersihkan seluruh elemen relasi yang menunjuk ke kategori tersebut pada setiap dokumen di `L1` untuk mencegah _dangling pointer_.
6. **Tampilkan Seluruh Dokumen & Kategorinya** — Menelusuri seluruh dokumen pada `L1` beserta daftar kategori yang terhubung pada masing-masing dokumen.
7. **Cari Dokumen Berdasarkan Kategori Tertentu** — Menelusuri `L1` dan memeriksa _list_ relasi setiap dokumen untuk menampilkan seluruh dokumen yang memiliki kategori tertentu.
8. **Cari Kategori Berdasarkan Dokumen Tertentu** — Mencari dokumen tertentu pada `L1` dan menelusuri _list_ relasinya untuk menampilkan seluruh kategori yang dimiliki dokumen tersebut.
9. **Statistik Dokumen (Kategori Terbanyak & Tersedikit)** — Menghitung jumlah kategori pada setiap dokumen di `L1` (termasuk dokumen tanpa kategori dengan jumlah `0`) untuk menampilkan dokumen dengan jumlah kategori terbanyak (`max`) dan tersedikit (`min`).

---

## Struktur Data

Program mengimplementasikan **Multi Linked List N-to-M Model 1**, di mana entitas dokumen dan kategori disimpan pada dua _list_ utama yang terpisah, sementara setiap elemen dokumen memiliki _sub-list_ relasi sendiri untuk mencatat kategori yang terhubung dengannya tanpa duplikasi data:

| List                            | Jenis Linked List  | Metode Insert  | Pointer Akses         | Keterangan                                                                                                                      |
| :------------------------------ | :----------------- | :------------- | :-------------------- | :------------------------------------------------------------------------------------------------------------------------------ |
| **List Parent (`L1`)** Dokumen  | Doubly Linked List | `Insert Last`  | `first`, `last`       | Menyimpan informasi dokumen (`idDokumen`, `judul`, `penulis`, `tahun`), pointer `next`, `prev`, dan `firstRelasi`               |
| **List Child (`L2`)** Kategori  | Singly Linked List | `Insert First` | `first`               | Menyimpan informasi kategori (`idKategori`, `namaKategori`) dan pointer `next`                                                  |
| **List Relasi** (per Dokumen)   | Singly Linked List | `Insert Last`  | `firstRelasi` (node)  | Menyimpan pointer `toKategori` (menunjuk ke node pada `L2`) dan pointer `next` untuk menghubungkan relasi `N to M`              |

### Skema Keterhubungan Pointer

```text
[L1: ListDokumen] ──> [ Dokumen ] <=============> [ Dokumen ] ──> NIL
                           │                           │
                     (firstRelasi)               (firstRelasi)
                           ▼                           ▼
                      [ Relasi  ] ──> [ Relasi ]  [ Relasi  ] ──> NIL
                           │              │            │
                      (toKategori)   (toKategori) (toKategori)
                           ▼              ▼            ▼
[L2: ListKategori] ─> [ Kategori] ──> [Kategori] ───────────────> NIL
```

### Struktur Berkas

```text
categoried-document/
├── dokumen.h           # Deklarasi struct, pointer ADT, dan prototipe primitif/prosedur/fungsi
├── dokumen.cpp         # Implementasi operasi primitif (create, alokasi, dealokasi) dan fitur utama
├── main.cpp         # Inisialisasi list dan antarmuka menu konsol CLI
└── README.md        # Dokumentasi proyek
```

---

## Cara Menjalankan Program

### Prasyarat

- Kompiler C++ (`g++` / MinGW / TDM-GCC) yang mendukung standar C++11 atau lebih baru.

### Langkah Kompilasi & Eksekusi

1. **Kloning repository ini:**

   ```bash
   git clone [https://github.com/SpringyRetzy/categoried-document.git](https://github.com/SpringyRetzy/categoried-document.git)
   cd categoried-document
   ```

2. **Kompilasi seluruh berkas `.cpp`:**

   ```bash
   g++ main.cpp dokumen.cpp -o program
   ```

3. **Jalankan program hasil kompilasi:**
   - **Linux / macOS:**
     ```bash
     ./program
     ```
   - **Windows (PowerShell / CMD):**
     ```powershell
     .\program.exe
     ```

---

## Daftar Anggota Kelompok

| Nama Lengkap                        | NIM            | Kelas / Program Studi             |
| :---------------------------------- | :------------- | :-------------------------------- |
| **Danendra Krisna Bagus Mahardika** | `108092500036` | IT-08-01 / S1 Teknologi Informasi |
| **Mochammad Fahrel Priya Pratama**  | `108092500044` | IT-08-01 / S1 Teknologi Informasi |
| **Muhammad Abdul Aziz Hehanussa**   | `108092500021` | IT-08-01 / S1 Teknologi Informasi |
