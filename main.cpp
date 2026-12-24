#include <iostream>
#include "tubes.h"
using namespace std;

int main() {
    ListParent LP;
    ListChild LC;
    adrBST rootBST;

    createListParent(LP);
    createListChild(LC);
    createBST(rootBST);

    int pilihan = -1;

    while (pilihan != 0) {
        cout << "\n======================================================\n";
        cout << "   SISTEM PENDAFTARAN SESI SEMINAR (MLL-01 & BST)     \n";
        cout << "======================================================\n";
        cout << endl;
        cout << "--- MANAJEMEN DATA MASTER (MLL & BST) ---\n";
        cout << "1.  Tambah Peserta Baru (Insert Last Parent + BST)\n";
        cout << "2.  Tambah Sesi Seminar Baru (Insert First Child)\n";
        cout << "3.  Daftarkan Peserta ke Sesi (Cek Kuota & Bentrok)\n";
        cout << "4.  Hapus Peserta Beserta Relasinya\n";
        cout << "5.  Hapus Sesi Beserta Relasinya\n";
        cout << "6.  Batalkan Pendaftaran Sesi Tertentu (Hapus Relasi)\n";
        cout << endl;
        cout << "--- PENCARIAN, TAMPILAN & HITUNG MLL ---\n";
        cout << "7.  Tampilkan Semua Peserta & Sesinya\n";
        cout << "8.  Tampilkan Semua Sesi & Pesertanya\n";
        cout << "9.  Cek Status Relasi Peserta & Sesi\n";
        cout << "10. Hitung Jumlah Sesi Peserta / Jumlah Peserta Sesi\n";
        cout << "15. Cari Peserta berdasarkan ID (MLL & BST)\n";
        cout << "16. Cari Sesi Seminar berdasarkan Kode\n";
        cout << endl;
        cout << "--- FITUR KHUSUS & OPERASI BST ---\n";
        cout << "11. Check-In Cepat Peserta via BST\n";
        cout << "12. Sesi Terpopuler & Sesi Belum Memenuhi Kuota Minimal\n";
        cout << "13. Traversal BST (In-Order, Pre-Order, Post-Order)\n";
        cout << "14. Info Statistik BST (Min, Max, Tinggi, Jumlah Node)\n";
        cout << "0.  Keluar\n";
        cout << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            bool lanjutInput = true;
            while (lanjutInput) {
                InfoPeserta p;
                cout << "Masukkan ID/NIM Peserta : ";
                cin >> p.id;
                cin.ignore();
                cout << "Masukkan Nama Peserta   : ";
                getline(cin, p.nama);
                cout << "Masukkan Instansi       : ";
                getline(cin, p.instansi);

                if (findParent(LP, p.id) != nullptr) {
                    cout << "Gagal: ID Peserta sudah terdaftar.\n";
                } else {
                    insertLastParent(LP, alokasiParent(p));
                    insertBST(rootBST, alokasiBST(p));
                    cout << "Peserta berhasil ditambahkan ke MLL dan BST.\n";
                }

                string jawab;
                cout << "Apakah masih ingin menginput? (ya/tidak): ";
                cin >> jawab;
                cout<<endl;
                if (jawab == "ya" || jawab == "YA" || jawab == "Ya" || jawab == "y" || jawab == "Y") {
                    lanjutInput = true;
                } else {
                    lanjutInput = false;
                }
            }
        } else if (pilihan == 2) {
            bool lanjutInput = true;
            while (lanjutInput) {
                InfoSesi s;
                cout << "Masukkan Kode Sesi           : ";
                cin >> s.kode;
                cin.ignore();
                cout << "Masukkan Judul Sesi          : ";
                getline(cin, s.judul);
                cout << "Masukkan Pembicara           : ";
                getline(cin, s.pembicara);
                cout << "Masukkan Ruang               : ";
                getline(cin, s.ruang);
                cout << "Jam Mulai (format 00.00)     : ";
                cin >> s.jamMulai;
                cout << "Jam Selesai (format 00.00)   : ";
                cin >> s.jamSelesai;
                cout << "Kuota Maksimal               : ";
                cin >> s.kuota;

                if (!isValidFormatJam(s.jamMulai) || !isValidFormatJam(s.jamSelesai)) {
                    cout << "Gagal: Format jam harus 00.00 (contoh: 08.30).\n";
                } else if (findChild(LC, s.kode) != nullptr) {
                    cout << "Gagal: Kode Sesi sudah ada.\n";
                } else {
                    insertFirstChild(LC, alokasiChild(s));
                    cout << "Sesi berhasil ditambahkan. Durasi: "
                         << formatDurasiSesi(s.jamMulai, s.jamSelesai) << "\n";
                }

                string jawab;
                cout << "Apakah masih ingin menginput? (ya/tidak): ";
                cin >> jawab;
                cout<<endl;
                if (jawab == "ya" || jawab == "YA" || jawab == "Ya" || jawab == "y" || jawab == "Y") {
                    lanjutInput = true;
                } else {
                    lanjutInput = false;
                }
            }
        } else if (pilihan == 3) {
            bool lanjutInput = true;
            while (lanjutInput) {
                string idP, kodeS;
                cout << "Masukkan ID Peserta : ";
                cin >> idP;
                cout << "Masukkan Kode Sesi  : ";
                cin >> kodeS;
                daftarPesertaKeSesi(LP, LC, idP, kodeS);

                string jawab;
                cout << "Apakah masih ingin menginput? (ya/tidak): ";
                cin >> jawab;
                cout<<endl;
                if (jawab == "ya" || jawab == "YA" || jawab == "Ya" || jawab == "y" || jawab == "Y") {
                    lanjutInput = true;
                } else {
                    lanjutInput = false;
                }
            }
        } else if (pilihan == 4) {
            string idP;
            cout << "Masukkan ID Peserta yang akan dihapus: ";
            cin >> idP;
            deleteParent(LP, idP);
            deleteBST(rootBST, idP);
        } else if (pilihan == 5) {
            string kodeS;
            cout << "Masukkan Kode Sesi yang akan dihapus: ";
            cin >> kodeS;
            deleteChild(LP, LC, kodeS);
        } else if (pilihan == 6) {
            string idP, kodeS;
            cout << "Masukkan ID Peserta : ";
            cin >> idP;
            cout << "Masukkan Kode Sesi  : ";
            cin >> kodeS;
            adrParent P = findParent(LP, idP);
            if (P != nullptr && isBerelasi(P, kodeS)) {
                deleteRelasiTertentu(P, kodeS);
                cout << "Relasi berhasil dihapus.\n";
            } else {
                cout << "Data peserta atau relasi tidak ditemukan.\n";
            }
        } else if (pilihan == 7) {
            showAllParentWithChild(LP);
        } else if (pilihan == 8) {
            showAllChildWithParent(LP, LC);
        } else if (pilihan == 9) {
            string idP, kodeS;
            cout << "Masukkan ID Peserta : ";
            cin >> idP;
            cout << "Masukkan Kode Sesi  : ";
            cin >> kodeS;
            adrParent P = findParent(LP, idP);
            if (P != nullptr && isBerelasi(P, kodeS)) {
                cout << "Status: Peserta TERDAFTAR pada sesi tersebut.\n";
            } else {
                cout << "Status: Peserta TIDAK terdaftar pada sesi tersebut.\n";
            }
        } else if (pilihan == 10) {
            string idP, kodeS;
            cout << "Masukkan ID Peserta : ";
            cin >> idP;
            adrParent P = findParent(LP, idP);
            if (P != nullptr) {
                cout << "Jumlah sesi yang diikuti " << P->info.nama << ": " << countChildOfParent(P) << "\n";
            } else {
                cout << "Peserta tidak ditemukan.\n";
            }

            cout << "Masukkan Kode Sesi  : ";
            cin >> kodeS;
            if (findChild(LC, kodeS) != nullptr) {
                cout << "Jumlah peserta pada sesi " << kodeS << ": " << countParentOfChild(LP, kodeS) << "\n";
            } else {
                cout << "Sesi tidak ditemukan.\n";
            }
        } else if (pilihan == 11) {
            string idP;
            cout << "Masukkan ID Peserta untuk Check-In: ";
            cin >> idP;
            checkInPesertaViaBST(rootBST, LP, idP);
        } else if (pilihan == 12) {
            int minKuota;
            cout << "Masukkan batas kuota minimal: ";
            cin >> minKuota;
            tampilkanStatistikSesi(LC, minKuota);
        } else if (pilihan == 13) {
            cout << "\n--- IN-ORDER TRAVERSAL ---\n";
            inOrderBST(rootBST);
            cout << "\n--- PRE-ORDER TRAVERSAL ---\n";
            preOrderBST(rootBST);
            cout << "\n--- POST-ORDER TRAVERSAL ---\n";
            postOrderBST(rootBST);
        } else if (pilihan == 14) {
            cout << "Key Minimum (ID Terkecil) : " << getMinKeyBST(rootBST) << "\n";
            cout << "Key Maksimum (ID Terbesar): " << getMaxKeyBST(rootBST) << "\n";
            cout << "Tinggi Pohon BST          : " << getHeightBST(rootBST) << "\n";
            cout << "Jumlah Node BST           : " << countNodesBST(rootBST) << "\n";
        } else if (pilihan == 15) {
            string idP;
            cout << "Masukkan ID Peserta yang dicari: ";
            cin >> idP;
            searchPesertaById(rootBST, LP, idP);
        } else if (pilihan == 16) {
            string kodeS;
            cout << "Masukkan Kode Sesi yang dicari: ";
            cin >> kodeS;
            searchSesiByKode(LP, LC, kodeS);
        } else if (pilihan == 0) {
            cout << "Program selesai.\n";
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }

    return 0;
}