# 🎵 Aplikasi Playlist Musik (C++)

Implementasi **Doubly Linked List**, **Queue**, dan **Stack** pada aplikasi playlist musik berbasis konsol (CLI), lengkap dengan fitur **Sorting** (Merge Sort), **Searching** (Linear Search), dan **Traversal** maju-mundur.

Proyek ini dibuat untuk memenuhi **Final Project UAS mata kuliah Struktur Data**, Program Studi DIII Sistem Informasi, Fakultas Ilmu Komputer, Universitas Pembangunan Nasional "Veteran" Jakarta.

> Aplikasi hanya mensimulasikan pengelolaan playlist, tanpa memutar audio sebenarnya dan tanpa koneksi internet maupun basis data eksternal.

---

## 📑 Daftar Isi

- [Struktur Data yang Digunakan](#-struktur-data-yang-digunakan)
- [Daftar Fitur](#-daftar-fitur)
- [Instalasi](#-instalasi)
- [Cara Menjalankan](#-cara-menjalankan)
- [Struktur Folder](#-struktur-folder)
- [Data Awal (Dummy)](#-data-awal-dummy)
- [Kompleksitas Algoritma](#-kompleksitas-algoritma)
- [Pengujian](#-pengujian)
- [Anggota Kelompok](#-anggota-kelompok)

---

## 🧱 Struktur Data yang Digunakan

| Struktur Data | Prinsip | Digunakan untuk |
|---|---|---|
| **Doubly Linked List** | Pointer `prev` & `next` | Menyimpan daftar lagu dan navigasi dua arah |
| **Queue** | FIFO (First In First Out) | Antrean lagu *Play Next* |
| **Stack** | LIFO (Last In First Out) | Riwayat pemutaran (*Previous*) |

Setiap lagu menyimpan atribut: `id` (otomatis), `judul`, `artis`, dan `durasi` (detik).

---

## ✨ Daftar Fitur

| Menu | Fitur | Deskripsi | Algoritma / Struktur |
|:---:|---|---|---|
| 1 | Tambah lagu | Menambah lagu baru (judul, artis, durasi) di akhir playlist, ID dibuat otomatis | Doubly Linked List (insert tail) |
| 2 | Hapus lagu | Menghapus lagu berdasarkan ID, sekaligus membersihkan referensinya di antrean dan riwayat | Doubly Linked List (delete node) |
| 3 | Tampil playlist maju | Menampilkan lagu dari awal ke akhir | Traversal maju |
| 4 | Tampil playlist mundur | Menampilkan lagu dari akhir ke awal | Traversal mundur |
| 5 | Putar lagu berdasarkan ID | Memutar lagu yang dipilih | Pencarian node |
| 6 | Next | Memutar lagu dari antrean lebih dulu; jika kosong lanjut ke lagu berikutnya di playlist | Queue (dequeue) + pointer `next` |
| 7 | Previous | Kembali ke lagu yang diputar sebelumnya | Stack (pop) |
| 8 | Urutkan playlist | Mengurutkan berdasarkan judul / artis / durasi, ascending / descending | Merge Sort |
| 9 | Tambah antrean Play Next | Memasukkan lagu ke antrean pemutaran | Queue (enqueue) |
| 10 | Lihat antrean | Menampilkan isi antrean dari depan | Traversal Queue |
| 11 | Lihat riwayat putar | Menampilkan riwayat dari yang terbaru | Traversal Stack |
| 12 | Kembali ke lagu terakhir diputar | Pindah ke lagu teratas di riwayat | Stack (pop) |
| 13 | Ringkasan playlist | Menampilkan jumlah lagu, total durasi, dan lagu yang sedang diputar | Traversal akumulasi |
| 14 | Cari lagu | Mencari berdasarkan judul atau artis (tidak peka huruf besar/kecil) | Linear Search |
| 0 | Keluar | Mengakhiri program dan membebaskan seluruh memori | - |

**Fitur pendukung:**
- Validasi input (angka di luar rentang, input kosong, dan input non-angka ditolak dan diminta ulang).
- Penghapusan lagu aman: node yang dihapus juga dibuang dari antrean dan riwayat agar tidak terjadi *dangling pointer*.
- Seluruh memori node, antrean, dan riwayat dibebaskan melalui destructor saat program selesai.

---

## 🛠️ Instalasi

### Kebutuhan

- Compiler C++ yang mendukung **C++11 atau lebih baru** (contoh: `g++`, `clang++`, atau MinGW)
- Git (opsional, untuk meng-clone repositori)

Tidak ada library eksternal. Program hanya memakai pustaka standar: `iostream`, `string`, `limits`, dan `cctype`.

### 1. Install compiler

**Windows**
- Install [MinGW-w64](https://www.mingw-w64.org/) atau [MSYS2](https://www.msys2.org/), atau gunakan IDE seperti Code::Blocks / Dev-C++ yang sudah menyertakan `g++`.
- Pastikan `g++` bisa dipanggil dari terminal:
  ```bash
  g++ --version
  ```

**Linux (Debian/Ubuntu)**
```bash
sudo apt update
sudo apt install build-essential
```

**macOS**
```bash
xcode-select --install
```

### 2. Clone repositori

```bash
git clone https://github.com/bana-prog/Playlist-Music-Struktur_Data.git
cd Playlist-Music-Struktur_Data
```

> Ganti `<username>` dan `<nama-repositori>` sesuai repositori GitHub kamu.

---

## ▶️ Cara Menjalankan

### 1. Kompilasi

```bash
g++ -std=c++11 -Wall -o playlist strukdatplaylist.cpp
```

### 2. Jalankan

**Linux / macOS**
```bash
./playlist
```

**Windows (CMD / PowerShell)**
```bash
playlist.exe
```

### Alternatif: lewat IDE

Buka `strukdatplaylist.cpp` di Code::Blocks, Dev-C++, atau Visual Studio Code, lalu *Build and Run*.

### Contoh tampilan menu

```
= APLIKASI PLAYLIST MUSIK =
1. Tambahkan lagu
2. Hapus lagu
3. Tampilkan playlist maju
4. Tampilkan playlist mundur
5. Putar lagu berdasarkan ID
6. Next (lagu selanjutnya)
7. Previous (lagu sebelumnya)
8. Urutkan playlist
9. Tambah antrean Play Next
10. Lihat antrean
11. Lihat riwayat putar
12. Kembali ke lagu terakhir diputar
13. Ringkasan playlist
14. Cari lagu
0. Keluar
Pilih menu:
```

### Alur penggunaan singkat

1. Jalankan program. Playlist langsung terisi 5 lagu contoh; antrean dan riwayat masih kosong.
2. Ketik nomor menu (0-14), lalu tekan Enter.
3. Untuk menambah lagu, isi judul, artis, durasi menit (0-999), dan durasi detik (0-59). ID lagu dibuat otomatis.
4. Gunakan menu **9** untuk memasukkan lagu ke antrean *Play Next*, lalu menu **6** untuk memutarnya.
5. Gunakan menu **7** atau **12** untuk kembali ke lagu yang diputar sebelumnya.
6. Ketik **0** untuk keluar.

---

## 📁 Struktur Folder

```
Playlist-Music-Struktur_Data/
├── strukdatplaylist.cpp      # Source code utama (seluruh program)
├── README.md                 # Dokumentasi proyek
└── docs/
    └── UAS_STRUKTUR_DATA.pdf # Makalah / laporan lengkap (opsional)
```

### Struktur di dalam `strukdatplaylist.cpp`

| Bagian | Keterangan |
|---|---|
| `struct Lagu` | Data lagu: `id`, `judul`, `artis`, `durasi` |
| `struct Node` | Node Doubly Linked List (`data`, `prev`, `next`) |
| `struct StackNode` | Node Stack untuk riwayat pemutaran |
| `struct QueueNode` | Node Queue untuk antrean Play Next |
| Fungsi bantu | `lowerCase()`, `inputInt()`, `inputText()`, `formatDurasi()` |
| `class Playlist` | Seluruh logika: tambah/hapus, traversal, next/previous, queue, stack, merge sort, pencarian, ringkasan |
| `main()` | Menu utama berbasis `switch-case` |

---

## 🎶 Data Awal (Dummy)

| ID | Judul | Artis | Durasi |
|:--:|---|---|:--:|
| 1 | Negoro Angin | Denny Chaknan | 4:05 |
| 2 | Evaluasi | Hindia | 3:50 |
| 3 | Satu Bulan | Bernadya | 3:30 |
| 4 | Komang | Raim Laode | 4:15 |
| 5 | Untuk Perempuan yang Sedang dalam Pelukan | Payung Teduh | 4:40 |

---

## 📊 Kompleksitas Algoritma

| Operasi | Kompleksitas Waktu |
|---|---|
| Tambah lagu (insert tail) | O(1) |
| Hapus lagu (cari ID + hapus) | O(n) |
| Enqueue / Dequeue | O(1) |
| Push / Pop (riwayat) | O(1) |
| Traversal maju / mundur | O(n) |
| Linear Search (judul/artis) | O(n) |
| Merge Sort (urutkan playlist) | O(n log n) |

> Menghapus lagu juga memindai antrean dan riwayat agar tidak ada pointer yang menggantung.

---

## 🧪 Pengujian

Pengujian dilakukan dengan metode **Black Box Testing** terhadap 12 skenario:

| ID | Skenario |
|:--:|---|
| P01 | Menambahkan lagu |
| P02 | Menghapus lagu |
| P03 | Menghapus lagu dengan ID tidak valid |
| P04 | Menampilkan playlist maju |
| P05 | Menampilkan playlist mundur |
| P06 | Memutar lagu berdasarkan ID |
| P07 | Memutar lagu berikutnya (Next) |
| P08 | Kembali ke lagu sebelumnya (Previous) |
| P09 | Menambah antrean Play Next |
| P10 | Melihat riwayat putar |
| P11 | Mengurutkan playlist dengan Merge Sort |
| P12 | Mencari lagu |

Detail hasil pengujian dan tangkapan layar tersedia pada laporan (Bab IV).

---

## 👥 Anggota Kelompok

| Nama | NIM |
|---|---|
| Frita Maulida | 2610501080 |
| Alfarisyi Fauzan | 2610501081 |
| Kartini Ajeng Mufadhylla | 2610501089 |
| Aura Fatma Fadillah | 2610501095 |
| Zahra Ramadhani | 2610501097 |
| Muhammad Faisal Haikal Habibi | 2610501100 |
| Albanna Gilang Ramadhan | 2610501101 |

**Program Studi DIII Sistem Informasi**
Fakultas Ilmu Komputer, Universitas Pembangunan Nasional "Veteran" Jakarta, 2026
