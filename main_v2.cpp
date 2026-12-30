// DOMAS (Dompet Mahasiswa) - Versi Update (void + vector) - Kelompok 7

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Helper garis & menu (Nabil)
void tampilGaris(string karakter, int n) {
    for (int i = 0; i < n; i++) {
        cout << karakter;
    }
    cout << endl;
}

void tampilMenu() {
    cout << endl;
    tampilGaris("=", 42);
    cout << "                  DOMAS                   " << endl;
    cout << "        (Dompet Mahasiswa Console)        " << endl;
    tampilGaris("=", 42);
    cout << " 1. Atur Anggaran per Kategori" << endl;
    cout << " 2. Catat Pemasukan" << endl;
    cout << " 3. Catat Pengeluaran" << endl;
    cout << " 4. Lihat Riwayat Transaksi" << endl;
    cout << " 5. Rekap Saldo & Sisa Anggaran" << endl;
    cout << " 6. Laporan Rentang Tanggal" << endl;
    cout << " 7. Analisis Pengeluaran Terbesar" << endl;
    cout << " 0. Keluar" << endl;
    tampilGaris("-", 42);
    cout << "Pilih menu [0-7] : ";
}

// Fitur 1: Atur Anggaran (Carrysya)
void aturAnggaran(vector<string> &namaKat, vector<long long> &anggaran) {
    long long totalAnggaran = 0;

    cout << endl;
    cout << "--- ATUR ANGGARAN BULANAN ---" << endl;

    for (int i = 0; i < 5; i++) {
        cout << "Anggaran " << namaKat[i];
        for (int j = (int)namaKat[i].size(); j < 9; j++) {
            cout << " ";
        }
        cout << " : ";
        cin >> anggaran[i];

        if (anggaran[i] < 0) {
            cout << "[PERINGATAN] Anggaran tidak boleh negatif, diset ke 0." << endl;
            anggaran[i] = 0;
        }

        totalAnggaran += anggaran[i];
    }

    cout << "Anggaran berhasil disimpan. Total anggaran: Rp " << totalAnggaran << endl;
}

// Fitur 2: Catat Pemasukan (Nabil)
void catatPemasukan(vector<string> &namaTrans, vector<int> &tanggal,
                    vector<int> &jenis, vector<int> &kategori,
                    vector<long long> &nominal, long long &totalPemasukan,
                    long long &saldo) {
    cout << endl;
    cout << "--- CATAT PEMASUKAN ---" << endl;

    int tglInput;
    string namaInput;
    long long nomInput;

    cout << "Tanggal (1-31) : ";
    cin >> tglInput;

    if (tglInput < 1 || tglInput > 31) {
        cout << "[GAGAL] Tanggal tidak valid!" << endl;
    } else {
        cout << "Nama pemasukan : ";
        cin >> namaInput;

        cout << "Nominal (Rp)   : ";
        cin >> nomInput;

        if (nomInput <= 0) {
            cout << "[GAGAL] Nominal harus lebih dari 0!" << endl;
        } else {
            tanggal.push_back(tglInput);
            namaTrans.push_back(namaInput);
            jenis.push_back(1);
            kategori.push_back(0);
            nominal.push_back(nomInput);

            totalPemasukan += nomInput;
            saldo += nomInput;

            cout << "Pemasukan tercatat. Saldo sekarang: Rp " << saldo << endl;
        }
    }
}

// Fitur 3: Catat Pengeluaran (Hanif)
void tambahTransaksi(string nama, int tanggalTrans, int jenisTrans,
                     int kategoriTrans, long long nominalTrans,
                     vector<string> &namaTrans, vector<int> &tanggal,
                     vector<int> &jenis, vector<int> &kategori,
                     vector<long long> &nominal) {
    namaTrans.push_back(nama);
    tanggal.push_back(tanggalTrans);
    jenis.push_back(jenisTrans);
    kategori.push_back(kategoriTrans);
    nominal.push_back(nominalTrans);
}

void tampilkanGagal(string pesan) {
    cout << "[GAGAL] " << pesan << endl;
}

void tampilkanHasilPengeluaran(long long saldo, string namaKategori,
                               long long sisaAnggaran) {
    cout << "Pengeluaran tercatat. Saldo sekarang: Rp " << saldo << endl;
    cout << "Sisa anggaran " << namaKategori << ": Rp " << sisaAnggaran << endl;
}

