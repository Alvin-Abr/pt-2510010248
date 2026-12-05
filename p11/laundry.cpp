
#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

const int MAKS_CUCIAN = 100;

// Prototipe fungsi
void tampilkanMenu();
int bacaPilihan();
string bacaNama();
double bacaBerat();

void tampilkanDaftar(
    const string nama[],
    const double berat[],
    const int status[],
    int jumlah
);

void terimaCucian(
    string nama[],
    double berat[],
    int status[],
    int &jumlah
);

void tandaiSelesai(
    const string nama[],
    int status[],
    int jumlah
);

void ambilCucian(
    const string nama[],
    const double berat[],
    int status[],
    int jumlah
);

double hitungTotalBerat(
    const double berat[],
    int jumlah
);

void rekapHarian(
    const string nama[],
    const double berat[],
    const int status[],
    int jumlah
);

// Program utama
int main() {
    string nama[MAKS_CUCIAN];
    double berat[MAKS_CUCIAN];
    int status[MAKS_CUCIAN] = {};

    int jumlah = 0;
    int pilihan;

    do {
        tampilkanMenu();
        pilihan = bacaPilihan();

        switch (pilihan) {
            case 1:
                terimaCucian(nama, berat, status, jumlah);
                break;

            case 2:
                tandaiSelesai(nama, status, jumlah);
                break;

            case 3:
                ambilCucian(nama, berat, status, jumlah);
                break;

            case 4:
                rekapHarian(nama, berat, status, jumlah);
                break;

            case 5:
                cout << "\nTerima kasih telah menggunakan "
                     << "program Laundry.\n";
                break;

            default:
                cout << "\nPilihan tidak tersedia.\n";
                break;
        }

    } while (pilihan != 5);

    return 0;
}

// Menampilkan menu
void tampilkanMenu() {
    cout << "\n================================\n";
    cout << "      SISTEM MANAJEMEN LAUNDRY\n";
    cout << "================================\n";
    cout << "1. Terima cucian\n";
    cout << "2. Tandai cucian selesai\n";
    cout << "3. Ambil cucian\n";
    cout << "4. Rekap harian\n";
    cout << "5. Keluar\n";
    cout << "================================\n";
    cout << "Pilih menu: ";
}

// Membaca pilihan menu
int bacaPilihan() {
    int pilihan;

    while (!(cin >> pilihan)) {
        cout << "Input harus berupa angka: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return pilihan;
}

// Membaca nama pelanggan
string bacaNama() {
    string nama;

    do {
        cout << "Nama pelanggan: ";
        getline(cin, nama);

        if (nama.empty()) {
            cout << "Nama tidak boleh kosong.\n";
        }

    } while (nama.empty());

    return nama;
}

// Membaca berat cucian
double bacaBerat() {
    double berat;

    while (true) {
        cout << "Berat cucian (kg): ";

        if (cin >> berat && berat > 0) {
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

            return berat;
        }

        cout << "Berat harus lebih dari 0.\n";

        cin.clear();
        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );
    }
}

// Menampilkan daftar cucian
void tampilkanDaftar(
    const string nama[],
    const double berat[],
    const int status[],
    int jumlah
) {
    if (jumlah == 0) {
        cout << "\nBelum ada data cucian.\n";
        return;
    }

    cout << "\nDAFTAR CUCIAN\n";

    cout << left
         << setw(5) << "No"
         << setw(22) << "Nama"
         << setw(12) << "Berat"
         << "Status\n";

    for (int i = 0; i < jumlah; i++) {
        cout << left
             << setw(5) << i + 1
             << setw(22) << nama[i]
             << setw(12) << fixed << setprecision(2)
             << berat[i];

        if (status[i] == 0) {
            cout << "Dalam proses\n";
        } else if (status[i] == 1) {
            cout << "Selesai\n";
        } else {
            cout << "Sudah diambil\n";
        }
    }
}

