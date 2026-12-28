# Kamen Rider Ryuki untuk Nokia E72 / E63 (S60v3) - v0.3

Kode gimnya jalan langsung di prosesor ponsel (bukan emulator). Berkas `.sisx` hanya berisi program; data gim dibaca dari disc milikmu sendiri.

## Memasang
1. Buat folder `Data\ryuki` di kartu memori (jadi `E:\Data\ryuki`).
2. Salin `Kamen Rider Ryuki (Japan).bin` ke folder itu (nama bebas; `.cue` tidak perlu).
3. Pasang `KamenRiderRyuki_S60v3.sisx` (hasil build), buka "Kamen Rider Ryuki", pilih PLAY GAME.

## Tombol (semua bisa diganti di Key Settings)
| Tombol | Fungsi |
|---|---|
| Panah | gerak, menu |
| D atau 7 | Lingkaran: pukul, pilih di menu |
| OK (tengah), S atau 5 | X: tendang, batal di menu |
| E atau 9 | Segitiga: cengkeram / lempar |
| A atau 0 | Kotak: pakai kartu (Advent) |
| R atau 3 | R1: ganti kartu |
| W / Q / T | L1 / L2 / R2 |
| Softkey kiri, P atau Enter | Start |
| Softkey kanan atau C | Select (kembali ke judul dari menu) |
| Tombol panggil atau H | tampilan FPS |
| Spasi, # atau F | jendela STATES (simpan / muat posisi, 3 slot) |
| Backspace | keluar |

Ini gim Jepang: di menu, **Lingkaran = pilih** dan **X = batal**.

## Bahasa
Menu utama > **Language**: ENGLISH (bawaan) atau JAPANESE. Berlaku saat PLAY GAME berikutnya.
Yang tetap Jepang: suara/ucapan, logo judul, baris hak cipta, dan sebagian nama staf di daftar kredit.

## Getar
- Menu utama > **Vibration** ON/OFF, dan di dalam gim: OPTION MODE > VIBRATION.
- **PROFILE OFF**: nyalakan getar di profil ponsel. **CHARGER ON**: lepas charger / kabel USB.

## Menyimpan
- OPTION MODE > MEMORY CARD milik gim: tersimpan di `Data\ryuki\card` (jangan hapus berkas `LIST`).
- Save state hanya cocok dengan versi program yang sama.

## Nokia E63 / E71
Pakai Dithering OFF dan Frame Skip AUTO.

## Belum ada
Mode 2 pemain (butuh pad kedua).

## Kalau ada masalah
Kirim `log.txt` (dan `crash.txt` kalau ada) dari `Data\ryuki`.

## Perubahan v0.2
- Suara berfungsi: musik, ucapan, dan efek. Di v0.1 chip suaranya tidak pernah dihidupkan.
- Save state dari v0.1 tidak bisa dimuat; simpanan kartu memori tetap terbaca.

## Perubahan v0.3
- Semua teks permainan berbahasa Inggris: menu, opsi, kartu memori, cerita Challenge, pesan pertarungan, nama petarung dan kartu, serta penjelasan 64 kartu di galeri.
- Pilihan Language di menu utama. Save state dari v0.2 tidak bisa dimuat; simpanan kartu memori tetap terbaca.
