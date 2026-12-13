#include "docs.h"
int main() {
    listJadwal LJ;
    listPenumpang LP;

    createListJadwal(LJ);
    createListPenumpang(LP);

    int pilihan = -1;

    while (pilihan != 0) {
        cout << "\n================ MENU UTAMA ================" << endl;
        cout << "1. Input Dokumen" << endl;
        cout << "2. Input Kategori" << endl;
        cout << "3. Tentukan relasi dokumen-kategori" << endl;
        cout << "4. Hapus Dokumen" << endl;
        cout << "5. Hapus kategori" << endl;
        cout << "6. Tampil semua dokumen + kategori" << endl;
        cout << "7. Tampil dokumen berkategori tertentu
" << endl;
        cout << "8. Tampil kategori milik dokumen tertentu" << endl;
        cout << "9. Dokumen dengan kategori terbanyak/tersedikit
" << endl;
        cout << "0. Matikan program" << endl;
        cout << "============================================" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            int n;
            cout << "\n--- Input Dokumen ---" << endl;
            cout << "Jumlah dokumen yang ingin ditambahkan: ";
            cin >> n;

            for (int i = 1; i <= n; i++) {
                infotypeJadwal dataJ;
                cout << "\nData dokumen ke-" << i << endl;
                cout << "nama: ";
                getline(cin >> ws, nama);
                cout << "no id: ";
                getline(cin >> ws, no_id);

                adr_jadwalP P = createElemenJadwal(dataJ);
                insertLastJ(LJ, P);
            }
            cout << "\n====== DOKUMEN TERDAFTAR ======" << endl;
            showJadwal(LJ);

        } else if (pilihan == 2) {
            int n;
            cout << "\n--- Input Kategori ---" << endl;
            cout << "Jumlah Kategori yang ingin ditambahkan: ";
            cin >> n;

            for (int i = 1; i <= n; i++) {
                infotypePenumpang dataP;
                string dari, ke, tanggal;

                cout << "\nData ke-" << i << endl;
                cout << "Nama: ";
                getline(cin >> ws, nama);
                cout << "ID: ";
                getline(cin >> ws, id);

                booking(LP, dataP, LJ, dari, ke, tanggal);
            }
            cout << "\n====== KATEGORI TERDAFTAR ======" << endl;
            showPenumpang(LP);

        } else if (pilihan == 3) {
            string kodeCari;
            cout << "\n--- Tentukan relasi dokumen-kategori ---" << endl;
            cout << "Kode: ";
            getline(cin >> ws, kodeCari);
            showAllListPenumpang(LJ, LP, kodeCari);

        } else if (pilihan == 4) {
            string nikReschedule, asalRes, tujuanRes, tanggalBaru;
            cout << "\n--- Reschedule ---" << endl;
            cout << "NIK: ";
            getline(cin >> ws, nikReschedule);
            cout << "Asal: ";
            getline(cin >> ws, asalRes);
            cout << "Tujuan: ";
            getline(cin >> ws, tujuanRes);
            cout << "Tanggal Baru: ";
            getline(cin >> ws, tanggalBaru);

            reschedule(LP, LJ, nikReschedule, asalRes, tujuanRes, tanggalBaru);
            cout << "Proses reschedule selesai." << endl;

        } else if (pilihan == 5) {
            string kodeCari;
            cout << "\n--- Tentukan relasi dokumen-kategori ---" << endl;
            cout << "Kode: ";
            getline(cin >> ws, kodeCari);
            showAllListPenumpang(LJ, LP, kodeCari);

        } else if (pilihan == 6) {
            string kodeCari;
            cout << "\n--- Tentukan relasi dokumen-kategori ---" << endl;
            cout << "Kode: ";
            getline(cin >> ws, kodeCari);
            showAllListPenumpang(LJ, LP, kodeCari);

        } else if (pilihan == 7) {
            string kodeCari;
            cout << "\n--- Tentukan relasi dokumen-kategori ---" << endl;
            cout << "Kode: ";
            getline(cin >> ws, kodeCari);
            showAllListPenumpang(LJ, LP, kodeCari);

        } else if (pilihan == 8) {
            string kodeCari;
            cout << "\n--- Tentukan relasi dokumen-kategori ---" << endl;
            cout << "Kode: ";
            getline(cin >> ws, kodeCari);
            showAllListPenumpang(LJ, LP, kodeCari);

        } else if (pilihan == 9) {
            string kodeCari;
            cout << "\n--- Tentukan relasi dokumen-kategori ---" << endl;
            cout << "Kode: ";
            getline(cin >> ws, kodeCari);
            showAllListPenumpang(LJ, LP, kodeCari);

        } else if (pilihan == 0) {
            cout << "Program selesai." << endl;

        } else {
            cout << "Pilihan tidak valid, silakan coba lagi." << endl;
        }
    }

    return 0;
}