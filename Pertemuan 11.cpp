#include <iostream>
#include <string>
#include <cstdlib>
#include <fstream>
using namespace std;

#define RESET "\033[0m"
#define MERAH "\033[31m"
#define KUNING "\033[33m"
#define BIRU "\033[34m"

struct RiwayatTransaksi {
    string nama;
    int lapangan;
    long long total;
};

class SistemPenyewaan {
private:
    string namaPelanggan;
    int noLapangan;
    int durasi;
    int hargaPerJam = 40000;
    long long totalBayar = 0;
    int pilihan;
    
    long long *ptrTotal;

    // Tambahan
    int jumlahShuttle;
    int jumlahRaket;
    int hargaShuttle = 5000;
    int hargaRaket = 15000;
    int totalShuttle;
    int totalRaket;
    
    // Pertemuan 9 - Array 2 Dimensi
    string jadwal[100][3];
    string jamSewa;

    // FITUR BARU: Array 2 Dimensi untuk status 3 Lapangan dan 14 Slot Jam (08.00 - 21.00)
    string statusLapangan[3][14];
    string daftarJam[15] = {
        "08.00", "09.00", "10.00", "11.00", "12.00",
        "13.00", "14.00", "15.00", "16.00", "17.00",
        "18.00", "19.00", "20.00", "21.00", "22.00"
    };

