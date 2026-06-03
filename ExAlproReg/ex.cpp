#include <iostream>
#include <fstream>
#include <cstring>
#include <climits>

using namespace std;

// ==========================================
// CONSTANT & GLOBAL DATA (MATRIKS 2D STATIS)
// ==========================================
const int NUM_CITIES = 5;
const char KOTA_NAMA[NUM_CITIES][30] = {"Gudang Utama", "Sleman", "Bantul", "Kota Jogja", "Kulon Progo"};

int matriksJarak[NUM_CITIES][NUM_CITIES] = {
    {0, 15, 20, 10, 30},  // 0: Gudang Utama
    {15, 0, 35, 12, 25},  // 1: Sleman
    {20, 35, 0, 15, 28},  // 2: Bantul
    {10, 12, 15, 0, 32},  // 3: Kota Jogja
    {30, 25, 28, 32, 0}   // 4: Kulon Progo
};

// ==========================================
// STRUCT DEFINITIONS
// ==========================================
struct Kurir {
    int idKurir;
    char namaKurir[30];
    int kapasitasMaks;
    int totalMuatan;
};

struct Paket {
    char resi[10];
    char penerima[30];
    int idKotaTujuan;
    int berat;
    int prioritas; 
    int idKurirPembawa; // -1 jika belum diplot
    char status[20];
};

int bestRoute[NUM_CITIES + 2];
int minDistance = INT_MAX;
int tempRoute[NUM_CITIES + 2];

// ==========================================
// FUNCTION PROTOTYPES
// ==========================================
void spaceToUnderscore(char* str);
void underscoreToSpace(char* str);

void loadKurirFromFile(Kurir* &daftarKurir, int &nKurir);
void loadPaketFromFile(Paket* &daftarPaket, int &nPaket);
void simpanSemuaDataFile(Paket* daftarPaket, int nPaket, Kurir* daftarKurir, int nKurir);

void tambahKurir(Kurir* &daftarKurir, int &nKurir);
void tambahPaket(Paket* &daftarPaket, int &nPaket);
void tampilkanKurir(Kurir* daftarKurir, int nKurir);
void tampilkanPaket(Paket* daftarPaket, int nPaket);
void antrekanPaket(Paket* daftarPaket, int nPaket, Kurir* daftarKurir, int nKurir);
void sortPaketPrioritas(Paket* daftarPaket, int nPaket);
void sortPaketResi(Paket* daftarPaket, int nPaket); 
int binarySearchResi(Paket* daftarPaket, int nPaket, const char* targetResi);
void hitungRuteRekursif(int cities[], int l, int r, int nCities, int kurirId);
void optimasiRuteSemuaKurir(Paket* daftarPaket, int nPaket, Kurir* daftarKurir, int nKurir);