void tampilkanPeringatanAnggaran(string namaKategori, long long kelebihan) {
    cout << "[PERINGATAN] Anggaran " << namaKategori << " terlampaui Rp "
         << kelebihan << "!" << endl;
}

void tampilkanPeringatanSaldo() {
    cout << "[PERINGATAN] Saldo di bawah batas aman (Rp 100000)!" << endl;
}

void tampilkanTanpaPeringatan() {
    cout << "Tidak ada peringatan." << endl;
}

void catatPengeluaran(vector<string> &namaTrans, vector<int> &tanggal,
                      vector<int> &jenis, vector<int> &kategori,
                      vector<long long> &nominal, vector<string> &namaKat,
                      vector<long long> &anggaran, long long &totalPengeluaran,
                      long long &saldo) {
    cout << endl;
    cout << "--- CATAT PENGELUARAN ---" << endl;

    int tanggalInput;
    int kategoriInput;
    long long nominalInput;
    string namaInput;

    cout << "Tanggal (1-31) : ";
    cin >> tanggalInput;

    if (tanggalInput < 1 || tanggalInput > 31) {
        tampilkanGagal("Tanggal harus berada di antara 1 dan 31.");
    } else {
        cout << "Nama pengeluaran : ";
        cin >> namaInput;
        cout << "Kategori (1=Makan 2=Transport 3=Kuliah 4=Hiburan 5=Lainnya) : ";
        cin >> kategoriInput;

        if (kategoriInput < 1 || kategoriInput > 5) {
            tampilkanGagal("Kategori harus berada di antara 1 dan 5.");
        } else {
            cout << "Nominal (Rp)   : ";
            cin >> nominalInput;

            if (nominalInput <= 0) {
                tampilkanGagal("Nominal harus lebih dari 0.");
            } else if (nominalInput > saldo) {
                tampilkanGagal("Saldo tidak cukup. Transaksi dibatalkan.");
            } else {
                tambahTransaksi(namaInput, tanggalInput, 2, kategoriInput,
                                nominalInput, namaTrans, tanggal, jenis, kategori,
                                nominal);

                totalPengeluaran += nominalInput;
                saldo -= nominalInput;

                long long totalKategori = 0;
                for (int i = 0; i < (int)namaTrans.size(); i++) {
                    if (jenis[i] == 2 && kategori[i] == kategoriInput) {
                        totalKategori += nominal[i];
                    }
                }

                long long sisaAnggaran = anggaran[kategoriInput - 1] - totalKategori;
                string namaKategori = namaKat[kategoriInput - 1];

                tampilkanHasilPengeluaran(saldo, namaKategori, sisaAnggaran);

                if (totalKategori > anggaran[kategoriInput - 1]) {
                    tampilkanPeringatanAnggaran(namaKategori, totalKategori - anggaran[kategoriInput - 1]);
                } else if (saldo < 100000) {
                    tampilkanPeringatanSaldo();
                } else {
                    tampilkanTanpaPeringatan();
                }
            }
        }
    }
}

// Fitur 4: Riwayat Transaksi (Indira)
void lihatRiwayat(const vector<string> &namaTrans, const vector<int> &tanggal,
                  const vector<int> &jenis, const vector<int> &kategori,
                  const vector<long long> &nominal, const vector<string> &namaKat) {
    if (namaTrans.empty()) {
        cout << endl << "Data kosong, belum ada transaksi." << endl;
        return;
    }

    cout << endl;
    cout << "===== RIWAYAT TRANSAKSI =====" << endl;
    cout << "NO | Tgl | Jenis | Kategori | Nama | Nominal (Rp)" << endl;
    cout << "---+-----+-------+----------+------+-------------" << endl;

    for (size_t i = 0; i < namaTrans.size(); i++) {
        string jenisTeks;
        if (jenis[i] == 1) {
            jenisTeks = "Pemasukan";
        } else if (jenis[i] == 2) {
            jenisTeks = "Pengeluaran";
        } else {
            jenisTeks = "Tidak diketahui";
        }

        string kategoriTeks = "-";
        if (jenis[i] == 2 && kategori[i] >= 1 && kategori[i] <= (int)namaKat.size()) {
            kategoriTeks = namaKat[kategori[i] - 1];
        }

        cout << (i + 1) << " | "
             << tanggal[i] << " | "
             << jenisTeks << " | "
             << kategoriTeks << " | "
             << namaTrans[i] << " | "
             << nominal[i] << endl;
    }
}

