# Album Musik: Album dan Lagu

Tugas Besar Struktur Data, menggunakan **Multi Linked List (MLL)** dan ditulis dalam **C++17**.

Program konsol untuk mencatat album musik dan lagu di dalamnya. Satu album punya banyak lagu, sedangkan satu node lagu hanya tergabung di satu album. Album dan lagu dicari berdasarkan ID melalui penelusuran linked list.

Versi ini memakai relasi **satu-ke-banyak (Album → Lagu)**. BST dan sistem playlist banyak-ke-banyak belum diimplementasikan.

## Anggota Kelompok

| No | Nama | NIM |
|---|---|---|
| 1 | Naufal Nafiz Fathurrahman | 103032500150 |
| 2 | Gyio Rangga Satria Putra | 103032500149 |
| 3 | Aqila Fathatulayya | 103032540004 |

## Struktur Data

| Struktur | Isi |
|---|---|
| Parent (`Album`) | ID album, judul, artis, tahun rilis, pointer `next`, dan `firstChild` |
| Child (`Lagu`) | ID lagu, judul, durasi dalam detik, dan pointer `next` |
| List utama (`ListAlbum`) | Pointer `first` ke album pertama |

## Fitur

### MLL: album dan lagu

- Tambah album, hapus album beserta lagunya, cari album, dan tampilkan seluruh album.
- Tambah lagu ke album yang tersedia, hapus lagu, cari lagu, dan tampilkan lagu berdasarkan album.
- Tampilkan seluruh album beserta daftar lagunya.
- Tolak ID album duplikat dan ID lagu duplikat di album yang sama.

### Fitur pendukung

- Muat data contoh berupa **3 album dan 5 lagu** ketika daftar masih kosong.
- Validasi input angka, teks kosong, ID, tahun rilis, dan format durasi.
- Kembali dari submenu dengan pilihan `0. Back`.
- Keluar dengan `0. Exit` dan membersihkan alokasi memori. Input yang berakhir (EOF) juga ditangani.

### Aturan input

- ID album, ID lagu, dan tahun rilis harus berupa integer positif.
- Judul dan artis tidak boleh kosong atau hanya berisi whitespace. Spasi di awal dan akhir dihapus.
- Durasi harus berformat `M:SS`, dengan bagian detik dua digit dari `00` sampai `59`.
- Durasi harus lebih dari nol dan tidak melebihi `INT_MAX` detik. `0:00`, `3:60`, dan durasi negatif ditolak.
- Spasi di sekitar durasi diterima, misalnya ` 3:15 `.
- Album tujuan harus tersedia sebelum lagu ditambahkan. ID yang tidak valid atau duplikat ditolak sebelum program meminta detail berikutnya.

## Cara Menjalankan

Butuh compiler C++ yang mendukung **C++17**, g++` dari MinGW/MSYS2 di Windows.

### Windows:

Buka folder proyek, lalu jalankan `run.cmd`. Script mencari compiler, melakukan build, lalu menjalankan program. Untuk memakai hasil build yang sudah tersedia, jalankan `album_lagu.exe` langsung.

### Windows: compile manual

Jalankan dari folder yang berisi `main.cpp` dan `album_mll.cpp`:

```bat
g++ -std=c++17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -static main.cpp album_mll.cpp -o album_lagu.exe
```

Jalankan di Command Prompt:

```bat
album_lagu.exe
```

Atau di PowerShell:

```powershell
.\album_lagu.exe
```

Executable yang disertakan dibangun untuk Windows x64. Build dan pengujian paket ini diverifikasi pada Windows dengan GCC 16.1.0; pengujian Linux/macOS belum dilakukan.

## Menu Program

Program dimulai dengan **daftar kosong**. Pilih menu utama **4** untuk memuat data contoh; data tidak dimuat otomatis.

```text
=== MLL MUSIC ALBUMS AND SONGS ===
1. Manage albums
2. Manage songs
3. Show all
4. Load sample data (3 albums, 5 songs)
0. Exit
```

| Menu utama | Isi |
|---|---|
| `1. Manage albums` | Tambah, hapus, cari, dan tampilkan album |
| `2. Manage songs` | Tambah, hapus, cari, dan tampilkan lagu berdasarkan album |
| `3. Show all` | Tampilkan seluruh album beserta lagunya |
| `4. Load sample data` | Muat 3 album dan 5 lagu jika daftar kosong |
| `0. Exit` | Bersihkan memori dan akhiri program |

Submenu album:

```text
--- MANAGE ALBUMS ---
1. Add album
2. Delete album
3. Find album
4. Show albums
0. Back
```

Submenu lagu:

```text
--- MANAGE SONGS ---
1. Add song
2. Delete song
3. Find song
4. Show songs by album
0. Back
```

### Contoh data awal

Dari sesi baru, pilih menu **4**, kemudian **3**. Berikut bagian keluaran datanya:

```text
[1] Sky - Nara (2024)
  [11] Dawn - 2:25
  [12] Noon - 3:28
[2] Earth - Sora (2025)
  [21] Rain - 3:00
  [22] Rainbow - 3:40
  [23] Night - 3:15
[3] Ocean - Mira (2026)
  No songs yet.
```

Contoh mencari lagu: pilih menu utama **2**, pilihan **3. Find song**, masukkan Album ID **2** dan Song ID **21**:

```text
Found: Rain (3:00)
```

Jika data contoh dimuat ketika daftar belum kosong, program menampilkan:

```text
Sample data can only be loaded when the list is empty.
```

## Skenario Demo

Mulai dari sesi baru. Angka pilihan berikut mengikuti posisi menu yang sedang aktif.

1. **Menu utama 4:** muat data contoh, lalu **menu utama 3** untuk melihat tiga album dan lima lagu. Album Ocean masih kosong.
2. **Menu utama 2 → pilihan 3:** masukkan Album ID `2` dan Song ID `21`. Hasilnya `Found: Rain (3:00)`.
3. **Masih di submenu lagu, pilihan 1:** masukkan Album ID `3`, Song ID `31`, judul `Waves`, dan durasi `4:10`. Program menampilkan `Song added.`.
4. **Submenu lagu, pilihan 4:** masukkan Album ID `3`. Lagu Waves tampil dengan durasi `4:10`.
5. **Submenu lagu, pilihan 2:** masukkan Album ID `2` dan Song ID `21` untuk menghapus Rain. Pilih **4** dengan Album ID `2`; yang tersisa adalah Rainbow dan Night.
6. **Submenu lagu 0 → menu utama 1 → pilihan 3:** masukkan Album ID `2`. Program menampilkan `Found: Earth - Sora (2025)`.
7. **Submenu album, pilihan 2:** masukkan Album ID `2`. Album Earth dan seluruh lagu yang masih dimilikinya dihapus. Pilihan **4** menampilkan Sky dan Ocean.
8. **Submenu album 0 → menu utama 3:** periksa hasil akhir. Earth sudah tidak ada, sedangkan Waves tetap berada di Ocean.
9. **Menu utama 4:** coba muat data contoh lagi. Operasi ditolak karena daftar belum kosong.
10. **Menu utama 0:** program menampilkan `Program finished.` dan berhenti.