// ==========================================
// MAIN FUNCTION
// ==========================================
int main() {
    int nKurir = 0;
    int nPaket = 0;
    Kurir* daftarKurir = NULL;
    Paket* daftarPaket = NULL;

    // Otomatis Muat Data dari File Terpisah di Awal Program
    loadKurirFromFile(daftarKurir, nKurir);
    loadPaketFromFile(daftarPaket, nPaket);

    int pilihan;
    do {
        cout << "\n==================================================\n";
        cout << "        SISTEM LOGISTIK MULTI-COURIER v2.0\n";
        cout << "==================================================\n";
        cout << "1. Manajemen Kurir (Lihat & Tambah)\n";
        cout << "2. Manajemen Paket (Lihat & Tambah)\n";
        cout << "3. Antrekan Paket ke Kurir (Manual Plotting)\n";
        cout << "4. Urutkan Antrean tiap Kurir (Sorting & Tampilkan)\n";
        cout << "5. Jalankan Optimasi Rute Rekursif (Mulai Tugas)\n";
        cout << "6. Tracking Resi Paket (Binary Searching)\n";
        cout << "7. Simpan Database & Keluar (File I/O)\n";
        cout << "==================================================\n";
        cout << "Pilih Menu (1-7): ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: {
                cout << "\n[1] Lihat Daftar Kurir\n[2] Tambah Kurir Baru\nPilih Opsi: ";
                int opt; cin >> opt;
                if (opt == 1) tampilkanKurir(daftarKurir, nKurir);
                else if (opt == 2) tambahKurir(daftarKurir, nKurir);
                break;
            }
            case 2: {
                cout << "\n[1] Lihat Semua Paket\n[2] Tambah Paket Baru\nPilih Opsi: ";
                int opt; cin >> opt;
                if (opt == 1) tampilkanPaket(daftarPaket, nPaket);
                else if (opt == 2) tambahPaket(daftarPaket, nPaket);
                break;
            }
            case 3:
                if (nPaket == 0 || nKurir == 0) {
                    cout << "\n[ERROR] Daftarkan kurir dan paket terlebih dahulu di Menu 1 & 2!\n";
                } else {
                    antrekanPaket(daftarPaket, nPaket, daftarKurir, nKurir);
                }
                break;
            case 4:
                if (nPaket == 0) cout << "\n[ERROR] Belum ada paket di dalam sistem.\n";
                else sortPaketPrioritas(daftarPaket, nPaket);
                break;
            case 5:
                if (nPaket == 0 || nKurir == 0) cout << "\n[ERROR] Data kurir atau paket tidak lengkap.\n";
                else optimasiRuteSemuaKurir(daftarPaket, nPaket, daftarKurir, nKurir);
                break;
            case 6: {
                if (nPaket == 0) {
                    cout << "\n[ERROR] Tidak ada data paket untuk dicari.\n";
                } else {
                    char target[10];
                    cout << "\nMasukkan Nomor Resi yang dicari: ";
                    cin >> target;
                    sortPaketResi(daftarPaket, nPaket);
                    int idx = binarySearchResi(daftarPaket, nPaket, target);
                    if (idx != -1) {
                        cout << "\n[FOUND] Data ditemukan!\n";
                        cout << "--------------------------------------------------\n";
                        cout << "Nomor Resi    : " << daftarPaket[idx].resi << "\n";
                        cout << "Nama Penerima : " << daftarPaket[idx].penerima << "\n";
                        cout << "Kota Tujuan   : " << KOTA_NAMA[daftarPaket[idx].idKotaTujuan] << "\n";
                        cout << "Berat         : " << daftarPaket[idx].berat << " Kg\n";
                        cout << "Status Paket  : " << daftarPaket[idx].status << "\n";
                        cout << "--------------------------------------------------\n";
                    } else {
                        cout << "\n[ERROR] Nomor resi tidak ditemukan di sistem.\n";
                    }
                }
                break;
            }
            case 7:
                simpanSemuaDataFile(daftarPaket, nPaket, daftarKurir, nKurir);
                break;
            default:
                cout << "\nPilihan tidak valid!\n";
        }
    } while (pilihan != 7);

    delete[] daftarKurir;
    delete[] daftarPaket;
    return 0;
}

// ==========================================
// HELPER STRINGS MODIFICATION
// ==========================================
void spaceToUnderscore(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ') str[i] = '_';
    }
}

void underscoreToSpace(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '_') str[i] = ' ';
    }
}

// ==========================================
// MATERIAL: FILE I/O IMPLEMENTATION SEPARATED
// ==========================================