// Fitur 5: Rekap Saldo & Sisa Anggaran (Fikri)
void rekapKeuangan(vector<int> &jenis, vector<int> &kategori,
                   vector<long long> &nominal, vector<string> &namaKat,
                   vector<long long> &anggaran, long long totalPemasukan,
                   long long totalPengeluaran, long long saldo) {
    int jumlahTrans = jenis.size();
    vector<long long> terpakai(5, 0);

    for (int i = 0; i < jumlahTrans; i++) {
        if (jenis[i] == 2) {
            terpakai[kategori[i] - 1] += nominal[i];
        }
    }

    cout << endl;
    cout << "=========== REKAP KEUANGAN ===========" << endl;
    cout << "Jumlah Transaksi  : " << jumlahTrans << endl;
    cout << "Total Pemasukan   : Rp " << totalPemasukan << endl;
    cout << "Total Pengeluaran : Rp " << totalPengeluaran << endl;
    cout << "Saldo Akhir       : Rp " << saldo << endl;
    cout << endl;

    cout << "Kategori | Anggaran | Terpakai | Sisa | Status" << endl;
    cout << "-----------+----------+----------+---------+-------" << endl;
    for (int k = 0; k < 5; k++) {
        long long sisa = anggaran[k] - terpakai[k];
        string status;

        if (terpakai[k] > anggaran[k]) {
            status = "Melebihi";
        } else if (anggaran[k] > 0 && terpakai[k] * 100 >= anggaran[k] * 80) {
            status = "Hampir Habis";
        } else {
            status = "Aman";
        }

        cout << namaKat[k] << " | " << anggaran[k] << " | " << terpakai[k]
             << " | " << sisa << " | " << status << endl;
    }
}

// Fitur 6: Laporan Rentang Tanggal (Nabil)
void laporanRentangTanggal(vector<string> &namaTrans, vector<int> &tanggal,
                           vector<int> &jenis, vector<int> &kategori,
                           vector<long long> &nominal, vector<string> &namaKat) {
    int jumlahTrans = namaTrans.size();

    cout << endl;
    cout << "--- LAPORAN RENTANG TANGGAL ---" << endl;
    int tglAwal, tglAkhir;

    cout << "Dari tanggal   : ";
    cin >> tglAwal;
    cout << "Sampai tanggal : ";
    cin >> tglAkhir;

    if (tglAwal < 1 || tglAkhir > 31 || tglAwal > tglAkhir) {
        cout << "[GAGAL] Rentang tanggal tidak valid!" << endl;
    } else {
        long long subPemasukan = 0;
        long long subPengeluaran = 0;
        int adaData = 0;

        cout << endl;
        cout << "Tgl | Jenis | Kategori | Nama | Nominal (Rp)" << endl;
        cout << "----+-------+----------+------+-------------" << endl;

        for (int i = 0; i < jumlahTrans; i++) {
            if (tanggal[i] >= tglAwal && tanggal[i] <= tglAkhir) {
                adaData = 1;
                cout << tanggal[i] << " | ";
                if (jenis[i] == 1) {
                    cout << "Pemasukan | - | " << namaTrans[i] << " | " << nominal[i] << endl;
                    subPemasukan += nominal[i];
                } else {
                    cout << "Pengeluaran | " << namaKat[kategori[i] - 1] << " | "
                         << namaTrans[i] << " | " << nominal[i] << endl;
                    subPengeluaran += nominal[i];
                }
            }
        }

        if (adaData == 0) {
            cout << "   (Tidak ada transaksi pada rentang tanggal tersebut)" << endl;
        }

        cout << endl;
        cout << "Pemasukan   : Rp " << subPemasukan << endl;
        cout << "Pengeluaran : Rp " << subPengeluaran << endl;
        cout << "Selisih     : Rp " << (subPemasukan - subPengeluaran) << endl;
    }
}