// Menerima cucian baru
void terimaCucian(
    string nama[],
    double berat[],
    int status[],
    int &jumlah
) {
    if (jumlah >= MAKS_CUCIAN) {
        cout << "\nData cucian sudah penuh.\n";
        return;
    }

    cout << "\n--- TERIMA CUCIAN ---\n";

    nama[jumlah] = bacaNama();
    berat[jumlah] = bacaBerat();
    status[jumlah] = 0;

    jumlah++;

    cout << "\nCucian berhasil diterima.\n";
}

// Menandai cucian selesai
void tandaiSelesai(
    const string nama[],
    int status[],
    int jumlah
) {
    if (jumlah == 0) {
        cout << "\nBelum ada data cucian.\n";
        return;
    }

    cout << "\n--- CUCIAN DALAM PROSES ---\n";

    bool ditemukan = false;

    for (int i = 0; i < jumlah; i++) {
        if (status[i] == 0) {
            cout << i + 1 << ". " << nama[i] << '\n';
            ditemukan = true;
        }
    }

    if (!ditemukan) {
        cout << "Tidak ada cucian dalam proses.\n";
        return;
    }

    int nomor;

    cout << "Nomor cucian yang selesai (0 untuk batal): ";

    while (!(cin >> nomor) || nomor < 0 || nomor > jumlah) {
        cout << "Nomor tidak valid. Masukkan ulang: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (nomor == 0) {
        cout << "Proses dibatalkan.\n";
    } else if (status[nomor - 1] != 0) {
        cout << "Cucian tersebut bukan dalam proses.\n";
    } else {
        status[nomor - 1] = 1;

        cout << "Cucian " << nama[nomor - 1]
             << " berhasil diselesaikan.\n";
    }
}

// Mengambil cucian yang sudah selesai
void ambilCucian(
    const string nama[],
    const double berat[],
    int status[],
    int jumlah
) {
    if (jumlah == 0) {
        cout << "\nBelum ada data cucian.\n";
        return;
    }

    cout << "\n--- CUCIAN SELESAI ---\n";

    bool ditemukan = false;

    for (int i = 0; i < jumlah; i++) {
        if (status[i] == 1) {
            cout << i + 1 << ". "
                 << nama[i] << " - "
                 << fixed << setprecision(2)
                 << berat[i] << " kg\n";

            ditemukan = true;
        }
    }

    if (!ditemukan) {
        cout << "Belum ada cucian yang selesai.\n";
        return;
    }

    int nomor;

    cout << "Nomor cucian yang diambil (0 untuk batal): ";

    while (!(cin >> nomor) || nomor < 0 || nomor > jumlah) {
        cout << "Nomor tidak valid. Masukkan ulang: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (nomor == 0) {
        cout << "Proses dibatalkan.\n";
    } else if (status[nomor - 1] != 1) {
        cout << "Cucian belum selesai atau sudah diambil.\n";
    } else {
        status[nomor - 1] = 2;

        cout << "Cucian " << nama[nomor - 1]
             << " berhasil diambil.\n";
    }
}

// Menghitung total berat cucian
double hitungTotalBerat(
    const double berat[],
    int jumlah
) {
    double total = 0;

    for (int i = 0; i < jumlah; i++) {
        total += berat[i];
    }

    return total;
}

// Menampilkan rekap harian
void rekapHarian(
    const string nama[],
    const double berat[],
    const int status[],
    int jumlah
) {
    int dalamProses = 0;
    int selesai = 0;
    int sudahDiambil = 0;

    for (int i = 0; i < jumlah; i++) {
        if (status[i] == 0) {
            dalamProses++;
        } else if (status[i] == 1) {
            selesai++;
        } else {
            sudahDiambil++;
        }
    }

    cout << "\n========== REKAP HARIAN ==========\n";

    cout << "Jumlah pelanggan : " << jumlah << '\n';
    cout << "Dalam proses     : " << dalamProses << '\n';
    cout << "Selesai          : " << selesai << '\n';
    cout << "Sudah diambil    : " << sudahDiambil << '\n';

    cout << "Total berat      : "
         << fixed << setprecision(2)
         << hitungTotalBerat(berat, jumlah)
         << " kg\n";

    cout << "\nDAFTAR PELANGGAN\n";

    tampilkanDaftar(nama, berat, status, jumlah);

    cout << "==================================\n";
}
