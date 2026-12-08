#include "tubes.h"

void createListParent(ListParent &LP) {
    LP.first = nullptr;
    LP.last = nullptr;
}

void createListChild(ListChild &LC) {
    LC.first = nullptr;
}

adrParent alokasiParent(InfoPeserta data) {
    adrParent P = new ElmParent;
    P->info = data;
    P->next = nullptr;
    P->prev = nullptr;
    P->firstRelasi = nullptr;
    return P;
}

adrChild alokasiChild(InfoSesi data) {
    adrChild C = new ElmChild;
    data.terisi = 0;
    C->info = data;
    C->next = nullptr;
    return C;
}

adrRelasi alokasiRelasi(adrChild C) {
    adrRelasi R = new ElmRelasi;
    R->child = C;
    R->next = nullptr;
    return R;
}

void insertLastParent(ListParent &LP, adrParent P) {
    if (LP.first == nullptr) {
        LP.first = P;
        LP.last = P;
    } else {
        P->prev = LP.last;
        LP.last->next = P;
        LP.last = P;
    }
}

void insertFirstChild(ListChild &LC, adrChild C) {
    if (LC.first == nullptr) {
        LC.first = C;
    } else {
        C->next = LC.first;
        LC.first = C;
    }
}

void insertLastRelasi(adrParent P, adrRelasi R) {
    if (P->firstRelasi == nullptr) {
        P->firstRelasi = R;
    } else {
        adrRelasi Q = P->firstRelasi;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = R;
    }
}

adrParent findParent(ListParent LP, string idPeserta) {
    adrParent P = LP.first;
    adrParent hasil = nullptr;
    bool found = false;

    while (P != nullptr && !found) {
        if (P->info.id == idPeserta) {
            hasil = P;
            found = true;
        } else {
            P = P->next;
        }
    }
    return hasil;
}

adrChild findChild(ListChild LC, string kodeSesi) {
    adrChild C = LC.first;
    adrChild hasil = nullptr;
    bool found = false;

    while (C != nullptr && !found) {
        if (C->info.kode == kodeSesi) {
            hasil = C;
            found = true;
        } else {
            C = C->next;
        }
    }
    return hasil;
}

bool isBerelasi(adrParent P, string kodeSesi) {
    bool found = false;
    if (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        while (R != nullptr && !found) {
            if (R->child->info.kode == kodeSesi) {
                found = true;
            } else {
                R = R->next;
            }
        }
    }
    return found;
}

void deleteRelasiTertentu(adrParent P, string kodeSesi) {
    if (P != nullptr && P->firstRelasi != nullptr) {
        adrRelasi R = P->firstRelasi;
        adrRelasi prevR = nullptr;
        bool found = false;

        while (R != nullptr && !found) {
            if (R->child->info.kode == kodeSesi) {
                found = true;
            } else {
                prevR = R;
                R = R->next;
            }
        }

        if (found) {
            if (R->child->info.terisi > 0) {
                R->child->info.terisi--;
            }
            if (prevR == nullptr) {
                P->firstRelasi = R->next;
            } else {
                prevR->next = R->next;
            }
            delete R;
        }
    }
}

void deleteParent(ListParent &LP, string idPeserta) {
    adrParent P = findParent(LP, idPeserta);
    if (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            adrRelasi temp = R;
            if (temp->child->info.terisi > 0) {
                temp->child->info.terisi--;
            }
            R = R->next;
            delete temp;
        }
        P->firstRelasi = nullptr;
        if (P == LP.first && P == LP.last) {
            LP.first = nullptr;
            LP.last = nullptr;
        } else if (P == LP.first) {
            LP.first = P->next;
            LP.first->prev = nullptr;
        } else if (P == LP.last) {
            LP.last = P->prev;
            LP.last->next = nullptr;
        } else {
            P->prev->next = P->next;
            P->next->prev = P->prev;
        }
        delete P;
        cout << "Peserta beserta seluruh relasinya berhasil dihapus.\n";
    } else {
        cout << "Peserta tidak ditemukan.\n";
    }
}