// Load Data Kurir dari data_kurir.txt
void loadKurirFromFile(Kurir* &daftarKurir, int &nKurir) {
    ifstream fileKurir("data_kurir.txt");
    if (!fileKurir) {
        nKurir = 0;
        return; // File belum ada, lewati penyiapan array kosong
    }

    int id, kap, muat;
    char nama[30];
    
    // Hitung jumlah baris/data
    while (fileKurir >> id >> nama >> kap >> muat) {
        nKurir++;
    }

    if (nKurir > 0) {
        fileKurir.clear();
        fileKurir.seekg(0, ios::beg);
        daftarKurir = new Kurir[nKurir];
        
        int i = 0;
        while (fileKurir >> id >> nama >> kap >> muat) {
            daftarKurir[i].idKurir = id;
            strcpy(daftarKurir[i].namaKurir, nama);
            underscoreToSpace(daftarKurir[i].namaKurir); // Kembalikan spasi asli
            daftarKurir[i].kapasitasMaks = kap;
            daftarKurir[i].totalMuatan = muat;
            i++;
        }
        cout << "[SYSTEM] Berhasil memuat " << nKurir << " data kurir dari 'data_kurir.txt'\n";
    }
    fileKurir.close();
}

// Load Data Paket dari data_paket.txt
void loadPaketFromFile(Paket* &daftarPaket, int &nPaket) {
    ifstream filePaket("data_paket.txt");
    if (!filePaket) {
        nPaket = 0;
        return;
    }

    char resi[10], penerima[30], status[20];
    int kota, berat, prioritas, idKurir;

    while (filePaket >> resi >> penerima >> kota >> berat >> prioritas >> idKurir >> status) {
        nPaket++;
    }

    if (nPaket > 0) {
        filePaket.clear();
        filePaket.seekg(0, ios::beg);
        daftarPaket = new Paket[nPaket];

        int i = 0;
        while (filePaket >> resi >> penerima >> kota >> berat >> prioritas >> idKurir >> status) {
            strcpy(daftarPaket[i].resi, resi);
            strcpy(daftarPaket[i].penerima, penerima);
            underscoreToSpace(daftarPaket[i].penerima); 
            daftarPaket[i].idKotaTujuan = kota;
            daftarPaket[i].berat = berat;
            daftarPaket[i].prioritas = prioritas;
            daftarPaket[i].idKurirPembawa = idKurir;
            strcpy(daftarPaket[i].status, status);
            underscoreToSpace(daftarPaket[i].status);
            i++;
        }
        cout << "[SYSTEM] Berhasil memuat " << nPaket << " data paket dari 'data_paket.txt'\n";
    }
    filePaket.close();
}

// Simpan Data Kurir & Paket ke File Terpisah Sebelum Shutdown
void simpanSemuaDataFile(Paket* daftarPaket, int nPaket, Kurir* daftarKurir, int nKurir) {
    // 1. Simpan Kurir
    ofstream fileKurir("data_kurir.txt");
    for (int i = 0; i < nKurir; i++) {
        char tempNama[30];
        strcpy(tempNama, daftarKurir[i].namaKurir);
        spaceToUnderscore(tempNama); // Ganti spasi dengan underscore agar aman dibaca
        
        fileKurir << daftarKurir[i].idKurir << " " 
                  << tempNama << " " 
                  << daftarKurir[i].kapasitasMaks << " " 
                  << daftarKurir[i].totalMuatan << "\n";
    }
    fileKurir.close();

    // 2. Simpan Paket
    ofstream filePaket("data_paket.txt");
    for (int i = 0; i < nPaket; i++) {
        char tempPenerima[30];
        char tempStatus[20];
        strcpy(tempPenerima, daftarPaket[i].penerima);
        strcpy(tempStatus, daftarPaket[i].status);
        spaceToUnderscore(tempPenerima);
        spaceToUnderscore(tempStatus);

        filePaket << daftarPaket[i].resi << " " 
                  << tempPenerima << " " 
                  << daftarPaket[i].idKotaTujuan << " " 
                  << daftarPaket[i].berat << " " 
                  << daftarPaket[i].prioritas << " " 
                  << daftarPaket[i].idKurirPembawa << " " 
                  << tempStatus << "\n";
    }
    filePaket.close();

    cout << "\n[SUCCESS] Database 'data_kurir.txt' & 'data_paket.txt' sukses di-update!\n";
    cout << "Aplikasi Berhenti Safely.\n";
}

