#include "dokumen.h"
int main() {
    ListDokumen L1;
    ListKategori L2;

    createListDokumen(L1);
    createListKategori(L2);

    int pilihan = -1;

    while (pilihan != 0) {
        if (pilihan >= 1 && pilihan <= 9) {
            clearCLI();
        }

        cout << "\n================ MENU UTAMA ================" << endl;
        cout << "1. Input Dokumen" << endl;
        cout << "2. Input Kategori" << endl;
        cout << "3. Tentukan relasi dokumen-kategori" << endl;
        cout << "4. Hapus Dokumen" << endl;
        cout << "5. Hapus kategori" << endl;
        cout << "6. Tampil semua dokumen + kategori" << endl;
        cout << "7. Tampil dokumen berkategori tertentu" << endl;
        cout << "8. Tampil kategori milik dokumen tertentu" << endl;
        cout << "9. Dokumen dengan kategori terbanyak/tersedikit" << endl;
        cout << "0. Matikan program" << endl;
        cout << "============================================" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        if (pilihan != 0) {
            clearCLI();
        }
        if (pilihan == 1) {
            int n;
            cout << "\n--- Daftar Dokumen Saat Ini ---" << endl;
            showListDokumenOnly(L1);

            cout << "\n--- Input Dokumen ---" << endl;
            cout << "Jumlah dokumen yang ingin ditambahkan: ";
            cin >> n;

            for (int i = 1; i <= n; i++) {
                infotypeDokumen dataD;
				bool datasama = true;
				while (datasama) {
					datasama = false;
	                cout << "\nData dokumen ke-" << i << endl;
    	            cout << "ID Dokumen: ";
        	        getline(cin >> ws, dataD.idDokumen);
					if (findDokumen(L1, dataD.idDokumen) != nil) {
						datasama = true;
						cout << "[Gagal] ID dokumen sudah ada! Silahkan input ID lain." << endl;
					}
					if (!datasama) {
	            	    cout << "Judul: ";
	                	getline(cin >> ws, dataD.judul);
		                cout << "Penulis: ";
						getline(cin >> ws, dataD.penulis);
						cout << "Tahun: ";
						cin >> dataD.tahun;
					}
				}

                adrDokumen P = alokasiDokumen(dataD);
                insertLastDokumen(L1, P);
            }
        } else if (pilihan == 2) {
            int n;
            cout << "\n--- Daftar Kategori Saat Ini ---" << endl;
            showListKategoriOnly(L2);

            cout << "\n--- Input Kategori ---" << endl;
            cout << "Jumlah Kategori yang ingin ditambahkan: ";
            cin >> n;

            for (int i = 1; i <= n; i++) {
                infotypeKategori dataK;
				bool datasama = true;
				while (datasama) {
					datasama = false;
					cout << "\nData kategori ke-" << i << endl;
                	cout << "ID Kategori   : ";
              	  	getline(cin >> ws, dataK.idKategori);
					if (findKategori(L2, dataK.idKategori) != nil) {
						datasama = true;
						cout << "[Gagal] ID kategori sudah ada! Silahkan input ID lain." << endl;
					}
					if (!datasama) {
						cout << "Nama Kategori : ";
               			getline(cin >> ws, dataK.namaKategori);
					}

				}
                adrKategori P = alokasiKategori(dataK);
                insertFirstKategori(L2, P);
            }
        } else if (pilihan == 3) {
            string idDok, idKat;
            cout << "\n--- Daftar Dokumen ---" << endl;
            showAllData(L1);
            cout << "\n--- Daftar Kategori ---" << endl;
            showListKategoriOnly(L2);

            cout << "\n--- Tentukan Relasi Dokumen-Kategori ---" << endl;
            cout << "ID Dokumen  : ";
            getline(cin >> ws, idDok);
            cout << "ID Kategori : ";
            getline(cin >> ws, idKat);

            connectRelasi(L1, L2, idDok, idKat);
        } else if (pilihan == 4) {
            string idDok;
            cout << "\n--- Daftar Dokumen ---" << endl;
            showAllData(L1);

            cout << "\n--- Hapus Dokumen ---" << endl;
            cout << "Masukkan ID Dokumen yang akan dihapus: ";
            getline(cin >> ws, idDok);

            deleteDokumen(L1, idDok);
        } else if (pilihan == 5) {
            string idKat;
            cout << "\n--- Daftar Kategori ---" << endl;
            showListKategoriOnly(L2);

            cout << "\n--- Hapus Kategori ---" << endl;
            cout << "Masukkan ID Kategori yang akan dihapus: ";
            getline(cin >> ws, idKat);

            deleteKategori(L1, L2, idKat);
        } else if (pilihan == 6) {
            cout << "\n====== DAFTAR DOKUMEN & KATEGORI ======" << endl;
            showAllData(L1);
        } else if (pilihan == 7) {
			cout << "\n====== DAFTAR DOKUMEN & KATEGORI ======" << endl;
            showAllData(L1);
			string idKat;
            cout << "\n--- Cari Dokumen Berdasarkan Kategori ---" << endl;
            cout << "Masukkan ID Kategori: ";
            getline(cin >> ws, idKat);

            showDokumenByKategori(L1, L2, idKat);
        } else if (pilihan == 8) {
            string idDok;
            cout << "\n--- Cari Kategori Berdasarkan Dokumen ---" << endl;
            cout << "Masukkan ID Dokumen: ";
            getline(cin >> ws, idDok);

            showKategoriByDokumen(L1, idDok);
        } else if (pilihan == 9) {
            cout << "\n====== STATISTIK KATEGORI DOKUMEN ======" << endl;
            showMinMaxKategori(L1);
        } else if (pilihan == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid, silakan coba lagi." << endl;
        }
    }

    return 0;
}