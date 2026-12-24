#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED
#include <iostream>
#include <string>

using namespace std;

struct InfoPeserta {
    string id;
    string nama;
    string instansi;
};

struct InfoSesi {
    string kode;
    string judul;
    string pembicara;
    string ruang;
    string jamMulai;   // Format "HH.MM", contoh: "08.30"
    string jamSelesai; // Format "HH.MM", contoh: "10.45"
    int kuota;
    int terisi;
};

typedef struct ElmParent *adrParent;
typedef struct ElmChild *adrChild;
typedef struct ElmRelasi *adrRelasi;

struct ElmChild {
    InfoSesi info;
    adrChild next;
};

struct ListChild {
    adrChild first;
};

struct ElmRelasi {
    adrChild child;
    adrRelasi next;
};

struct ElmParent {
    InfoPeserta info;
    adrParent next;
    adrParent prev;
    adrRelasi firstRelasi;
};

struct ListParent {
    adrParent first;
    adrParent last;
};

typedef struct NodeBST *adrBST;

struct NodeBST {
    InfoPeserta info;
    adrBST left;
    adrBST right;
};

void createListParent(ListParent &LP);
void createListChild(ListChild &LC);
adrParent alokasiParent(InfoPeserta data);
adrChild alokasiChild(InfoSesi data);
adrRelasi alokasiRelasi(adrChild C);

void insertLastParent(ListParent &LP, adrParent P);
void insertFirstChild(ListChild &LC, adrChild C);
void insertLastRelasi(adrParent P, adrRelasi R);

adrParent findParent(ListParent LP, string idPeserta);
adrChild findChild(ListChild LC, string kodeSesi);
bool isBerelasi(adrParent P, string kodeSesi);

void deleteRelasiTertentu(adrParent P, string kodeSesi);
void deleteParent(ListParent &LP, string idPeserta);
void deleteChild(ListParent &LP, ListChild &LC, string kodeSesi);

void showAllParentWithChild(ListParent LP);
void showAllChildWithParent(ListParent LP, ListChild LC);

int countChildOfParent(adrParent P);
int countParentOfChild(ListParent LP, string kodeSesi);

void createBST(adrBST &root);
adrBST alokasiBST(InfoPeserta data);
void insertBST(adrBST &root, adrBST nodeBaru);
adrBST searchBST(adrBST root, string idPeserta);
adrBST findMinNodeBST(adrBST root);
void deleteBST(adrBST &root, string idPeserta);
void inOrderBST(adrBST root);
void preOrderBST(adrBST root);
void postOrderBST(adrBST root);
string getMinKeyBST(adrBST root);
string getMaxKeyBST(adrBST root);
int getHeightBST(adrBST root);
int countNodesBST(adrBST root);

// Validasi jam ("HH.MM") & perhitungan durasi
bool isValidFormatJam(string jamFormat);
int jamKeMenit(string jamFormat);
void hitungDurasiJamMenit(string jamMulai, string jamSelesai, int &jamDurasi, int &menitDurasi);
string formatDurasiSesi(string jamMulai, string jamSelesai);

// Pencarian terpisah (Peserta vs Sesi)
void searchPesertaById(adrBST root, ListParent LP, string idPeserta);
void searchSesiByKode(ListParent LP, ListChild LC, string kodeSesi);

bool cekJadwalBentrok(adrParent P, InfoSesi sesiBaru);
void daftarPesertaKeSesi(ListParent &LP, ListChild &LC, string idPeserta, string kodeSesi);
void checkInPesertaViaBST(adrBST root, ListParent LP, string idPeserta);
void tampilkanStatistikSesi(ListChild LC, int kuotaMinimal);

#endif // TUBES_H_INCLUDED