// ==========================================
// CORE FUNCTIONS
// ==========================================
void tambahKurir(Kurir* &daftarKurir, int &nKurir) {
    Kurir* temp = new Kurir[nKurir + 1];
    for (int i = 0; i < nKurir; i++) temp[i] = daftarKurir[i];
    
    cout << "\n--- INPUT DATA KURIR BARU ---\n";
    cout << "Nama Kurir : ";
    cin.ignore();
    cin.getline(temp[nKurir].namaKurir, 30);
    cout << "Kapasitas Maks Kendaraan (Kg): ";
    cin >> temp[nKurir].kapasitasMaks;
    
    temp[nKurir].idKurir = nKurir + 1; 
    temp[nKurir].totalMuatan = 0;

    delete[] daftarKurir;
    daftarKurir = temp;
    nKurir++;
    cout << "\n[SUCCESS] Kurir " << daftarKurir[nKurir-1].namaKurir << " Berhasil Ditambahkan!\n";
}

void tambahPaket(Paket* &daftarPaket, int &nPaket) {
    Paket* temp = new Paket[nPaket + 1];
    for (int i = 0; i < nPaket; i++) temp[i] = daftarPaket[i];

    cout << "\n--- INPUT DATA PAKET BARU ---\n";
    cout << "Nomor Resi: ";
    cin >> temp[nPaket].resi;
    cout << "Nama Penerima : ";
    cin.ignore();
    cin.getline(temp[nPaket].penerima, 30);
    
    cout << "Kota Tujuan:\n";
    for(int i = 1; i < NUM_CITIES; i++) cout << " [" << i << "] " << KOTA_NAMA[i] << "\n";
    cout << "Pilih ID Kota Tujuan (1-4): ";
    cin >> temp[nPaket].idKotaTujuan;
    
    cout << "Berat Paket (Kg): ";
    cin >> temp[nPaket].berat;
    cout << "Prioritas (1: Express, 2: Reguler): ";
    cin >> temp[nPaket].prioritas;
    
    temp[nPaket].idKurirPembawa = -1;
    strcpy(temp[nPaket].status, "Di Gudang");

    delete[] daftarPaket;
    daftarPaket = temp;
    nPaket++;
    cout << "\n[SUCCESS] Paket " << daftarPaket[nPaket-1].resi << " Berhasil Didata!\n";
}

void tampilkanKurir(Kurir* daftarKurir, int nKurir) {
    if (nKurir == 0) {
        cout << "\n[Pemberitahuan] Belum ada kurir yang terdaftar.\n";
        return;
    }
    cout << "\nDaftar Kurir Aktif Sistem:\n";
    cout << "--------------------------------------------------\n";
    cout << "ID\tNama Kurir\tKapasitas\tMuatan Saat Ini\n";
    cout << "--------------------------------------------------\n";
    for (int i = 0; i < nKurir; i++) {
        cout << daftarKurir[i].idKurir << "\t" << daftarKurir[i].namaKurir 
             << "\t\t" << daftarKurir[i].kapasitasMaks << " Kg\t\t" << daftarKurir[i].totalMuatan << " Kg\n";
    }
    cout << "--------------------------------------------------\n";
}

void tampilkanPaket(Paket* daftarPaket, int nPaket) {
    if (nPaket == 0) {
        cout << "\n[Pemberitahuan] Gudang kosong. Belum ada paket.\n";
        return;
    }
    cout << "\nDaftar Paket Global:\n";
    cout << "----------------------------------------------------------------------\n";
    cout << "Resi\tPenerima\tTujuan\t\tBerat\tPrioritas\tStatus\n";
    cout << "----------------------------------------------------------------------\n";
    for (int i = 0; i < nPaket; i++) {
        cout << daftarPaket[i].resi << "\t" << daftarPaket[i].penerima << "\t\t" 
             << KOTA_NAMA[daftarPaket[i].idKotaTujuan] << "\t" << daftarPaket[i].berat << " Kg\t" 
             << (daftarPaket[i].prioritas == 1 ? "Express" : "Reguler") << "\t\t" << daftarPaket[i].status << "\n";
    }
    cout << "----------------------------------------------------------------------\n";
}

