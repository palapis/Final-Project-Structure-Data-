# Album Musik: Album dan Lagu — MLL + BST

Tugas Besar Struktur Data, menggunakan **Multi Linked List (MLL)** dan **Binary Search Tree (BST)**, ditulis dalam **C++17**.

Program konsol untuk mencatat album musik dan lagu di dalamnya. MLL menyimpan relasi satu-ke-banyak antara album dan lagu. BST menjadi indeks pencarian lagu, dan selalu diperbarui ketika lagu ditambah atau dihapus.

## Anggota Kelompok

| No | Nama | NIM |
|---|---|---|
| 1 | Naufal Nafiz Fathurrahman | 103032500150 |
| 2 | Gyio Rangga Satria Putra | 103032500149 |
| 3 | Aqila Fathatulayya | 103032540004 |

## Struktur Data

| Struktur | Isi |
|---|---|
| Parent MLL (`Album`) | ID album, judul, artis, tahun rilis, `next`, dan `firstChild` |
| Child MLL (`Lagu`) | ID lagu, judul, durasi dalam detik, dan `next` |
| BST (`BstNode`) | ID album, ID lagu, pointer ke lagu MLL, serta `left` dan `right` |
| Pengelola (`ListAlbum`) | Pointer album pertama dan root indeks lagu (`songIndex`) |

## Fitur
### MLL: album dan lagu

- Tambah album, hapus album beserta lagunya, cari album, dan tampilkan album.
- Tambah lagu, hapus lagu, cari lagu, dan tampilkan lagu berdasarkan album.
- Tampilkan seluruh album beserta lagunya.
- Tolak ID album duplikat dan ID lagu duplikat dalam album yang sama.

### BST: indeks lagu

- Insert otomatis ketika lagu ditambahkan.
- Cari lagu berdasarkan ID album dan ID lagu.
- Hapus node daun, node dengan satu anak, dan node dengan dua anak.
- Traversal **in-order, pre-order, post-order, dan reverse in-order**.
- Tampilkan kunci terendah dan tertinggi.
- Hitung jumlah node dan tinggi pohon. Pohon kosong memiliki tinggi 0; satu node memiliki tinggi 1.
- Hapus lagu dari menu BST dengan pembaruan MLL dan BST sekaligus.

### Fitur pendukung

- Data contoh: 3 album dan 5 lagu; dimuat hanya jika daftar kosong.
- Validasi integer, ID/tahun positif, teks kosong, dan format durasi.
- Spasi awal/akhir pada teks dan durasi dihapus.
- Penanganan EOF dan pembersihan memori saat keluar.

## Struktur Folder

```text
.
├── album_mll.h / album_mll.cpp    ADT Multi Linked List dan integrasi indeks
├── bst.h / bst.cpp                ADT Binary Search Tree
├── main.cpp                      menu, validasi input, dan data contoh
├── run.cmd                       compile dan jalankan di Windows
├── album_lagu.exe                executable Windows x64
├── README.md
├── Laporan_Final_MLL_BST.docx     laporan implementasi dan pengujian
├── Laporan_Final_MLL_BST.pdf      hasil ekspor laporan
├── tests/                        pengujian MLL, BST, CLI, dan memori
├── screenshots/                  screenshot aktual dan INDEX.html
└── evidence/                     log, bukti RED/GREEN, coverage, dan verifikasi
```

## Cara Menjalankan

Compiler C++17, misalnya `g++` dari MinGW/MSYS2. Jalankan dari folder utama:

```bat
g++ -std=c++17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -static main.cpp album_mll.cpp bst.cpp -o album_lagu.exe
```

Command Prompt:

```bat
album_lagu.exe
```

PowerShell:

```powershell
.\album_lagu.exe
```

## Menu Program

Program mulai dengan daftar kosong. Pilih **4** untuk memuat data contoh.

```text
=== MLL MUSIC ALBUMS AND SONGS ===
1. Manage albums
2. Manage songs
3. Show all
4. Load sample data (3 albums, 5 songs)
5. Song index (BST)
0. Exit
```

| Menu | Isi |
|---|---|
| 1. Manage albums | Tambah, hapus, cari, dan tampilkan album |
| 2. Manage songs | Tambah, hapus, cari, dan tampilkan lagu berdasarkan album |
| 3. Show all | Tampilkan seluruh relasi Album–Lagu |
| 4. Load sample data | Muat tiga album dan lima lagu beserta indeks BST |
| 5. Song index (BST) | Cari, traversal, kunci minimum/maksimum, jumlah/tinggi, dan hapus lagu |
| 0. Exit | Bersihkan kedua struktur dan keluar |

Submenu BST:

```text
--- SONG INDEX (BST) ---
1. Find song (BST)
2. In-order
3. Pre-order
4. Post-order
5. Reverse in-order
6. Lowest/highest key
7. Node count and tree height
8. Delete song (MLL + BST)
0. Back
```

Setelah memilih menu utama **4**, kemudian **5 → 2**, bagian keluaran traversal in-order adalah:

```text
Album 1 | [11] Dawn - 2:25
Album 1 | [12] Noon - 3:28
Album 2 | [21] Rain - 3:00
Album 2 | [22] Rainbow - 3:40
Album 2 | [23] Night - 3:15
```

## Skenario Demo

Mulai dari sesi baru:

1. **Menu utama 4:** muat data contoh.
2. **Menu utama 5 → pilihan 2:** lihat seluruh indeks melalui in-order.
3. **Submenu BST, pilihan 7:** periksa jumlah node dan tinggi pohon.
4. **Submenu BST, pilihan 1:** masukkan Album ID `2`, Song ID `21`. Hasilnya `BST found: Rain (3:00)`.
5. **BST 0 → menu utama 2 → pilihan 1:** tambahkan lagu ke album `1`, ID `5`, judul `Prelude`, durasi `1:30`. Pilih `0` untuk kembali.
6. **Menu utama 5 → pilihan 3:** pre-order kini menunjukkan root `(1,11)` dengan cabang kiri `(1,5)` dan cabang kanan `(1,12)`.
7. **Submenu BST, pilihan 8:** hapus Album ID `1`, Song ID `11`. Ini menguji penghapusan root dengan dua anak; lagu Dawn juga hilang dari MLL.
8. **Submenu BST, pilihan 1:** cari kembali `(1,11)`. Hasilnya `Song not found in BST.`. Pilihan `2` menunjukkan indeks yang tersisa.
9. **BST 0 → menu utama 1 → pilihan 2:** hapus album `2`, lalu kembali dengan `0`. Buka menu `5 → 7`; semua indeks milik Earth ikut dihapus.
10. **BST 0 → menu utama 0:** program membebaskan memori kedua struktur dan berhenti.


## Ketentuan Implementasi

- ADT MLL dan BST dipisahkan menjadi header dan file implementasi.
- Kedua struktur benar-benar terhubung: insert/delete lagu memperbarui keduanya, dan pencarian lagu memakai BST.
- Daftar album/lagu bukan variabel global aplikasi; data diteruskan melalui parameter.
- Node indeks tidak membebaskan lagu yang dirujuknya. Pemilik lagu adalah MLL.