    static RiwayatTransaksi histori[100]; // Array statis menampung total 100 data akumulatif
    static int jumlahTransaksi;           // Menyimpan jumlah total transaksi yang pernah menginput

public:
    // FITUR BARU: Constructor untuk inisialisasi status lapangan menjadi "Kosong"
    SistemPenyewaan() {
    	ptrTotal = &totalBayar;
    	
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 14; j++) {
                statusLapangan[i][j] = "Kosong";
            }
        }
    }

    // FITUR BARU: Konversi input jam (string) menjadi index array (int)
    int konversiJamKeIndex(string jam) {
        for (int i = 0; i < 14; i++) {
            if (daftarJam[i] == jam) {
                return i;
            }
        }
        return -1; // Mengembalikan -1 jika format jam tidak valid / tidak ditemukan
    }

    // FITUR BARU: Validasi apakah slot jam lapangan kosong sesuai durasi
    bool cekKetersediaanLapangan(int lapangan, int startIndex, int durasiCek) {
        // Cek apakah penyewaan melebihi jam tutup GOR (22.00)
        if (startIndex + durasiCek > 14) {
            return false;
        }
        // Cek bentrok dengan jadwal yang sudah ada
        for (int i = 0; i < durasiCek; i++) {
            if (statusLapangan[lapangan - 1][startIndex + i] != "Kosong") {
                return false;
            }
        }
        return true;
    }

    // FITUR BARU: Menampilkan status seluruh lapangan
    void lihatStatusPesanan() {
        system("cls");
        system("color 0E");
        cout << "==========================================" << endl;
        cout << "           STATUS LAPANGAN GOR            " << endl;
        cout << "==========================================" << endl;
        
        for (int i = 0; i < 3; i++) {
            cout << "\nLapangan " << i + 1 << endl;
            cout << "-------------------------" << endl;
            for (int j = 0; j < 14; j++) {
                cout << daftarJam[j] << " - " << daftarJam[j + 1] << " : " << statusLapangan[i][j] << endl;
            }
        }
        cout << endl;
        system("pause");
    }

    // FITUR BARU: Submenu khusus untuk penyewa
    void menuPenyewa() {
        bool jalanPenyewa = true;
        int pilPenyewa;

        while (jalanPenyewa) {
            system("cls");
            system("color 0B");
            cout << "==========================" << endl;
            cout << "       MENU PENYEWA      " << endl;
            cout << "==========================" << endl;
            cout << "[1] Lihat Status Pesanan" << endl;
            cout << "[2] Pesan Lapangan" << endl;
            cout << "[3] Kembali" << endl;
            cout << "-------------------------" << endl;
            cout << "Pilih Menu : ";
            cin >> pilPenyewa;

            if (pilPenyewa == 1) {
                lihatStatusPesanan();
            } else if (pilPenyewa == 2) {
                inputPenyewa();      // Panggil fungsi pesanan
                cetakGor();          // Cetak aturan
                informasiDenda(1);   // Cetak denda
                system("pause");
            } else if (pilPenyewa == 3) {
                jalanPenyewa = false;
            } else {
                cout << "Pilihan tidak valid!" << endl;
                system("pause");
            }
        }
    }

    void halamanAdmin() {
        system("cls");
        system("color 0E");

        cout << "==========================================" << endl;
        cout << "       D A S H B O A R D  A D M I N       " << endl;
        cout << "==========================================" << endl;
        cout << "[1] Lihat Harga Sewa Saat Ini" << endl;
        cout << "[2] Atur Harga Sewa Per Jam" << endl;
        cout << "[3] Lihat Riwayat & Urutkan (Sorting)" << endl;
        cout << "[4] Cari Nama Penyewa (Searching)" << endl;
        cout << "-------------------------------------------" << endl;
        cout << "Pilih Menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            cout << "Harga sewa saat ini: Rp " << hargaPerJam << "/jam" << endl;
            system("pause");
        }
        else if (pilihan == 2) {
            cout << "Masukkan Harga Baru: Rp ";
            cin >> hargaPerJam;
            cout << "Harga berhasil diperbarui!" << endl;
            system("pause");
        }
        else if (pilihan == 3) {
            if (jumlahTransaksi == 0) {
                cout << "\nBelum ada riwayat transaksi." << endl;
            } else {
                for (int i = 0; i < jumlahTransaksi - 1; i++) {
                    for (int j = 0; j < jumlahTransaksi - i - 1; j++) {
                        if (histori[j].total < histori[j+1].total) {
                            RiwayatTransaksi temp = histori[j];
                            histori[j] = histori[j+1];
                            histori[j+1] = temp;
                        }
                    }
                }
                
                cout << "\n--- RIWAYAT TRANSAKSI ---" << endl;
                for (int i = 0; i < jumlahTransaksi; i++) {
                    cout << i + 1 << ". Nama     : " << histori[i].nama;
                    cout << "\n   Lapangan : " << histori[i].lapangan;
                    cout << "\n   Jam      : " << jadwal[i][2];
                    cout << "\n   Total    : Rp " << histori[i].total << endl << endl;
                }
            }
            system("pause");
        }
        else if (pilihan == 4) {
            if (jumlahTransaksi == 0) {
                cout << "\nBelum ada riwayat transaksi." << endl;
            } else {
                string cariNama;
                cout << "\nMasukkan Nama Penyewa yang Dicari: ";
                cin.ignore();
                getline(cin, cariNama);

                bool ditemukan = false;
                cout << "\n--- HASIL PENCARIAN ---" << endl;
                for (int i = 0; i < jumlahTransaksi; i++) {
                    if (histori[i].nama.find(cariNama) != string::npos) {
                        cout << "Ditemukan pada data ke-" << i + 1 << endl;
                        cout << "-> Nama      : " << histori[i].nama << endl;
                        cout << "-> Lapangan  : " << histori[i].lapangan << endl;
                        cout << "-> Jam       : " << jadwal[i][2] << endl;
                        cout << "-> Total     : Rp " << histori[i].total << endl;
                        cout << "-----------------------" << endl;
                        ditemukan = true;
                    }
                }
                if (!ditemukan) {
                    cout << "Nama \"" << cariNama << "\" tidak ditemukan dalam sistem." << endl;
                }
            }
            system("pause");
        }
    }
    
    void informasiDenda(int denda) {
        if (denda > 2)
            return;

        if (denda == 1) {
            cout << MERAH << "\n   !  INFORMASI DENDA  !   " << RESET << endl;
            cout << MERAH << "---------------------------\n" << RESET;
            cout << MERAH << "# Senar putus -> Rp 45.000\n" << RESET;
        } else if (denda == 2) {
            cout << MERAH << "# Raket patah -> Rp 350.000\n " << RESET << endl;
        }

        informasiDenda(denda + 1);
    }

    void inputPenyewa() {
        system("cls");
//        system("color 0B");
		
		cout << BIRU;

        cout << "     INPUT PENYEWAAN      " << endl;
        cout << "-------------------------" << endl;

        cin.ignore();

        cout << "Nama Pelanggan : ";
        getline(cin, namaPelanggan);

        // MODIFIKASI: Implementasi validasi menggunakan looping sementara
        bool jadwalValid = false;
        int startIndex = -1;

        while (!jadwalValid) {
            cout << "Nomor Lapangan (1-3): ";
            cin >> noLapangan;
            
            if (noLapangan < 1 || noLapangan > 3) {
                cout << RESET << MERAH << "Hanya tersedia 3 lapangan! Silakan ulangi.\n\n" << RESET << BIRU;
                continue;
            }

            cout << "Jam Penyewaan (cth. 09.00) : ";
            cin >> jamSewa;
            
            cout << "Durasi / Jam   : ";
            cin >> durasi;

            startIndex = konversiJamKeIndex(jamSewa);

            if (startIndex == -1) {
                cout << RESET << MERAH << "\n[!] Format jam tidak valid! Jam operasional (08.00 - 21.00).\n\n" << RESET << BIRU;
                continue;
            }

            // MODIFIKASI: Pengecekan ke array 2 dimensi statusLapangan
            if (cekKetersediaanLapangan(noLapangan, startIndex, durasi)) {
                jadwalValid = true; 
                // Otomatis ubah status slot lapangan tersebut menjadi nama penyewa
                for (int i = 0; i < durasi; i++) {
                    statusLapangan[noLapangan - 1][startIndex + i] = namaPelanggan;
                }
            } else {
                cout << "\n--------------------------------------------------" << endl;
                cout << RESET << MERAH << "Maaf.\nLapangan " << noLapangan << " sudah dipesan pada jam tersebut atau melebihi jam operasional.\nSilakan pilih lapangan atau jam lain." << RESET << BIRU << endl;
                cout << "--------------------------------------------------\n\n";
            }
        }

        cout << "\n    TAMBAHAN PENYEWAAN      " << endl;
        cout << "--------------------------" << endl;

        cout << "Jumlah Shuttlecock : ";
        cin >> jumlahShuttle;

        cout << "Jumlah Raket       : ";
        cin >> jumlahRaket;

        hitungTotal();

        if (jumlahTransaksi < 100) {
            histori[jumlahTransaksi].nama = namaPelanggan;
            histori[jumlahTransaksi].lapangan = noLapangan;
            histori[jumlahTransaksi].total = totalBayar;
        
            jadwal[jumlahTransaksi][0] = namaPelanggan;
            jadwal[jumlahTransaksi][1] = "";
            jadwal[jumlahTransaksi][1] += char(noLapangan + '0');
            jadwal[jumlahTransaksi][2] = jamSewa;
        
            jumlahTransaksi++;
        }
        outputStruk();
        simpanFile();
    }
    
    int hitungRekursif(int jumlah, int harga) {
        if (jumlah == 0)
        return 0;
        return harga + hitungRekursif(jumlah - 1, harga);
    }

    void hitungTotal() {
        int temp = durasi * hargaPerJam;

        totalShuttle = hitungRekursif(jumlahShuttle, hargaShuttle);
        totalRaket = hitungRekursif(jumlahRaket, hargaRaket);

        *ptrTotal = temp;
        *ptrTotal += totalShuttle;
        *ptrTotal += totalRaket;
    }

    void outputStruk() {
        cout << endl;
        system("color 0B");

        cout << "===> | STRUK PEMBAYARAN | <===" << endl;
        cout << "------------------------------" << endl;
        cout << "Nama Pelanggan : " << namaPelanggan << endl;
        cout << "No. Lapangan   : " << noLapangan << endl;
        cout << "Jam Penyewaan  : " << jamSewa << endl;
        cout << "Durasi / Jam   : " << durasi << endl;

        cout << "Biaya Lapangan : Rp "
             << (durasi * hargaPerJam) << endl;

        cout << "Shuttlecock    : "
             << jumlahShuttle
             << " x Rp "
             << hargaShuttle
             << endl;

        cout << "Raket          : "
             << jumlahRaket
             << " x Rp "
             << hargaRaket
             << endl;

        cout << "------------------------------" << endl;
        cout << "Total Bayar    : Rp " << totalBayar << endl;
        cout << "==============================\n" << endl;
        
        system("pause");
    }
    
    void simpanFile() {
        ofstream file("riwayat.txt", ios::app);
        
        if(file.is_open()){
            file << namaPelanggan << "|"
                 << noLapangan << "|"
                 << jamSewa << "|"
                 << durasi << "|"
                 << totalBayar
                 << endl;
            file.close();
        }
    }

    void cetakGor() {
        system("cls");
	
        // Informasi GOR (Array 1 Dimensi)
        string infoGOR[5] = {
            "Bila berhalangan, jadwal yang sudah dipesan tidak dapat diganti.",
            "Dilarang merokok di dalam GOR.",
            "Mohon kerjasama saat jam 18.00 - malam tidak berteriak keras.",
            "Sepatu kondisi bersih saat masuk GOR (tidak dipakai dari luar).",
            "Alas kaki diletakkan di luar / di sebelah keset."
        };

        cout << MERAH << "\n                         !  INFORMASI GOR  !   " << RESET << endl;
        cout << MERAH << "---------------------------------------------------------------------" << RESET << endl;

        for (int i = 0; i < 5; i++) {
            cout << MERAH << "# "
                 << i + 1
                 << ". "
                 << infoGOR[i]
                 << RESET
                 << endl;
        }
    }
};

RiwayatTransaksi SistemPenyewaan::histori[100];
int SistemPenyewaan::jumlahTransaksi = 0;

int main() {
    SistemPenyewaan sp;
    int menu;
    bool berjalan = true;

    while (berjalan) {
        system("cls");
        cout << RESET << "Pilih Menu (1. Admin, 2. Penyewa, 3. Exit): ";
        cin >> menu;

        if (menu == 1) {
            sp.halamanAdmin();
        } else if (menu == 2) {
            // MODIFIKASI: Dialihkan ke fungsi submenu Penyewa baru
            sp.menuPenyewa();
        } else if (menu == 3) {
            cout << "\nTerima kasih telah reservasi di lapangan kami!" << endl;
            berjalan = false;
        } else {
            cout << "\nMenu tidak dikenali. Silahkan coba lagi." << endl;
            system("pause");
        }
    }

    return 0;
}