void antrekanPaket(Paket* daftarPaket, int nPaket, Kurir* daftarKurir, int nKurir) {
    cout << "\n==================================================\n";
    cout << "         PROSES PLOTTING PAKET (MANUAL)\n";
    cout << "==================================================\n";
    
    int idPilihan;
    bool adaPaketGudang = false;

    for (int i = 0; i < nPaket; i++) {
        if (daftarPaket[i].idKurirPembawa == -1) {
            adaPaketGudang = true;
            cout << "\nResi: " << daftarPaket[i].resi << " | Tujuan: " << KOTA_NAMA[daftarPaket[i].idKotaTujuan] << " | Berat: " << daftarPaket[i].berat << " Kg\n";
            tampilkanKurir(daftarKurir, nKurir); 
            
            cout << "Masukkan ID Kurir untuk membawa paket ini (Ketik 0 untuk skip): ";
            cin >> idPilihan;

            if (idPilihan == 0) continue;

            bool kurirKetemu = false;
            for (int j = 0; j < nKurir; j++) {
                if (daftarKurir[j].idKurir == idPilihan) {
                    kurirKetemu = true;
                    if (daftarKurir[j].totalMuatan + daftarPaket[i].berat <= daftarKurir[j].kapasitasMaks) {
                        daftarPaket[i].idKurirPembawa = daftarKurir[j].idKurir;
                        daftarKurir[j].totalMuatan += daftarPaket[i].berat;
                        
                        char statusBaru[30] = "Diantar [";
                        strcat(statusBaru, daftarKurir[j].namaKurir);
                        strcat(statusBaru, "]");
                        strcpy(daftarPaket[i].status, statusBaru);

                        cout << "[SUCCESS] Paket " << daftarPaket[i].resi << " ditugaskan ke " << daftarKurir[j].namaKurir << "\n";
                    } else {
                        cout << "[ERROR] Gagal! Muatan melebihi kapasitas maks Kurir!\n";
                        i--; 
                    }
                    break;
                }
            }
            if (!kurirKetemu) {
                cout << "[ERROR] ID Kurir tidak valid!\n";
                i--; 
            }
        }
    }
    if (!adaPaketGudang) cout << "Semua paket sudah ter-plot ke kurir.\n";
}

void sortPaketPrioritas(Paket* daftarPaket, int nPaket) {
    cout << "\n==================================================\n";
    cout << "           PROSES SORTING ANTREAN PAKET\n";
    cout << "==================================================\n";
    cout << "[+] Mengurutkan antrean menggunakan Bubble Sort...\n";

    for (int i = 0; i < nPaket - 1; i++) {
        for (int j = 0; j < nPaket - i - 1; j++) {
            if (daftarPaket[j].prioritas > daftarPaket[j + 1].prioritas || 
               (daftarPaket[j].prioritas == daftarPaket[j + 1].prioritas && daftarPaket[j].berat < daftarPaket[j + 1].berat)) {
                Paket temp = daftarPaket[j];
                daftarPaket[j] = daftarPaket[j + 1];
                daftarPaket[j + 1] = temp;
            }
        }
    }

    cout << "[SUCCESS] Seluruh antrean berhasil diurutkan!\n";
    cout << "\nHasil Urutan Antrean Paket Terbaru:\n";
    cout << "----------------------------------------------------------------------\n";
    cout << "Resi\tPenerima\tBerat\tPrioritas\tStatus Pengiriman\n";
    cout << "----------------------------------------------------------------------\n";
    for (int i = 0; i < nPaket; i++) {
        cout << daftarPaket[i].resi << "\t" << daftarPaket[i].penerima << "\t\t" 
             << daftarPaket[i].berat << " Kg\t" 
             << (daftarPaket[i].prioritas == 1 ? "1-Express" : "2-Reguler") << "\t" << daftarPaket[i].status << "\n";
    }
    cout << "----------------------------------------------------------------------\n";
}