void deleteChild(ListParent &LP, ListChild &LC, string kodeSesi) {
    adrChild C = findChild(LC, kodeSesi);
    if (C != nullptr) {
        adrParent P = LP.first;
        while (P != nullptr) {
            deleteRelasiTertentu(P, kodeSesi);
            P = P->next;
        }
        adrChild curr = LC.first;
        adrChild prev = nullptr;
        bool found = false;

        while (curr != nullptr && !found) {
            if (curr == C) {
                found = true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        if (found) {
            if (prev == nullptr) {
                LC.first = curr->next;
            } else {
                prev->next = curr->next;
            }
            delete curr;
            cout << "Sesi beserta seluruh relasinya berhasil dihapus.\n";
        }
    } else {
        cout << "Sesi tidak ditemukan.\n";
    }
}

void showAllParentWithChild(ListParent LP) {
    adrParent P = LP.first;
    if (P == nullptr) {
        cout << "Data peserta masih kosong.\n";
    } else {
        while (P != nullptr) {
            cout << "ID: " << P->info.id << " | Nama: " << P->info.nama
                 << " (" << P->info.instansi << ")\n";
            adrRelasi R = P->firstRelasi;
            if (R == nullptr) {
                cout << "   -> Belum mendaftar sesi apapun.\n";
            } else {
                while (R != nullptr) {
                    cout << "   -> [" << R->child->info.kode << "] "
                         << R->child->info.judul << " ("
                         << R->child->info.jamMulai << ":00 - "
                         << R->child->info.jamSelesai << ":00)\n";
                    R = R->next;
                }
            }
            P = P->next;
        }
    }
}

void showAllChildWithParent(ListParent LP, ListChild LC) {
    adrChild C = LC.first;
    if (C == nullptr) {
        cout << "Data sesi seminar masih kosong.\n";
    } else {
        while (C != nullptr) {
            cout << "Kode: " << C->info.kode << " | Judul: " << C->info.judul
                 << " | Pembicara: " << C->info.pembicara
                 << " | Ruang: " << C->info.ruang
                 << " | Jam: " << C->info.jamMulai << ":00-" << C->info.jamSelesai << ":00"
                 << " | Kuota: " << C->info.terisi << "/" << C->info.kuota << "\n";

            adrParent P = LP.first;
            bool adaPeserta = false;
            while (P != nullptr) {
                if (isBerelasi(P, C->info.kode)) {
                    cout << "   -> " << P->info.id << " - " << P->info.nama << "\n";
                    adaPeserta = true;
                }
                P = P->next;
            }
            if (!adaPeserta) {
                cout << "   -> Belum ada peserta yang mendaftar.\n";
            }
            C = C->next;
        }
    }
}

int countChildOfParent(adrParent P) {
    int count = 0;
    if (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            count++;
            R = R->next;
        }
    }
    return count;
}

int countParentOfChild(ListParent LP, string kodeSesi) {
    int count = 0;
    adrParent P = LP.first;
    while (P != nullptr) {
        if (isBerelasi(P, kodeSesi)) {
            count++;
        }
        P = P->next;
    }
    return count;
}

void createBST(adrBST &root) {
    root = nullptr;
}

adrBST alokasiBST(InfoPeserta data) {
    adrBST node = new NodeBST;
    node->info = data;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

void insertBST(adrBST &root, adrBST nodeBaru) {
    if (root == nullptr) {
        root = nodeBaru;
    } else if (nodeBaru->info.id < root->info.id) {
        insertBST(root->left, nodeBaru);
    } else if (nodeBaru->info.id > root->info.id) {
        insertBST(root->right, nodeBaru);
    }
}

adrBST searchBST(adrBST root, string idPeserta) {
    if (root == nullptr || root->info.id == idPeserta) {
        return root;
    } else if (idPeserta < root->info.id) {
        return searchBST(root->left, idPeserta);
    } else {
        return searchBST(root->right, idPeserta);
    }
}

adrBST findMinNodeBST(adrBST root) {
    adrBST curr = root;
    while (curr != nullptr && curr->left != nullptr) {
        curr = curr->left;
    }
    return curr;
}

void deleteBST(adrBST &root, string idPeserta) {
    if (root != nullptr) {
        if (idPeserta < root->info.id) {
            deleteBST(root->left, idPeserta);
        } else if (idPeserta > root->info.id) {
            deleteBST(root->right, idPeserta);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                root = nullptr;
            }
            else if (root->left == nullptr) {
                adrBST temp = root;
                root = root->right;
                delete temp;
            }
            else if (root->right == nullptr) {
                adrBST temp = root;
                root = root->left;
                delete temp;
            }
            else {
                adrBST temp = findMinNodeBST(root->right);
                root->info = temp->info;
                deleteBST(root->right, temp->info.id);
            }
        }
    }
}

void inOrderBST(adrBST root) {
    if (root != nullptr) {
        inOrderBST(root->left);
        cout << "[" << root->info.id << "] " << root->info.nama << " (" << root->info.instansi << ")\n";
        inOrderBST(root->right);
    }
}

void preOrderBST(adrBST root) {
    if (root != nullptr) {
        cout << "[" << root->info.id << "] " << root->info.nama << " (" << root->info.instansi << ")\n";
        preOrderBST(root->left);
        preOrderBST(root->right);
    }
}

void postOrderBST(adrBST root) {
    if (root != nullptr) {
        postOrderBST(root->left);
        postOrderBST(root->right);
        cout << "[" << root->info.id << "] " << root->info.nama << " (" << root->info.instansi << ")\n";
    }
}

string getMinKeyBST(adrBST root) {
    if (root == nullptr) {
        return "-";
    }
    adrBST curr = root;
    while (curr->left != nullptr) {
        curr = curr->left;
    }
    return curr->info.id;
}

string getMaxKeyBST(adrBST root) {
    if (root == nullptr) {
        return "-";
    }
    adrBST curr = root;
    while (curr->right != nullptr) {
        curr = curr->right;
    }
    return curr->info.id;
}

int getHeightBST(adrBST root) {
    if (root == nullptr) {
        return 0;
    }
    int leftH = getHeightBST(root->left);
    int rightH = getHeightBST(root->right);
    if (leftH > rightH) {
        return leftH + 1;
    } else {
        return rightH + 1;
    }
}

int countNodesBST(adrBST root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + countNodesBST(root->left) + countNodesBST(root->right);
}

bool cekJadwalBentrok(adrParent P, InfoSesi sesiBaru) {
    bool bentrok = false;
    adrRelasi R = P->firstRelasi;

    while (R != nullptr && !bentrok) {
        InfoSesi sLama = R->child->info;
        if (sesiBaru.jamMulai < sLama.jamSelesai && sLama.jamMulai < sesiBaru.jamSelesai) {
            bentrok = true;
        } else {
            R = R->next;
        }
    }
    return bentrok;
}

void daftarPesertaKeSesi(ListParent &LP, ListChild &LC, string idPeserta, string kodeSesi) {
    adrParent P = findParent(LP, idPeserta);
    adrChild C = findChild(LC, kodeSesi);

    if (P == nullptr) {
        cout << "Gagal: Peserta dengan ID " << idPeserta << " tidak ditemukan.\n";
    } else if (C == nullptr) {
        cout << "Gagal: Sesi dengan kode " << kodeSesi << " tidak ditemukan.\n";
    } else if (isBerelasi(P, kodeSesi)) {
        cout << "Gagal: Peserta sudah terdaftar di sesi ini.\n";
    } else if (C->info.terisi >= C->info.kuota) {
        cout << "Gagal: Kuota sesi " << C->info.judul << " sudah penuh ("
             << C->info.terisi << "/" << C->info.kuota << ").\n";
    } else if (cekJadwalBentrok(P, C->info)) {
        cout << "Gagal: Jadwal sesi bertabrakan dengan sesi lain yang sudah diambil peserta.\n";
    } else {
        adrRelasi R = alokasiRelasi(C);
        insertLastRelasi(P, R);
        C->info.terisi++;
        cout << "Berhasil: " << P->info.nama << " terdaftar pada sesi " << C->info.judul << ".\n";
    }
}

void checkInPesertaViaBST(adrBST root, ListParent LP, string idPeserta) {
    adrBST hasilBST = searchBST(root, idPeserta);
    if (hasilBST == nullptr) {
        cout << "Check-In Gagal: ID " << idPeserta << " tidak terdaftar dalam sistem BST.\n";
    } else {
        cout << "=== CHECK-IN BERHASIL ===\n";
        cout << "ID       : " << hasilBST->info.id << "\n";
        cout << "Nama     : " << hasilBST->info.nama << "\n";
        cout << "Instansi : " << hasilBST->info.instansi << "\n";

        adrParent P = findParent(LP, idPeserta);
        if (P != nullptr) {
            cout << "Sesi yang diikuti (" << countChildOfParent(P) << " sesi):\n";
            adrRelasi R = P->firstRelasi;
            if (R == nullptr) {
                cout << " - Belum mengambil sesi seminar.\n";
            } else {
                while (R != nullptr) {
                    cout << " - [" << R->child->info.kode << "] " << R->child->info.judul
                         << " | Ruang: " << R->child->info.ruang
                         << " (" << R->child->info.jamMulai << ":00-" << R->child->info.jamSelesai << ":00)\n";
                    R = R->next;
                }
            }
        }
    }
}

void tampilkanStatistikSesi(ListChild LC, int kuotaMinimal) {
    if (LC.first == nullptr) {
        cout << "Belum ada data sesi seminar.\n";
    } else {
        adrChild C = LC.first;
        adrChild terpopuler = C;

        while (C != nullptr) {
            if (C->info.terisi > terpopuler->info.terisi) {
                terpopuler = C;
            }
            C = C->next;
        }

        cout << "=== SESI TERPOPULER ===\n";
        cout << "[" << terpopuler->info.kode << "] " << terpopuler->info.judul
             << " (Pendaftar: " << terpopuler->info.terisi << "/" << terpopuler->info.kuota << ")\n\n";

        cout << "=== SESI BELUM MEMENUHI KUOTA MINIMAL (< " << kuotaMinimal << " peserta) ===\n";
        C = LC.first;
        bool adaKurang = false;
        while (C != nullptr) {
            if (C->info.terisi < kuotaMinimal) {
                cout << "- [" << C->info.kode << "] " << C->info.judul
                     << " (Terisi: " << C->info.terisi << ")\n";
                adaKurang = true;
            }
            C = C->next;
        }
        if (!adaKurang) {
            cout << "Semua sesi sudah memenuhi kuota minimal.\n";
        }
    }
}