// Fitur 7: Analisis Pengeluaran Terbesar (Fauzil)
void analisisPengeluaran(vector<string> &namaTrans, vector<int> &tanggal,
                         vector<int> &jenis, vector<int> &kategori,
                         vector<long long> &nominal, vector<string> &namaKat) {
    int jumlahTrans = namaTrans.size();

    cout << endl;
    cout << "--- ANALISIS PENGELUARAN ---" << endl;

    long long terbesar = 0;
    long long terbesar2 = 0;
    int idx1 = 0;
    int idx2 = 0;
    int jumlahKeluar = 0;
    vector<long long> totalKat(6, 0);

    for (int i = 0; i < jumlahTrans; i++) {
        if (jenis[i] == 2) {
            jumlahKeluar++;
            totalKat[kategori[i]] += nominal[i];

            if (nominal[i] > terbesar) {
                terbesar2 = terbesar;
                idx2 = idx1;
                terbesar = nominal[i];
                idx1 = i;
            } else if (nominal[i] > terbesar2) {
                terbesar2 = nominal[i];
                idx2 = i;
            }
        }
    }

    int boros = 1;
    for (int k = 2; k <= 5; k++) {
        if (totalKat[k] > totalKat[boros]) {
            boros = k;
        }
    }

    if (jumlahKeluar == 0) {
        cout << "Belum ada transaksi pengeluaran." << endl;
    } else {
        cout << "Pengeluaran terbesar       : " << namaTrans[idx1]
             << " (" << namaKat[kategori[idx1] - 1] << ") Rp " << terbesar
             << ", tanggal " << tanggal[idx1] << endl;

        if (jumlahKeluar >= 2) {
            cout << "Pengeluaran terbesar kedua : " << namaTrans[idx2]
                 << " (" << namaKat[kategori[idx2] - 1] << ") Rp " << terbesar2
                 << ", tanggal " << tanggal[idx2] << endl;
        } else {
            cout << "Pengeluaran terbesar kedua : - (hanya ada 1 pengeluaran)" << endl;
        }

        cout << "Kategori paling boros      : " << namaKat[boros - 1]
             << " (Rp " << totalKat[boros] << ")" << endl;
    }
}

int main() {
    vector<string> namaTrans;
    vector<int> tanggal;
    vector<int> jenis;       // 1 = pemasukan, 2 = pengeluaran
    vector<int> kategori;    // 1-5 pengeluaran, 0 pemasukan
    vector<long long> nominal;

    vector<string> namaKat = {"Makan", "Transport", "Kuliah", "Hiburan", "Lainnya"};
    vector<long long> anggaran(5, 0);

    long long totalPemasukan = 0;
    long long totalPengeluaran = 0;
    long long saldo = 0;

    int menu = -1;

    while (menu != 0) {
        tampilMenu();
        cin >> menu;

        if (menu == 1) {
            aturAnggaran(namaKat, anggaran);
        } else if (menu == 2) {
            catatPemasukan(namaTrans, tanggal, jenis, kategori, nominal, totalPemasukan, saldo);
        } else if (menu == 3) {
            catatPengeluaran(namaTrans, tanggal, jenis, kategori, nominal, namaKat, anggaran, totalPengeluaran, saldo);
        } else if (menu == 4) {
            lihatRiwayat(namaTrans, tanggal, jenis, kategori, nominal, namaKat);
        } else if (menu == 5) {
            rekapKeuangan(jenis, kategori, nominal, namaKat, anggaran, totalPemasukan, totalPengeluaran, saldo);
        } else if (menu == 6) {
            laporanRentangTanggal(namaTrans, tanggal, jenis, kategori, nominal, namaKat);
        } else if (menu == 7) {
            analisisPengeluaran(namaTrans, tanggal, jenis, kategori, nominal, namaKat);
        } else if (menu == 0) {
            cout << endl;
            tampilGaris("=", 42);
            cout << " Terima kasih telah menggunakan DOMAS!   " << endl;
            cout << " Keluar dari program...                   " << endl;
            tampilGaris("=", 42);
        } else {
            cout << endl;
            cout << "[ERROR] Pilihan menu tidak valid. Silakan pilih [0-7]." << endl;
        }
    }

    return 0;
}