void sortPaketResi(Paket* daftarPaket, int nPaket) {
    for (int i = 0; i < nPaket - 1; i++) {
        for (int j = 0; j < nPaket - i - 1; j++) {
            if (strcmp(daftarPaket[j].resi, daftarPaket[j + 1].resi) > 0) {
                Paket temp = daftarPaket[j];
                daftarPaket[j] = daftarPaket[j + 1];
                daftarPaket[j + 1] = temp;
            }
        }
    }
}

int binarySearchResi(Paket* daftarPaket, int nPaket, const char* targetResi) {
    int low = 0, high = nPaket - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int res = strcmp(daftarPaket[mid].resi, targetResi);
        
        if (res == 0) return mid; 
        if (res < 0) low = mid + 1;
        else high = mid - 1;
    }
    return -1; 
}

void hitungRuteRekursif(int cities[], int l, int r, int nCities, int kurirId) {
    if (l == r) {
        int currentDist = 0;
        int startCity = 0; 
        
        tempRoute[0] = startCity;
        for (int i = 0; i < nCities; i++) {
            currentDist += matriksJarak[startCity][cities[i]];
            startCity = cities[i];
            tempRoute[i + 1] = cities[i];
        }
        currentDist += matriksJarak[startCity][0]; 
        tempRoute[nCities + 1] = 0;

        cout << "    - Mencoba rute: Gudang";
        for(int i=0; i<nCities; i++) cout << " -> " << KOTA_NAMA[cities[i]];
        cout << " -> Gudang | Jarak: " << currentDist << " Km\n";

        if (currentDist < minDistance) {
            minDistance = currentDist;
            for (int i = 0; i <= nCities + 1; i++) bestRoute[i] = tempRoute[i];
        }
        return;
    }

    for (int i = l; i <= r; i++) {
        int t = cities[l]; cities[l] = cities[i]; cities[i] = t;
        hitungRuteRekursif(cities, l + 1, r, nCities, kurirId);
        t = cities[l]; cities[l] = cities[i]; cities[i] = t;
    }
}

void optimasiRuteSemuaKurir(Paket* daftarPaket, int nPaket, Kurir* daftarKurir, int nKurir) {
    cout << "\n==================================================\n";
    cout << "        SIMULASI OPTIMASI RUTE REKURSIF\n";
    cout << "==================================================\n";

    bool adaTugas = false;
    for (int i = 0; i < nKurir; i++) {
        int kurirId = daftarKurir[i].idKurir;
        int uniqueCities[NUM_CITIES];
        int nCities = 0;

        for (int j = 0; j < nPaket; j++) {
            if (daftarPaket[j].idKurirPembawa == kurirId) {
                int targetCity = daftarPaket[j].idKotaTujuan;
                bool sdhAda = false;
                for (int k = 0; k < nCities; k++) {
                    if (uniqueCities[k] == targetCity) { sdhAda = true; break; }
                }
                if (!sdhAda && targetCity != 0) uniqueCities[nCities++] = targetCity;
            }
        }

        if (nCities == 0) continue;
        adaTugas = true;

        minDistance = INT_MAX;
        cout << "\n[+] MEMPROSES RUTE KURIR " << kurirId << ": " << daftarKurir[i].namaKurir << "\n";
        hitungRuteRekursif(uniqueCities, 0, nCities - 1, nCities, kurirId);

        cout << "    => RUTE TERBAIK " << daftarKurir[i].namaKurir << " : ";
        for (int c = 0; c <= nCities + 1; c++) {
            cout << KOTA_NAMA[bestRoute[c]];
            if (c < nCities + 1) cout << " -> ";
        }
        cout << "\n    => TOTAL JARAK TEMPUH  : " << minDistance << " Km\n";
        cout << "--------------------------------------------------\n";
    }
    if(!adaTugas) cout << "\n[Pemberitahuan] Belum ada kurir yang memiliki antrean paket.\n";
}