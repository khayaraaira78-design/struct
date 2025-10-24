#include <iostream>
#include <limits> // untuk error handling input
using namespace std;

// Struktur untuk tanggal lahir
struct Tanggal {
    int hari;
    int bulan;
    int tahun;
};

// Struktur untuk nilai mahasiswa
struct Nilai {
    float nilaiMTK;
    float nilaiBindo;
    float nilaiBing;
    float nilaiIPA;
};

// Struktur utama: data mahasiswa
struct Mahasiswa {
    string nisn;
    string nama;
    int umurMahasiswa;
    string jurusanMahasiswa;
    Tanggal tanggalLahir;
    Nilai nilaiMahasiswa;
};

// Fungsi untuk memastikan input numerik valid
template <typename T>
void inputValid(T &var, string pesan) {
    while (true) {
        cout << pesan;
        cin >> var;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input tidak valid! Harap masukkan angka.\n";
        } else {
            break;
        }
    }
}

// Fungsi untuk memastikan nilai 0–100
float inputNilai(string pesan) {
    float nilai;
    while (true) {
        cout << pesan;
        cin >> nilai;

        if (cin.fail() || nilai < 0 || nilai > 100) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Nilai tidak valid! Harus antara 0 - 100.\n";
        } else {
            break;
        }
    }
    return nilai;
}

// Fungsi untuk menghitung nilai akhir
float hitungNilaiAkhir(Nilai nilai) {
    float totalAkhir =
        (nilai.nilaiMTK * 0.40) +
        (nilai.nilaiBindo * 0.25) +
        (nilai.nilaiBing * 0.20) +
        (nilai.nilaiIPA * 0.35);
    return totalAkhir;
}

// Fungsi void untuk menampilkan data mahasiswa
void tampilkanDataMahasiswa(Mahasiswa data) {
    cout << "\n=== Data Mahasiswa ===" << endl;
    cout << "NISN           : " << data.nisn << endl;
    cout << "Nama           : " << data.nama << endl;
    cout << "Umur           : " << data.umurMahasiswa << endl;
    cout << "Jurusan        : " << data.jurusanMahasiswa << endl;
    cout << "Tanggal Lahir  : " << data.tanggalLahir.hari << "-"
         << data.tanggalLahir.bulan << "-" << data.tanggalLahir.tahun << endl;

    cout << "\n--- Nilai Mata Pelajaran ---" << endl;
    cout << "Matematika     : " << data.nilaiMahasiswa.nilaiMTK << endl;
    cout << "B. Indonesia   : " << data.nilaiMahasiswa.nilaiBindo << endl;
    cout << "B. Inggris     : " << data.nilaiMahasiswa.nilaiBing << endl;
    cout << "IPA            : " << data.nilaiMahasiswa.nilaiIPA << endl;

    float nilaiAkhir = hitungNilaiAkhir(data.nilaiMahasiswa);
    cout << "\nNilai Akhir    : " << nilaiAkhir << endl;

    // Tentukan grade
    char nilaiHuruf;
    if (nilaiAkhir >= 85) nilaiHuruf = 'A';
    else if (nilaiAkhir >= 75) nilaiHuruf = 'B';
    else if (nilaiAkhir >= 65) nilaiHuruf = 'C';
    else if (nilaiAkhir >= 50) nilaiHuruf = 'D';
    else nilaiHuruf = 'E';

    cout << "Grade          : " << nilaiHuruf << endl;
}

// Fungsi void untuk input data mahasiswa
void inputDataMahasiswa(Mahasiswa &data) {
    cout << "Masukkan NISN: ";
    cin >> data.nisn;

    cout << "Masukkan nama: ";
    cin.ignore();
    getline(cin, data.nama);

    inputValid(data.umurMahasiswa, "Masukkan umur: ");

    cout << "Masukkan jurusan: ";
    getline(cin, data.jurusanMahasiswa);

    cout << "Masukkan tanggal lahir (hari bulan tahun): ";
    inputValid(data.tanggalLahir.hari, "");
    inputValid(data.tanggalLahir.bulan, "");
    inputValid(data.tanggalLahir.tahun, "");

    cout << "\n--- Masukkan Nilai ---\n";
    data.nilaiMahasiswa.nilaiMTK = inputNilai("Nilai Matematika: ");
    data.nilaiMahasiswa.nilaiBindo = inputNilai("Nilai Bahasa Indonesia: ");
    data.nilaiMahasiswa.nilaiBing = inputNilai("Nilai Bahasa Inggris: ");
    data.nilaiMahasiswa.nilaiIPA = inputNilai("Nilai IPA: ");
}

int main() {
    int jumlahMahasiswa;
    inputValid(jumlahMahasiswa, "Masukkan jumlah mahasiswa: ");

    for (int indeks = 0; indeks < jumlahMahasiswa; indeks++) {
        cout << "\n=== Mahasiswa ke-" << indeks + 1 << " ===" << endl;
        Mahasiswa dataMhs;
        inputDataMahasiswa(dataMhs);
        tampilkanDataMahasiswa(dataMhs);
    }

    return 0;
}
