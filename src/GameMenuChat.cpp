// GameMenu v33.32 — v33.31 + LAYOUT dialog Buku Utang SERVER saja (perintah
// Ade 27 Nov 2026 ~15:51 WIB: "buat, jangan rubah yang lain inget", setelah
// preview v11 yang disetujui). HANYA 3 hal layout, dialog CLIENT TIDAK
// disentuh sama sekali:
// (1) Lebar kolom TABEL UTAMA diseimbangkan (total tetap 780): Nama 90,
// Barang 120, Harga 65, Jumlah 55, Total 80, PC 140, Waktu 110, Status 120
// (sebelumnya Barang 304, Harga 40, Jumlah 50, Total 75, PC 80, Waktu 80,
// Status 61). Header kolom tetap "Waktu".
// (2) Seksi "Total per User (BELUM)" dinaikin: label (12,362), ListView
// (12,382) 780x120 (sebelumnya label 392 + list 412 780x92); tombol baris 2
// berakhir y=352 jadi label 362 tidak numpuk. Kolom per-user: Nama 80,
// Total BELUM 140, Rincian 560 (sebelumnya 150/200/430). Isi per-user
// TETAP seperti v33.31.
// (3) Perataan teks: TABEL UTAMA semua kolom rata tengah (header + isi);
// list per-user: Nama tengah (header + isi), Total BELUM + Rincian header
// tengah tapi ISI rata kiri (format kolom LEFT + header di-HDF_CENTER).
// Posisi tabel/summary/tombol TETAP; ukuran dialog tetap 804x520; logika
// hitung total/rincian, data, protokol TIDAK berubah. Perbaikan refresh
// rincian (tambah dari client) TIDAK masuk v33.32 — masih DITAHAN Ade.
// GameMenu v33.3 — v33.2 + TEMA GELAP PENUH (perintah Ade 26 Nov ~11:18 WIB: "ok buat",
// setelah preview tombol + preview icon). Tombol bar atas/bawah owner-draw gelap
// (latar tile, teks terang); title bar + border gelap via DWM immersive dark mode
// (ikut skin); icon baru logo Jink.Net + BUG LAMA DIPERBAIKI: wc.hIcon tidak pernah
// di-set sehingga icon tidak muncul di title bar; scrollbar samping gelap via
// SetWindowTheme DarkMode_Explorer (best-effort). Panel kiri TIDAK disentuh.
// GameMenu v33.1 — v33 + TUTUP-SESUDAH-MAIN GLOBAL (perintah Ade 26 Nov
// ~10:29 WIB: "terlalu ribet, buat global aja ky v29"). Sistem per-client
// v32 (client-settings.txt + dialog "Pengaturan Client") DIHAPUS. Sekarang
// SATU setting global: tutup_sesudah_main= di tampilan.txt server berlaku
// buat SEMUA client (dikirim via HELLO CLOSEAFTER). Checkbox di Pengaturan
// server diaktifkan lagi ("Tutup GameMenu client sesudah game dibuka") dan
// jadi pengatur global; server sendiri tetap TIDAK PERNAH auto-close.
// Buku Utang: field Billing dihapus dari dialog server; "Billing" jadi
// pilihan built-in paling atas di dropdown Barang form client (barang =
// "Billing", kolom billing tetap 0, data utang.txt lama tidak berubah).
// GameMenu v33 — v32 + CACHE DAFTAR GAME DI CLIENT (24 Nov 18:45 WIB, perintah Ade:
// "yang di server ditutup yang client ilang semua"). Penyebab: client TIDAK menyimpan
// daftar dari server — begitu server ditutup, client yang dibuka ulang / klik Muat Ulang
// jatuh ke DB lokal (kosong di client PC) -> game ilang semua. Sekarang client menyimpan
// daftar terakhir yang berhasil diambil dari server ke games_cache.txt di folder Data
// (tiap LIST sukses); kalau server tidak terjangkau (saat start / Muat Ulang), client
// menampilkan daftar terakhir itu (status bar: "dari daftar terakhir"), bukan DB lokal
// kosong. Cover sudah di-cache di covers_cache, jadi poster tetap tampil. Server tetap
// harus dibuka supaya client dapat game baru / update; yang berubah: server ditutup
// tidak lagi mengosongkan menu client.
// GameMenu v32 — v31 + PENGATURAN TUTUP-SESUDAH-MAIN DARI SERVER, PER CLIENT
// 08:01 WIB: "jangan maen sharing", model iCafe: server pegang katalog,
// client ambil daftar dari server). TANPA Windows file sharing (SMB) sama
// sekali — client tidak pernah membuka file di server, semua lewat TCP.
// Satu codebase, dua target build (lihat cara compile di bawah):
//   GameMenuServer.exe — UI sama seperti v29 + listener TCP 0.0.0.0:18899.
//     Database SQLite lokal seperti biasa (db_path= di tampilan.txt tetap
//     berlaku buat DB server sendiri). Listener jalan di thread sendiri;
//     semua akses SQLite diserialisasi pakai CRITICAL_SECTION (g_dbCs +
//     DbLock di tiap fungsi DB; CRITICAL_SECTION itu rekursif jadi DbLock
//     bersarang di thread yang sama aman). sqlite3.o tetap THREADSAFE=0 —
//     aman karena TIDAK ADA dua thread yang menyentuh handle SQLite yang
//     sama secara bersamaan: semua sudah dikunci. Tiap koneksi ditangani
//     thread sendiri, socket selalu ditutup (client putus / timeout 10 dtk /
//     perintah selesai), log koneksi ke GameMenu.log. Status bar nunjukin
//     "Server aktif: port 18899" kalau listener jalan.
//   GameMenuClient.exe — UI sama, tapi sumber data UTAMA = server lewat
//     TCP (server= di tampilan.txt, default 192.168.1.2; port= default
//     18899). Saat start, minta LIST ke server; kalau server tidak
//     terjangkau, FALLBACK ke daftar terakhir (games_cache.txt, v33), lalu ke
//     database lokal seperti v29 (menu tetap jalan).
//     Cover diambil dari server (COVER) dan di-cache di folder covers_cache
//     di sebelah exe + memori. Tiap game dibuka, client kirim PLAYED ke
//     server (konek baru, timeout ~2 dtk, fire-and-forget; kalau gagal,
//     status bar cukup bilang statistik tidak terkirim dan game tetap jalan).
//     Edit Game + drag&drop tambah game + pengaturan Database + Reset
//     Statistik DINONAKTIFKAN di client (khusus server) — katalog cuma
//     diurus di server. Dialog Statistik di client re-fetch LIST dulu.
// GameMenu v32 — v31 + PENGATURAN TUTUP-SESUDAH-MAIN DARI SERVER, PER CLIENT
// (DIGANTI v33.1: per-client dihapus, jadi SATU setting GLOBAL — lihat header
// v33.1 di atas. Server kirim nilai global tutup_sesudah_main= ke semua
// client via HELLO CLOSEAFTER; client pakai nilai server selama terhubung,
// kalau tidak terhubung pakai tutup_sesudah_main= lokal seperti v31.
// Server tetap TIDAK PERNAH auto-close.)
// GameMenu v31 — v30 + TUTUP MENU SESUDAH GAME DIBUKA (perintah Ade 23 Nov
// 09:19 WIB: "begitu klik game di game menu langsung close game menunya,
// terus bikin juga buat pengaturan biar bisa seting kalau klik game mau
// close apa engga"). Setting baru tutup_sesudah_main= di tampilan.txt
// (default 1 = NYALA kalau key tidak ada). CLIENT saja: sesudah game
// berhasil dibuka DAN laporan PLAYED sudah terkirim (atau percobaan
// kirimnya selesai, timeout ~2 dtk dihormati) / statistik lokal sudah
// dicatat, menu ditutup programatik — game yang dibuka TETAP jalan.
// Tutup programatik ini melewati kunci tutup=0 (kunci hanya memblokir
// user klik X, bukan close dari program) via flag g_forceClose di WM_CLOSE.
// SERVER tidak pernah auto-close (jalur auto-close client-only) — kalau
// server ketutup, listener TCP mati dan semua client putus. Sejak v33.1
// checkbox server justru pengatur GLOBAL buat semua client. Pengaturan
// dialog: checkbox baru di bawah "GameMenu bisa ditutup (tombol X)".
// PROTOKOL (teks per baris, akhiri \n; \t dan newline di nama game diganti
// spasi waktu kirim; satu koneksi boleh dipakai buat beberapa perintah):
//   Client kirim HELLO -> server balas HELLO GameMenuServer 30 CLOSEAFTER=n MINIMIZE=m QUEUE=q ONEGAME=o DRIVELOCK=X PWHAS=p
//     (v33.1: CLOSEAFTER n = 0/1, nilai GLOBAL tutup_sesudah_main= dari tampilan.txt server;
//     v33.13: MINIMIZE m = 0/1, nilai GLOBAL minimize_sesudah_main= dari tampilan.txt server;
//     client lama mengabaikan token tambahan ini; server lama tidak mengirimnya)
//   Client kirim LIST -> server balas satu baris per game:
//     GAME <id>\t<name>\t<category>\t<target>\t<cover>\t<params>\t<favorite>\t<plays>
//     lalu baris END
//   Client kirim PLAYED <id> -> server UPDATE plays=plays+1, balas
//     OK <plays-baru> atau ERR
//   Client kirim COVER <basename> -> server balas COVER <ukuran-byte> +
//     byte mentah file cover dari folder covers server, atau ERR. Nama file
//     yang mengandung \ / atau .. ditolak (hanya basename).
//   Client kirim HARGA -> server balas HARGA <ukuran-byte> + byte mentah
//     harga.txt dari folder server (0 = file tidak ada/kosong, client
//     menampilkan placeholder), atau ERR.
//   Client kirim PENGUMUMAN_TXT -> server balas PENGUMUMAN_TXT <ukuran-byte>
//     + byte mentah pengumuman.txt (teks utuh, baris baru dipertahankan —
//     beda dari PENGUMUMAN yang diratakan satu baris buat ticker).
//   Client kirim QRIS -> server balas QRIS <ukuran-byte> + byte mentah
//     qris.png (fallback qris.jpg/qris.jpeg), 0 = tidak ada file.
//   (v33.20: panel kiri client — QRIS/HARGA/PENGUMUMAN — diambil dari server
//     di koneksi refresh berkala yang sama dengan QUEUE_LIST/PENGUMUMAN/
//     KECUALI1_LIST; server mati = pakai data panel terakhir.)
//   Perintah tidak dikenal -> ERR.
// KONFIG tampilan.txt (baru): server= (default 192.168.1.2, khusus
// client), port= (default 18899; server pakai buat listen, client buat
// konek; kosong / bukan angka / di luar 1-65535 -> default),
// tutup_sesudah_main= (default 1 kalau key tidak ada; GLOBAL buat semua
// client, diatur dari server; server sendiri tidak pernah auto-close).
// Catatan: game .exe lokal cuma jalan di client kalau path-nya sama dengan
// di server (misal F:\Game\... ada di client juga); game Roblox/URL jalan
// di semua client. Cover yang sudah di-cache tidak diunduh ulang — hapus
// folder covers_cache di client kalau poster di server diganti.
// GameMenu v29 — v28 + FIX HITUNGAN MAIN TIDAK MASUK STATISTIK (koreksi Ade
// 17:36: "bukan resetnya yang ga jalan tapi klient udah klik beberapa kali
// game tapi tidak masuk di statistik"). Penyebabnya SAMA kayak reset v28:
// hasil UPDATE plays=plays+1 tidak dicek — kalau database tidak bisa ditulis
// (folder server read-only buat client), klik game berkali-kali pun tidak
// tercatat; memori naik tapi database tidak. Sekarang kalau gagal, status bar
// langsung bilang "statistik GAGAL dicatat (database tidak bisa ditulis...)"
// dan dicatat di GameMenu.log (baris STAT GAGAL). Dialog Statistik juga
// sekarang menampilkan database mana yang dipakai di bawah (server / lokal),
// biar ketahuan kalau client ternyata pakai database lokal sendiri.
// GameMenu v28 — v27 + (1) FIX RESET STATISTIK: reset tidak jalan di client
// (permintaan Ade 17:31: "ga jalan, di klient udah beberapa kali klik tetap
// segitu aja terus"). Penyebab: hasil UPDATE plays=0 tidak dicek — kalau
// database tidak bisa ditulis (misal folder server read-only buat client),
// reset gagal diam-diam dan daftar tetap segitu. Sekarang kalau gagal muncul
// pesan jelas (cek izin tulis folder server / kunci client lain). (2) STATISTIK
// BEBAS DILIHAT: tombol Statistik tidak minta password lagi; yang pakai
// password cuma tombol Reset Semua di dalam dialog Statistik.
// GameMenu v27 — v26 + FIX KEDIP PAS SCROLL: bar atas/bawah diam, tidak kedip
// (permintaan Ade 16:58: "slider atas dan bawah bisa tidak kalau scroll naik
// turun tidak berkedip seperti tanggal dan jam hanya diam tidak berkedip").
// Penyebab: jendela utama tanpa WS_CLIPCHILDREN + tanpa WM_ERASEBKGND, dan
// tiap scroll invalidate SELURUH jendela — gambar buffer ketimpa di atas
// kontrol bar atas/bawah lalu kontrolnya gambar ulang, jadi kedip. Tanggal/
// jam tidak kedip karena digambar langsung di buffer. Sekarang: (1) jendela
// pakai WS_CLIPCHILDREN, (2) WM_ERASEBKGND return 1 (tidak hapus background),
// (3) scroll cuma invalidate area grid, bar atas/bawah tidak disentuh.
// GameMenu v26 — v25 + FIX SCROLL: poster dipotong pas di batas area grid
// (permintaan Ade 16:49: "bila di scroll ke atas bawah menutupi poster game").
// Penyebab: tile yang setengah keliatan di bawah digambar utuh sampai masuk
// area bar bawah, jadi pas scroll poster ketutupan slider/tombol Statistik/
// Pengaturan. Sekarang area gambar di-clip ke viewport grid (SetClip) —
// poster berhenti pas di garis bar bawah, tidak ada lagi yang ketutupan.
// GameMenu v25 — v24 + (1) FIX HAPUS: game yang dihapus TIDAK balik lagi
// (permintaan Ade 15:43: "ini knp ga bisa di apus, diapus ada lagi").
// Penyebab: tiap tabel kosong di-seed ulang dari games.txt. Sekarang seed
// cuma SEKALI seumur database (tabel meta, flag seeded=1). (2) SERVER/
// CLIENT: pengaturan folder database (db_path= di tampilan.txt, ada di
// dialog Pengaturan) — isi folder share server (misal \\SERVER\GameMenu)
// biar semua client pakai SATU games.db: setting/nambah game cukup sekali
// di server, client tinggal pakai (client di-freeze pun aman, database di
// server). Covers ikut folder database. Kalau server tidak bisa dibuka,
// fallback database lokal + pesan peringatan. (3) Edit Game (klik kanan)
// sudah edit-di-tempat: ubah game tidak perlu hapus lalu tambah lagi.
// v24 diarsip jadi GameMenu-v24.cpp.
// Compile v32 (MinGW cross, SEMUA static; -lws2_32 baru buat WinSock):
//   Server: x86_64-w64-mingw32-g++ -O2 -mwindows -static-libgcc -static-libstdc++ -DGAMEMENU_SERVER -o GameMenuServer.exe GameMenu.cpp sqlite3.o gamemenu.res -lgdiplus -lshell32 -lversion -lcomctl32 -lole32 -lws2_32
//   Client: x86_64-w64-mingw32-g++ -O2 -mwindows -static-libgcc -static-libstdc++ -DGAMEMENU_CLIENT -o GameMenuClient.exe GameMenu.cpp sqlite3.o gamemenu.res -lgdiplus -lshell32 -lversion -lcomctl32 -lole32 -lws2_32
//   (sqlite3.o dari: gcc -O2 -DSQLITE_THREADSAFE=0 -c sqlite/sqlite3.c -o sqlite3.o; gamemenu.res dari: windres gamemenu.rc -O coff -o gamemenu.res)
// Compile v32 TANPA STATIC (perintah Ade 24 Nov 2026 "ilangin statiknya"):
//   Sama seperti di atas tapi TANPA -static-libgcc -static-libstdc++.
//   Exe jadi ~380 KB lebih kecil, TAPI butuh 3 DLL MinGW di folder yang
//   sama dengan exe: libstdc++-6.dll + libgcc_s_seh-1.dll +
//   libwinpthread-1.dll (dari ~/workspace/mingw; WAJIB di-strip dulu —
//   libstdc++-6.dll mentah 26,8 MB, sesudah strip 2,2 MB).
//   Zip hasil: GameMenu-v32-nostatic-server-client.zip.
#include <winsock2.h> // HARUS sebelum windows.h (kalau tidak, winsock.h lama ikut)
#include <ws2tcpip.h>
#include <windows.h>
#include <ole2.h> // PROPID buat gdiplus.h (MinGW)
#include <shellapi.h>
#include <shlobj.h> // SHBrowseForFolderA (pilih folder database)
#include <commdlg.h> // GetOpenFileNameA
#include <commctrl.h> // trackbar (slider Perbesaran)
#include <dwmapi.h>  // v33.3: DwmSetWindowAttribute (title bar gelap)
#include <uxtheme.h> // v33.3: SetWindowTheme (scrollbar gelap, best-effort)
#include <richedit.h> // v33.6: RichEdit20A buat Cari Game (EM_SETBKGNDCOLOR + EM_SETCHARFORMAT)
#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
// v33.12: nilai LAMA DWMWA_USE_IMMERSIVE_DARK_MODE (Win10 1809-1909).
// MinGW dwmapi.h tidak mendefinisikan atribut ini sama sekali, jadi kedua
// nilai ditulis eksplisit di sini.
#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE_OLD
#define DWMWA_USE_IMMERSIVE_DARK_MODE_OLD 19
#endif
#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif
#ifndef DWMWA_CAPTION_COLOR
#define DWMWA_CAPTION_COLOR 35
#endif
#include <tlhelp32.h> // ToolHelp32 (monitor proses 1-game)
#include <gdiplus.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <cstdarg> // v39 addf save_tampilan
#include <map>
#include <mutex> // v53 cache baca config terkunci
#include <io.h> // v54 _open_osfhandle fallback tmpfile %TEMP%
#include <fcntl.h> // v54 _O_BINARY
#include "sqlite/sqlite3.h"

using namespace Gdiplus;

#define ID_CAT     101
#define ID_SEARCH  102
#define ID_SKIN    103
#define ID_LOCK    104
#define ID_RELOAD  105
// kontrol bar bawah (Perbesaran + tombol Pengaturan)
#define ID_ZOOM    601
#define ID_SET     606
#define ID_STAT    607 // tombol Statistik (bebas dilihat; Reset di dalamnya pakai password)
#define ID_QUEUE   608 // tombol Antrean PC (bar bawah, v33)
#define ID_UTANG   609 // tombol Buku Utang (bar bawah, v33)
#define IDM_EDIT   200
#define IDM_RENAME 201
#define IDM_CAT    202
#define IDM_DELETE 203
// kontrol dialog Edit Game
#define ED_ID      301
#define ED_CAT     302
#define ED_NAME    303
#define ED_PATH    304
#define ED_BROWSE  305
#define ED_PARAMS  306
#define ED_SIZE    307
#define ED_VER     308
#define ED_DATE    309
#define ED_FAV     310
#define ED_POSTER  311
#define ED_ICON    312
#define ED_SAVE    313
// kontrol dialog Pengaturan Proteksi
#define PD_ACTIVE  401
#define PD_LIST    402
#define PD_NEW     403
#define PD_ADD     404
#define PD_DEL     405
#define PD_REDIRECT 406
#define PD_KILL0   407
#define PD_KILL1   408
#define PD_COUNT   409
#define PD_LAST    410
#define PD_SAVE    411
// kontrol dialog Pengaturan (semua pengaturan di satu tempat)
#define ST_ZOOM    701
#define ST_ZOOMPCT 702
#define ST_W       703
#define ST_H       704
#define ST_SKIN0   705
#define ST_SKIN1   706
#define ST_PROT    707
#define ST_PROTSET 708
#define ST_SAVE    709
// kontrol password di dialog Pengaturan
#define ST_PWSAVE  710
#define ST_PW1     711
#define ST_PW2     712
#define ST_PWSTATUS 713
// kontrol background di dialog Pengaturan
#define ST_BG      714
#define ST_BGDEF   715
// kontrol kunci tutup GameMenu di dialog Pengaturan
#define ST_CLOSE   716
// kontrol "tutup sesudah main" (v31) di dialog Pengaturan
#define ST_CLOSEAFTER 724
// kontrol gambar background di dialog Pengaturan
#define ST_BGIMG   717
// kontrol Terapkan di dialog Pengaturan
#define ST_APPLY   718
// kontrol lebar/tinggi gambar background di dialog Pengaturan
#define ST_BGW     719
#define ST_BGH     721
// kontrol Database (server/client) di dialog Pengaturan
#define ST_DB      722
#define ST_DBSET   723
// kontrol Reset di dialog Statistik
#define ST_RESET   720
// kontrol tab di dialog Pengaturan (port v29-tab; ID 724 tabrakan
// dengan ST_CLOSEAFTER v33, jadi dinomori ulang 732-739)
#define ST_TAB       732 // tab control di dialog Pengaturan
#define ST_PANELW    733
#define ST_PANELQR   734
#define ST_PANELQRIS 735
#define ST_PANELHARGA 736
#define ST_PANELUMUM 737
#define ST_PANELBUKA 738
#define ST_MAXIMAL   739 // checkbox "Buka maximize" (Tab 3 Panel Kiri)
// kontrol keamanan baru di Tab 2 Proteksi (v33)
#define ST_DRIVELOCK 741 // checkbox "Kunci drive game di client (server tidak dikunci)"
#define ST_DRIVELETTER 742 // edit huruf drive yang dikunci
#define ST_ONEGAME   743 // checkbox "Cuma 1 game yang jalan (berlaku semua client)"
#define ST_TICKER    744
#define ST_TICKERTXT 862 // v32 kotak isi teks berjalan dekat checkbox (tab Umum) // checkbox "Tampilkan teks berjalan" (Tab 4 Umum; v33.16: dikembalikan, label tanpa "antrean")
#define ST_MINIMIZE  745 // checkbox "Minimize ke taskbar saat game diklik" (Tab 4 Umum, v33.13)
#define ST_CHATON    746 // checkbox "Chat aktif" saklar ON/OFF chat gabungan (Tab Chat, v15)
#define ST_JUDUL 750
#define ST_HARGA 751
#define ST_UMUMTXT 752
#define ST_QRISFILE 753
#define ST_DAFTARGAME 754
#define ST_KECUALI 755
#define ST_KATABLOKIR 756
#define ST_KATATAMBAH 757
#define ST_REDIRECT 758
#define ST_KILL 759
#define ST_LOCKFILES 760
#define ST_UNLOCKFILES 761
#define ST_LOCKSTATUS 762
// ST_BARANG 763: v26 kotak Barang Tagihan tab Database dihapus (cukup tab Tagihan)
// ST_AKUN/ST_PENDING 764-767: v29 form akun + persetujuan tab Database dihapus (cukup dialog Kelola Akun)
#define ST_COVERS 768
#define ST_COVERS_OPEN 769
#define ST_KATEGORI 770
#define ST_GAMESINFO 771
#define ST_MODE 772
#define ST_SERVERIP 773
#define ST_PORT 774
#define ST_INBOXPORT 775
#define ST_NAMAPC 776
#define ST_PCNAMA 777
#define ST_TOKEN 778
#define ST_CHATID 779
#define ST_OPERATOR 780
#define ST_CALLINT 781
#define ST_TAG_FMT0 782
#define ST_TAG_FMT1 783
#define ST_TAG_ICON 784
#define ST_TAG_DATE 785
#define ST_TAG_PC 786
#define ST_TAG_LAMBANG 787
#define ST_UTANGPATH 788
#define ST_TAG_EMOJI_ORANG 789 // v19 kotak ikon orang tab Tagihan
#define ST_TAG_EMOJI_TGL 800   // v19 kotak ikon kalender
#define ST_TAG_EMOJI_PC 812    // v19 kotak ikon komputer
#define ST_TAG_EMOJI_LAIN 813  // v19 kotak ikon barang lain
#define ST_UTANG_BROWSE 814    // v20 tombol Cari di ujung path Tagihan
#define ST_COVERS_BROWSE 815   // v20 tombol Cari di ujung folder covers
#define ST_BGIMG_PATH 816      // v20 kotak nama file gambar latar
#define ST_QRIS_PATH 817       // v20 kotak path gambar QRIS
#define ST_TOKEN_DEL 856 // v23 hapus token+chat id
#define ST_TAG_EMOJI_PICK_ORANG 857 // v24 tombol Pilih di sebelah Ikon orang
#define ST_TAG_EMOJI_PICK_TGL   858 // v24 tombol Pilih di sebelah Ikon kalender
#define ST_TAG_EMOJI_PICK_PC    859 // v24 tombol Pilih di sebelah Ikon komputer
#define ST_TAG_EMOJI_PICK_LAIN  860 // v24 tombol Pilih di sebelah Ikon barang lain
#define ST_EMOJI_PICK0 820    // v22 tombol pemilih emoji tab Tagihan (820..930, grid dihapus v25)
#define ST_TAG_LAMBANG_PICK 861 // v25 tombol Pilih emoji lambang (popup scroll)
#define ST_IMPEXP0 940 // v26 impor/ekspor txt daftar: 940+2*i impor, 941+2*i ekspor (i: 0 kata,1 kata tambahan,2 daftar 1-game,3 kecuali,4 kategori,5 mapping PC,6 lambang)
#define EMOJI_PICK_N 111 // v24 36 awal + 75 makanan/minuman, popup+grid scroll
// ST_AKUN_* 790-796: v29 form akun tab Database dihapus (cukup dialog Kelola Akun)
#define ST_KAT_PILIH 797 // combobox pilihan kategori baku (tab Database, v18)
#define ST_KAT_TAMBAH 798
#define ST_KAT_HAPUS 799
// timer baru (timer 1 sudah dipakai proteksi + jam)
#define IDT_MONITOR  2 // monitor 1-game + refresh antrean berkala (3 dtk)
#define IDT_TICKER   3 // geser teks berjalan (50 ms)
// kontrol dialog Antrean PC
#define QU_NAME      801
#define QU_PC        802
#define QU_JOIN      803
#define QU_LIST      804
#define QU_RELOAD    805
#define QU_LEAVE     806
#define QU_CLOSE     807
#define QU_CALL      808
#define QU_DEL       809
#define QU_CLEAR     810
#define QU_MINE      811 // label status "Terakhir ditambah" (server, dialog Antrean PC)
// kontrol dialog Buku Utang (client)
#define UT_NAME      901
#define UT_BARANG    902
#define UT_HARGA     903
#define UT_JUMLAH    904
#define UT_TOTAL     905
#define UT_KIRIM     906
#define UT_LIST      907
#define UT_LOGOUT    908
#define UT_CLOSE     909
#define UT_LOGIN_NAME 910
#define UT_LOGIN_PW  911
#define UT_LOGIN_OK  912
#define UT_LOGIN_CANCEL 913
#define UT_RELOAD    914 // tombol "Muat Ulang" (client)
#define UT_LOGIN_REG 915 // v33.30: tombol "Daftar Akun Baru" di dialog login (client)
// kontrol dialog Buku Utang (server / operator)
#define UT_SRV_LIST  920
#define UT_SRV_LUNAS 921
#define UT_SRV_DEL   922
#define UT_SRV_RELOAD 923
#define UT_SRV_CLOSE 924
#define UT_SRV_AKUN  925
#define UT_SRV_BARANG 926
#define UT_SRV_BAYAR  927 // v33.24: tombol Bayar Sebagian (server)
#define UT_SRV_TOTAL 927
#define UT_SRV_DELALL 928 // v33.28: tombol "Hapus Semua" (server, per nama user)
#define UT_SRV_ADD    929 // v33.28: tombol "Tambah Utang" (server)
#define UT_SRV_FILTER 930 // v33.28: dropdown filter User (server)
#define TU_NAME       931 // v33.28: dialog Tambah Utang — EDIT Nama
#define TU_BARANG     932 // v33.28: dialog Tambah Utang — COMBOBOX Barang
#define TU_HARGA      933 // v33.28: dialog Tambah Utang — EDIT Harga
#define TU_JUMLAH     934 // v33.28: dialog Tambah Utang — EDIT Jumlah
#define TU_TOTAL      935 // v33.28: dialog Tambah Utang — STATIC Total
// kontrol dialog Daftar Akun (client, v33.30)
#define RG_NAME       936 // dialog Daftar Akun — EDIT Username
#define RG_PW         937 // dialog Daftar Akun — EDIT Password (*)
#define RG_PW2        938 // dialog Daftar Akun — EDIT Ulangi Password (*)
#define RG_OK         939 // dialog Daftar Akun — tombol Daftar
#define RG_CANCEL     940 // dialog Daftar Akun — tombol Batal
// kontrol dialog Kelola Akun (server)
#define AK_LIST      941
#define AK_NAME      942
#define AK_PW        943
#define AK_ADD       944
#define AK_RESET     945
#define AK_TOGGLE    946
#define AK_DEL       947
#define AK_CLOSE     948
#define AK_SETUJU    949 // v33.30: tombol "Setujui" permintaan pendaftaran (server)
#define AK_TOLAK     950 // v33.30: tombol "Tolak" permintaan pendaftaran (server)
// kontrol dialog Daftar Barang (server)
#define BR_LIST      951
#define BR_NAME      952
#define BR_ADD       953
#define BR_RENAME    954
#define BR_DEL       955
#define BR_CLOSE     956

#define TOP_H    46
#define STATUS_H 26
#define MARGIN   12
#define GAP      10
#define TILE_NAME 28
#define BOTTOM_H 28 // bar bawah: slider Perbesaran + tombol Pengaturan (diperkecil v10)
#define TICKER_H 22 // tinggi strip teks berjalan pengumuman (v33; bacaan antrean dihapus v33.14)
#define MAX_GAMES 500

enum { G_ROBLOX, G_EXE, G_URL };

struct Game {
    int id = 0;
    std::string name, cat, target, cover, params;
    int type = G_ROBLOX;
    int favorite = 0;
    int plays = 0; // berapa kali dibuka (buat Statistik)
    Bitmap* bmp = nullptr;
    // v12: cache cover hasil scale persis ukuran tile. Bukti log DIAG
    // PC-09 13 Des 2026 19:31: PAINT 1087x641 durasi 437ms karena tiap
    // restore/aktivasi semua cover di-scale ulang GDI+ dari bitmap asli.
    // Cache dibuat sekali, invalid kalau sumber/ukuran tile berubah
    // (daftar game/zoom/lebar/tinggi berubah -> ukuran/sumber beda).
    Bitmap* bmpScaled = nullptr;
    Bitmap* scaledSrc = nullptr;
    int scaledW = 0, scaledH = 0;
};

struct Pal {
    Color bg, topbar, status, tile, nameBg, nameTx, headTx, border, accent, placeTx;
};

static Pal palDark() {
    Pal p;
    p.bg      = Color(255, 26, 30, 38);
    p.topbar  = Color(255, 18, 22, 30);
    p.status  = Color(255, 14, 17, 24);
    p.tile    = Color(255, 44, 52, 66);
    p.nameBg  = Color(255, 34, 40, 52);
    p.nameTx  = Color(255, 235, 238, 245);
    p.headTx  = Color(255, 200, 208, 220);
    p.border  = Color(255, 60, 68, 86);
    p.accent  = Color(255, 47, 123, 255);
    p.placeTx = Color(255, 160, 170, 190);
    return p;
}
static Pal palLight() {
    Pal p;
    p.bg      = Color(255, 238, 240, 244);
    p.topbar  = Color(255, 225, 228, 233);
    p.status  = Color(255, 215, 218, 224);
    p.tile    = Color(255, 255, 255, 255);
    p.nameBg  = Color(255, 245, 246, 248);
    p.nameTx  = Color(255, 30, 34, 42);
    p.headTx  = Color(255, 60, 66, 78);
    p.border  = Color(255, 200, 205, 214);
    p.accent  = Color(255, 47, 123, 255);
    p.placeTx = Color(255, 120, 128, 142);
    return p;
}

static std::vector<Game> g_games;
static std::vector<int> g_view;
static std::string g_search = "", g_cat = "All Game";
// v33 (Plus): pilihan kategori dari SERVER (client cache hasil
// KATEGORI_LIST). Dulu client cuma baca kategori.txt lokal yang
// kosong, jadi kategori pilihan server tidak pernah tampil di
// dropdown client. Server tidak memakai cache ini.
static std::vector<std::string> g_kategoriServer;
static std::string g_msg = "Siap.";
static int g_skin = 0; // 0 gelap, 1 terang
static int g_baseW = 150, g_baseH = 150, g_zoom = 100; // ukuran dasar poster (px) + perbesaran (%)
static int g_canClose = 1; // 1 = GameMenu bisa ditutup (tombol X), 0 = dikunci
static int g_closeAfterPlay = 1; // v33.1 GLOBAL: 1 = tutup menu sesudah game dibuka (server: buat semua client; client: lokal kalau tidak konek), 0 = menu tetap terbuka. Server sendiri tidak pernah auto-close.
static int g_minimizeAfterPlay = 1; // v33.13 GLOBAL: 1 = minimize menu ke taskbar sesudah game dibuka (server: buat semua client; client: lokal kalau tidak konek), 0 = menu tetap tampil. Default 1 (Ade yang minta). Server sendiri tidak pernah auto-minimize.
static bool g_forceClose = false; // v31: tutup programatik (auto-close) — lewati kunci tutup=0 di WM_CLOSE
static bool g_bgCustom = false; // background custom (kalau true, pakai g_bgColor bukan warna skin)
static COLORREF g_bgColor = RGB(27, 27, 47);
static bool g_bgImage = false; // background gambar (kalau true, gambar menang atas warna)
static char g_bgImageFile[MAX_PATH] = ""; // nama file gambar di sebelah exe (misal background.jpg)
static int g_bgW = 100, g_bgH = 100; // ukuran gambar background (lebar x tinggi, %; 100 = menuhin layar)
static Bitmap* g_bgBmp = nullptr;
static int tile_w() { return g_baseW * g_zoom / 100; }
static int tile_img() { return g_baseH * g_zoom / 100; }
static int tile_h() { return tile_img() + TILE_NAME; }
static int g_scroll = 0, g_cols = 7, g_hover = -1;
static HWND g_hwnd, hCat, hSearch, hSkin, hLock, hReload;
// v7 anti-kedip: isi frame berubah sejak paint penuh terakhir?
// Paint penuh dari Windows (restore/aktivasi) tanpa perubahan isi
// cukup blit cache, tanpa redraw tile+child sama sekali.
static bool g_frameDirty = true;
static void invalidate_full(HWND h) { g_frameDirty = true; if (h) InvalidateRect(h, NULL, FALSE); }
static HWND hZoom, hSet, hStat;
static HWND hQueue, hUtang; // v33: tombol Antrean PC + Buku Utang (bar bawah)

// ---- v33.3: tema gelap penuh (tombol + title bar + scrollbar) ----
static HBRUSH g_hCtlBrush = NULL; // brush latar kontrol edit/combo, ikut skin
static HBRUSH g_hTopBrush = NULL; // v33.7: brush latar label bar atas (warna topbar, ikut skin)
static void update_ctl_brushes() { // panggil tiap ganti skin
    if (g_hCtlBrush) { DeleteObject(g_hCtlBrush); g_hCtlBrush = NULL; }
    if (g_hTopBrush) { DeleteObject(g_hTopBrush); g_hTopBrush = NULL; }
    Pal P = g_skin ? palLight() : palDark();
    g_hCtlBrush = CreateSolidBrush(RGB(P.tile.GetR(), P.tile.GetG(), P.tile.GetB()));
    g_hTopBrush = CreateSolidBrush(RGB(P.topbar.GetR(), P.topbar.GetG(), P.topbar.GetB()));
}
// ---- v33.8: FALLBACK title bar standar DWM (custom title bar v33.5 DICABUT) ----
// Akar masalah (screenshot Ade 26 Nov 13:22 WIB, analisis pixel): strip atas
// jendela client PUTIH (255,255,255), padahal field sudah gelap + teks terbaca.
// Custom title bar v33.5 (tanpa WS_CAPTION, gambar sendiri via WM_NCPAINT)
// TIDAK TAMPIL di mesin Ade - DWM Win10/11 menimpa gambar WM_NCPAINT (risiko
// ini sudah dicatat builder v33.5 di notes-v33.5, tapi tetap kejadian). Tanpa
// WS_CAPTION, DWMWA_USE_IMMERSIVE_DARK_MODE + DWMWA_CAPTION_COLOR juga tidak
// punya caption untuk digelapkan (no-op) - jadi strip atas cuma bisa putih.
// Perbaikan: kembali ke title bar standar Windows (WS_CAPTION, lihat
// CreateWindow) + gelapkan via DWM (apply_window_dark_mode, cara v33.3 yang
// sudah terbukti jalan di mesin Ade - Ade tidak pernah komplain title bar
// putih di v33.3/v33.4). Konsekuensi: patch tile di belakang logo+judul
// HILANG (tidak bisa patch sebagian title bar standar); yang penting title
// bar GELAP, bukan putih. Icon + judul tetap tampil (wc.hIcon + WM_SETICON
// v33.3). Drag + tombol + resize kembali ditangani Windows (DefWindowProc).

// ---- v33.6: hSearch = RichEdit20A single-line (lihat refresh_topbar_colors) ----
// v33.5 mengubah Cari Game jadi combobox editable owner-draw karena
// WM_CTLCOLOREDIT "terbukti tidak mewarnai EDIT". Ternyata EM_SETBKGNDCOLOR
// adalah pesan RichEdit (richedit.h) — TIDAK ADA di EDIT biasa (compile
// gagal kalau dipakai ke EDIT). v33.6 memakai RichEdit20A: latar via
// EM_SETBKGNDCOLOR + teks via EM_SETCHARFORMAT (keduanya langsung ke kontrol,
// tanpa WM_CTLCOLOREDIT). Dropdown kosong dihapus (Ade: ga kepake).
// EN_CHANGE diaktifkan via EM_SETEVENTMASK ENM_CHANGE.
// ---- v33.5: field dropdown + input Cari Game BENAR-BENAR gelap ----
// WM_CTLCOLOREDIT v33.3 terbukti TIDAK mewarnai field (screenshot Ade 12:03 WIB:
// field putih + teks gelap). Combo DROPDOWNLIST: field digambar sistem (putih),
// satu-satunya cara andal = owner-draw. EDIT Cari Game: diganti jadi combobox
// editable owner-draw (CBS_DROPDOWN) — EM_SETBKGNDCOLOR saja berisiko teks hitam
// di atas gelap karena warna teks bergantung pada WM_CTLCOLOREDIT yang sama.
// Panah dropdown tetap digambar sistem (Ade: "bukan panah tapi kolomnya").
// Gambar item combobox owner-draw (field + daftar): latar tile, teks terang.
// ODS_COMBOBOXEDIT = yang digambar adalah field (bukan item daftar).
// v33.7 (REGRESI v33.5 — teks field tampil ACAK "ðe0÷ôl"/"¨CO÷ôl"):
// Akar penyebab: combo owner-draw (CBS_OWNERDRAWFIXED) dibuat TANPA
// CBS_HASSTRINGS, padahal item ditambah sebagai string via CB_ADDSTRING.
// Tanpa CBS_HASSTRINGS, CB_GETLBTEXT tidak mengembalikan string item dengan
// benar (isi buffer jadi sampah) — itulah teks acaknya. Perbaikan:
//  (1) CBS_HASSTRINGS ditambahkan saat combo dibuat (lihat WM_CREATE);
//  (2) teks field diambil deterministik via CB_GETCURSEL + CB_GETLBTEXT dan
//      Divalidasi (return CB_ERR / panjang tidak wajar / ada byte bukan
//      ASCII printable -> dianggap gagal); kalau gagal, fallback ke state
//      aplikasi sendiri (g_cat untuk Kategori, "Gelap"/"Terang" untuk Skin)
//      yang SELALU benar — jadi teks sampah tidak pernah tergambar;
//  (3) font = font kontrol itu sendiri (WM_GETFONT), bukan DEFAULT_GUI_FONT.
// Validasi teks: hanya ASCII printable (0x20-0x7E) yang boleh digambar.
static bool combo_text_ok(const char* s, int len) {
    if (len <= 0 || len >= 256) return false;
    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c < 0x20 || c > 0x7E) return false; // bukan ASCII printable -> sampah
    }
    return true;
}
static void draw_dark_combo_item(LPDRAWITEMSTRUCT d) {
    Pal P = g_skin ? palLight() : palDark();
    HDC hdc = d->hDC;
    RECT rc = d->rcItem;
    bool isField = (d->itemState & ODS_COMBOBOXEDIT) != 0;
    bool selected = (d->itemState & ODS_SELECTED) != 0;
    bool disabled = (d->itemState & ODS_DISABLED) != 0;
    // field: selalu tile (jangan highlight walau fokus — samain tombol).
    // item daftar: terpilih = border (highlight halus).
    COLORREF bg;
    if (isField) bg = RGB(P.tile.GetR(), P.tile.GetG(), P.tile.GetB());
    else bg = selected ? RGB(P.border.GetR(), P.border.GetG(), P.border.GetB())
                       : RGB(P.tile.GetR(), P.tile.GetG(), P.tile.GetB());
    COLORREF tx = disabled ? RGB(P.placeTx.GetR(), P.placeTx.GetG(), P.placeTx.GetB())
                           : RGB(P.nameTx.GetR(), P.nameTx.GetG(), P.nameTx.GetB());
    HBRUSH br = CreateSolidBrush(bg);
    FillRect(hdc, &rc, br);
    DeleteObject(br);
    char buf[256] = "";
    int len = 0;
    if (isField) {
        // v33.7: teks field = item terpilih saat ini (deterministik).
        int sel = (int)SendMessageA(d->hwndItem, CB_GETCURSEL, 0, 0);
        if (sel >= 0) {
            len = (int)SendMessageA(d->hwndItem, CB_GETLBTEXT, sel, (LPARAM)buf);
            if (len == CB_ERR || !combo_text_ok(buf, len)) { buf[0] = 0; len = 0; }
        }
        // Fallback (CB_GETLBTEXT gagal): state aplikasi sendiri — selalu benar.
        if (!buf[0]) {
            if (d->hwndItem == hCat) {
                strncpy(buf, g_cat.c_str(), sizeof(buf) - 1);
                buf[sizeof(buf) - 1] = 0;
            } else if (d->hwndItem == hSkin) {
                strncpy(buf, g_skin ? "Terang" : "Gelap", sizeof(buf) - 1);
                buf[sizeof(buf) - 1] = 0;
            }
        }
    } else if (d->itemID != (UINT)-1) {
        len = (int)SendMessageA(d->hwndItem, CB_GETLBTEXT, d->itemID, (LPARAM)buf);
        if (len == CB_ERR || !combo_text_ok(buf, len)) buf[0] = 0;
    }
    if (buf[0]) {
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, tx);
        HFONT f = (HFONT)SendMessageA(d->hwndItem, WM_GETFONT, 0, 0);
        if (!f) f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
        HFONT oldF = (HFONT)SelectObject(hdc, f);
        RECT tr = rc;
        tr.left += 6;
        tr.right -= 4;
        DrawTextA(hdc, buf, -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        SelectObject(hdc, oldF);
    }
    if (!isField && (d->itemState & ODS_FOCUS) && d->itemID != (UINT)-1) {
        RECT fr = rc;
        InflateRect(&fr, -1, -1);
        DrawFocusRect(hdc, &fr);
    }
}
// Segarkan warna kontrol bar atas (latar edit + field combo ikut skin).
// Dipanggil sesudah load_skin() (WM_CREATE) dan tiap ganti skin.
static void refresh_topbar_colors() {
    // v33.6: hSearch = RichEdit20A — latar via EM_SETBKGNDCOLOR + teks via
    // EM_SETCHARFORMAT (CFM_COLOR, SCF_ALL). Keduanya pesan LANGSUNG ke
    // kontrol, andal, tanpa tergantung WM_CTLCOLOREDIT (yang terbukti tidak
    // mewarnai EDIT biasa). Dipanggil sesudah load_skin() (WM_CREATE) dan
    // tiap ganti skin (apply_skin_to_window).
    Pal P = g_skin ? palLight() : palDark();
    COLORREF bg = RGB(P.tile.GetR(), P.tile.GetG(), P.tile.GetB());
    COLORREF tx = RGB(P.nameTx.GetR(), P.nameTx.GetG(), P.nameTx.GetB());
    if (!g_hCtlBrush) update_ctl_brushes();
    if (hSearch) {
        SendMessageA(hSearch, EM_SETBKGNDCOLOR, 0, (LPARAM)bg);
        CHARFORMAT2A cf;
        memset(&cf, 0, sizeof(cf));
        cf.cbSize = sizeof(cf);
        cf.dwMask = CFM_COLOR;
        cf.crTextColor = tx;
        SendMessageA(hSearch, EM_SETCHARFORMAT, (WPARAM)SCF_ALL, (LPARAM)&cf);
        InvalidateRect(hSearch, NULL, FALSE);
    }
    if (hCat) InvalidateRect(hCat, NULL, FALSE);
    if (hSkin) InvalidateRect(hSkin, NULL, FALSE);
}

static void apply_window_dark_mode(HWND hwnd) { // v33.3: title bar + border + scrollbar gelap ikut skin
    if (!hwnd) return;
    BOOL dark = (g_skin == 0) ? TRUE : FALSE;
    // v33.12: Title bar gelap — nilai DWMWA_USE_IMMERSIVE_DARK_MODE BEDA per build Windows 10:
    //   20 = Win10 20H1 (build 19041) ke atas + Windows 11 (dipakai v33.3-v33.11 saja).
    //   19 = Win10 1809 (build 17763) s.d. 1909 (build 18363).
    // v33.3-v33.11 cuma set nilai 20 -> di Win10 lama atribut tidak dikenal dan
    // title bar tetap PUTIH (client Ade: server Win10 baru gelap, client Win10 lama
    // putih). Set KEDUANYA: nilai yang tidak didukung diabaikan OS, yang didukung
    // yang jalan. Di bawah 1809 (build < 17763) keduanya tidak didukung -> DWM dark
    // mode tidak mungkin (butuh update Windows ke 1809+, build 17763+).
    // (Dipanggil dari WinMain yang sama untuk server DAN client — satu CreateWindow,
    // satu call site, tanpa #ifdef — jadi client memang sudah dipanggil, hanya nilainya
    // yang salah untuk Win10 lama.)
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark)); // 20: 20H1+ / Win11
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE_OLD, &dark, sizeof(dark)); // 19: 1809-1909
    if (dark) {
        // Windows 11 saja: caption + border sewarna topbar. Di Windows 10 atribut ini
        // diabaikan (title bar jadi abu gelap sistem via immersive dark mode di atas —
        // tetap gelap, bukan putih). Gagal = abaikan.
        COLORREF cap = RGB(18, 22, 30);
        DwmSetWindowAttribute(hwnd, DWMWA_CAPTION_COLOR, &cap, sizeof(cap));
        DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &cap, sizeof(cap));
    }
    // Scrollbar + kontrol ikut tema gelap (best-effort; gagal = abaikan).
    SetWindowTheme(hwnd, dark ? L"DarkMode_Explorer" : NULL, NULL);
}
static void apply_skin_to_window(HWND hwnd) { // v33.3: dipanggil tiap ganti skin
    update_ctl_brushes();
    apply_window_dark_mode(hwnd);
    if (hwnd) invalidate_full(hwnd); // v7: skin berubah = frame kotor
    // v33.8: title bar standar DWM ikut skin via apply_window_dark_mode di atas.
    // v33.5: field dropdown + input Cari Game ikut skin juga.
    refresh_topbar_colors();
}
// Gambar tombol owner-draw (bar atas + bar bawah): latar tile, teks terang, ikut skin.
static void draw_dark_button(LPDRAWITEMSTRUCT d) {
    Pal P = g_skin ? palLight() : palDark();
    HDC hdc = d->hDC;
    RECT rc = d->rcItem;
    bool pressed = (d->itemState & ODS_SELECTED) != 0;
    bool hot = (d->itemState & ODS_HOTLIGHT) != 0;
    bool disabled = (d->itemState & ODS_DISABLED) != 0;
    bool focused = (d->itemState & ODS_FOCUS) != 0;
    COLORREF bg = pressed ? RGB(P.nameBg.GetR(), P.nameBg.GetG(), P.nameBg.GetB())
                : hot ? RGB(P.border.GetR(), P.border.GetG(), P.border.GetB())
                : RGB(P.tile.GetR(), P.tile.GetG(), P.tile.GetB());
    COLORREF tx = disabled ? RGB(P.placeTx.GetR(), P.placeTx.GetG(), P.placeTx.GetB())
                : RGB(P.nameTx.GetR(), P.nameTx.GetG(), P.nameTx.GetB());
    HBRUSH br = CreateSolidBrush(bg);
    FillRect(hdc, &rc, br);
    DeleteObject(br);
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(P.border.GetR(), P.border.GetG(), P.border.GetB()));
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    HBRUSH oldBr = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
    SelectObject(hdc, oldBr);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
    char buf[256];
    GetWindowTextA(d->hwndItem, buf, sizeof(buf));
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, tx);
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HFONT oldF = (HFONT)SelectObject(hdc, f);
    DrawTextA(hdc, buf, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, oldF);
    if (focused) {
        RECT fr = rc; InflateRect(&fr, -3, -3);
        DrawFocusRect(hdc, &fr);
    }
}
// v6 anti-putih tombol bawah: tombol owner-draw (Buku Utang/Antrean/
// Statistik/Pengaturan + Lock/Muat Ulang + slider) tetap kena
// WM_ERASEBKGND class BUTTON/trackbar (brush terang) SEBELUM
// WM_DRAWITEM menggambar gelap. Pas jendela aktif lagi/restore,
// parent paint GDI+ antre duluan di UI thread, jadi tombol tampil
// PUTIH kosong dulu baru teksnya keluar (video Ade 13 Des 18:23 WIB).
// Subclass ini menahan erase itu: gambar lama tombol tetap tampil
// sampai DRAWITEM menggambar ulang gelap di atasnya, tanpa putih.
static LRESULT CALLBACK noerase_subclass(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam,
                                        UINT_PTR id, DWORD_PTR ref) {
    (void)id; (void)ref;
    if (msg == WM_ERASEBKGND) return 1; // jangan hapus: tanpa kedip putih
    if (msg == WM_NCDESTROY) RemoveWindowSubclass(hwnd, noerase_subclass, 1);
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}
static void noerase_ctl(HWND ctl) {
    if (ctl) SetWindowSubclass(ctl, noerase_subclass, 1, 0);
}
static char g_exeDir[MAX_PATH] = "";
// database (games.db): foldernya bisa diatur di tampilan.txt (db_path=) —
// kosong = di sebelah exe. g_dbDir = folder tempat DB itu berada (dipakai
// juga buat folder covers, biar cover ikut database-nya). g_dbOpenPath =
// path lengkap DB yang sedang dibuka (buat deteksi perubahan).
static char g_dbDir[MAX_PATH] = "";
static std::string g_dbPathCfg;
static char g_dbOpenPath[MAX_PATH] = "";
static ULONG_PTR g_gdiToken = 0;
static sqlite3* g_db = nullptr;

// ---- v30: server/client via TCP (tanpa SMB) ----
// Target build: -DGAMEMENU_SERVER atau -DGAMEMENU_CLIENT. Kalau tidak ada
// yang didefinisikan, default = server (perilaku lama: menu lokal + DB).
#if defined(GAMEMENU_CLIENT)
#define GM_IS_CLIENT 1
#define GM_IS_SERVER 0
#elif defined(GAMEMENU_SERVER)
#define GM_IS_CLIENT 0
#define GM_IS_SERVER 1
#else
#define GM_IS_CLIENT 0
#define GM_IS_SERVER 1
#endif
static std::string g_serverHost = "192.168.1.2"; // server= di tampilan.txt (client)
static std::string g_judul = "GameMenu+"; // GameMenu+ (rename 13 Des 2026); judul= di tampilan.txt tetap bisa mengganti tanpa rebuild
// v38: judul tampil = g_judul + versi EXE sebenarnya. Dulu suffix
// hardcoded [v33.57] di semua versi Plus (v13-v37), jadi Ade tidak
// bisa membedakan exe lama/baru dari judul jendela (dikira config).
// Suffix versi lama yang nyangkut di judul= config dibuang.
#define GM_VERSION "v54"
static std::string g_displayTitle = "GameMenu+ [" GM_VERSION "]";
static void update_display_title() {
    std::string j = g_judul;
    while (!j.empty() && (j.back()==' '||j.back()=='\t')) j.pop_back();
    if (!j.empty() && j.back()==']') {
        size_t a = j.rfind(" [v");
        if (a != std::string::npos) j = j.substr(0, a);
        while (!j.empty() && (j.back()==' '||j.back()=='\t')) j.pop_back();
    }
    if (j.empty()) j = "GameMenu+";
    g_judul = j;
    g_displayTitle = j + " [" GM_VERSION "]";
}
static int g_serverPort = 18899;                  // port= di tampilan.txt (keduanya)
static bool g_remote = false;  // client: true = daftar dari server, false = DB lokal
static bool g_cacheMode = false; // v33 client: true = daftar yang tampil = cache terakhir dari server
static bool g_serverListening = false; // server: true = listener TCP jalan
static SOCKET g_listenSock = INVALID_SOCKET;
static HANDLE g_listenerThread = NULL;
static volatile LONG g_shuttingDown = 0;
// Semua akses ke handle SQLite (g_db) dari thread mana pun HARUS lewat
// DbLock. CRITICAL_SECTION itu rekursif: DbLock bersarang di thread yang
// sama (misal db_open -> db_exec) aman, tidak deadlock.
static CRITICAL_SECTION g_dbCs;
struct DbLock {
    DbLock() { EnterCriticalSection(&g_dbCs); }
    ~DbLock() { LeaveCriticalSection(&g_dbCs); }
};
// ---- v33.1: nilai tutup-sesudah-main dari server (dulu v32 per-client, sekarang GLOBAL) ----
// g_closeAfterFromServer = true kalau HELLO terakhir dari server membawa
// token CLOSEAFTER=n; selama terhubung, nilai itu yang berlaku (mengalahkan
// tutup_sesudah_main= lokal). Kalau server lama / fallback lokal, pakai lokal.
static bool g_closeAfterFromServer = false;
static int g_closeAfterServer = 1;
// v23 audit: tutup= (bisa ditutup X) juga GLOBAL server, dikirim
// token CANCLOSE= di HELLO; dulu client checkbox-nya dikunci tapi
// nilainya tidak pernah dikirim server (membeku dari file lokal).
static bool g_canCloseFromServer = false;
static int g_canCloseServer = 1;
static int can_close_effective(){
#if GM_IS_CLIENT
  if(g_canCloseFromServer) return g_canCloseServer;
#endif
  return g_canClose;
}
#if GM_IS_CLIENT
static int close_after_effective() {
    // v33: nilai server (dari HELLO terakhir atau server-cache.txt)
    // menang atas lokal — jadi kalau server mati, pakai setting terakhir.
    if (g_closeAfterFromServer) return g_closeAfterServer;
    return g_closeAfterPlay;
}
#endif
// ---- v33.13: nilai minimize-sesudah-main dari server (pola sama seperti CLOSEAFTER) ----
static bool g_minimizeFromServer = false;
static int g_minimizeServer = 1;
#if GM_IS_CLIENT
static int minimize_after_effective() {
    // nilai server (dari HELLO terakhir atau server-cache.txt)
    // menang atas lokal — jadi kalau server mati, pakai setting terakhir.
    if (g_minimizeFromServer) return g_minimizeServer;
    return g_minimizeAfterPlay;
}
#endif
// ---- v33: maximize + panel kiri (port v29-tab) ----
static int g_maksimal = 1; // maksimal= : 1 buka langsung maximize, 0 buka ukuran normal
static int SIDEBAR_W = 240; // lebar panel kiri (QRIS / HARGA / PENGUMUMAN)
static bool g_sidebarOpen = true; // default TERBUKA tiap GameMenu dibuka
static int g_panelQr = 0;      // panel_qr= : ukuran QR px; 0 = 200 tetap
static int g_panelQris = 1;    // panel_qris= : 1 tampilkan seksi QRIS, 0 sembunyikan
static int g_panelHarga = 1;   // panel_harga= : 1 tampilkan seksi HARGA, 0 sembunyikan
static int g_panelUmum = 1;    // panel_pengumuman= : 1 tampilkan seksi PENGUMUMAN, 0 sembunyikan
static int g_panelBuka = 1;    // panel_buka= : 1 panel terbuka tiap dibuka, 0 tertutup
static bool g_panelFirstLoad = true; // panel_buka= cuma dipakai pas pertama buka
static Bitmap* g_qrisBmp = nullptr;
static unsigned long long g_qrisHash = 0; // v3 anti-kedip: hash byte QRIS terakhir yang tampil
static unsigned long long g_qrisFetchHash = 0; // hash hasil fetch terakhir (net_fetch_qris)
static std::string g_hargaText, g_umumText; // isi harga.txt / pengumuman.txt
static int grid_x0() { return g_sidebarOpen ? SIDEBAR_W : 0; } // awal area grid

// ---- v33: teks berjalan / ticker pengumuman ----
// v33.14: bacaan ANTREAN dihapus dari ticker — ticker hanya menampilkan
// pengumuman. v33.16: checkbox "Tampilkan teks berjalan" + kunci
// tampil_ticker= dikembalikan (Ade: setting-nya tidak boleh dihapus,
// yang dihapus cuma bacaan antrean-nya).
static int g_tickerOn = 1; // tampil_ticker= : 1 tampilkan strip teks berjalan, 0 sembunyikan
static std::string g_tickerText; // teks yang sedang digeser
static int g_tickerOff = 0; // offset geser (px)
static int g_tickerW = 0; // lebar teks ticker terukur (px, diisi on_paint)
static int ticker_h() { return g_tickerOn ? TICKER_H : 0; } // 0 kalau ticker dimatikan
static int grid_bottom(RECT& rc) { return rc.bottom - STATUS_H - BOTTOM_H - ticker_h(); } // batas bawah area grid

// ---- v33: main 1 game saja ----
static int g_oneGame = 1; // onegame= (server): 1 = cuma 1 game jalan, 0 = bebas
static bool g_oneGameFromServer = false; // client: HELLO terakhir membawa ONEGAME=n
static int g_oneGameServer = 1;
#if GM_IS_CLIENT
static int onegame_enabled() {
    if (g_oneGameFromServer) return g_oneGameServer;
    return g_oneGame;
}
#else
static int onegame_enabled() { return g_oneGame; }
#endif
static char g_runningGame[256] = ""; // nama game yang sedang jalan ("" = tidak ada)
static char g_runningExe[256] = "";  // nama exe game yang sedang jalan (buat scan proses)
static DWORD g_runningPid = 0; // PID game (kalau didapat via CreateProcess, 0 = tidak ada)
static DWORD g_runningSince = 0; // GetTickCount saat game diluncurkan (grace period start)

// ---- v33.18: pengecualian 1-game (kecuali-1game.txt, folder SERVER) ----
// Daftar nama (tile dan/atau exe) yang dikecualikan dari aturan 1-game.
// Self-service: Ade edit file teksnya, berlaku ke semua client (server kirim
// daftar terbaru tiap refresh berkala + client simpan di server-cache.txt).
static std::vector<std::string> g_except1; // isi daftar yang sedang berlaku
static CRITICAL_SECTION g_except1Cs;
struct Except1Lock { Except1Lock() { EnterCriticalSection(&g_except1Cs); } ~Except1Lock() { LeaveCriticalSection(&g_except1Cs); } };
static bool g_except1Loaded = false; // daftar sudah dimuat (server: dari file; client: dari server/cache)

// ---- v33.57: daftar proses game (daftar-game.txt, folder SERVER) ----
// Daftar nama exe yang dihitung sebagai "game" oleh penjaga 1-game.
// Self-service: Ade edit file teksnya, berlaku ke semua client (server kirim
// daftar terbaru tiap refresh berkala + client simpan di server-cache.txt).
// kGameExeDefaults = isi default file itu (46 nama terverifikasi, riset
// Kill Game 6 Des 2026) + fallback client kalau belum terima daftar server.
static const char* kGameExeDefaults[] = {
    "Brawlhalla.exe", "BloodStrike.exe", "Cat Mario 4 .exe",
    "CombatMaster.exe", "cstrike-online.exe", "Discord.exe",
    "DragonNest.exe", "DNLauncher.exe", "dragonnest_reborn.exe",
    "dota2.exe", "eurotrucks2.exe", "left4dead.exe", "left4dead2.exe",
    "lostsaga.exe", "speed2.exe", "PlantsVsZombies.exe",
    "popcapgame1.exe", "PointBlank.exe", "pbid.exe",
    "RobloxPlayerBeta.exe", "RobloxPortable.exe",
    "Windows10Universal.exe", "steam.exe", "ros.exe", "ros64.exe",
    "Mirae Labs Launcher.exe", "Stumble Guys.exe", "YTDownloader.exe",
    "VALORANT.exe", "VALORANT-Win64-Shipping.exe", "cs2.exe",
    "PlayGTAV.exe", "GTA5.exe", "GTA5_Enhanced.exe",
    "FortniteClient-Win64-Shipping.exe", "javaw.exe", "TslGame.exe",
    "League of Legends.exe", "LeagueClient.exe", "r5apex.exe",
    "r5apex_dx12.exe", "Overwatch.exe", "AndroidEmulator.exe",
    "AndroidEmulatorEn.exe", "aow_exe.exe", "GameLoop.exe",
};
static std::vector<std::string> g_gameexe; // isi daftar yang sedang berlaku
static CRITICAL_SECTION g_gameexeCs;
struct GameexeLock { GameexeLock() { EnterCriticalSection(&g_gameexeCs); } ~GameexeLock() { LeaveCriticalSection(&g_gameexeCs); } };
static bool g_gameexeLoaded = false; // daftar sudah dimuat (server: dari file; client: dari server/cache)

// ---- v33: kunci drive (NoViewOnDrive) ----
static char g_driveLetter = 0; // drivelock= (server): huruf drive yang dikunci, 0 = mati
static bool g_driveFromServer = false; // client: HELLO terakhir membawa DRIVELOCK=X
static char g_driveServer = 0;
// ---- v33.22: server memasang password Pengaturan? (token HELLO PWHAS=n) ----
static bool g_pwHasFromServer = false; // client: HELLO terakhir membawa PWHAS=n
static int g_pwHasServer = 0;
#if GM_IS_CLIENT
static char drivelock_effective() { // client-only (server pakai g_driveLetter langsung)
    if (g_driveFromServer) return g_driveServer;
    return g_driveLetter;
}
#endif

// ---- v33: antrean PC ----
struct QueueEntry { std::string nomor, nama, pc, waktu, status; };
static std::vector<QueueEntry> g_queue;
static CRITICAL_SECTION g_queueCs;
struct QueueLock { QueueLock() { EnterCriticalSection(&g_queueCs); } ~QueueLock() { LeaveCriticalSection(&g_queueCs); } };
#if GM_IS_CLIENT
static char g_myQueueNo[16] = ""; // nomor antrean saya (client), "" = belum gabung
static int g_myQueuePos = 0;
#endif

// ---- v33: buku utang ----
struct UtangEntry { std::string nama, barang; int harga = 0, jumlah = 1, billing = 0, dibayar = 0; std::string pc, jam, status; };
// v33.24: sisa utang satu entri = harga*jumlah - dibayar (dijaga >= 0).
// dibayar = jumlah yang sudah dibayar sebagian (kolom ke-9 utang.txt, opsional).
// Tanpa guard GM_IS_SERVER: utang_send_list dikompilasi di kedua build.
static int utang_sisa(const UtangEntry& e) {
    int s = e.harga * e.jumlah - e.dibayar;
    return s < 0 ? 0 : s;
}
static std::vector<UtangEntry> g_utang;
static CRITICAL_SECTION g_utangCs;
struct UtangLock { UtangLock() { EnterCriticalSection(&g_utangCs); } ~UtangLock() { LeaveCriticalSection(&g_utangCs); } };
static std::vector<std::string> g_barang; // daftar nama barang (server)
static CRITICAL_SECTION g_barangCs;
struct BarangLock { BarangLock() { EnterCriticalSection(&g_barangCs); } ~BarangLock() { LeaveCriticalSection(&g_barangCs); } };
struct Akun { std::string nama, hash; int aktif = 1; };
static std::vector<Akun> g_akun; // akun pelanggan (server)
// v33.30: permintaan daftar akun dari client yang masih menunggu
// persetujuan operator (file akun_pending.txt). Bukan akun aktif —
// TIDAK bisa login. Dikunci dengan g_akunCs yang sama (AkunLock).
struct AkunPending { std::string nama, hash; };
static std::vector<AkunPending> g_akunPending;
static CRITICAL_SECTION g_akunCs;
struct AkunLock { AkunLock() { EnterCriticalSection(&g_akunCs); } ~AkunLock() { LeaveCriticalSection(&g_akunCs); } };
#if GM_IS_CLIENT
static std::string g_utangLogin; // nama akun yang login di client ("" = belum login)
// v33.17: login WAJIB — "lanjut tanpa login" DIHAPUS (Ade: user bisa iseng
// pakai nama lain).
#endif

// forward declarations (dipakai launch_game / dialog sebelum definisi net)
static std::string build_ticker_text(const std::string& umum); // v33.14: teks ticker dari pengumuman saja
#if GM_IS_SERVER
static void kelola_akun_dialog(HWND parent); // v33: kelola akun pelanggan (server)
static void daftar_barang_dialog(HWND parent); // v33: daftar barang (server)
#endif
static void apply_drive_lock(); // v33: pasang kunci drive dari nilai efektif
#if GM_IS_CLIENT
static void except1_apply_from_server(const std::vector<std::string>& list); // v33.18
static void gameexe_apply_from_server(const std::vector<std::string>& list); // v33.57
#endif
static unsigned long long pw_hash(const char* s); // FNV-1a (dipakai akun_* sebelum definisi)
static bool net_report_played(int id, int* newPlays);
static bool client_refresh_from_server();
static bool server_start_listener();
static void server_stop_listener();
static std::string data_path_read(const char* name); // v33.45: jalur baca config/data (Data\ dulu, fallback exeDir)
#if GM_IS_CLIENT
static bool utang_outbox_empty(); // v33.47: antrean utang offline masih ada isinya?
static int utang_outbox_flush(); // v33.47: kirim antrean utang offline ke server
#endif
static std::string data_path_write(const char* name); // v33.45: jalur tulis config/data (Data\)
static FILE* cfg_fopen_baca(const std::string& path); // v52: baca file terkunci deny-read
static FILE* cfg_fopen_tulis(const std::string& path,const char* mode); // v54 B4: tulis file terkunci per file
static bool cfg_fclose_tulis(const std::string& path,FILE* f); // v54 B4: tutup + kunci lagi per file
static Bitmap* bitmap_from_memory(const void* data, size_t len); // v52 fwd buat QRIS terkunci
static Bitmap* qris_bitmap_baca(const char* path); // v52

// ---- proteksi browser (dulu ProteksiWarnet, sekarang di dalam GameMenu) ----
#define PROT_SCAN_MS 1000
#define PROT_COOLDOWN_MS 3000
#define PROT_MAX_KW 600
#define PROT_MAX_KW_LEN 64
static int g_protActive = 1;
static int g_protBlocked = 0;
static DWORD g_protLastAction = 0;
static char g_protRedirect[512] = "";
static char g_protLastTitle[512] = "";
static int g_protKill = 0;
static char g_protKw[PROT_MAX_KW][PROT_MAX_KW_LEN];
static int g_protKwCount = 0;

// ---------------- util ----------------
static std::wstring W(const std::string& s) {
    int n = MultiByteToWideChar(CP_ACP, 0, s.c_str(), -1, NULL, 0);
    if (n <= 0) return L"";
    std::wstring w(n, 0);
    MultiByteToWideChar(CP_ACP, 0, s.c_str(), -1, &w[0], n);
    if (!w.empty() && w.back() == L'\0') w.pop_back();
    return w;
}
static void load_bg_image() {
    if (g_bgBmp) { delete g_bgBmp; g_bgBmp = nullptr; }
    if (!g_bgImage || !g_bgImageFile[0]) return;
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s\\%s", g_exeDir, g_bgImageFile);
    Bitmap* b = Bitmap::FromFile(W(path).c_str());
    if (b->GetLastStatus() != Ok) { delete b; g_bgImage = false; return; }
    g_bgBmp = b;
}
static void trim(char* s) {
    char* e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n')) *--e = 0;
    char* b = s;
    while (*b == ' ' || *b == '\t') b++;
    if (b != s) memmove(s, b, strlen(b) + 1);
}
static void trim_str(std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) { s.clear(); return; }
    size_t b = s.find_last_not_of(" \t\r\n");
    s = s.substr(a, b - a + 1);
}
// v33.48: nama user selalu huruf besar (dipakai di semua pintu nama utang/akun).
static std::string utang_upper(std::string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = (char)toupper((unsigned char)s[i]);
    return s;
}
static int all_digits(const char* s) {
    if (!*s) return 0;
    for (; *s; s++) if (*s < '0' || *s > '9') return 0;
    return 1;
}
static int type_of(const char* target) {
    if (strncmp(target, "roblox:", 7) == 0) return G_ROBLOX;
    if (all_digits(target)) return G_ROBLOX;
    if (strncmp(target, "http://", 7) == 0 || strncmp(target, "https://", 8) == 0) return G_URL;
    return G_EXE;
}
static std::string base_name_noext(const std::string& path) {
    size_t slash = path.find_last_of("\\/");
    std::string f = (slash == std::string::npos) ? path : path.substr(slash + 1);
    size_t dot = f.find_last_of('.');
    if (dot != std::string::npos) f = f.substr(0, dot);
    return f;
}
static std::string ext_lower(const std::string& path) {
    size_t dot = path.find_last_of('.');
    if (dot == std::string::npos) return "";
    std::string e = path.substr(dot);
    std::transform(e.begin(), e.end(), e.begin(), ::tolower);
    return e;
}
static std::string sanitize_filename(const std::string& s) {
    std::string r = s;
    const char* bad = "\\/:*?\"<>|";
    for (char& c : r) if (strchr(bad, c)) c = '_';
    return r;
}

// ---------------- database ----------------
static bool db_exec(const char* sql) {
    DbLock _lock; // v30: serialisasi akses SQLite (listener thread + UI thread)
    char* err = nullptr;
    int rc = sqlite3_exec(g_db, sql, nullptr, nullptr, &err);
    if (err) sqlite3_free(err);
    return rc == SQLITE_OK;
}
// v30: naikkan plays 1x dan baca nilai BARU-nya dalam satu kunci yang sama,
// jadi angka yang dikembalikan selalu sama dengan yang tersimpan di DB
// (penting buat server: client lain bisa menaikkan plays di antaranya).
// Return false kalau DB tidak ada / id tidak ketemu / UPDATE gagal.
static bool db_bump_plays(int id, int* newPlays) {
    DbLock _lock;
    if (!g_db || id <= 0) return false;
    char sql[64];
    snprintf(sql, sizeof(sql), "UPDATE games SET plays=plays+1 WHERE id=%d", id);
    char* err = nullptr;
    int rc = sqlite3_exec(g_db, sql, nullptr, nullptr, &err);
    if (err) sqlite3_free(err);
    if (rc != SQLITE_OK) return false;
    if (sqlite3_changes(g_db) == 0) return false; // id tidak ada
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(g_db, "SELECT plays FROM games WHERE id=?", -1, &st, nullptr) != SQLITE_OK)
        return false;
    sqlite3_bind_int(st, 1, id);
    bool ok = false;
    if (sqlite3_step(st) == SQLITE_ROW) {
        if (newPlays) *newPlays = sqlite3_column_int(st, 0);
        ok = true;
    }
    sqlite3_finalize(st);
    return ok;
}
static void db_add(const char* name, const char* cat, const char* target, const char* cover) {
    DbLock _lock; // v30: serialisasi akses SQLite
    sqlite3_stmt* st = nullptr;
    sqlite3_prepare_v2(g_db,
        "INSERT OR IGNORE INTO games(name, category, target, cover) VALUES(?,?,?,?)",
        -1, &st, nullptr);
    if (!st) return;
    sqlite3_bind_text(st, 1, name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 2, cat, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 3, target, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 4, cover, -1, SQLITE_TRANSIENT);
    sqlite3_step(st);
    sqlite3_finalize(st);
}
static void db_seed_roblox() {
    static const char* seed[][4] = {
        {"Steal a Brainrot", "Online Game", "roblox:127866468638911", "covers\\Steal a Brainrot.png"},
        {"Brookhaven RP", "Online Game", "roblox:4924922222", "covers\\Brookhaven RP.png"},
        {"Blox Fruits", "Online Game", "roblox:2753915549", "covers\\Blox Fruits.png"},
        {"Adopt Me!", "Online Game", "roblox:920587237", "covers\\Adopt Me!.png"},
        {"Pet Simulator 99", "Online Game", "roblox:8737899170", "covers\\Pet Simulator 99.png"},
        {"BedWars", "Online Game", "roblox:6872265039", "covers\\BedWars.png"},
        {"Arsenal", "Online Game", "roblox:286090429", "covers\\Arsenal.png"},
        {"DOORS", "Online Game", "roblox:6516141723", "covers\\DOORS.png"},
        {"Murder Mystery 2", "Online Game", "roblox:142823291", "covers\\Murder Mystery 2.png"},
    };
    for (auto& s : seed) db_add(s[0], s[1], s[2], s[3]);
}
static void db_import_txt() {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", data_path_read("games.txt").c_str());
    FILE* f = fopen(path, "r");
    if (!f) { db_seed_roblox(); return; }
    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        trim(line);
        if (!line[0] || line[0] == '#') continue;
        char* parts[4] = {0, 0, 0, 0};
        parts[0] = line;
        int n = 1;
        for (char* p = line; *p && n < 4; p++) {
            if (*p == '|') { *p = 0; parts[n++] = p + 1; }
        }
        for (int i = 0; i < n; i++) trim(parts[i]);
        if (!parts[0] || !parts[0][0]) continue;
        const char* cat = (n > 1 && parts[1] && parts[1][0]) ? parts[1] : "Lainnya";
        const char* target = (n > 2 && parts[2]) ? parts[2] : "";
        const char* cover = (n > 3 && parts[3]) ? parts[3] : "";
        if (!target[0]) continue;
        db_add(parts[0], cat, target, cover);
    }
    fclose(f);
}
static int db_load();
static void fill_categories();
static void refilter();
// v33.21: PORTABLE — cek keberadaan file (bukan direktori).
static bool file_exists(const char* p) {
    DWORD a = GetFileAttributesA(p);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}
// v33.45: folder Data\ untuk file config/data (server + client, client ngikut server).
// Baca: Data\ dulu, fallback ke exeDir (file lama yang belum migrasi).
// Tulis: selalu ke Data\.
static std::string data_dir() { return std::string(g_exeDir) + "\\Data"; }
static void ensure_data_dir() { CreateDirectoryA(data_dir().c_str(), NULL); }
static std::string data_path_read(const char* name) {
    std::string p = data_dir() + "\\" + name;
    if (file_exists(p.c_str())) return p;
    return std::string(g_exeDir) + "\\" + name;
}
static std::string data_path_write(const char* name) {
    ensure_data_dir();
    return data_dir() + "\\" + name;
}
// v33.45: migrasi sekali jalan — pindahkan file config/data dari exeDir ke
// Data\ kalau belum ada di sana. Gagal pindah = biarkan (fallback baca tetap jalan).
// Daftar file beda per build (server 17 file, client 6 file — client ngikut server).
static void data_migrate_files() {
#if GM_IS_SERVER
    static const char* files[] = {
        "tampilan.txt", "harga.txt", "pengumuman.txt", "teks-berjalan.txt",
        "qris.png", "qris.jpg", "qris.jpeg",
        "password.txt", "proteksi.txt", "kata-blokir.txt", "kata-blokir-tambahan.txt",
        "kecuali-1game.txt", "skin.txt", "akun.txt", "akun_pending.txt",
        "utang.txt", "barang.txt", "games.txt", "GameMenu.log", "antrian.txt",
    };
#else
    static const char* files[] = {
        "tampilan.txt", "skin.txt", "server-cache.txt",
        "games_cache.txt", "games_cache.tmp", "GameMenu.log",
    };
#endif
    ensure_data_dir();
    for (size_t i = 0; i < sizeof(files) / sizeof(files[0]); i++) {
        std::string src = std::string(g_exeDir) + "\\" + files[i];
        std::string dst = data_dir() + "\\" + files[i];
        if (file_exists(src.c_str()) && !file_exists(dst.c_str())) {
            MoveFileA(src.c_str(), dst.c_str()); // gagal = biarkan, fallback baca jalan
        }
    }
}
// v33.21: PORTABLE — path absolut (C:\... atau UNC \\server\share)?
static bool is_abs_path(const std::string& p) {
    if (p.size() >= 2 && p[1] == ':') return true;
    if (p.size() >= 2 && p[0] == '\\' && p[1] == '\\') return true;
    return false;
}
// v33.21: PORTABLE — folder database efektif (server saja; client selalu
// pakai sebelah exe). Aturan: db_path kosong -> sebelah exe; db_path
// relatif -> resolve terhadap folder exe (bukan working directory);
// db_path absolut -> pakai hanya kalau games.db benar-benar ada di sana,
// kalau tidak ada -> fallback ke games.db di sebelah exe (pindah
// folder/drive tidak boleh bikin game hilang); kalau tidak ada di
// mana-mana -> tetap pakai yang dikonfigurasi (DB baru dibuat di sana,
// perilaku lama).
static std::string db_dir_effective() {
    if (g_dbPathCfg.empty()) return std::string(g_exeDir);
    if (!is_abs_path(g_dbPathCfg)) return std::string(g_exeDir) + "\\" + g_dbPathCfg;
    if (file_exists((g_dbPathCfg + "\\games.db").c_str())) return g_dbPathCfg;
    if (file_exists((std::string(g_exeDir) + "\\games.db").c_str())) return std::string(g_exeDir);
    return g_dbPathCfg;
}
// path lengkap games.db: folder yang diatur di tampilan.txt (db_path=),
// kosong = di sebelah exe. v30 client: db_path= DIABAIKAN (cuma dipakai
// buat fallback lokal di sebelah exe) — client tidak pernah buka DB share.
// v33.21: server pakai db_dir_effective() (fallback portable).
static std::string db_want_path() {
#if GM_IS_CLIENT
    (void)g_dbPathCfg;
    return std::string(g_exeDir) + "\\games.db";
#else
    return db_dir_effective() + "\\games.db";
#endif
}

// v48: pulihkan database lama kalau yang kebuka cuma seed
// Roblox 9 game (db_path= ketimpa kosong dari salinan
// tampilan.txt basi sesudah Kunci/Simpan v44-v47, DB baru
// ke-seed di sebelah exe, 27 game lama seolah ilang).
// Kandidat: db_path= di backup-config, folder exe/Data/
// Database, lokasi lama warnet Ade. Pilih games.db dengan
// game terbanyak (>9), simpan db_path= balik. Ade tidak
// perlu edit manual. DB sah >9 game tidak disentuh.
static bool save_tampilan(); // v48 fwd (definisi di bawah)
static void log_launch(const char* game, const char* url, INT_PTR rc); // v48 fwd
static std::string tampilan_dbpath_di_file(const std::string& path){
    FILE* f=cfg_fopen_baca(path); if(!f) return "";
    char line[512]; std::string out;
    while(fgets(line,sizeof(line),f)){ trim(line);
        if(strncmp(line,"db_path=",8)==0){ out=line+8;
            while(!out.empty()&&(out.back()==' '||out.back()=='\t'||out.back()=='\\')) out.pop_back(); } }
    fclose(f); return out;
}
static int db_count_di_file(const std::string& path){
    sqlite3* d=nullptr;
    if(sqlite3_open_v2(path.c_str(),&d,SQLITE_OPEN_READONLY,nullptr)!=SQLITE_OK){
        if(d) sqlite3_close(d); return -1; }
    sqlite3_stmt* st=nullptr; int n=-1;
    if(sqlite3_prepare_v2(d,"SELECT COUNT(*) FROM games",-1,&st,nullptr)==SQLITE_OK){
        if(sqlite3_step(st)==SQLITE_ROW) n=sqlite3_column_int(st,0);
        sqlite3_finalize(st); }
    sqlite3_close(d); return n;
}
static bool db_seed_roblox_saja(){
    sqlite3_stmt* st=nullptr; int total=0, roblox=0;
    if(sqlite3_prepare_v2(g_db,"SELECT target FROM games",-1,&st,nullptr)!=SQLITE_OK) return false;
    while(sqlite3_step(st)==SQLITE_ROW){ total++;
        const unsigned char* t=sqlite3_column_text(st,0);
        if(t&&strncmp((const char*)t,"roblox:",7)==0) roblox++; }
    sqlite3_finalize(st);
    return total>0&&total<=9&&roblox==total;
}
static std::string db_cari_lama(const std::string& want){
    std::vector<std::string> dirs;
    auto add=[&](const std::string& d){ if(d.empty()) return;
        for(auto&x:dirs) if(_stricmp(x.c_str(),d.c_str())==0) return; dirs.push_back(d); };
    // db_path= dari backup-config (semua tanggal, terbaru menang urutan nama)
    { std::string bak=data_dir()+"\\backup-config";
      WIN32_FIND_DATAA fd; HANDLE h=FindFirstFileA((bak+"\\*").c_str(),&fd);
      std::vector<std::string> subs;
      if(h!=INVALID_HANDLE_VALUE){ do{
          if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY &&
             strcmp(fd.cFileName,".")&&strcmp(fd.cFileName,".."))
              subs.push_back(bak+"\\"+fd.cFileName);
        }while(FindNextFileA(h,&fd)); FindClose(h); }
      std::sort(subs.begin(),subs.end());
      for(auto&sub:subs) add(tampilan_dbpath_di_file(sub+"\\tampilan.txt")); }
    add(tampilan_dbpath_di_file(data_dir()+"\\tampilan.txt"));
    add(tampilan_dbpath_di_file(std::string(g_exeDir)+"\\tampilan.txt"));
    add(std::string(g_exeDir)+"\\Database");
    add(data_dir());
    add(std::string(g_exeDir));
    add("D:\\Game Menu Server\\Database");
    add("D:\\Game Menu Server\\Data");
    add("D:\\Game Menu Server");
    add("F:\\GameMenu-v29-lengkap\\Database");
    add("F:\\GameMenuPlus\\Database");
    add("F:\\GameMenuPlus");
    std::string best; int bestN=9;
    for(auto&d:dirs){ std::string f=d+"\\games.db";
        if(_stricmp(f.c_str(),want.c_str())==0) continue;
        if(!file_exists(f.c_str())) continue;
        int n=db_count_di_file(f);
        if(n>bestN){ bestN=n; best=d; } }
    if(!best.empty()){ char lb[512];
        snprintf(lb,sizeof(lb),"database lama dipulihkan: %s (%d game), sebelumnya %s",
                 best.c_str(),bestN,want.c_str());
        log_launch("DB-PULIH",lb,0); }
    return best;
}
static void db_close() {
    DbLock _lock; // v30: serialisasi akses SQLite
    if (g_db) { sqlite3_close(g_db); g_db = nullptr; }
    g_dbOpenPath[0] = 0;
}
static void db_open() {
    DbLock _lock; // v30: serialisasi akses SQLite (rekursif, aman: db_open
                  // memanggil db_exec/db_add di thread yang sama)
    std::string want = db_want_path();
    if (sqlite3_open(want.c_str(), &g_db) != SQLITE_OK) {
        if (g_db) { sqlite3_close(g_db); g_db = nullptr; }
#if GM_IS_CLIENT
        return; // client v30: DB lokal di sebelah exe tidak bisa dibuat —
                // tidak ada fallback lagi (db_path= diabaikan di client)
#else
        // folder server tidak bisa dibuka (server mati / share putus):
        // jatuh ke database lokal di sebelah exe biar menu tetap jalan
        if (!g_dbPathCfg.empty()) {
            g_msg = "Database server tidak bisa dibuka, pakai database lokal.";
            std::string local = std::string(g_exeDir) + "\\games.db";
            if (sqlite3_open(local.c_str(), &g_db) != SQLITE_OK) {
                if (g_db) { sqlite3_close(g_db); g_db = nullptr; }
                return;
            }
            want = local;
        } else return;
#endif
    }
    strncpy(g_dbOpenPath, want.c_str(), sizeof(g_dbOpenPath) - 1);
    g_dbOpenPath[sizeof(g_dbOpenPath) - 1] = 0;
    // folder database (dipakai juga buat folder covers)
    strncpy(g_dbDir, want.c_str(), sizeof(g_dbDir) - 1);
    g_dbDir[sizeof(g_dbDir) - 1] = 0;
    char* slash = strrchr(g_dbDir, '\\');
    if (slash) *slash = 0;
    // beberapa client nulis barengan (misal main bareng): tunggu giliran,
    // jangan langsung gagal
    sqlite3_busy_timeout(g_db, 5000);
    db_exec("CREATE TABLE IF NOT EXISTS games("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "name TEXT NOT NULL, category TEXT NOT NULL DEFAULT 'Game PC',"
            "target TEXT NOT NULL, cover TEXT NOT NULL DEFAULT '',"
            "params TEXT NOT NULL DEFAULT '', favorite INTEGER NOT NULL DEFAULT 0)");
    db_exec("CREATE UNIQUE INDEX IF NOT EXISTS idx_games_target ON games(target)");
    // migrasi db lama (v3/v4): tambah kolom baru kalau belum ada
    db_exec("ALTER TABLE games ADD COLUMN params TEXT NOT NULL DEFAULT ''");
    db_exec("ALTER TABLE games ADD COLUMN favorite INTEGER NOT NULL DEFAULT 0");
    db_exec("ALTER TABLE games ADD COLUMN plays INTEGER NOT NULL DEFAULT 0");
    // migrasi kategori lama -> skema baru (cuma nama bawaan lama yang diubah,
    // kategori buatan Ade sendiri tidak pernah disentuh; idempotent)
    db_exec("UPDATE games SET category='Online Game' WHERE category='Roblox'");
    db_exec("UPDATE games SET category='Offline Game' WHERE category='Game PC'");
    db_exec("CREATE TABLE IF NOT EXISTS meta(key TEXT PRIMARY KEY, value TEXT NOT NULL DEFAULT '')");
    sqlite3_stmt* st = nullptr;
    int count = -1;
    if (sqlite3_prepare_v2(g_db, "SELECT COUNT(*) FROM games", -1, &st, nullptr) == SQLITE_OK) {
        if (sqlite3_step(st) == SQLITE_ROW) count = sqlite3_column_int(st, 0);
        sqlite3_finalize(st);
    }
    // seed/import cuma SEKALI seumur database. Dulu: tiap tabel kosong
    // di-seed ulang — game yang sudah dihapus balik lagi.
    int seeded = 0;
    if (sqlite3_prepare_v2(g_db, "SELECT value FROM meta WHERE key='seeded'", -1, &st, nullptr) == SQLITE_OK) {
        if (sqlite3_step(st) == SQLITE_ROW) seeded = atoi((const char*)sqlite3_column_text(st, 0));
        sqlite3_finalize(st);
    }
#if GM_IS_SERVER
    // v48: DB kosong / cuma seed Roblox 9 = db_path= hilang,
    // cari database lama terbanyak lalu buka itu (sekali saja).
    { static bool pulih=false;
      if(!pulih && (count==0 || db_seed_roblox_saja())){
          std::string lama=db_cari_lama(want);
          if(!lama.empty()){ pulih=true;
              sqlite3_close(g_db); g_db=nullptr; g_dbOpenPath[0]=0;
              g_dbPathCfg=lama; save_tampilan(); db_open(); return; } } }
#endif
    if (count == 0 && !seeded) {
        db_import_txt(); // database baru: migrasi games.txt / seed Roblox
        db_exec("INSERT OR REPLACE INTO meta(key,value) VALUES('seeded','1')");
    }
}
// buka ulang database kalau foldernya berubah (dari dialog Pengaturan)
static void db_reopen() {
    if (db_want_path() == std::string(g_dbOpenPath)) return;
    db_close();
    db_open();
    if (!g_db) return;
    db_load();
    fill_categories();
    refilter();
    invalidate_full(g_hwnd);
}
static void free_bitmaps() {
    for (auto& g : g_games) { delete g.bmp; g.bmp = nullptr; delete g.bmpScaled; g.bmpScaled = nullptr; g.scaledSrc = nullptr; g.scaledW = g.scaledH = 0; }
}
// v20: folder covers bisa diganti dari Pengaturan tab Database
// (tombol Cari di ujung kotak). Tersimpan Data\covers-path.txt;
// kosong/tidak ada = folder covers di folder database (perilaku lama).
// Client tetap pakai covers_cache dari server, jadi config ini
// hanya berlaku di server.
static std::string covers_dir() {
#if GM_IS_SERVER
    // v48: salinan Data\ kosong tidak menutupi salinan exe.
    const std::string cps[2] = { data_dir() + "\\covers-path.txt",
                                 std::string(g_exeDir) + "\\covers-path.txt" };
    for (auto& p : cps) {
        FILE* f = cfg_fopen_baca(p);
        if (!f) continue;
        char buf[MAX_PATH] = "";
        std::string v;
        if (fgets(buf, sizeof(buf), f)) {
            v = buf;
            while (!v.empty() && (v.back() == '\n' || v.back() == '\r' ||
                                  v.back() == ' ' || v.back() == '\t')) v.pop_back();
        }
        fclose(f);
        if (!v.empty()) return v;
    }
#endif
    return std::string(g_dbDir[0] ? g_dbDir : g_exeDir) + "\\covers";
}
static std::string cover_basename(const std::string& rel) {
    size_t sl = rel.find_last_of("\\/");
    return sl == std::string::npos ? rel : rel.substr(sl + 1);
}
static std::string cover_abs(const std::string& rel) {
    return covers_dir() + "\\" + cover_basename(rel);
}
// v49: poster hilang sebagian padahal file ada di folder covers lain
// (F:\GameMenuPlus\covers, F:\GameMenuClient\covers_cache,
// D:\Game Menu Server\covers + Database\covers) atau namanya beda
// dikit (spasi/tanda hubung/ekstensi/akhiran, mis. PointBlank BTG
// vs PointBlank.png). Cari di semua folder dikenal + variasi nama.
static std::string cover_stem(const std::string& base) {
    size_t dot = base.find_last_of('.');
    return dot == std::string::npos ? base : base.substr(0, dot);
}
static std::string cover_norm(const std::string& s) {
    std::string r;
    for (char c : s) if (isalnum((unsigned char)c)) r += (char)tolower((unsigned char)c);
    return r;
}
static bool cover_img_ext(const std::string& name) {
    std::string e = ext_lower(name);
    return e == ".png" || e == ".jpg" || e == ".jpeg" || e == ".bmp" || e == ".webp";
}
static std::vector<std::string> cover_dirs() {
    std::vector<std::string> dirs;
    auto add = [&](const std::string& d) {
        if (d.empty()) return;
        std::string low = d;
        std::transform(low.begin(), low.end(), low.begin(), ::tolower);
        for (auto& x : dirs) {
            std::string xl = x;
            std::transform(xl.begin(), xl.end(), xl.begin(), ::tolower);
            if (xl == low) return;
        }
        dirs.push_back(d);
    };
    add(covers_dir());
    if (g_dbDir[0]) {
        add(std::string(g_dbDir) + "\\covers");
        std::string par = g_dbDir;
        size_t sl = par.find_last_of("\\/");
        if (sl != std::string::npos) add(par.substr(0, sl) + "\\covers");
    }
    add(std::string(g_exeDir) + "\\covers");
    add(std::string(g_exeDir) + "\\covers_cache");
    add(data_dir() + "\\covers");
#if GM_IS_SERVER
    add("F:\\GameMenuPlus\\covers");
#endif
    add("F:\\GameMenuClient\\covers_cache");
    add("F:\\GameMenuClient\\covers");
#if GM_IS_SERVER
    // v50: client lewati folder server (poster client dari
    // covers_cache lokal / kiriman server, bukan folder server).
    add("D:\\Game Menu Server\\covers");
    add("D:\\Game Menu Server\\Database\\covers");
    add("D:\\Game Menu Server\\Data\\covers");
    add("F:\\GameMenu-v29-lengkap\\Database\\covers");
    add("F:\\GameMenu-v29-lengkap\\covers");
#endif
    return dirs;
}
typedef std::map<std::string, std::string> CoverMap;
static CoverMap cover_scan() {
    CoverMap m;
    for (auto& dir : cover_dirs()) {
        WIN32_FIND_DATAA fd;
        HANDLE h = FindFirstFileA((dir + "\\*.*").c_str(), &fd);
        if (h == INVALID_HANDLE_VALUE) continue;
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            std::string name = fd.cFileName;
            if (!cover_img_ext(name)) continue;
            std::string key = cover_norm(cover_stem(name));
            if (!key.empty() && !m.count(key)) m[key] = dir + "\\" + name;
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    return m;
}
static std::string cover_find(const std::string& rel, const std::string& gameName,
                              const CoverMap* scan) {
    std::string base = cover_basename(rel);
    std::vector<std::string> cands;
    if (!base.empty()) cands.push_back(base);
    const char* exts[] = {".png", ".jpg", ".jpeg", ".bmp", ".webp"};
    std::vector<std::string> stems;
    if (!base.empty()) stems.push_back(cover_stem(base));
    if (!gameName.empty()) {
        stems.push_back(sanitize_filename(gameName));
        stems.push_back(gameName);
    }
    for (auto& st : stems) for (auto e : exts) cands.push_back(st + e);
    // v50: nama persis (kandidat pertama) menang di SEMUA folder
    // dulu, baru variasi nama -- dulu urutan folder menang,
    // variasi di folder awal bisa ngalahin nama persis di
    // folder berikutnya.
    {
        std::vector<std::string> uniq;
        for (auto& c : cands) {
            bool ada = false;
            for (auto& u : uniq) if (_stricmp(u.c_str(), c.c_str()) == 0) ada = true;
            if (!ada) uniq.push_back(c);
        }
        for (auto& c : uniq)
            for (auto& dir : cover_dirs()) {
                std::string p = dir + "\\" + c;
                if (GetFileAttributesA(p.c_str()) != INVALID_FILE_ATTRIBUTES) return p;
            }
    }
    // cocok longgar: nama dinormalkan (huruf+angka saja), lalu awalan
    // TERDEKAT (v50, dulu terpanjang bisa salah pasang: target
    // pointblank bisa kena pointblankzapeto). Cocok persis selalu
    // menang duluan; awalan dipilih selisih panjang terkecil
    // (PointBlank BTG -> pointblank, Mobile Legend ->
    // mobilelegends).
    CoverMap local;
    const CoverMap& m = scan ? *scan : (local = cover_scan(), local);
    std::vector<std::string> targets;
    if (!base.empty()) targets.push_back(cover_norm(cover_stem(base)));
    if (!gameName.empty()) targets.push_back(cover_norm(gameName));
    for (auto& t : targets) {
        auto it = m.find(t);
        if (it != m.end()) return it->second;
    }
    std::string best; size_t bestDiff = (size_t)-1, bestLen = 0;
    for (auto& t : targets) {
        if (t.size() < 6) continue;
        for (auto& kv : m) {
            const std::string& k = kv.first;
            if (k.size() < 6) continue;
            bool pref = t.rfind(k, 0) == 0 || k.rfind(t, 0) == 0;
            if (!pref) continue;
            size_t diff = k.size() > t.size() ? k.size() - t.size()
                                              : t.size() - k.size();
            if (diff < bestDiff || (diff == bestDiff && k.size() > bestLen)) {
                best = kv.second; bestDiff = diff; bestLen = k.size();
            }
        }
    }
    return best;
}
static void load_covers() {
    CoverMap scan = cover_scan();
    for (auto& g : g_games) {
        std::string p = cover_find(g.cover, g.name, &scan);
        if (p.empty()) continue;
        Bitmap* b = Bitmap::FromFile(W(p).c_str());
        if (b && b->GetLastStatus() == Ok) g.bmp = b;
        else delete b;
    }
}
static int db_load() {
    DbLock _lock; // v30: serialisasi akses SQLite
    free_bitmaps();
    g_games.clear();
    if (!g_db) return 0;
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(g_db,
            "SELECT id, name, category, target, cover, params, favorite, plays FROM games "
            "ORDER BY favorite DESC, name COLLATE NOCASE ASC",
            -1, &st, nullptr) != SQLITE_OK) return 0;
    while (sqlite3_step(st) == SQLITE_ROW && (int)g_games.size() < MAX_GAMES) {
        Game g;
        g.id = sqlite3_column_int(st, 0);
        g.name = (const char*)sqlite3_column_text(st, 1);
        g.cat = (const char*)sqlite3_column_text(st, 2);
        g.target = (const char*)sqlite3_column_text(st, 3);
        const unsigned char* cv = sqlite3_column_text(st, 4);
        g.cover = cv ? (const char*)cv : "";
        const unsigned char* pm = sqlite3_column_text(st, 5);
        g.params = pm ? (const char*)pm : "";
        g.favorite = sqlite3_column_int(st, 6);
        g.plays = sqlite3_column_int(st, 7);
        g.type = type_of(g.target.c_str());
        // target roblox: simpan tanpa prefix buat dipakai
        if (g.type == G_ROBLOX && g.target.rfind("roblox:", 0) == 0)
            g.target = g.target.substr(7);
        g_games.push_back(g);
    }
    sqlite3_finalize(st);
    load_covers();
    return (int)g_games.size();
}
static bool db_update_field(int id, const char* field, const char* value) {
    DbLock _lock; // v30: serialisasi akses SQLite
    if (!g_db) return false;
    std::string sql = std::string("UPDATE games SET ") + field + "=? WHERE id=?";
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(g_db, sql.c_str(), -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(st, 1, value, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(st, 2, id);
    int rc = sqlite3_step(st);
    sqlite3_finalize(st);
    return rc == SQLITE_DONE;
}
static bool db_update_full(const Game& g) {
    DbLock _lock; // v30: serialisasi akses SQLite
    if (!g_db) return false;
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(g_db,
            "UPDATE games SET name=?, category=?, target=?, cover=?, params=?, favorite=? WHERE id=?",
            -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(st, 1, g.name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 2, g.cat.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 3, g.target.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 4, g.cover.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 5, g.params.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(st, 6, g.favorite);
    sqlite3_bind_int(st, 7, g.id);
    int rc = sqlite3_step(st);
    sqlite3_finalize(st);
    return rc == SQLITE_DONE;
}
static bool db_delete(int id) {
    DbLock _lock; // v30: serialisasi akses SQLite
    if (!g_db) return false;
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(g_db, "DELETE FROM games WHERE id=?", -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, id);
    int rc = sqlite3_step(st);
    sqlite3_finalize(st);
    return rc == SQLITE_DONE;
}

// ---------------- icon exe -> png ----------------
static int GetEncoderClsid(const WCHAR* format, CLSID* pClsid) {
    UINT num = 0, size = 0;
    GetImageEncodersSize(&num, &size);
    if (size == 0) return -1;
    ImageCodecInfo* p = (ImageCodecInfo*)malloc(size);
    if (!p) return -1;
    GetImageEncoders(num, size, p);
    for (UINT i = 0; i < num; i++) {
        if (wcscmp(p[i].MimeType, format) == 0) { *pClsid = p[i].Clsid; free(p); return (int)i; }
    }
    free(p);
    return -1;
}
static bool extract_exe_icon(const std::string& exePath, const std::string& outPngRel) {
    HICON hIcon = nullptr;
    if (ExtractIconExA(exePath.c_str(), 0, &hIcon, nullptr, 1) == 0 || !hIcon) return false;
    Bitmap* bmp = Bitmap::FromHICON(hIcon);
    DestroyIcon(hIcon);
    if (!bmp || bmp->GetLastStatus() != Ok) { delete bmp; return false; }
    CLSID pngClsid;
    if (GetEncoderClsid(L"image/png", &pngClsid) < 0) { delete bmp; return false; }
    std::string outAbs = cover_abs(outPngRel); // v20 ikut folder covers pilihan
    Status st = bmp->Save(W(outAbs).c_str(), &pngClsid, nullptr);
    delete bmp;
    return st == Ok;
}

static int grid_cols(int cw);
static void update_scroll();
// v39: nama file yang gagal ditulis pas Simpan (dulu dideklarasikan
// di cfg_write_any; dipindah ke sini biar save_tampilan ikut ngisi).
static std::string g_saveFail;
static void log_launch(const char* game, const char* url, INT_PTR rc); // v39 fwd

// v40: MAKSIMAL disk-truth. Bukti Ade 14 Des 03:20-03:21:
// di SERVER kebuka langsung maximize, CLIENT tidak; checkbox
// "sudah kecentang dari tadi" tapi log client START
// maksimal=0 tanpa baris SIMPAN. Akar berlapis:
// (1) maksimal= itu config PER-PC (tampilan.txt folder exe
//     masing-masing): centang+Simpan di server menulis
//     tampilan.txt SERVER saja, client tetap maksimal=0.
//     Setting global lain (CLOSEAFTER/MINIMIZE/CANCLOSE)
//     dikirim server->client via token HELLO, maksimal
//     TIDAK -- itu lubangnya. v40 server kirim MAKSIMAL=
//     di HELLO; client yang terima MAKSIMAL=1 ikut
//     maximize + menulis maksimal=1 ke disk client sendiri
//     (jadi startup berikutnya langsung maximize walau
//     server mati). (v40 MAKSIMAL=0 tidak memaksa client 0,
//     centang lokal per-PC dihormati -- DIGANTIKAN v42:
//     Pengaturan client dihapus v41, jadi MAKSIMAL= sekarang
//     DUA ARAH, lepas centang di server membalikkan client
//     yang sudah maximize ke ukuran normal + maksimal=0
//     ditulis dua salinan disk client.)
// (2) Checkbox tampil dari memori g_maksimal (default 1),
//     bukan dari disk: Terapkan mengubah memori tanpa
//     menulis file, jadi buka Pengaturan lagi checkbox
//     kecentang padahal maksimal= di disk 0, restart
//     balik normal. v40: Terapkan ikut menulis maksimal=
//     ke DUA salinan (maksimal_tulis_disk), Batal menulis
//     balik snapshot, buka Pengaturan + startup menyamakan
//     memori dari disk (maksimal_sinkron_disk).
// (3) Dua salinan bisa beda (Data\ maksimal=0 basi menang
//     karena load_tampilan cuma baca Data\ dulu). v40 baca
//     OR dua salinan: salah satu 1 = maximize, lalu dua
//     salinan disamakan tertulis+terverifikasi. Lepas
//     centang+Simpan/Terapkan menulis 0 ke dua-duanya,
//     jadi OR tidak menghidupkan lagi yang dimatikan
//     lewat Pengaturan.
static bool cfg_is_locked(); static void cfg_lock_apply(bool lock,bool buatBackup); // v40 fwd (definisi di bawah)
static void cfg_hide_cache_files(bool hide); // v44 fwd
static bool tampilan_maksimal_di_file(const std::string& path, int* out) {
    FILE* f = cfg_fopen_baca(path);
    if (!f) return false;
    char line[512]; bool ada = false; int v = 0;
    while (fgets(line, sizeof(line), f)) {
        char* q = line;
        while (*q == ' ' || *q == '\t') q++;
        if (strncmp(q, "maksimal=", 9) == 0) { v = atoi(q + 9) ? 1 : 0; ada = true; }
    }
    fclose(f);
    if (ada && out) *out = v;
    return ada;
}
// Baca OR maksimal= dari dua salinan. Return true kalau ada
// baris maksimal= di salah satu; *lengkap = dua salinan ada
// dan nilainya sama (tidak perlu disamakan).
static bool maksimal_baca_disk(int* out, bool* lengkap) {
    const std::string paths[2] = { data_dir() + "\\tampilan.txt",
                                   std::string(g_exeDir) + "\\tampilan.txt" };
    int v[2] = {0, 0}; bool ada[2] = {false, false};
    for (int i = 0; i < 2; i++) ada[i] = tampilan_maksimal_di_file(paths[i], &v[i]);
    if (lengkap) *lengkap = ada[0] && ada[1] && v[0] == v[1];
    if (!ada[0] && !ada[1]) return false;
    if (out) *out = (ada[0] && v[0]) || (ada[1] && v[1]) ? 1 : 0;
    return true;
}
// Tulis HANYA baris maksimal=mk ke dua salinan tampilan.txt
// (isi lain dipertahankan apa adanya; salinan yang belum ada
// meniru isi salinan satunya biar tidak menutupi config lama
// dengan file nyaris kosong). Verifikasi baca ulang dua
// salinan wajib == mk. Gagal = log SIMPAN .. GAGAL +
// g_saveFail. File terkunci (Kunci File) yang menolak tulis
// dibuka sementara lalu dikunci lagi, pola Simpan v23.
static bool maksimal_tulis_disk(int mk, const char* why) {
    mk = mk ? 1 : 0;
    // v54 B1: tangkap wl SEBELUM unlock. Dulu relock dicek
    // cfg_is_locked() sesudah unlock menghapus marker
    // config-lock.txt, jadi tidak pernah relock: kunci bolong
    // permanen + telegram plaintext sesudah maksimal beda/hilang,
    // buka/simpan/batal Pengaturan, atau HELLO client beda.
    bool wl = cfg_is_locked(); bool dibuka = false;
    const std::string paths[2] = { data_path_write("tampilan.txt"),
                                   std::string(g_exeDir) + "\\tampilan.txt" };
    std::string isi[2]; bool adaFile[2] = {false, false};
    for (int i = 0; i < 2; i++) {
        FILE* f = cfg_fopen_baca(paths[i]);
        if (f) { adaFile[i] = true; char b[4096]; size_t n;
            while ((n = fread(b, 1, sizeof(b), f)) > 0) isi[i].append(b, n);
            fclose(f); }
    }
    bool okSemua = true;
    for (int attempt = 0; attempt < 2; attempt++) {
        okSemua = true;
        for (int i = 0; i < 2; i++) {
            std::string base = adaFile[i] ? isi[i]
                : (adaFile[1 - i] ? isi[1 - i] : std::string("# Tampilan GameMenu\n"));
            // ganti baris maksimal= pertama, buang duplikatnya
            std::string out; bool sudah = false; size_t a = 0;
            while (a <= base.size()) {
                size_t e = base.find('\n', a);
                std::string ln = base.substr(a, e == std::string::npos ? std::string::npos : e - a);
                std::string tr = ln; trim_str(tr);
                if (tr.rfind("maksimal=", 0) == 0) {
                    if (!sudah) { out += "maksimal=" + std::to_string(mk) + "\n"; sudah = true; }
                } else if (!(a == base.size() && ln.empty())) {
                    out += ln + "\n";
                }
                if (e == std::string::npos) break;
                a = e + 1;
            }
            if (!sudah) out += "maksimal=" + std::to_string(mk) + "\n";
            bool ok = false;
            DWORD attr = GetFileAttributesA(paths[i].c_str());
            if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_READONLY))
                SetFileAttributesA(paths[i].c_str(), attr & ~FILE_ATTRIBUTE_READONLY);
            FILE* f = fopen(paths[i].c_str(), "wb");
            if (f) {
                ok = fwrite(out.data(), 1, out.size(), f) == out.size();
                if (fflush(f) != 0) ok = false;
                if (fclose(f) != 0) ok = false;
            }
            int maksDisk = -1;
            if (ok) ok = tampilan_maksimal_di_file(paths[i], &maksDisk) && maksDisk == mk;
            if (!ok) okSemua = false;
        }
        if (okSemua) break;
        if (attempt == 0 && wl) { cfg_lock_apply(false,false); dibuka = true; continue; }
        break;
    }
    if (dibuka) cfg_lock_apply(true, false); // v54 B1 relock dari wl awal, hanya kalau sempat unlock
    char lb[320];
    snprintf(lb, sizeof(lb), "maksimal=%d %s %s", mk, why,
             okSemua ? "dua salinan ok" : "GAGAL");
    log_launch("SIMPAN", lb, okSemua ? 0 : -1);
    if (!okSemua && g_saveFail.find("tampilan.txt") == std::string::npos) {
        if (!g_saveFail.empty()) g_saveFail += ", ";
        g_saveFail += "tampilan.txt";
    }
    return okSemua;
}
// Samakan memori g_maksimal dari disk (OR dua salinan) dan
// samakan dua salinan tertulis kalau beda/belum ada barisnya.
// Dipanggil startup (sebelum jendela dibuat) + buka
// Pengaturan (sebelum snapshot/checkbox): checkbox kecentang
// WAJIB berarti maksimal=1 di disk dua salinan.
static void maksimal_sinkron_disk(const char* why) {
    int md = 0; bool lengkap = false;
    if (maksimal_baca_disk(&md, &lengkap)) {
        g_maksimal = md;
        if (!lengkap) maksimal_tulis_disk(g_maksimal, why);
    } else {
        maksimal_tulis_disk(g_maksimal, why);
    }
}
// v49 cfg_pulih, diaudit v50 (lihat cfg_pulih_terbaik):
// sekali saja pakai marker, gabung kunci hilang saja, sumber
// terbaru, unlock hanya kalau menulis, client lewati folder
// server. Config sekarang tidak ditimpa utuh/basi.
static std::string cfg_baca_file(const std::string& p) {
    FILE* f = cfg_fopen_baca(p);
    if (!f) return "";
    std::string s; char b[4096]; size_t n;
    while ((n = fread(b, 1, sizeof(b), f)) > 0) s.append(b, n);
    fclose(f); return s;
}
static bool cfg_tulis_file(const std::string& p, const std::string& s) {
    DWORD a = GetFileAttributesA(p.c_str());
    if (a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_READONLY))
        SetFileAttributesA(p.c_str(), a & ~FILE_ATTRIBUTE_READONLY);
    FILE* f = fopen(p.c_str(), "wb");
    if (!f) return false;
    bool ok = fwrite(s.data(), 1, s.size(), f) == s.size();
    if (fclose(f) != 0) ok = false;
    return ok;
}
static std::vector<std::string> cfg_sumber(const char* name) {
    std::vector<std::string> v;
    auto add = [&](const std::string& p) {
        for (auto& x : v) if (_stricmp(x.c_str(), p.c_str()) == 0) return;
        v.push_back(p);
    };
    add(data_dir() + "\\" + name);
    add(std::string(g_exeDir) + "\\" + name);
    // backup-config semua tanggal (terbaru dulu urutan nama)
    std::string bak = data_dir() + "\\backup-config";
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA((bak + "\\*").c_str(), &fd);
    std::vector<std::string> subs;
    if (h != INVALID_HANDLE_VALUE) {
        do { if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                 fd.cFileName[0] != '.') subs.push_back(fd.cFileName);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    std::sort(subs.begin(), subs.end(), std::greater<std::string>());
    for (auto& s : subs) add(bak + "\\" + s + "\\" + name);
#if GM_IS_SERVER
    // v50: client lewati folder server -- config client tidak
    // boleh ketarik dari folder server (beda PC/peran).
    add(std::string("F:\\GameMenuPlus\\Data\\") + name);
    add(std::string("F:\\GameMenuPlus\\") + name);
    add(std::string("D:\\Game Menu Server\\Data\\") + name);
    add(std::string("D:\\Game Menu Server\\") + name);
#endif
    return v;
}
static std::map<std::string, std::string> cfg_parse_kv(const std::string& s) {
    std::map<std::string, std::string> m;
    size_t a = 0;
    while (a <= s.size()) {
        size_t e = s.find('\n', a);
        std::string ln = s.substr(a, e == std::string::npos ? std::string::npos : e - a);
        trim_str(ln);
        if (!ln.empty() && ln[0] != '#') {
            size_t eq = ln.find('=');
            if (eq != std::string::npos) {
                std::string k = ln.substr(0, eq), val = ln.substr(eq + 1);
                trim_str(k); trim_str(val);
                if (!k.empty()) m[k] = val;
            }
        }
        if (e == std::string::npos) break;
        a = e + 1;
    }
    return m;
}
// v50 audit v49: cfg_pulih TIDAK jalan tiap start lagi.
// - Sekali saja: marker Data\cfg-pulih-v50.txt; sudah ada =
//   langsung balik, tanpa unlock/relock (dulu tiap boot
//   unlock+relock+decrypt telegram + bisa menghidupkan nilai
//   yang sengaja dikosongkan Ade tiap restart).
// - tampilan.txt yang ADA tidak ditimpa utuh: cuma kunci yang
//   HILANG (tidak ada barisnya) yang ditambah di akhir, isi
//   sekarang dipertahankan persis termasuk kunci kosong
//   sengaja. Tampilan hilang/kosong total baru dipulihkan
//   utuh dari sumber terbaru.
// - Sumber dipilih yang TERBARU (mtime), bukan skor/terbesar:
//   backup basi tidak menang atas salinan baru.
// - File teks lain: hanya kalau sekarang kosong/hilang, dari
//   sumber terbaru yang ada isinya.
// - Unlock HANYA kalau ada yang benar-benar ditulis.
static unsigned long long cfg_mtime(const std::string& p) {
    WIN32_FILE_ATTRIBUTE_DATA d;
    if (!GetFileAttributesExA(p.c_str(), GetFileExInfoStandard, &d)) return 0;
    return ((unsigned long long)d.ftLastWriteTime.dwHighDateTime << 32) |
           d.ftLastWriteTime.dwLowDateTime;
}
// Sumber yang ada, urut terbaru dulu.
static std::vector<std::string> cfg_sumber_terbaru(const char* name) {
    std::vector<std::string> v = cfg_sumber(name);
    std::vector<std::string> ada;
    for (auto& p : v)
        if (GetFileAttributesA(p.c_str()) != INVALID_FILE_ATTRIBUTES) ada.push_back(p);
    std::stable_sort(ada.begin(), ada.end(),
        [](const std::string& a, const std::string& b) {
            return cfg_mtime(a) > cfg_mtime(b);
        });
    return ada;
}
static void cfg_pulih_terbaik() {
    ensure_data_dir();
    std::string marker = data_dir() + "\\cfg-pulih-v50.txt";
    if (GetFileAttributesA(marker.c_str()) != INVALID_FILE_ATTRIBUTES)
        return; // sudah pernah: jangan sentuh apa-apa lagi
    struct Tulis { std::string path, isi, dari; };
    std::vector<Tulis> tulis;
    // --- tampilan.txt ---
    {
        std::string dataPath = data_dir() + "\\tampilan.txt";
        std::string exePath = std::string(g_exeDir) + "\\tampilan.txt";
        std::string isiData = cfg_baca_file(dataPath);
        std::string isiExe = cfg_baca_file(exePath);
        std::string trimData = isiData, trimExe = isiExe;
        trim_str(trimData); trim_str(trimExe);
        if (trimData.empty() && trimExe.empty()) {
            // tampilan hilang total: pulihkan utuh dari sumber
            // terbaru yang ada isinya (bukan Data/exe kosong itu).
            for (auto& p : cfg_sumber_terbaru("tampilan.txt")) {
                if (_stricmp(p.c_str(), dataPath.c_str()) == 0 ||
                    _stricmp(p.c_str(), exePath.c_str()) == 0) continue;
                std::string isi = cfg_baca_file(p);
                std::string t = isi; trim_str(t);
                if (t.empty() || cfg_parse_kv(isi).empty()) continue;
                tulis.push_back({dataPath, isi, p});
                tulis.push_back({exePath, isi, p});
                break;
            }
        } else {
            // nilai kunci dari sumber terbaru dulu (pertama menang)
            std::map<std::string, std::string> sumberKv;
            std::map<std::string, std::string> sumberDari;
            for (auto& p : cfg_sumber_terbaru("tampilan.txt")) {
                for (auto& kv : cfg_parse_kv(cfg_baca_file(p)))
                    if (!kv.second.empty() && !sumberKv.count(kv.first)) {
                        sumberKv[kv.first] = kv.second;
                        sumberDari[kv.first] = p;
                    }
            }
            // tiap salinan yang ada: tambah HANYA kunci hilang
            const std::string paths[2] = {dataPath, exePath};
            const std::string isis[2] = {isiData, isiExe};
            for (int i = 0; i < 2; i++) {
                std::string t = isis[i]; trim_str(t);
                if (t.empty()) continue; // salinan kosong tidak dibuatkan
                auto kini = cfg_parse_kv(isis[i]);
                std::string tambah, dari;
                for (auto& kv : sumberKv)
                    if (!kini.count(kv.first)) {
                        tambah += kv.first + "=" + kv.second + "\n";
                        if (dari.empty()) dari = sumberDari[kv.first];
                    }
                if (tambah.empty()) continue;
                std::string out = isis[i];
                if (!out.empty() && out.back() != '\n') out += "\n";
                out += "# kunci dipulihkan v50 (yang lain tidak diubah)\n" + tambah;
                tulis.push_back({paths[i], out, dari});
            }
        }
    }
    // --- file teks lain: sekarang kosong/hilang -> sumber terbaru ---
    static const char* teks[] = {
        "harga.txt", "pengumuman.txt", "teks-berjalan.txt", "kategori.txt",
        "covers-path.txt", "skin.txt", "proteksi.txt", "kata-blokir.txt",
        "daftar-game.txt", "kecuali-1game.txt", "barang.txt", "tagihan.txt",
        "pc-nama.txt", nullptr
    };
    for (int i = 0; teks[i]; i++) {
        std::string dataPath = data_dir() + "\\" + teks[i];
        std::string kiniTrim = cfg_baca_file(dataPath); trim_str(kiniTrim);
        bool kosong = kiniTrim.empty() ||
            (strcmp(teks[i], "kategori.txt") == 0 &&
             kiniTrim.find('\n') == std::string::npos &&
             kiniTrim.rfind("#pilihan-baku", 0) == 0);
        if (!kosong) continue;
        for (auto& p : cfg_sumber_terbaru(teks[i])) {
            if (_stricmp(p.c_str(), dataPath.c_str()) == 0) continue;
            std::string isi = cfg_baca_file(p);
            std::string t = isi; trim_str(t);
            if (t.empty()) continue;
            tulis.push_back({dataPath, isi, p}); // terbaru yang ada isi
            break;
        }
    }
    bool semuaOk = true;
    if (!tulis.empty()) {
        bool wl = cfg_is_locked();
        if (wl) cfg_lock_apply(false, false); // unlock hanya menulis
        for (auto& w : tulis) {
            bool ok = cfg_tulis_file(w.path, w.isi);
            if (!ok) semuaOk = false;
            char lb[512];
            snprintf(lb, sizeof(lb), "%s dari %s %s",
                     w.path.c_str(), w.dari.c_str(), ok ? "ok" : "GAGAL");
            log_launch("CFG-PULIH", lb, ok ? 0 : -1);
        }
        if (wl) cfg_lock_apply(true, false);
    }
    if (semuaOk) {
        // marker sekali: boot berikutnya cfg_pulih tidak jalan lagi
        if (cfg_tulis_file(marker, "selesai=1\n"))
            SetFileAttributesA(marker.c_str(),
                FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
    }
}
// ---------------- tampilan: zoom + ukuran poster (tampilan.txt) ----------------
static void load_tampilan() {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", data_path_read("tampilan.txt").c_str());
    FILE* f = cfg_fopen_baca(path);
    if (!f) return;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        trim(line);
        if (!line[0] || line[0] == '#') continue;
        if (strncmp(line, "zoom=", 5) == 0) g_zoom = atoi(line + 5);
        else if (strncmp(line, "lebar=", 6) == 0) g_baseW = atoi(line + 6);
        else if (strncmp(line, "tinggi=", 7) == 0) g_baseH = atoi(line + 7);
        else if (strncmp(line, "latar=", 6) == 0) {
            // latar=RRGGBB (hex); kosong = ikuti warna skin
            unsigned int v = 0;
            if (sscanf(line + 6, "%06x", &v) == 1) {
                g_bgColor = RGB((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF);
                g_bgCustom = true;
            } else g_bgCustom = false; // v23: latar= kosong = ikut skin (Batal pulih)
        }
        else if (strncmp(line, "tutup=", 6) == 0) g_canClose = atoi(line + 6) ? 1 : 0;
        else if (strncmp(line, "tutup_sesudah_main=", 19) == 0) g_closeAfterPlay = atoi(line + 19) ? 1 : 0;
        else if (strncmp(line, "minimize_sesudah_main=", 22) == 0) g_minimizeAfterPlay = atoi(line + 22) ? 1 : 0;
        else if (strncmp(line, "tampil_ticker=", 14) == 0) g_tickerOn = atoi(line + 14) ? 1 : 0;
        else if (strncmp(line, "latar_gambar=", 13) == 0) {
            // latar_gambar= : nama file gambar di sebelah exe; kosong = tidak pakai gambar
            strncpy(g_bgImageFile, line + 13, sizeof(g_bgImageFile) - 1);
            g_bgImageFile[sizeof(g_bgImageFile) - 1] = 0;
            trim(g_bgImageFile);
            g_bgImage = g_bgImageFile[0] != 0;
        }
        else if (strncmp(line, "latar_zoom=", 11) == 0) {
            // format lama (v16): satu angka buat kedua sumbu
            int z = atoi(line + 11);
            if (z < 10) z = 10; if (z > 300) z = 300;
            g_bgW = z; g_bgH = z;
        }
        else if (strncmp(line, "latar_lebar=", 12) == 0) {
            g_bgW = atoi(line + 12);
            if (g_bgW < 10) g_bgW = 10; if (g_bgW > 300) g_bgW = 300;
        }
        else if (strncmp(line, "latar_tinggi=", 13) == 0) {
            g_bgH = atoi(line + 13);
            if (g_bgH < 10) g_bgH = 10; if (g_bgH > 300) g_bgH = 300;
        }
        else if (strncmp(line, "db_path=", 8) == 0) {
            // db_path= : folder database (server/client); kosong = di sebelah exe
            g_dbPathCfg = line + 8;
            while (!g_dbPathCfg.empty() && (g_dbPathCfg.back() == ' ' || g_dbPathCfg.back() == '\t'))
                g_dbPathCfg.pop_back();
            while (!g_dbPathCfg.empty() && g_dbPathCfg.back() == '\\')
                g_dbPathCfg.pop_back();
        }
        else if (strncmp(line, "server=", 7) == 0) {
            // v30 server= : alamat IP/host server GameMenu (khusus client).
            // Kosong / cuma spasi -> default 192.168.1.2.
            g_serverHost = line + 7;
            trim_str(g_serverHost);
            // v52: server Ade 192.168.1.2; default lama .1 salah
            // dan tidak boleh menimpa .2 di salinan mana pun.
            if (g_serverHost.empty() || g_serverHost == "192.168.1.1")
                g_serverHost = "192.168.1.2";
        }
        else if (strncmp(line, "port=", 5) == 0) {
            // v30 port= : port TCP server (khusus client buat konek, server
            // buat listen). Bukan angka / di luar 1-65535 -> default 18899.
            int p = atoi(line + 5);
            if (p >= 1 && p <= 65535) g_serverPort = p;
        }
        else if (strncmp(line, "maksimal=", 9) == 0) g_maksimal = atoi(line + 9) ? 1 : 0;
        else if (strncmp(line, "judul=", 6) == 0) {
            // v33.5: judul= : judul jendela utama (mis. "Menu Game - Jink.Net").
            // Kosong = default. Ade edit tampilan.txt + restart, judul berubah.
            std::string v = line + 6;
            trim_str(v);
            if (v.size() > 200) v = v.substr(0, 200);
            g_judul = v.empty() ? "GameMenu+" : v; // v23 kosong = default
            update_display_title();
        }
        else if (strncmp(line, "panel_lebar=", 12) == 0) {
            SIDEBAR_W = atoi(line + 12);
            if (SIDEBAR_W < 200) SIDEBAR_W = 200; if (SIDEBAR_W > 500) SIDEBAR_W = 500;
        }
        else if (strncmp(line, "panel_qr=", 9) == 0) {
            g_panelQr = atoi(line + 9);
            if (g_panelQr < 0) g_panelQr = 0; if (g_panelQr > 220) g_panelQr = 220;
        }
        else if (strncmp(line, "panel_qris=", 11) == 0) g_panelQris = atoi(line + 11) ? 1 : 0;
        else if (strncmp(line, "panel_harga=", 12) == 0) g_panelHarga = atoi(line + 12) ? 1 : 0;
        else if (strncmp(line, "panel_pengumuman=", 17) == 0) g_panelUmum = atoi(line + 17) ? 1 : 0;
        else if (strncmp(line, "panel_buka=", 11) == 0) g_panelBuka = atoi(line + 11) ? 1 : 0;
        else if (strncmp(line, "onegame=", 8) == 0) g_oneGame = atoi(line + 8) ? 1 : 0;
        else if (strncmp(line, "drivelock=", 10) == 0) {
            // drivelock= : huruf drive yang dikunci (A-Z), kosong = mati.
            // Server saja (diatur dari Pengaturan server); client abaikan
            // nilai lokal ini kalau terhubung ke server (pakai nilai server).
            // Huruf C (drive sistem) selalu ditolak.
            char c = line[10];
            if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
            g_driveLetter = (c >= 'A' && c <= 'Z' && c != 'C') ? c : 0;
        }
    }
    fclose(f);
    // v48: db_path= kosong di salinan yang dibaca (Data\ basi)
    // tidak boleh menutupi db_path= asli di salinan satunya.
    if (g_dbPathCfg.empty()) {
        std::string alt = tampilan_dbpath_di_file(data_dir() + "\\tampilan.txt");
        if (alt.empty()) alt = tampilan_dbpath_di_file(std::string(g_exeDir) + "\\tampilan.txt");
        if (!alt.empty()) g_dbPathCfg = alt;
    }
    // v40: maksimal= OR dua salinan (Data\ + sebelah exe);
    // salinan basi maksimal=0 tidak menang atas yang 1.
    { int md = 0; bool lg = false;
      if (maksimal_baca_disk(&md, &lg)) g_maksimal = md; }
    // panel_buka= cuma dipakai pas pertama buka (biar tombol << tidak direset tiap Muat Ulang)
    if (g_panelFirstLoad) { g_sidebarOpen = g_panelBuka ? true : false; g_panelFirstLoad = false; }
    if (g_zoom < 50) g_zoom = 50; if (g_zoom > 200) g_zoom = 200;
    if (g_baseW < 60) g_baseW = 60; if (g_baseW > 400) g_baseW = 400;
    if (g_baseH < 60) g_baseH = 60; if (g_baseH > 400) g_baseH = 400;
}
// v39: Simpan tampilan WAJIB tertulis + terverifikasi.
// Laporan Ade 14 Des 03:11: centang Buka maximize sudah
// kesimpen dari tadi, tapi log START maksimal=0 zoomed=0.
// Akar: save_tampilan lama fopen("w") gagal = return diam,
// CopyFile salinan exeDir gagal = diam, g_saveFail tidak
// pernah diisi jalur ini, jadi dialog Pengaturan tutup
// seolah tersimpan padahal maksimal= di disk tetap 0
// (file readonly / sisa Kunci File icacls deny / salinan
// basi). Sekarang: isi dibangun sekali, ditulis PAKSA ke
// DUA salinan (Data\ + sebelah exe) sendiri-sendiri,
// atribut readonly dibersihkan dulu, sesudah tulis DIBACA
// ULANG dua-duanya dan maksimal= wajib sama dengan
// checkbox. Gagal salah satu = g_saveFail diisi
// tampilan.txt, ST_SAVE tampil pesan + dialog tetap
// terbuka. Hasil dicatat ke GameMenu.log (baris SIMPAN).
static bool save_tampilan() {
    // v44: client config terkunci otomatis; simpan program sendiri
    // buka kunci sebentar lalu kunci lagi (Pengaturan sudah unlock
    // di luar -> cfg_is_locked false -> tidak dobel).
    bool wlSave = cfg_is_locked(); if (wlSave) cfg_lock_apply(false,false);
    std::string isi;
    auto addf = [&isi](const char* fmt, ...) {
        char buf[1024];
        va_list ap; va_start(ap, fmt);
        vsnprintf(buf, sizeof(buf), fmt, ap);
        va_end(ap);
        isi += buf;
    };
    addf("# Tampilan GameMenu\n");
    addf("# zoom= : perbesaran poster (%%, 50-200)\n");
    addf("zoom=%d\n", g_zoom);
    addf("# lebar= / tinggi= : ukuran dasar poster (pixel, 60-400)\n");
    addf("lebar=%d\ntinggi=%d\n", g_baseW, g_baseH);
    addf("# latar= : warna background (hex RRGGBB); kosong = ikuti warna skin\n");
    if (g_bgCustom)
        addf("latar=%02X%02X%02X\n", GetRValue(g_bgColor), GetGValue(g_bgColor), GetBValue(g_bgColor));
    else
        addf("latar=\n");
    addf("# tutup= : 1 = GameMenu bisa ditutup (tombol X), 0 = dikunci tidak bisa ditutup\n");
    addf("tutup=%d\n", g_canClose);
    addf("# tutup_sesudah_main= : v33.1 GLOBAL, 1 = tutup GameMenu sesudah game dibuka (server: buat semua client; client: lokal kalau tidak konek), 0 = menu tetap terbuka. Server sendiri tidak pernah auto-close.\n");
    addf("tutup_sesudah_main=%d\n", g_closeAfterPlay);
    addf("# minimize_sesudah_main= : v33.13 GLOBAL, 1 = minimize GameMenu ke taskbar sesudah game dibuka (server: buat semua client; client: lokal kalau tidak konek), 0 = menu tetap tampil. Default 1. Server sendiri tidak pernah auto-minimize.\n");
    addf("minimize_sesudah_main=%d\n", g_minimizeAfterPlay);
    addf("# tampil_ticker= : v33.16 (dikembalikan dari v33.14), 1 = tampilkan teks berjalan pengumuman, 0 = sembunyikan strip ticker. Default 1.\n");
    addf("tampil_ticker=%d\n", g_tickerOn);
    addf("# latar_gambar= : nama file gambar background di sebelah exe; kosong = tidak pakai gambar\n");
    addf("latar_gambar=%s\n", g_bgImage ? g_bgImageFile : "");
    addf("# latar_lebar= / latar_tinggi= : ukuran gambar background dalam persen (10-300, 100 = menuhin layar)\n");
    addf("latar_lebar=%d\n", g_bgW);
    addf("latar_tinggi=%d\n", g_bgH);
    addf("# db_path= : folder database (server/client, misal \\\\SERVER\\GameMenu); kosong = di sebelah exe\n");
    addf("db_path=%s\n", g_dbPathCfg.c_str());
    addf("# server= : alamat IP/host server GameMenu (khusus client v30; default 192.168.1.2)\n");
    addf("server=%s\n", g_serverHost.c_str());
    addf("# port= : port TCP server v30 (1-65535; default 18899; server=listen, client=konek)\n");
    addf("port=%d\n", g_serverPort);
    addf("# maksimal= : 1 = buka langsung maximize, 0 = buka ukuran normal (1120x680)\n");
    addf("maksimal=%d\n", g_maksimal);
    addf("# judul= : judul jendela utama (kosong = \"GameMenu+\"; edit + restart buat ganti)\n");
    addf("judul=%s\n", g_judul.c_str());
    addf("# panel_lebar= : lebar panel kiri (pixel, 200-500; 240 = bawaan)\n");
    addf("panel_lebar=%d\n", SIDEBAR_W);
    addf("# panel_qr= : ukuran gambar QR (pixel, 80-220; 0 = 200 tetap, ukuran awal)\n");
    addf("panel_qr=%d\n", g_panelQr);
    addf("# panel_qris= / panel_harga= / panel_pengumuman= : 1 = seksi ditampilkan, 0 = disembunyikan\n");
    addf("panel_qris=%d\n", g_panelQris);
    addf("panel_harga=%d\n", g_panelHarga);
    addf("panel_pengumuman=%d\n", g_panelUmum);
    addf("# panel_buka= : 1 = panel terbuka tiap GameMenu dibuka, 0 = tertutup\n");
    addf("panel_buka=%d\n", g_panelBuka);
    addf("# onegame= : (server) 1 = cuma 1 game yang jalan, 0 = bebas buka banyak game\n");
    addf("onegame=%d\n", g_oneGame);
    addf("# drivelock= : (server) huruf drive yang dikunci (A-Z, tanpa C), kosong = mati\n");
    if (g_driveLetter) addf("drivelock=%c\n", g_driveLetter);
    else addf("drivelock=\n");
    // tulis paksa dua salinan + verifikasi baca ulang
    const std::string paths[2] = { data_path_write("tampilan.txt"),
                                   std::string(g_exeDir) + "\\tampilan.txt" };
    bool okSemua = true;
    for (int i = 0; i < 2; i++) {
        bool ok = false;
        DWORD attr = GetFileAttributesA(paths[i].c_str());
        if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_READONLY))
            SetFileAttributesA(paths[i].c_str(), attr & ~FILE_ATTRIBUTE_READONLY);
        FILE* f = fopen(paths[i].c_str(), "wb");
        if (f) {
            ok = fwrite(isi.data(), 1, isi.size(), f) == isi.size();
            if (fflush(f) != 0) ok = false;
            if (fclose(f) != 0) ok = false;
        }
        int maksDisk = -1;
        if (ok) ok = tampilan_maksimal_di_file(paths[i], &maksDisk) && maksDisk == g_maksimal;
        if (!ok) {
            okSemua = false;
            char lb[512];
            snprintf(lb, sizeof(lb), "tampilan maksimal=%d salinan=%s GAGAL path=%s",
                     g_maksimal, i == 0 ? "Data" : "exeDir", paths[i].c_str());
            log_launch("SIMPAN", lb, -1);
        }
    }
    if (okSemua) {
        char lb[256];
        snprintf(lb, sizeof(lb), "tampilan maksimal=%d dua salinan ok", g_maksimal);
        log_launch("SIMPAN", lb, 0);
    }
    if (!okSemua && g_saveFail.find("tampilan.txt") == std::string::npos) {
        if (!g_saveFail.empty()) g_saveFail += ", ";
        g_saveFail += "tampilan.txt";
    }
    if (wlSave) cfg_lock_apply(true,false);
    return okSemua;
}
// ---- PANEL KIRI (QRIS / HARGA / PENGUMUMAN; perintah Ade 24 Nov 2026) ----
// baca isi file teks utuh (harga.txt / pengumuman.txt); "" kalau tidak ada.
// \r\n disamakan jadi \n biar DrawString pindah baris dengan benar.
static std::string read_text_file(const char* name) {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", data_path_read(name).c_str());
    FILE* f = cfg_fopen_baca(path);
    if (!f) return "";
    std::string s;
    char buf[4096];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), f)) > 0) s.append(buf, n);
    fclose(f);
    std::string out;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '\r') continue;
        out.push_back(s[i]);
    }
    return out;
}
// muat ulang isi panel kiri: gambar QRIS + teks harga + teks pengumuman.
// v33.20: HANYA server yang baca file panel lokal. Client TIDAK lagi baca
// file panel lokal — data panel (QRIS/HARGA/PENGUMUMAN) diambil dari server
// di client_refresh_queue(); panggilan ini jadi no-op di client.
// v33.46: client JUGA baca file panel lokal (Data\) sebagai CADANGAN offline —
// hanya isi yang masih kosong (data dari server tetap menang). Jadi panel
// tetap tampil walau server mati pas client nyala.
static void load_sidebar() {
#if GM_IS_SERVER
    if (g_qrisBmp) { delete g_qrisBmp; g_qrisBmp = nullptr; }
    const char* cand[] = {"qris.png", "qris.jpg", "qris.jpeg"};
    for (int i = 0; i < 3 && !g_qrisBmp; i++) {
        char path[MAX_PATH];
        snprintf(path, sizeof(path), "%s", data_path_read(cand[i]).c_str());
        Bitmap* b = qris_bitmap_baca(path); // v52 terkunci tetap terbaca
        if (b && b->GetLastStatus() == Ok) g_qrisBmp = b;
        else delete b;
    }
    g_hargaText = read_text_file("harga.txt");
    g_umumText = read_text_file("pengumuman.txt");
#else
    // v33.46: cadangan offline — isi hanya yang masih kosong, supaya data
    // panel dari server (kalau ada) tidak tertimpa file lokal.
    if (!g_qrisBmp) {
        const char* cand[] = {"qris.png", "qris.jpg", "qris.jpeg"};
        for (int i = 0; i < 3 && !g_qrisBmp; i++) {
            char path[MAX_PATH];
            snprintf(path, sizeof(path), "%s", data_path_read(cand[i]).c_str());
            Bitmap* b = qris_bitmap_baca(path); // v52 terkunci tetap terbaca
            if (b && b->GetLastStatus() == Ok) g_qrisBmp = b;
            else delete b;
        }
    }
    if (g_hargaText.empty()) g_hargaText = read_text_file("harga.txt");
    if (g_umumText.empty()) g_umumText = read_text_file("pengumuman.txt");
#endif
}
// kunci/buka tombol X jendela utama sesuai g_canClose
static void apply_close_lock() {
    if (!g_hwnd) return;
    HMENU sm = GetSystemMenu(g_hwnd, FALSE);
    if (sm) EnableMenuItem(sm, SC_CLOSE, MF_BYCOMMAND | (can_close_effective() ? MF_ENABLED : MF_GRAYED));
}
static void apply_tile_size() {
    RECT rc; GetClientRect(g_hwnd, &rc);
    g_cols = grid_cols(rc.right);
    update_scroll();
    invalidate_full(g_hwnd);
}
static void layout_bottom_bar() {
    RECT rc; GetClientRect(g_hwnd, &rc);
    int y = rc.bottom - STATUS_H - BOTTOM_H;
    MoveWindow(hZoom, 12, y + 4, 220, 20, TRUE);
    // bar bawah (dari kanan): Pengaturan, Statistik, Antrean PC, Buku Utang
    // v43: sama server+client lagi (Pengaturan client balik terbatas).
    MoveWindow(hStat, rc.right - 224, y + 4, 100, 20, TRUE);
    MoveWindow(hSet, rc.right - 112, y + 4, 100, 20, TRUE);
    MoveWindow(hQueue, rc.right - 336, y + 4, 100, 20, TRUE);
    MoveWindow(hUtang, rc.right - 448, y + 4, 100, 20, TRUE);
}

// ---------------- filter / layout ----------------
// v18: pilihan kategori baku, bisa ditambah/dihapus Ade sendiri dari
// tab Database Pengaturan, tersimpan satu nama per baris di
// Data\kategori.txt. Pilihan awal di bawah ini digabung SEKALI saja
// (baris penanda "#pilihan-baku" di kategori.txt; file lama v17 yang
// belum ada penandanya ikut digabung sekali); sesudah itu isi file
// yang menang, jadi pilihan yang Ade hapus tidak muncul lagi sendiri
// (file tinggal penanda = memang tidak ada pilihan). Hapus pilihan hanya
// menghapus namanya dari daftar pilihan: game yang memakai kategori
// itu TIDAK dihapus dan kategorinya tidak diubah, jadi nama itu
// tetap tampil di dropdown selama masih ada game yang memakainya.
static const char* KATEGORI_BAKU[] = {
    "Action", "Sport", "Racing", "RPG", "FPS", "MOBA",
    "Simulator", "Horror", "Adventure", "Puzzle", "Strategy", "Casual",
    nullptr
};
static bool kategori_sama(const std::string& a, const std::string& b) {
    return _stricmp(a.c_str(), b.c_str()) == 0;
}
static bool kategori_pilihan_save(const std::vector<std::string>& v) {
    FILE* f = fopen(data_path_write("kategori.txt").c_str(), "wb");
    if (!f) return false;
    // penanda: pilihan awal sudah pernah digabung, jangan digabung lagi
    const char* tanda = "#pilihan-baku\r\n";
    fwrite(tanda, 1, strlen(tanda), f);
    for (auto& c : v) { fwrite(c.data(), 1, c.size(), f); fwrite("\r\n", 1, 2, f); }
    fclose(f);
    return true;
}
static std::vector<std::string> kategori_pilihan_load(bool seed_if_missing) {
    std::vector<std::string> out;
    std::string path = data_path_read("kategori.txt");
    bool adaFile = file_exists(path.c_str());
    bool adaPenanda = false;
    if (adaFile) {
        FILE* kf = cfg_fopen_baca(path);
        if (kf) {
            char ln[256];
            while (fgets(ln, sizeof(ln), kf)) {
                std::string c = ln; trim_str(c);
                if (c.rfind("#pilihan-baku", 0) == 0) { adaPenanda = true; continue; }
                if (c.empty() || c[0] == '#' || kategori_sama(c, "All Game")) continue;
                bool dup = false;
                for (auto& e : out) if (kategori_sama(e, c)) { dup = true; break; }
                if (!dup) out.push_back(c);
            }
            fclose(kf);
        }
    }
    if (seed_if_missing && !adaPenanda) {
        // gabung pilihan awal sekali: urutan baku dulu, isi lama
        // (mis. kategori buatan v17) tetap dipertahankan di belakang
        std::vector<std::string> gabung;
        for (int i = 0; KATEGORI_BAKU[i]; i++) gabung.push_back(KATEGORI_BAKU[i]);
        for (auto& c : out) {
            bool dup = false;
            for (auto& e : gabung) if (kategori_sama(e, c)) { dup = true; break; }
            if (!dup) gabung.push_back(c);
        }
        out = gabung;
        // file config lagi terkunci: tampilkan gabungan di memori saja,
        // jangan bikin/ubah file di luar kunci (tambah/hapus pilihan
        // membuka kunci sementara lalu menyimpan + penanda)
        if (!file_exists((std::string(g_exeDir) + "\\config-lock.txt").c_str()))
            kategori_pilihan_save(out);
    }
    return out;
}
static void fill_categories() {
    SendMessageA(hCat, CB_RESETCONTENT, 0, 0);
    SendMessageA(hCat, CB_ADDSTRING, 0, (LPARAM)"All Game");
    // kategori bawaan selalu ada, walau belum ada gamenya
    SendMessageA(hCat, CB_ADDSTRING, 0, (LPARAM)"Online Game");
    SendMessageA(hCat, CB_ADDSTRING, 0, (LPARAM)"Offline Game");
    std::vector<std::string> seen = {"All Game", "Online Game", "Offline Game"};
    { // v18: pilihan kategori baku dari kategori.txt (server yang
      // menulis pilihan awal; client hanya membaca yang sudah ada)
#if GM_IS_SERVER
        auto pilihan = kategori_pilihan_load(true);
#else
        // v33 (Plus): kategori server (KATEGORI_LIST) yang utama,
        // kategori.txt lokal client cuma tambahan di belakang.
        auto pilihan = g_kategoriServer;
        for (auto& c : kategori_pilihan_load(false)) {
            bool dup = false;
            for (auto& e : pilihan) if (kategori_sama(e, c)) { dup = true; break; }
            if (!dup) pilihan.push_back(c);
        }
#endif
        for (auto& c : pilihan) {
            bool dup = false;
            for (auto& e : seen) if (kategori_sama(e, c)) { dup = true; break; }
            if (!dup) {
                seen.push_back(c);
                SendMessageA(hCat, CB_ADDSTRING, 0, (LPARAM)c.c_str());
            }
        }
    }
    for (auto& g : g_games) {
        bool dup = false;
        for (auto& e : seen) if (kategori_sama(e, g.cat)) { dup = true; break; }
        if (!dup) {
            seen.push_back(g.cat);
            SendMessageA(hCat, CB_ADDSTRING, 0, (LPARAM)g.cat.c_str());
        }
    }
    int idx = (int)SendMessageA(hCat, CB_FINDSTRINGEXACT, 0, (LPARAM)g_cat.c_str());
    SendMessageA(hCat, CB_SETCURSEL, idx >= 0 ? idx : 0, 0);
}
static int grid_cols(int cw) {
    int avail = cw - grid_x0();
    int c = (avail - 2 * MARGIN + GAP) / (tile_w() + GAP);
    return c < 1 ? 1 : c;
}
static int grid_h() {
    int rows = (int)((g_view.size() + g_cols - 1) / g_cols);
    return rows * (tile_h() + GAP);
}
static void update_scroll() {
    RECT rc; GetClientRect(g_hwnd, &rc);
    int areaH = grid_bottom(rc) - (TOP_H + 8);
    if (areaH < 1) areaH = 1;
    int total = grid_h();
    int maxPos = total - areaH;
    if (maxPos < 0) maxPos = 0;
    if (g_scroll > maxPos) g_scroll = maxPos;
    if (g_scroll < 0) g_scroll = 0;
    SCROLLINFO si;
    si.cbSize = sizeof(si);
    si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    si.nMin = 0; si.nMax = total; si.nPage = (UINT)areaH; si.nPos = g_scroll;
    SetScrollInfo(g_hwnd, SB_VERT, &si, TRUE);
}
static void refilter() {
    g_view.clear();
    std::string s = g_search;
    std::transform(s.begin(), s.end(), s.begin(), ::tolower);
    for (int i = 0; i < (int)g_games.size(); i++) {
        if (g_cat != "All Game" && g_games[i].cat != g_cat) continue;
        if (!s.empty()) {
            std::string n = g_games[i].name;
            std::transform(n.begin(), n.end(), n.begin(), ::tolower);
            if (n.find(s) == std::string::npos) continue;
        }
        g_view.push_back(i);
    }
    g_scroll = 0;
    update_scroll();
}
static void set_ready_msg() {
    char buf[512];
#if GM_IS_SERVER
    if (g_serverListening)
        snprintf(buf, sizeof(buf), "Siap. %d game dari database. | Server aktif: port %d",
                 (int)g_games.size(), g_serverPort);
    else
        snprintf(buf, sizeof(buf), "Siap. %d game dari database.", (int)g_games.size());
#else
    if (g_remote)
        snprintf(buf, sizeof(buf), "Siap. %d game dari server %s:%d.",
                 (int)g_games.size(), g_serverHost.c_str(), g_serverPort);
    else if (g_cacheMode)
        // v33.4: prefix "OFFLINE — menu dari cache (server mati)" digambar
        // terpisah di status bar (WM_PAINT), jadi di sini cukup jumlah game.
        snprintf(buf, sizeof(buf), "Siap. %d game dari daftar terakhir.",
                 (int)g_games.size());
    else
        snprintf(buf, sizeof(buf), "Siap. %d game dari database lokal (server tidak terjangkau — pakai setting terakhir).",
                 (int)g_games.size());
#endif
    g_msg = buf;
}

// ---------------- launch + log ----------------
static void log_launch(const char* game, const char* url, INT_PTR rc) {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", data_path_write("GameMenu.log").c_str());
    FILE* f = fopen(path, "a");
    if (!f) return;
    SYSTEMTIME st; GetLocalTime(&st);
    fprintf(f, "%04d-%02d-%02d %02d:%02d:%02d | %s | %s | rc=%d\n",
            st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
            game, url, (int)rc);
    fclose(f);
}
// ---- v4 anti-kedip minimize/restore (bug live PC-09 13 Des 2026) ----
// Bukti log v3: JENDELA minimize/restore bergantian tiap 1-3 dtk.
// Satu-satunya SW_MINIMIZE programatik di seluruh source adalah
// minimize-sesudah-buka-game di launch_game; tidak ada timer yang
// minimize. Jadi minimize berulang itu datang dari luar proses ini
// (billing CyberIndo / program lain / klik taskbar) atau klik tile
// berulang, dan restore-nya dari klik taskbar / instance kedua.
// v4: (1) tiap minimize/restore dicatat pemicunya + jendela foreground
// saat itu, (2) minimize EKSTERNAL yang berulang (>=2x dalam 10 dtk,
// bukan klik user, bukan buka-game) langsung di-restore sendiri
// supaya menu tidak kedip hilang-muncul.
static char g_minTrigger[160] = ""; // pemicu minimize/restore berikutnya
static DWORD g_extMinTicks[4] = {0,0,0,0};
static int g_extMinIdx = 0;
#define IDT_ANTIFLAP 77
static void log_window_event(const char* state) {
    char fgInfo[256] = "-";
    HWND fg = GetForegroundWindow();
    if (fg) {
        char cls[64] = "", title[128] = "";
        GetClassNameA(fg, cls, sizeof(cls));
        GetWindowTextA(fg, title, sizeof(title));
        for (char* q = title; *q; q++) if (*q=='|'||*q=='\n'||*q=='\r') *q=' ';
        snprintf(fgInfo, sizeof(fgInfo), "fg=%s:%s", cls, title);
    }
    char buf[448];
    snprintf(buf, sizeof(buf), "%s pemicu=%s %s", state,
             g_minTrigger[0] ? g_minTrigger : "eksternal", fgInfo);
    log_launch("JENDELA", buf, 0);
    g_minTrigger[0] = 0;
}
// v38: maximize PAKSA + terverifikasi. v37 cuma ShowWindow
// SW_MAXIMIZE sekali dan hanya kalau nilai checkbox BERUBAH
// (mk != g_maksimal): kalau maksimal= sudah 1 di config tapi
// jendela lagi ukuran normal (di-restore manual / startup
// ke-override shell), centang+Simpan tidak melakukan apa-apa.
// Sekarang keputusan dari keadaan jendela ASLI (IsZoomed),
// dicoba berurutan ShowWindow -> SC_MAXIMIZE -> SetWindowPos
// sebesar area kerja monitor (scaling 125% PC client: rcWork
// fisik dari MonitorFromWindow, bukan angka tebakan), hasil
// akhir dicatat ke GameMenu.log buat bukti diagnosis.
#define IDT_MAXIMIZE 78
static void force_maximize(HWND hwnd, const char* why) {
    if (!hwnd || !IsWindow(hwnd)) return;
    if (IsIconic(hwnd)) ShowWindow(hwnd, SW_RESTORE);
    if (!IsZoomed(hwnd)) ShowWindow(hwnd, SW_MAXIMIZE);
    if (!IsZoomed(hwnd)) SendMessageA(hwnd, WM_SYSCOMMAND, SC_MAXIMIZE, 0);
    RECT work = {0,0,0,0};
    HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi; mi.cbSize = sizeof(mi);
    if (mon && GetMonitorInfoA(mon, &mi)) work = mi.rcWork;
    if (!IsZoomed(hwnd) && work.right > work.left && work.bottom > work.top) {
        SetWindowPos(hwnd, NULL, work.left, work.top,
                     work.right - work.left, work.bottom - work.top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }
    RECT wr = {0,0,0,0}; GetWindowRect(hwnd, &wr);
    char buf[320];
    snprintf(buf, sizeof(buf),
        "maximize %s zoomed=%d rect=%ld,%ld,%ld,%ld work=%ld,%ld,%ld,%ld",
        why, IsZoomed(hwnd) ? 1 : 0,
        wr.left, wr.top, wr.right, wr.bottom,
        work.left, work.top, work.right, work.bottom);
    log_launch("JENDELA", buf, 0);
}
// v42: kebalikan force_maximize -- jendela balik ukuran normal
// (restore, BUKAN minimize). Dipanggil handler WM_APP+44 saat
// MAKSIMAL=0 dari server/cache mengubah g_maksimal 1->0.
// - Zoomed: SW_RESTORE ke ukuran normal sebelumnya.
// - Minimize dari maximize: JANGAN pop-up (bisa ganggu game);
//   cukup cabut WPF_RESTORETOMAXIMIZED biar restore manual
//   berikutnya mendarat di ukuran normal, tetap minimize.
// - Tidak zoomed tapi rect sebesar area kerja (sisa fallback
//   SetWindowPos force_maximize v38): kecilkan 1120x680 tengah.
// Sudah normal = tidak ngapa-ngapain, tidak log (anti kedip:
// HELLO berkala tidak mengutak-atik jendela yang sudah benar).
static void force_restore_normal(HWND hwnd, const char* why) {
    if (!hwnd || !IsWindow(hwnd)) return;
    RECT work = {0,0,0,0};
    HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi; mi.cbSize = sizeof(mi);
    if (mon && GetMonitorInfoA(mon, &mi)) work = mi.rcWork;
    long workW = work.right - work.left, workH = work.bottom - work.top;
    bool acted = false;
    if (IsIconic(hwnd)) {
        WINDOWPLACEMENT wp; wp.length = sizeof(wp);
        if (GetWindowPlacement(hwnd, &wp) &&
            (wp.flags & WPF_RESTORETOMAXIMIZED)) {
            wp.flags &= ~WPF_RESTORETOMAXIMIZED;
            // ukuran normal tersimpan ikut sebesar layar (sisa
            // fallback v38) -> ganti 1120x680 tengah area kerja
            if (workW > 0 && workH > 0 &&
                wp.rcNormalPosition.right - wp.rcNormalPosition.left >= workW - 2 &&
                wp.rcNormalPosition.bottom - wp.rcNormalPosition.top >= workH - 2) {
                long w = workW < 1120 ? workW : 1120;
                long h = workH < 680 ? workH : 680;
                wp.rcNormalPosition.left = work.left + (workW - w) / 2;
                wp.rcNormalPosition.top = work.top + (workH - h) / 2;
                wp.rcNormalPosition.right = wp.rcNormalPosition.left + w;
                wp.rcNormalPosition.bottom = wp.rcNormalPosition.top + h;
            }
            wp.showCmd = SW_SHOWMINIMIZED; // tetap minimize, tidak pop-up
            acted = SetWindowPlacement(hwnd, &wp) != FALSE;
        }
    } else {
        if (IsZoomed(hwnd)) { ShowWindow(hwnd, SW_RESTORE); acted = true; }
        RECT wr = {0,0,0,0}; GetWindowRect(hwnd, &wr);
        if (workW > 0 && workH > 0 &&
            wr.right - wr.left >= workW - 2 &&
            wr.bottom - wr.top >= workH - 2) {
            long w = workW < 1120 ? workW : 1120;
            long h = workH < 680 ? workH : 680;
            SetWindowPos(hwnd, NULL, work.left + (workW - w) / 2,
                         work.top + (workH - h) / 2, w, h,
                         SWP_NOZORDER | SWP_NOACTIVATE);
            acted = true;
        }
    }
    if (!acted) return;
    RECT wr = {0,0,0,0}; GetWindowRect(hwnd, &wr);
    char buf[320];
    snprintf(buf, sizeof(buf),
        "restore-normal %s zoomed=%d iconic=%d rect=%ld,%ld,%ld,%ld work=%ld,%ld,%ld,%ld",
        why, IsZoomed(hwnd) ? 1 : 0, IsIconic(hwnd) ? 1 : 0,
        wr.left, wr.top, wr.right, wr.bottom,
        work.left, work.top, work.right, work.bottom);
    log_launch("JENDELA", buf, 0);
}
// ---- v33: Main 1 game (monitor proses) ----
// Ambil nama exe dari target game (buat monitor 1-game).
// G_EXE -> basename target; G_ROBLOX -> RobloxPlayerBeta.exe;
// G_URL -> "" (game web tidak punya proses sendiri, tidak ikut 1-game).
static void game_exe_name(Game* g, char* out, int outSz) {
    out[0] = 0;
    if (g->type == G_ROBLOX) {
        strncpy(out, "RobloxPlayerBeta.exe", outSz - 1);
        out[outSz - 1] = 0;
    } else if (g->type == G_EXE) {
        const char* base = strrchr(g->target.c_str(), '\\');
        base = base ? base + 1 : g->target.c_str();
        strncpy(out, base, outSz - 1);
        out[outSz - 1] = 0;
    }
}
// ---- v33.18: daftar pengecualian 1-game (kecuali-1game.txt) ----
// Satu nama per baris; baris kosong + baris diawali '#' diabaikan.
// Berlaku DUA arah: nama exe yang cocok TIDAK dihitung sebagai "game sedang
// jalan", dan nama tile yang cocok BOLEH diklik/dibuka walau ada game lain
// yang sedang jalan. Pencocokan case-insensitive.
// TIDAK ditulis di UI mana pun — pengecualian ini cuma di belakang layar.
static std::string except1_path() {
    return data_path_read("kecuali-1game.txt");
}
static std::string except1_lower(const std::string& s) {
    std::string r = s; trim_str(r);
    for (char& c : r) c = (char)tolower((unsigned char)c);
    return r;
}
// Isi default kalau file belum ada (server saja yang membuat file).
static void except1_ensure_default() {
#if GM_IS_SERVER
    FILE* f = cfg_fopen_baca(except1_path());
    if (f) { fclose(f); return; }
    f = fopen(data_path_write("kecuali-1game.txt").c_str(), "w");
    if (!f) return;
    fprintf(f, "# Nama yang dikecualikan dari aturan 1-game (satu per baris).\n");
    fprintf(f, "# Boleh nama tile (mis. Discord) atau nama exe (mis. Discord.exe).\n");
    fprintf(f, "# Baris kosong + baris diawali '#' diabaikan. Nama tidak boleh mengandung koma.\n");
    fprintf(f, "# Edit + simpan — berlaku ke semua client tanpa restart server.\n");
    fprintf(f, "Discord\nDiscord.exe\n");
    fclose(f);
#endif
}
// Baca file ke g_except1 (dipakai server; client pakai hasil fetch dari server).
static void except1_load() {
    Except1Lock _lock;
    g_except1.clear();
    FILE* f = cfg_fopen_baca(except1_path());
    if (!f) { g_except1Loaded = true; return; }
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        std::string s = line;
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
        trim_str(s);
        if (s.empty() || s[0] == '#') continue;
        if (s.size() > 80) s = s.substr(0, 80);
        g_except1.push_back(s);
    }
    fclose(f);
    g_except1Loaded = true;
}
// Cek apakah nama cocok dengan daftar (case-insensitive). Daftar belum
// dimuat (client baru start / server lama) -> fallback ke "Discord" saja,
// sesuai perilaku sebelum v33.18.
static bool except1_match(const std::string& s) {
    std::string key = except1_lower(s);
    if (key.empty()) return false;
    Except1Lock _lock;
    if (!g_except1Loaded) return key == "discord" || key == "discord.exe";
    for (auto& e : g_except1) if (except1_lower(e) == key) return true;
    return false;
}
static bool is_excluded_exe(const char* exe) { return except1_match(exe ? exe : ""); }
static bool is_excepted_name(const char* name) { return except1_match(name ? name : ""); }
// ---- v33.57: daftar proses game (daftar-game.txt) ----
// Satu nama exe per baris; baris kosong + baris diawali '#' diabaikan.
// Berlaku sebagai sumber (b) penjaga 1-game: proses yang namanya ada di sini
// dihitung sebagai game, selain yang cocok dengan exe tile di database.
// Pencocokan case-insensitive. TIDAK ditulis di UI mana pun.
static std::string gameexe_path() {
    return data_path_read("daftar-game.txt");
}
// Isi default kalau file belum ada (server saja yang membuat file).
static void gameexe_ensure_default() {
#if GM_IS_SERVER
    FILE* f = cfg_fopen_baca(gameexe_path());
    if (f) { fclose(f); return; }
    f = fopen(data_path_write("daftar-game.txt").c_str(), "w");
    if (!f) return;
    fprintf(f, "# Daftar proses game buat penjaga 1-game (satu nama exe per baris).\n");
    fprintf(f, "# Penjaga menghitung proses sebagai game kalau namanya ada di sini\n");
    fprintf(f, "# ATAU cocok dengan exe tile di database. Hapus / tambah nama bebas\n");
    fprintf(f, "# - edit + simpan, berlaku ke semua client tanpa restart server.\n");
    fprintf(f, "# Baris kosong + baris diawali '#' diabaikan.\n");
    for (size_t i = 0; i < sizeof(kGameExeDefaults) / sizeof(kGameExeDefaults[0]); i++)
        fprintf(f, "%s\n", kGameExeDefaults[i]);
    fclose(f);
#endif
}
// Baca file ke g_gameexe (dipakai server; client pakai hasil fetch dari server).
static void gameexe_load() {
    GameexeLock _lock;
    g_gameexe.clear();
    FILE* f = cfg_fopen_baca(gameexe_path());
    if (!f) { g_gameexeLoaded = true; return; }
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        std::string s = line;
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
        trim_str(s);
        if (s.empty() || s[0] == '#') continue;
        if (s.size() > 80) s = s.substr(0, 80);
        g_gameexe.push_back(s);
    }
    fclose(f);
    g_gameexeLoaded = true;
}
// Cek apakah nama cocok dengan daftar (case-insensitive). Daftar belum
// dimuat -> false (penjaga pakai daftar bawaan lewat wrapper-nya).
static bool gameexe_match(const std::string& s) {
    std::string key = except1_lower(s);
    if (key.empty()) return false;
    GameexeLock _lock;
    if (!g_gameexeLoaded) return false;
    for (auto& e : g_gameexe) if (except1_lower(e) == key) return true;
    return false;
}
// Cek apakah game yang dicatat masih jalan.
// return true = masih jalan (state dipertahankan);
// return false = sudah tutup (state dibersihkan) atau memang tidak ada game.
// Grace period 10 detik sesudah launch (Roblox butuh waktu start sebelum
// prosesnya muncul; game .exe langsung muncul tapi grace tidak merugikan).
// Cek PID dulu (kalau ada), lalu nama exe (ToolHelp32). Salah satu hidup
// sudah cukup (launcher yang spawn exe lain lalu keluar tetap ketahuan
// lewat nama exe-nya kalau namanya sama).
static bool scan_running_game() {
    if (!g_runningGame[0]) return false;
    DWORD now = GetTickCount();
    if (now - g_runningSince < 10000) return true; // grace period
    bool alive = false;
    if (g_runningPid) {
        HANDLE h = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, g_runningPid);
        if (h) {
            DWORD code = 0;
            if (GetExitCodeProcess(h, &code) && code == STILL_ACTIVE) alive = true;
            CloseHandle(h);
        }
    }
    if (!alive && g_runningExe[0]) {
        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snap != INVALID_HANDLE_VALUE) {
            PROCESSENTRY32 pe = {0};
            pe.dwSize = sizeof(pe);
            if (Process32First(snap, &pe)) {
                do {
                    if (_stricmp(pe.szExeFile, g_runningExe) == 0) { alive = true; break; }
                } while (Process32Next(snap, &pe));
            }
            CloseHandle(snap);
        }
    }
    if (!alive) {
        g_runningGame[0] = 0; g_runningExe[0] = 0; g_runningPid = 0;
        return false;
    }
    return true;
}
// v33.21: PORTABLE — resolve path game lokal (.exe/.bat) yang menunjuk
// drive/folder lama. Hanya untuk game lokal (bukan Roblox ID / URL —
// launch_game hanya memanggil ini di cabang .exe/.bat). Urutan coba:
//   (1) path tersimpan apa adanya;
//   (2) path relatif -> ditempel ke folder exe;
//   (3) huruf drive diganti drive tempat exe GameMenu berada sekarang;
//   (4) potongan-potongan path (dari yang terpanjang) ditempel ke folder
//       exe — mis. tersimpan "D:\GameMenu\Games\PB.exe", exe kini di
//       "E:\GameMenu\" -> coba "E:\GameMenu\Games\PB.exe".
// Kembalikan path tersimpan kalau tidak ketemu di mana pun (perilaku lama:
// game tidak jalan, tanpa pesan baru).
// ---- v33.55: penjaga 1-game (bukan cuma lewat GameMenu) ----
// Aturan 1-game lama cuma jalan waktu klik tile di GameMenu (launch_game):
// game yang dibuka dari folder/Explorer TIDAK ketahuan, jadi 2 game beda
// bisa jalan barengan (bukti 6 Des 2026: Cat Mario + Roblox jalan bareng).
// Penjaga ini jalan tiap tick monitor (3 dtk, client saja): enumerasi semua
// proses, cocokkan dengan exe game di DB; kalau ada 2 game BERBEDA yang
// jalan, yang "pendatang" dimatikan (TerminateProcess).
// Yang BOLEH jalan (tidak dimatikan):
//  - game yang diluncurkan GameMenu (g_runningGame/g_runningExe) -
//    prioritas tertinggi, karena billing jalan di situ;
//  - kalau GameMenu tidak meluncurkan apa-apa: game yang PALING DULUAN
//    ketahuan jalan (first-seen; seri -> PID terkecil).
// Yang TIDAK dihitung sebagai game:
//  - tile G_URL (exe kosong) dan nama di kecuali-1game.txt (Discord, dll);
//  - LAUNCHER yang tetap jalan selagi gamenya jalan (bukan gamenya):
//    steam.exe (game Steam butuh Steam jalan), LeagueClient.exe (Riot),
//    EpicGamesLauncher.exe, RobloxPortable.exe (jendelanya tetap kebuka
//    selagi player jalan), "Mirae Labs Launcher.exe" (ROS), DNLauncher.exe.
//    Kalau launcher ikut dihitung, tiap game Steam = 2 "game" (launcher +
//    gamenya) dan game yang sah ikut dimatikan. Launcher baru yang bikin
//    false-kill bisa ditambah Ade sendiri ke kecuali-1game.txt.
// Satu game yang sama (2 copy exe yang sama) TIDAK dimatikan - sama kayak
// aturan 1-game lama yang mengizinkan klik game yang sama. Roblox dobel
// sudah dicegah mutex RobloxPortable v9.
// v33.56: tambah sumber (b) - daftar proses game terverifikasi. Tanpa ini,
// penjaga buta terhadap game yang prosesnya beda dari target tile-nya
// (emulator, Roblox player, Valorant shipping, PvZ) - terbukti 6 Des 2026
// Roblox + GameLoop jalan bareng tanpa dimatikan.
// v33.57: daftar (b) pindah ke file daftar-game.txt di folder server -
// Ade bisa hapus / tambah nama sendiri, berlaku ke semua client tanpa
// restart server (server kirim tiap refresh, client simpan di cache).
// Daftar bawaan di atas cuma fallback kalau client belum terima daftar
// dari server.
#if GM_IS_CLIENT
struct GuardRun { std::string exe; DWORD pid; };
struct GuardSeen { std::string exe; DWORD firstTick; DWORD pid; };
static std::vector<GuardSeen> g_guardSeen; // exe game yang pernah ketahuan jalan
static bool guard_is_known_game_exe_default(const char* exe) {
    // Daftar bawaan (fallback): 46 nama proses game terverifikasi, sumber yang
    // sama dengan isi default daftar-game.txt (kGameExeDefaults). Dipakai kalau
    // client belum terima daftar dari server. Nama yang juga launcher /
    // dikecualikan tetap disaring sesudahnya oleh is_excluded_exe /
    // guard_is_launcher_exe, jadi aman dicantumkan.
    for (size_t i = 0; i < sizeof(kGameExeDefaults) / sizeof(kGameExeDefaults[0]); i++)
        if (_stricmp(exe, kGameExeDefaults[i]) == 0) return true;
    return false;
}
// Daftar yang berlaku: daftar-game.txt dari server (kalau sudah diterima) -
// kalau belum, daftar bawaan di atas. Jadi Ade bisa hapus / tambah nama
// sendiri tanpa rebuild.
static bool guard_is_known_game_exe(const char* exe) {
    if (g_gameexeLoaded) return gameexe_match(exe ? exe : "");
    return guard_is_known_game_exe_default(exe);
}
// v3 anti-kedip: penjaga 1-game TIDAK BOLEH mematikan program menu/chat
// sendiri. Kalau ada tile yang target exe-nya nama program ini (atau chat
// lama), guard lama bisa menghitungnya sebagai "game" dan
// TerminateProcess proses sendiri -> jendela hilang, lalu launcher /
// startup / billing menyalakannya lagi -> hilang-muncul berulang.
static bool guard_is_self_exe(const char* exe) {
    static const char* kSelf[] = {
        "GameMenuPlusClient.exe", "GameMenuPlusServer.exe",
        "GameMenuClient.exe", "GameMenuServer.exe", "GameMenu.exe",
        "GameMenuChatClient.exe", "GameMenuChatServer.exe",
        "ChatClient.exe", "PasangDanBuka-Client.exe",
        "Buka-GameMenuPlus.exe",
    };
    for (size_t i = 0; i < sizeof(kSelf) / sizeof(kSelf[0]); i++)
        if (_stricmp(exe, kSelf[i]) == 0) return true;
    return false;
}
static bool guard_is_launcher_exe(const char* exe) {
    static const char* kLaunchers[] = {
        "steam.exe", "LeagueClient.exe", "EpicGamesLauncher.exe",
        "RobloxPortable.exe", "Mirae Labs Launcher.exe", "DNLauncher.exe",
    };
    for (size_t i = 0; i < sizeof(kLaunchers) / sizeof(kLaunchers[0]); i++)
        if (_stricmp(exe, kLaunchers[i]) == 0) return true;
    return false;
}
static void guard_log_kill(const char* exe, const char* allowed) {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s\\guard-1game.log", g_exeDir);
    FILE* f = fopen(path, "a");
    if (!f) return;
    SYSTEMTIME st; GetLocalTime(&st);
    fprintf(f, "%04d-%02d-%02d %02d:%02d:%02d | dimatikan: %s | yang jalan: %s\n",
            st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
            exe, allowed);
    fclose(f);
}
static void guard_one_game() {
    // v8: daftar exe tile dihitung SEKALI per scan. Dulu tiap proses
    // (~200) x tiap game (27) memanggil game_exe_name (parse path)
    // di UI thread tiap 3 dtk.
    std::vector<std::string> tileExes;
    for (size_t i = 0; i < g_games.size(); i++) {
        char exe[64];
        game_exe_name(&g_games[i], exe, sizeof(exe));
        if (!exe[0]) continue;
        if (is_excepted_name(g_games[i].name.c_str())) continue;
        tileExes.push_back(exe);
    }
    std::vector<GuardRun> running;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return;
    PROCESSENTRY32 pe;
    pe.dwSize = sizeof(pe);
    if (Process32First(snap, &pe)) {
        do {
            // Cocokkan exe proses dari DUA sumber: (a) exe tile di DB, atau
            // (b) daftar proses game terverifikasi. (b) penting buat game
            // yang prosesnya beda dari target tile-nya: emulator (tile
            // Free Fire / Mobile Legend ke GameLoop.exe / Mobile_Legend.exe,
            // tapi yang jalan AndroidEmulator.exe), Roblox (tile bisa G_EXE
            // ke RobloxPortable.exe yang dikecualikan sebagai launcher, tapi
            // player-nya RobloxPlayerBeta.exe), Valorant (tile ke VALORANT.exe
            // stub, game-nya VALORANT-Win64-Shipping.exe), PvZ (tile ke
            // PlantsVsZombies.exe launcher, game-nya popcapgame1.exe).
            bool isGame = false;
            for (size_t i = 0; i < tileExes.size() && !isGame; i++)
                if (_stricmp(pe.szExeFile, tileExes[i].c_str()) == 0) isGame = true;
            if (!isGame && guard_is_known_game_exe(pe.szExeFile)) isGame = true;
            if (pe.th32ProcessID == GetCurrentProcessId()) continue; // v3: jangan bunuh diri
            if (guard_is_self_exe(pe.szExeFile)) continue; // v3: menu/chat bukan game
            if (!isGame) continue;
            if (is_excluded_exe(pe.szExeFile)) continue;
            if (guard_is_launcher_exe(pe.szExeFile)) continue;
            GuardRun r; r.exe = pe.szExeFile; r.pid = pe.th32ProcessID;
            running.push_back(r);
        } while (Process32Next(snap, &pe));
    }
    CloseHandle(snap);
    if (running.empty()) { g_guardSeen.clear(); return; }
    // Daftar exe berbeda yang jalan.
    std::vector<std::string> exes;
    for (size_t i = 0; i < running.size(); i++) {
        bool ada = false;
        for (size_t j = 0; j < exes.size(); j++)
            if (_stricmp(exes[j].c_str(), running[i].exe.c_str()) == 0) { ada = true; break; }
        if (!ada) exes.push_back(running[i].exe);
    }
    // Catat first-seen tiap exe; buang entri yang sudah tidak jalan.
    for (size_t i = 0; i < exes.size(); i++) {
        bool ada = false;
        for (size_t j = 0; j < g_guardSeen.size(); j++)
            if (_stricmp(g_guardSeen[j].exe.c_str(), exes[i].c_str()) == 0) { ada = true; break; }
        if (!ada) {
            GuardSeen s; s.exe = exes[i]; s.firstTick = GetTickCount();
            s.pid = running[0].pid;
            for (size_t k = 0; k < running.size(); k++)
                if (_stricmp(running[k].exe.c_str(), exes[i].c_str()) == 0 && running[k].pid < s.pid) s.pid = running[k].pid;
            g_guardSeen.push_back(s);
        }
    }
    for (size_t j = 0; j < g_guardSeen.size(); ) {
        bool jalan = false;
        for (size_t i = 0; i < exes.size(); i++)
            if (_stricmp(g_guardSeen[j].exe.c_str(), exes[i].c_str()) == 0) { jalan = true; break; }
        if (!jalan) g_guardSeen.erase(g_guardSeen.begin() + j);
        else j++;
    }
    if (exes.size() <= 1) return; // cuma 1 game: tidak ada yang dimatikan
    // 2+ game beda: tentukan yang boleh jalan.
    std::string allowed;
    if (g_runningGame[0] && g_runningExe[0]) {
        for (size_t i = 0; i < exes.size(); i++)
            if (_stricmp(exes[i].c_str(), g_runningExe) == 0) { allowed = exes[i]; break; }
    }
    if (allowed.empty()) {
        DWORD bestTick = 0xFFFFFFFF, bestPid = 0xFFFFFFFF;
        for (size_t i = 0; i < exes.size(); i++) {
            DWORD ft = 0, pid = 0xFFFFFFFF;
            for (size_t j = 0; j < g_guardSeen.size(); j++)
                if (_stricmp(g_guardSeen[j].exe.c_str(), exes[i].c_str()) == 0) { ft = g_guardSeen[j].firstTick; pid = g_guardSeen[j].pid; break; }
            if (ft < bestTick || (ft == bestTick && pid < bestPid)) { bestTick = ft; bestPid = pid; allowed = exes[i]; }
        }
    }
    if (allowed.empty()) return; // pengaman: jangan matikan kalau tidak jelas
    // Matikan semua proses game yang bukan yang dibolehkan.
    for (size_t i = 0; i < running.size(); i++) {
        if (_stricmp(running[i].exe.c_str(), allowed.c_str()) == 0) continue;
        HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, running[i].pid);
        if (h) { TerminateProcess(h, 1); CloseHandle(h); }
        guard_log_kill(running[i].exe.c_str(), allowed.c_str());
        char buf[640];
        snprintf(buf, sizeof(buf), "Penjaga 1-game: %s dimatikan, %s sedang jalan (cuma boleh 1 game).",
                 running[i].exe.c_str(), allowed.c_str());
        g_msg = buf;
        RECT rc; GetClientRect(g_hwnd, &rc);
        RECT sr = {0, rc.bottom - STATUS_H, rc.right, rc.bottom};
        InvalidateRect(g_hwnd, &sr, FALSE);
    }
}
#endif
static std::string resolve_game_target(const std::string& target) {
    if (target.empty()) return target;
    if (file_exists(target.c_str())) return target;
    if (!is_abs_path(target)) {
        std::string cand = std::string(g_exeDir) + "\\" + target;
        if (file_exists(cand.c_str())) return cand;
        return target;
    }
    // (3) ganti huruf drive
    if (target.size() >= 2 && target[1] == ':' && g_exeDir[0] && g_exeDir[1] == ':') {
        std::string t = target;
        t[0] = g_exeDir[0];
        if (file_exists(t.c_str())) return t;
    }
    // (4) suffix path relatif terhadap folder exe (terpanjang dulu)
    std::string rest = target;
    if (rest.size() >= 2 && rest[1] == ':') rest = rest.substr(2); // buang "D:"
    while (!rest.empty() && (rest[0] == '\\' || rest[0] == '/')) rest.erase(rest.begin());
    std::string tail = rest;
    while (!tail.empty()) {
        std::string cand = std::string(g_exeDir) + "\\" + tail;
        if (file_exists(cand.c_str())) return cand;
        size_t bs = tail.find('\\');
        if (bs == std::string::npos) break;
        tail = tail.substr(bs + 1);
    }
    return target;
}
// v8: laporan PLAYED ke server (connect+getline timeout 2+2 dtk) dulu
// sinkron di UI thread sesudah ShellExecute — klik PrimeVideo/Firefox
// bisa bikin jendela Not Responding beberapa detik. Sekarang thread
// latar, hasil apply via WM_APP+43. Pengecualian: close-after nyala
// tetap sinkron (proses mau keluar, thread latar bisa keburu mati dan
// statistik hilang — urutan lama dipertahankan di jalur itu).
struct PlayedResult { int id; int plays; std::string name; };
#if GM_IS_CLIENT
static DWORD WINAPI played_report_thread(LPVOID param) {
    PlayedResult* pr = (PlayedResult*)param;
    int np = 0;
    pr->plays = net_report_played(pr->id, &np) ? np : -1;
    if (!g_hwnd || !PostMessageA(g_hwnd, WM_APP + 43, 0, (LPARAM)pr)) delete pr;
    return 0;
}
#endif
static void launch_game(Game* g) {
    char msg[640];
    bool ok = false;
    // v33: Main 1 game — kalau ada game lain yang sedang jalan, blokir.
    // Game web (G_URL) dan game yang dikecualikan (nama tile / exe ada di
    // kecuali-1game.txt) tidak ikut aturan ini.
    // Klik game yang SAMA dengan yang sedang jalan diizinkan (mis. buka lagi).
    if (onegame_enabled() && g_runningGame[0] && strcmp(g->name.c_str(), g_runningGame) != 0) {
        char exe[64]; game_exe_name(g, exe, sizeof(exe));
        // v33.18: tile yang dikecualikan boleh dibuka walau ada game lain jalan.
        if (!is_excepted_name(g->name.c_str()) && !is_excluded_exe(exe) && scan_running_game()) {
            // v33.11: pesan 1-game jadi POP UP dialog (MessageBox), BUKAN teks
            // status bar — Ade: pop up saja biar kelihatan + "ilang yang di bar".
            // Teks status bar untuk kasus ini DIHILANGKAN: pop up satu-satunya
            // tempat pesan ini tampil (tidak ada duplikasi di bar).
            snprintf(msg, sizeof(msg),
                "Masih ada game yang jalan (%s). Tutup dulu game-nya baru buka game lain.",
                g_runningGame);
            MessageBoxA(g_hwnd, msg, "GameMenu+", MB_OK | MB_ICONWARNING);
            return;
        }
        // scan bilang game sudah tutup -> state sudah dibersihkan, lanjut
    }
    if (g->type == G_ROBLOX) {
        char url[512];
        snprintf(url, sizeof(url), "https://www.roblox.com/games/start?placeId=%s", g->target.c_str());
        HINSTANCE r = ShellExecuteA(NULL, "open", url, NULL, NULL, SW_SHOWNORMAL);
        log_launch(g->name.c_str(), url, (INT_PTR)r);
        ok = ((INT_PTR)r > 32);
        if (ok) snprintf(msg, sizeof(msg), "Membuka: %s", g->name.c_str());
        else snprintf(msg, sizeof(msg), "Gagal membuka browser (kode %d).", (int)(INT_PTR)r);
    } else if (g->type == G_URL) {
        HINSTANCE r = ShellExecuteA(NULL, "open", g->target.c_str(), NULL, NULL, SW_SHOWNORMAL);
        log_launch(g->name.c_str(), g->target.c_str(), (INT_PTR)r);
        ok = ((INT_PTR)r > 32);
        snprintf(msg, sizeof(msg), "Membuka: %s", g->name.c_str());
    } else {
        // .exe maupun .bat: jalankan dari foldernya sendiri (+ Command Params kalau ada).
        // v33.21: PORTABLE — path lama (drive/folder pindah) di-resolve dulu;
        // kalau ketemu di lokasi baru, pakai itu + simpan ke DB lokal (server
        // atau client-lokal) supaya tidak di-resolve ulang tiap kali. Client
        // remote (g_db == NULL) hanya mengubah di memori sesi ini.
        std::string runTarget = resolve_game_target(g->target);
        if (runTarget != g->target) {
            g->target = runTarget;
            if (g_db) db_update_field(g->id, "target", runTarget.c_str());
        }
        char dir[MAX_PATH];
        strncpy(dir, runTarget.c_str(), sizeof(dir) - 1);
        dir[sizeof(dir) - 1] = 0;
        char* slash = strrchr(dir, '\\');
        if (slash) *slash = 0; else strcpy(dir, ".");
        HINSTANCE r = ShellExecuteA(NULL, "open", runTarget.c_str(),
            g->params.empty() ? NULL : g->params.c_str(), dir, SW_SHOWNORMAL);
        log_launch(g->name.c_str(), runTarget.c_str(), (INT_PTR)r);
        ok = ((INT_PTR)r > 32);
        if (ok) snprintf(msg, sizeof(msg), "Menjalankan: %s", g->name.c_str());
        else snprintf(msg, sizeof(msg), "Gagal menjalankan %s (kode %d).", g->name.c_str(), (int)(INT_PTR)r);
    }
    // tiap game berhasil dibuka dihitung 1x (statistik, bisa dilihat siapa saja; Reset-nya pakai password)
    // v30: server + client-lokal -> UPDATE langsung ke DB (angka baru dibaca
    // balik dari DB biar sama persis); client-remote -> kirim PLAYED ke
    // server (fire-and-forget, timeout ~2 dtk; kalau gagal, game tetap jalan
    // dan status bar cukup bilang statistik tidak terkirim).
    if (ok && g->id) {
#if GM_IS_CLIENT
        if (g_remote && !close_after_effective()) {
            PlayedResult* pr = new PlayedResult();
            pr->id = g->id; pr->plays = -1; pr->name = g->name;
            HANDLE h = CreateThread(NULL, 0, played_report_thread, pr, 0, NULL);
            if (h) CloseHandle(h);
            else { // thread gagal: jalur sinkron lama
                int np = 0;
                if (net_report_played(g->id, &np)) g->plays = np;
                else snprintf(msg, sizeof(msg),
                    "Menjalankan: %s — statistik tidak terkirim (server tidak terjangkau).",
                    g->name.c_str());
                delete pr;
            }
        } else if (g_remote) {
            int np = 0;
            if (net_report_played(g->id, &np)) {
                g->plays = np;
            } else {
                snprintf(msg, sizeof(msg),
                    "Menjalankan: %s — statistik tidak terkirim (server tidak terjangkau).",
                    g->name.c_str());
            }
        } else if (g_db) {
            int np = 0;
            if (db_bump_plays(g->id, &np)) {
                g->plays = np;
            } else {
                // jangan naikkan memori (biar sama dengan database), kasih tahu
                // di status bar + catat di GameMenu.log biar ketahuan penyebabnya
                snprintf(msg, sizeof(msg),
                    "Menjalankan: %s — statistik GAGAL dicatat (database lokal tidak bisa ditulis).",
                    g->name.c_str());
                log_launch("STAT GAGAL", g_dbOpenPath, -1);
            }
        }
#else
        if (g_db) {
            int np = 0;
            if (db_bump_plays(g->id, &np)) {
                g->plays = np;
            } else {
                // jangan naikkan memori (biar sama dengan database), kasih tahu
                // di status bar + catat di GameMenu.log biar ketahuan penyebabnya
                snprintf(msg, sizeof(msg),
                    "Menjalankan: %s — statistik GAGAL dicatat (database tidak bisa ditulis, cek izin folder server).",
                    g->name.c_str());
                log_launch("STAT GAGAL", g_dbOpenPath, -1);
            }
        }
#endif
    }
    // v33: catat game yang sedang jalan (buat aturan 1-game + monitor).
    // Game web dan game yang dikecualikan (nama tile / exe) tidak dicatat.
    if (ok) {
        char exe[64]; game_exe_name(g, exe, sizeof(exe));
        // v33.18: nama tile yang dikecualikan juga tidak dicatat.
        if (exe[0] && !is_excepted_name(g->name.c_str()) && !is_excluded_exe(exe)) {
            strncpy(g_runningGame, g->name.c_str(), sizeof(g_runningGame) - 1);
            g_runningGame[sizeof(g_runningGame) - 1] = 0;
            strncpy(g_runningExe, exe, sizeof(g_runningExe) - 1);
            g_runningExe[sizeof(g_runningExe) - 1] = 0;
            g_runningPid = 0; // ShellExecute tidak memberi PID (lihat catatan Tahap 5)
            g_runningSince = GetTickCount();
        }
    }
    g_msg = msg;
    RECT rc; GetClientRect(g_hwnd, &rc);
    RECT sr = {0, rc.bottom - STATUS_H, rc.right, rc.bottom};
    InvalidateRect(g_hwnd, &sr, FALSE);
    // v31: client saja — kalau setting nyala dan game berhasil dibuka, tutup
    // menu. URUTAN DIJAMIN: sampai di sini PLAYED sudah terkirim (atau
    // percobaan kirimnya sudah selesai, timeout ~2 dtk dihormati) / db lokal
    // sudah di-update, jadi statistik tidak hilang gara-gara menu ketutup.
    // Game yang dibuka TETAP jalan (ShellExecute sudah lepas). Tutup ini
    // melewati kunci tutup=0 via g_forceClose (lihat WM_CLOSE).
#if GM_IS_CLIENT
    if (ok && minimize_after_effective()) { // v33.13: minimize ke taskbar sesudah game dibuka (nilai server mengalahkan lokal)
        snprintf(g_minTrigger, sizeof(g_minTrigger), "buka-game:%s", g->name.c_str()); // v4 log pemicu
        ShowWindow(g_hwnd, SW_MINIMIZE);
    } else if (ok && close_after_effective()) { // v32: nilai server (kalau ada) mengalahkan lokal
        g_forceClose = true;
        PostMessageA(g_hwnd, WM_CLOSE, 0, 0);
    }
#endif
}

// ---------------- v30: jaringan TCP (server <-> client, tanpa SMB) ----------------
// Protokol teks per baris, akhiri \n (lihat header file). Satu koneksi boleh
// dipakai buat beberapa perintah; server menutup kalau client putus atau
// diam >10 detik. Semua socket SELALU ditutup di semua jalur keluar.
#define GM_NET_MAX_LINE 8192
#define GM_NET_MAX_COVER (32 * 1024 * 1024)
#define GM_NET_MAX_SIDEBAR_TEXT (1024 * 1024) // v33.20: batas isi harga.txt / pengumuman.txt via TCP

// ganti \t \n \r dengan spasi (nama game tidak boleh mengandung pemisah protokol)
static std::string proto_sanitize(const std::string& s) {
    std::string r = s;
    for (char& c : r) if (c == '\t' || c == '\n' || c == '\r') c = ' ';
    return r;
}
// kirim semua byte (send() boleh kirim sebagian) — false kalau socket putus/error
static bool net_send_all(SOCKET s, const char* data, int len) {
    int sent = 0;
    while (sent < len) {
        int n = send(s, data + sent, len - sent, 0);
        if (n <= 0) return false;
        sent += n;
    }
    return true;
}
static bool net_send_line(SOCKET s, const std::string& line) {
    std::string out = line + "\n";
    return net_send_all(s, out.c_str(), (int)out.size());
}
// pembaca baris + byte mentah di atas satu socket (buffer internal biar
// recv tidak makan byte perintah berikutnya)
struct LineReader {
    SOCKET s = INVALID_SOCKET;
    std::string buf;
    // baca satu baris (tanpa \n, \r di ujung dibuang). false kalau timeout,
    // socket putus/error, atau buffer membengkak tanpa newline.
    bool getline(std::string& line, int timeoutMs) {
        DWORD deadline = GetTickCount() + (DWORD)timeoutMs;
        while (true) {
            size_t pos = buf.find('\n');
            if (pos != std::string::npos) {
                line = buf.substr(0, pos);
                buf.erase(0, pos + 1);
                if (!line.empty() && line.back() == '\r') line.pop_back();
                return true;
            }
            if (buf.size() > GM_NET_MAX_LINE) return false;
            // selisih signed biar aman kalau GetTickCount() melompati 49,7 hari
            int remain = (int)(deadline - GetTickCount());
            if (remain <= 0) return false;
            fd_set rf; FD_ZERO(&rf); FD_SET(s, &rf);
            timeval tv; tv.tv_sec = remain / 1000; tv.tv_usec = (remain % 1000) * 1000;
            int r = select(0, &rf, NULL, NULL, &tv);
            if (r <= 0) return false; // timeout atau error
            char tmp[4096];
            int n = recv(s, tmp, sizeof(tmp), 0);
            if (n <= 0) return false; // putus / error
            buf.append(tmp, n);
        }
    }
    // baca tepat n byte (dipakai buat isi file COVER). false kalau timeout/putus.
    bool read_exact(char* dst, int n, int timeoutMs) {
        DWORD deadline = GetTickCount() + (DWORD)timeoutMs;
        int got = 0;
        while (got < n) {
            if (!buf.empty()) {
                int take = (int)buf.size();
                if (take > n - got) take = n - got;
                memcpy(dst + got, buf.data(), take);
                buf.erase(0, take);
                got += take;
                continue;
            }
            int remain = (int)(deadline - GetTickCount());
            if (remain <= 0) return false;
            fd_set rf; FD_ZERO(&rf); FD_SET(s, &rf);
            timeval tv; tv.tv_sec = remain / 1000; tv.tv_usec = (remain % 1000) * 1000;
            int r = select(0, &rf, NULL, NULL, &tv);
            if (r <= 0) return false;
            char tmp[4096];
            int m = recv(s, tmp, sizeof(tmp), 0);
            if (m <= 0) return false;
            buf.append(tmp, m);
        }
        return true;
    }
};
// konek TCP dengan timeout (connect() biasa bisa nunggu puluhan detik kalau
// host tidak menjawab — di LAN warnet itu bikin UI nge-freeze). Return
// INVALID_SOCKET kalau gagal. getaddrinfo dipakai biar IP maupun nama host
// bisa dipakai di server=.
static SOCKET net_connect_timeout(const char* host, int port, int timeoutMs) {
    char portStr[16];
    snprintf(portStr, sizeof(portStr), "%d", port);
    addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    addrinfo* res = nullptr;
    if (getaddrinfo(host, portStr, &hints, &res) != 0) return INVALID_SOCKET;
    SOCKET s = INVALID_SOCKET;
    for (addrinfo* ai = res; ai; ai = ai->ai_next) {
        s = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
        if (s == INVALID_SOCKET) continue;
        // non-blocking + select: connect dibatasi timeoutMs
        u_long nb = 1;
        ioctlsocket(s, FIONBIO, &nb);
        int rc = connect(s, ai->ai_addr, (int)ai->ai_addrlen);
        bool ok = false;
        if (rc == 0) ok = true;
        else if (WSAGetLastError() == WSAEWOULDBLOCK) {
            fd_set wf; FD_ZERO(&wf); FD_SET(s, &wf);
            timeval tv; tv.tv_sec = timeoutMs / 1000; tv.tv_usec = (timeoutMs % 1000) * 1000;
            int r = select(0, NULL, &wf, NULL, &tv);
            if (r > 0) {
                int err = 0; int elen = sizeof(err);
                if (getsockopt(s, SOL_SOCKET, SO_ERROR, (char*)&err, &elen) == 0 && err == 0) ok = true;
            }
        }
        u_long blk = 0;
        ioctlsocket(s, FIONBIO, &blk); // kembali blocking (timeout dijaga select di LineReader)
        if (ok) break;
        closesocket(s);
        s = INVALID_SOCKET;
    }
    freeaddrinfo(res);
    if (s != INVALID_SOCKET) {
        // backstop: recv/send tidak boleh gantung selamanya
        DWORD to = (DWORD)timeoutMs;
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char*)&to, sizeof(to));
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, (const char*)&to, sizeof(to));
    }
    return s;
}

// ---- sisi client ----
// Ambil basename yang aman dari nilai cover di DB (misal "covers\X.png" ->
// "X.png"). Tolak string kosong / ".." / yang masih mengandung pemisah.
static bool cover_basename(const std::string& cover, std::string& base) {
    size_t slash = cover.find_last_of("\\/");
    base = (slash == std::string::npos) ? cover : cover.substr(slash + 1);
    if (base.empty() || base == "." || base == "..") return false;
    if (base.find_first_of("\\/:*?\"<>|") != std::string::npos) return false;
    return true;
}
// v32: parse CLOSEAFTER=n dari balasan HELLO server (misal
// "HELLO GameMenuServer 30 CLOSEAFTER=1"). Return true kalau token ada
// dan valid (0/1). Server lama (v30/v31) tidak mengirim token ini.
static bool parse_hello_closeafter(const std::string& line, int* out) {
    size_t p = line.find("CLOSEAFTER=");
    if (p == std::string::npos) return false;
    char c = line[p + 11];
    if (c != '0' && c != '1') return false;
    *out = c - '0';
    return true;
}
// v33: parse token int dari balasan HELLO (misal "QUEUE=12")
static bool parse_hello_int_token(const std::string& line, const char* token, int* out) {
    std::string key = std::string(token) + "=";
    size_t p = line.find(key);
    if (p == std::string::npos) return false;
    size_t s = p + key.size();
    if (s >= line.size() || line[s] < '0' || line[s] > '9') return false;
    int v = 0;
    while (s < line.size() && line[s] >= '0' && line[s] <= '9') { v = v * 10 + (line[s] - '0'); s++; }
    *out = v;
    return true;
}
// v33: parse token string dari balasan HELLO (misal "DRIVELOCK=F")
static bool parse_hello_str_token(const std::string& line, const char* token, std::string& out) {
    std::string key = std::string(token) + "=";
    size_t p = line.find(key);
    if (p == std::string::npos) return false;
    size_t s = p + key.size();
    size_t e = line.find(' ', s);
    out = line.substr(s, e == std::string::npos ? std::string::npos : e - s);
    return true;
}
// v42: MAKSIMAL= dari server (HELLO) / server-cache, DUA ARAH
// simetris. v40/v41 cuma bereaksi nilai 1; nilai 0 diabaikan
// karena dulu matiin maximize per-PC lewat Pengaturan client.
// Pengaturan client dihapus v41, jadi sekarang server satu-
// satunya pengatur: MAKSIMAL=0 membalikkan client maximize ke
// normal + maksimal=0 ditulis dua salinan disk client (startup
// berikutnya tetap normal walau server mati). Hanya bertindak
// saat nilai BERUBAH (transisi g_maksimal) atau disk beda dari
// perintah server: HELLO/refresh berkala dengan nilai sama
// tidak menulis file, tidak maximize/restore ulang, tidak
// kedip, dan tidak melawan maximize/restore manual user.
// Token tidak ada (server lama) = tidak dipanggil, nilai disk
// lokal tetap berlaku. Client saja; server tidak berubah.
static void maksimal_dari_server(int mk, const char* why) {
#if GM_IS_CLIENT
    mk = mk ? 1 : 0;
    if (mk != g_maksimal) {
        g_maksimal = mk;
        maksimal_tulis_disk(mk, why);
        if (g_hwnd) PostMessageA(g_hwnd, WM_APP + 44, 0, 0);
    } else {
        int md = 0; bool lg = false;
        if (!maksimal_baca_disk(&md, &lg) || md != mk || !lg)
            maksimal_tulis_disk(mk, why);
    }
#else
    (void)mk; (void)why;
#endif
}
// v33: simpan nilai terakhir dari server (server-cache.txt, di folder Data client)
// Dipakai saat server tidak terjangkau: client pakai nilai terakhir ini.
static void client_save_server_cache() {
#if GM_IS_CLIENT
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", data_path_write("server-cache.txt").c_str());
    FILE* f = fopen(path, "w");
    if (!f) return;
    fprintf(f, "# Nilai terakhir dari server (ditulis tiap HELLO sukses; dibaca saat server mati)\n");
    fprintf(f, "closeafter=%d\n", g_closeAfterFromServer ? g_closeAfterServer : g_closeAfterPlay);
    fprintf(f, "canclose=%d\n", g_canCloseFromServer ? g_canCloseServer : g_canClose);
    fprintf(f, "minimize=%d\n", g_minimizeFromServer ? g_minimizeServer : g_minimizeAfterPlay);
    fprintf(f, "maksimal=%d\n", g_maksimal); // v40/v42 nilai maximize terakhir (dua arah)
    fprintf(f, "onegame=%d\n", g_oneGameFromServer ? g_oneGameServer : g_oneGame);
    char dl = g_driveFromServer ? g_driveServer : g_driveLetter;
    if (dl) fprintf(f, "drivelock=%c\n", dl);
    else fprintf(f, "drivelock=\n");
    // v33.22: status password server terakhir (hanya kalau token diterima).
    if (g_pwHasFromServer) fprintf(f, "pwhas=%d\n", g_pwHasServer ? 1 : 0);
    // v33.18: daftar pengecualian 1-game terakhir dari server (dipisah koma).
    if (g_except1Loaded) {
        std::string ej;
        { Except1Lock _l; for (auto& e : g_except1) { if (e.find(',') != std::string::npos) continue; if (!ej.empty()) ej += ","; ej += e; } }
        fprintf(f, "except1=%s\n", ej.c_str());
    }
    // v33.57: daftar proses game terakhir dari server (dipisah koma).
    if (g_gameexeLoaded) {
        std::string gj;
        { GameexeLock _l; for (auto& e : g_gameexe) { if (e.find(',') != std::string::npos) continue; if (!gj.empty()) gj += ","; gj += e; } }
        fprintf(f, "gameexe=%s\n", gj.c_str());
    }
    fclose(f);
    cfg_hide_cache_files(true); // v44: cache tetap tersembunyi
#endif
}
#if GM_IS_CLIENT
// v33: baca server-cache.txt (nilai terakhir dari server) ke global client.
static void client_load_server_cache() {
#if GM_IS_CLIENT
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", data_path_read("server-cache.txt").c_str());
    FILE* f = fopen(path, "r");
    if (!f) return;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        trim(line);
        if (!line[0] || line[0] == '#') continue;
        if (strncmp(line, "closeafter=", 11) == 0) { g_closeAfterFromServer = true; g_closeAfterServer = atoi(line + 11) ? 1 : 0; }
        else if (strncmp(line, "minimize=", 9) == 0) { g_minimizeFromServer = true; g_minimizeServer = atoi(line + 9) ? 1 : 0; }
        else if (strncmp(line, "maksimal=", 9) == 0) {
            // v42 server mati: nilai maximize terakhir dari
            // server tetap berlaku DUA ARAH (cache 0 juga
            // membalikkan ke normal) + ditulis ke disk client.
            maksimal_dari_server(atoi(line + 9) ? 1 : 0, "cache-server");
        }
        else if (strncmp(line, "canclose=", 9) == 0) { g_canCloseFromServer = true; g_canCloseServer = atoi(line + 9) ? 1 : 0; }
        else if (strncmp(line, "onegame=", 8) == 0) { g_oneGameFromServer = true; g_oneGameServer = atoi(line + 8) ? 1 : 0; }
        else if (strncmp(line, "drivelock=", 10) == 0) {
            char c = line[10];
            if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
            g_driveFromServer = true;
            g_driveServer = (c >= 'A' && c <= 'Z' && c != 'C') ? c : 0;
        }
        else if (strncmp(line, "pwhas=", 6) == 0) { g_pwHasFromServer = true; g_pwHasServer = atoi(line + 6) ? 1 : 0; }
        else if (strncmp(line, "except1=", 8) == 0) {
            // v33.18: daftar pengecualian 1-game terakhir dari server.
            std::vector<std::string> xl;
            std::string rest = line + 8;
            size_t start = 0;
            while (true) {
                size_t comma = rest.find(',', start);
                std::string one = (comma == std::string::npos) ? rest.substr(start) : rest.substr(start, comma - start);
                trim_str(one);
                if (!one.empty()) xl.push_back(one);
                if (comma == std::string::npos) break;
                start = comma + 1;
            }
            { Except1Lock _l; g_except1 = xl; g_except1Loaded = true; }
        }
        else if (strncmp(line, "gameexe=", 8) == 0) {
            // v33.57: daftar proses game terakhir dari server.
            std::vector<std::string> gl;
            std::string grest = line + 8;
            size_t gstart = 0;
            while (true) {
                size_t gcomma = grest.find(',', gstart);
                std::string gone = (gcomma == std::string::npos) ? grest.substr(gstart) : grest.substr(gstart, gcomma - gstart);
                trim_str(gone);
                if (!gone.empty()) gl.push_back(gone);
                if (gcomma == std::string::npos) break;
                gstart = gcomma + 1;
            }
            { GameexeLock _l; g_gameexe = gl; g_gameexeLoaded = true; }
        }
    }
    fclose(f);
#endif
}
#endif // GM_IS_CLIENT (client_load_server_cache)
// v33: terapkan semua token HELLO ke global client + simpan ke server-cache.txt.
// Dipanggil tiap HELLO sukses (net_fetch_cover / net_fetch_list / client_refresh_queue).
static void apply_hello_tokens(const std::string& line) {
    int ca = 0;
    if (parse_hello_closeafter(line, &ca)) { g_closeAfterFromServer = true; g_closeAfterServer = ca; }
    else g_closeAfterFromServer = false;
    int cc = 0;
    if (parse_hello_int_token(line, "CANCLOSE", &cc)) { g_canCloseFromServer = true; g_canCloseServer = cc ? 1 : 0; }
    else g_canCloseFromServer = false;
    int mn = 0;
    if (parse_hello_int_token(line, "MINIMIZE", &mn)) { g_minimizeFromServer = true; g_minimizeServer = mn ? 1 : 0; }
    else g_minimizeFromServer = false;
    int og = 0;
    if (parse_hello_int_token(line, "ONEGAME", &og)) { g_oneGameFromServer = true; g_oneGameServer = og ? 1 : 0; }
    else g_oneGameFromServer = false;
    std::string dl;
    if (parse_hello_str_token(line, "DRIVELOCK", dl)) {
        g_driveFromServer = true;
        g_driveServer = (!dl.empty() && dl[0] >= 'A' && dl[0] <= 'Z' && dl[0] != 'C') ? dl[0] : 0;
    } else g_driveFromServer = false;
    int ph = 0;
    if (parse_hello_int_token(line, "PWHAS", &ph)) { g_pwHasFromServer = true; g_pwHasServer = ph ? 1 : 0; }
    else g_pwHasFromServer = false;
    // v42: MAKSIMAL= dari server DUA ARAH (v40/v41 cuma 1):
    // 1 -> client maximize, 0 -> client balik ukuran normal,
    // dua-duanya ditulis ke disk client (startup berikutnya
    // ikut nilai itu walau server mati). Lihat
    // maksimal_dari_server (anti kedip: nilai sama = diam).
    int mk = 0;
    if (parse_hello_int_token(line, "MAKSIMAL", &mk))
        maksimal_dari_server(mk, "dari-server");
    client_save_server_cache();
    // v23: kunci X ikut nilai server begitu HELLO diterima
    if (g_hwnd) { HMENU sm = GetSystemMenu(g_hwnd, FALSE);
      if (sm) EnableMenuItem(sm, SC_CLOSE, MF_BYCOMMAND | (can_close_effective() ? MF_ENABLED : MF_GRAYED)); }
}
// Minta satu file cover dari server, simpan ke savePath (biner). Return
// false kalau server tidak terjangkau / balas ERR / ukuran tidak masuk akal.
// File setengah jadi dihapus biar cache tidak berisi file rusak.
static bool net_fetch_cover(const std::string& base, const std::string& savePath) {
    SOCKET s = net_connect_timeout(g_serverHost.c_str(), g_serverPort, 3000);
    if (s == INVALID_SOCKET) return false;
    bool ok = false;
    do {
        LineReader rd; rd.s = s;
        if (!net_send_line(s, "HELLO")) break;
        std::string line;
        if (!rd.getline(line, 3000)) break;
        if (line.rfind("HELLO GameMenuServer", 0) != 0) break; // bukan server GameMenu
        apply_hello_tokens(line); // v33: segarkan semua token server (CLOSEAFTER/ONEGAME/DRIVELOCK)
        if (!net_send_line(s, "COVER " + base)) break;
        if (!rd.getline(line, 5000)) break;
        if (line.rfind("COVER ", 0) != 0) break; // "ERR" atau jawaban lain
        long sz = atol(line.c_str() + 6);
        if (sz <= 0 || sz > GM_NET_MAX_COVER) break;
        FILE* f = fopen(savePath.c_str(), "wb");
        if (!f) break;
        std::vector<char> buf(8192);
        long left = sz;
        bool good = true;
        while (left > 0) {
            int chunk = left > (long)buf.size() ? (int)buf.size() : (int)left;
            if (!rd.read_exact(buf.data(), chunk, 5000)) { good = false; break; }
            if (fwrite(buf.data(), 1, chunk, f) != (size_t)chunk) { good = false; break; }
            left -= chunk;
        }
        fclose(f);
        if (!good) { remove(savePath.c_str()); break; }
        ok = true;
    } while (false);
    closesocket(s);
    return ok;
}
// ---- v33.20: panel kiri client dari server (QRIS / HARGA / PENGUMUMAN) ----
// Muat Bitmap GDI+ dari byte di memori (tanpa file sementara). Return
// nullptr kalau byte bukan gambar yang dikenali GDI+. Bitmap hasil Clone
// tidak tergantung stream-nya lagi, jadi stream boleh dilepas.
// v52: server juga pakai (QRIS terkunci)
static Bitmap* bitmap_from_memory(const void* data, size_t len) {
    if (!data || len == 0) return nullptr;
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, len);
    if (!hMem) return nullptr;
    void* p = GlobalLock(hMem);
    if (!p) { GlobalFree(hMem); return nullptr; }
    memcpy(p, data, len);
    GlobalUnlock(hMem);
    IStream* st = nullptr;
    if (CreateStreamOnHGlobal(hMem, TRUE, &st) != S_OK) { GlobalFree(hMem); return nullptr; }
    Bitmap* b = Bitmap::FromStream(st);
    Bitmap* out = nullptr;
    if (b && b->GetLastStatus() == Ok) {
        out = b->Clone(0, 0, b->GetWidth(), b->GetHeight(), b->GetPixelFormat());
        if (!out || out->GetLastStatus() != Ok) { delete out; out = nullptr; }
    }
    delete b;
    st->Release(); // hMem ikut dibebaskan (fDeleteOnRelease=TRUE)
    return out;
}
#if GM_IS_CLIENT
// Client: ambil satu file teks panel dari server (HARGA / PENGUMUMAN_TXT).
// Server balas "<CMD> <nbytes>" + n byte mentah, atau "ERR". Teks diterima
// apa adanya (baris baru dipertahankan, \r dibuang seperti read_text_file).
// Return false kalau gagal (data terakhir tetap dipakai).
static bool net_fetch_sidebar_text(SOCKET s, LineReader& rd, const char* cmd, std::string& out) {
    if (!net_send_line(s, cmd)) return false;
    std::string line;
    if (!rd.getline(line, 5000)) return false;
    std::string hdr = std::string(cmd) + " ";
    if (line.rfind(hdr, 0) != 0) return false; // "ERR" atau jawaban lain
    long sz = atol(line.c_str() + hdr.size());
    if (sz < 0 || sz > GM_NET_MAX_SIDEBAR_TEXT) return false;
    std::string buf;
    if (sz > 0) {
        buf.resize((size_t)sz);
        if (!rd.read_exact(&buf[0], (int)sz, 10000)) return false;
    }
    std::string clean;
    clean.reserve(buf.size());
    for (char c : buf) if (c != '\r') clean.push_back(c);
    out = clean;
    return true;
}
// Client: ambil gambar QRIS dari server. Return false = gagal ambil (pakai
// gambar lama); true = berhasil — outBmp = bitmap baru, atau nullptr kalau
// server tidak punya file qris.* (panel menampilkan placeholder).
static bool net_fetch_qris(SOCKET s, LineReader& rd, std::vector<char>& outBytes,
                           unsigned long long& outHash) {
    outBytes.clear();
    outHash = 0;
    if (!net_send_line(s, "QRIS")) return false;
    std::string line;
    if (!rd.getline(line, 5000)) return false;
    if (line.rfind("QRIS ", 0) != 0) return false; // "ERR" atau jawaban lain
    long sz = atol(line.c_str() + 5);
    if (sz < 0 || sz > GM_NET_MAX_COVER) return false;
    if (sz == 0) return true; // server tidak punya qris.* -> placeholder
    std::vector<char> buf((size_t)sz);
    if (!rd.read_exact(buf.data(), (int)sz, 10000)) return false;
    {   // v3 anti-kedip: hash isi gambar, biar refresh berkala tidak
        // repaint panel kalau gambarnya sama persis.
        unsigned long long hh = 1469598103934665603ULL;
        for (size_t i = 0; i < buf.size(); i++) {
            hh ^= (unsigned char)buf[i];
            hh *= 1099511628211ULL;
        }
        outHash = hh;
    }
    // v8: byte mentah saja yang dibawa pulang; decode Bitmap dilakukan
    // UI thread saat apply (GDI+ tidak disentuh thread jaringan).
    outBytes.swap(buf);
    return true;
}
#endif // GM_IS_CLIENT (helper panel v33.20)
// Muat cover buat semua game di g_games (client): pakai cache di
// covers_cache dulu, yang belum ada diunduh dari server (best effort —
// gagal unduh = tile huruf seperti biasa, menu tetap jalan).
static void client_load_covers() {
    char cacheDir[MAX_PATH];
    snprintf(cacheDir, sizeof(cacheDir), "%s\\covers_cache", g_exeDir);
    CreateDirectoryA(cacheDir, NULL); // gagal = sudah ada, tidak masalah
    for (auto& g : g_games) {
        if (g.cover.empty() || g.bmp) continue; // v35 sudah ada: jangan decode ulang
        std::string base;
        if (!cover_basename(g.cover, base)) continue;
        std::string cachePath = std::string(cacheDir) + "\\" + base;
        DWORD attr = GetFileAttributesA(cachePath.c_str());
        bool fromCache = (attr != INVALID_FILE_ATTRIBUTES);
        if (!fromCache) {
            if (!net_fetch_cover(base, cachePath)) continue; // tetap tanpa cover
        }
        Bitmap* b = Bitmap::FromFile(W(cachePath).c_str());
        if (b && b->GetLastStatus() == Ok) { g.bmp = b; continue; }
        delete b;
        // v33.4: file cache rusak (0 byte / setengah unduh) — hapus lalu coba
        // unduh ulang sekali dari server; gagal = tile huruf seperti biasa.
        if (fromCache) {
            remove(cachePath.c_str());
            if (net_fetch_cover(base, cachePath)) {
                Bitmap* b2 = Bitmap::FromFile(W(cachePath).c_str());
                if (b2 && b2->GetLastStatus() == Ok) g.bmp = b2;
                else delete b2;
            }
        }
    }
}
// ---- v33: CACHE DAFTAR GAME DI CLIENT (games_cache.txt) ----
// Format cache = sama seperti baris GAME dari server: 8 field dipisah \t.
// Disimpan tiap LIST sukses; dimuat kalau server tidak terjangkau.
static void client_save_cache() {
    // v33.4: jangan timpa cache bagus dengan daftar kosong (server balas END
    // tapi 0 game — mis. DB server kosong/rusak) — cache selalu berisi daftar
    // terakhir yang tidak kosong, jadi menu tetap tampil kalau server mati.
    if (g_games.empty()) return;
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", data_path_write("games_cache.txt").c_str());
    // v33.4: tulis atomik (tmp + rename) — crash/listrik mati di tengah tulis
    // tidak boleh merusak cache yang sudah ada.
    char tmpPath[MAX_PATH];
    snprintf(tmpPath, sizeof(tmpPath), "%s", data_path_write("games_cache.tmp").c_str());
    FILE* f = fopen(tmpPath, "w");
    if (!f) return;
    auto clean = [](std::string s) { for (char& c : s) if (c == '\t' || c == '\n' || c == '\r') c = ' '; return s; };
    for (auto& g : g_games) {
        fprintf(f, "%d\t%s\t%s\t%s\t%s\t%s\t%d\t%d\n", g.id,
                clean(g.name).c_str(), clean(g.cat).c_str(), clean(g.target).c_str(),
                clean(g.cover).c_str(), clean(g.params).c_str(), g.favorite, g.plays);
    }
    fclose(f);
    if (!MoveFileExA(tmpPath, path, MOVEFILE_REPLACE_EXISTING)) {
        // rename gagal (jarang): fallback — hapus yang lama lalu pindah.
        remove(path);
        MoveFileExA(tmpPath, path, 0);
    }
    cfg_hide_cache_files(true); // v44: cache tetap tersembunyi
}
static bool client_load_cache() {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", data_path_read("games_cache.txt").c_str());
    FILE* f = fopen(path, "r");
    if (!f) return false;
    std::vector<Game> tmp;
    char line[2048];
    while (fgets(line, sizeof(line), f)) {
        std::string rest = line;
        while (!rest.empty() && (rest.back() == '\n' || rest.back() == '\r')) rest.pop_back();
        if (rest.empty()) continue;
        std::vector<std::string> fld;
        size_t start = 0;
        while (true) {
            size_t tab = rest.find('\t', start);
            if (tab == std::string::npos) { fld.push_back(rest.substr(start)); break; }
            fld.push_back(rest.substr(start, tab - start));
            start = tab + 1;
        }
        if (fld.size() != 8) continue;
        bool idOk = !fld[0].empty();
        for (char c : fld[0]) if (c < '0' || c > '9') idOk = false;
        if (!idOk) continue;
        Game g;
        g.id = atoi(fld[0].c_str());
        if (g.id <= 0) continue;
        g.name = fld[1];
        g.cat = fld[2].empty() ? "Offline Game" : fld[2];
        g.target = fld[3];
        g.cover = fld[4];
        g.params = fld[5];
        g.favorite = atoi(fld[6].c_str()) ? 1 : 0;
        g.plays = atoi(fld[7].c_str());
        if (g.plays < 0) g.plays = 0;
        g.type = type_of(g.target.c_str());
        if (g.type == G_ROBLOX && g.target.rfind("roblox:", 0) == 0)
            g.target = g.target.substr(7);
        if ((int)tmp.size() < MAX_GAMES) tmp.push_back(g);
    }
    fclose(f);
    if (tmp.empty()) return false;
    free_bitmaps();
    g_games = tmp;
    g_cacheMode = true;
    client_load_covers();
    return true;
}
// Ambil LIST dari server ke vector sementara; kalau SUKSES penuh (sampai
// baris END), ganti g_games + muat cover. Kalau gagal di tengah jalan,
// g_games TIDAK disentuh (data lama tetap tampil).
static bool net_fetch_list() {
    // v35 Muat Ulang cepat: timeout LAN pendek + jelas (dulu
    // connect 3 dtk + HELLO 3 dtk + tiap baris 5 dtk, semua
    // sinkron di UI thread).
    SOCKET s = net_connect_timeout(g_serverHost.c_str(), g_serverPort, 1200);
    if (s == INVALID_SOCKET) return false;
    std::vector<Game> tmp;
    bool ok = false;
    do {
        LineReader rd; rd.s = s;
        if (!net_send_line(s, "HELLO")) break;
        std::string line;
        if (!rd.getline(line, 1200)) break;
        if (line.rfind("HELLO GameMenuServer", 0) != 0) break; // bukan server GameMenu
        apply_hello_tokens(line); // v33: segarkan semua token server (CLOSEAFTER/ONEGAME/DRIVELOCK)
        if (!net_send_line(s, "LIST")) break;
        while (true) {
            if (!rd.getline(line, 2000)) break; // timeout/putus -> gagal
            if (line == "END") { ok = true; break; }
            if (line.rfind("GAME ", 0) != 0) break; // "ERR" / baris rusak -> gagal
            // GAME <id>\t<name>\t<cat>\t<target>\t<cover>\t<params>\t<favorite>\t<plays>
            std::string rest = line.substr(5);
            std::vector<std::string> f;
            size_t start = 0;
            while (true) {
                size_t tab = rest.find('\t', start);
                if (tab == std::string::npos) { f.push_back(rest.substr(start)); break; }
                f.push_back(rest.substr(start, tab - start));
                start = tab + 1;
            }
            if (f.size() != 8) continue; // baris rusak: lewati satu game ini
            // id harus angka > 0 (kalau bukan angka, lewati)
            bool idOk = !f[0].empty();
            for (char c : f[0]) if (c < '0' || c > '9') idOk = false;
            if (!idOk) continue;
            Game g;
            g.id = atoi(f[0].c_str());
            if (g.id <= 0) continue;
            g.name = f[1];
            g.cat = f[2].empty() ? "Offline Game" : f[2];
            g.target = f[3];
            g.cover = f[4];
            g.params = f[5];
            g.favorite = atoi(f[6].c_str()) ? 1 : 0;
            g.plays = atoi(f[7].c_str());
            if (g.plays < 0) g.plays = 0;
            g.type = type_of(g.target.c_str());
            if (g.type == G_ROBLOX && g.target.rfind("roblox:", 0) == 0)
                g.target = g.target.substr(7);
            if ((int)tmp.size() < MAX_GAMES) tmp.push_back(g);
            // kalau sudah MAX_GAMES, tetap baca sampai END biar koneksi bersih
        }
    } while (false);
    closesocket(s);
    if (!ok) return false;
    // v35: bitmap cover lama dipakai ulang (kunci nama file
    // cover). Dulu free_bitmaps + decode ulang SEMUA cover dari
    // cache tiap Muat Ulang = delay terasa walau daftar sama.
    {
        std::vector<std::pair<std::string, Bitmap*>> lamaBmp;
        for (auto& g : g_games) {
            if (g.bmp && !g.cover.empty())
                lamaBmp.push_back({cover_basename(g.cover), g.bmp});
            else delete g.bmp;
            g.bmp = nullptr;
            delete g.bmpScaled; g.bmpScaled = nullptr;
            g.scaledSrc = nullptr; g.scaledW = g.scaledH = 0;
        }
        for (auto& g : tmp) {
            if (g.cover.empty()) continue;
            std::string base = cover_basename(g.cover);
            for (auto& pr : lamaBmp) {
                if (pr.second && _stricmp(pr.first.c_str(), base.c_str()) == 0) {
                    g.bmp = pr.second; pr.second = nullptr; break;
                }
            }
        }
        for (auto& pr : lamaBmp) delete pr.second;
    }
    g_games = tmp;
    client_save_cache(); // v33: simpan daftar terakhir buat kalau server mati
    client_load_covers(); // cuma yang belum ada bitmapnya
    return true;
}
// v33 (Plus): ambil pilihan kategori dari server (KATEGORI_LIST ->
// KITEM ... + END) ke cache client. Server lama yang belum kenal
// perintah ini membalas ERR/baris lain -> cache lama tetap dipakai.
static bool net_kategori_fetch() {
#if GM_IS_CLIENT
    SOCKET s = net_connect_timeout(g_serverHost.c_str(), g_serverPort, 1200);
    if (s == INVALID_SOCKET) return false;
    std::vector<std::string> tmp;
    bool ok = false;
    do {
        LineReader rd; rd.s = s;
        if (!net_send_line(s, "HELLO")) break;
        std::string line;
        if (!rd.getline(line, 1200)) break;
        if (line.rfind("HELLO GameMenuServer", 0) != 0) break;
        apply_hello_tokens(line);
        if (!net_send_line(s, "KATEGORI_LIST")) break;
        while (rd.getline(line, 2000)) {
            if (line == "END") { ok = true; break; }
            if (line.rfind("KITEM ", 0) == 0) tmp.push_back(line.substr(6));
            else break;
        }
    } while (false);
    closesocket(s);
    if (!ok) return false;
    g_kategoriServer = tmp;
    return true;
#else
    return false;
#endif
}
// Refresh daftar dari server (dipakai saat start, tombol Muat Ulang, dan
// pas dialog Statistik dibuka). Sukses -> mode remote; gagal -> data lama
// tetap, mode tidak berubah (caller yang menentukan fallback).
static bool client_refresh_from_server() {
    if (!net_fetch_list()) return false;
    net_kategori_fetch(); // v33 (Plus): kategori pilihan ikut server
    g_remote = true;
    g_cacheMode = false;
    set_ready_msg();
    fill_categories();
    refilter();
    invalidate_full(g_hwnd);
#if GM_IS_CLIENT
    // v33.47: server terjangkau — kirim antrean utang offline.
    if (!utang_outbox_empty()) utang_outbox_flush();
#endif
    return true;
}
// v33 client: ambil QUEUE_LIST + PENGUMUMAN dari server, isi g_queue
// (dialog Antrean) + g_tickerText (pengumuman saja, v33.14). Dipanggil dari
// timer (berkala) + saat dialog antrean dibuka.
// Return false kalau server tidak terjangkau (data terakhir tetap dipakai).
#if GM_IS_CLIENT
// v8: refresh berkala TIDAK LAGI di UI thread. Dulu client_refresh_queue
// jalan sinkron dari WM_TIMER: connect timeout 3 dtk + belasan getline
// timeout 3-5 dtk berurutan (HELLO/QUEUE/PENGUMUMAN/KECUALI1/GAMEEXE/
// HARGA/PENGUMUMAN_TXT/QRIS) + utang_outbox_flush — server lambat =
// UI thread block belasan detik, paint antre, jendela Not Responding.
// Sekarang: thread latar yang fetch (jaringan + file outbox saja,
// tidak menyentuh global tampilan), hasil di-PostMessage WM_APP+42,
// UI thread apply cepat (assign string/bitmap + invalidate).
struct RefreshResult {
    bool ok = false;
    std::string hello;
    std::vector<QueueEntry> queue;
    std::string umum;
    bool hasXl = false; std::vector<std::string> xl;
    bool hasGl = false; std::vector<std::string> gl;
    bool hasKat = false; std::vector<std::string> kat; // v33 (Plus) kategori server
    bool hasHarga = false; std::string harga;
    bool hasUmumTxt = false; std::string umumTxt;
    bool hasQris = false; std::vector<char> qrisBytes;
    unsigned long long qrisHash = 0;
};
static volatile LONG g_refreshBusy = 0;
static DWORD WINAPI client_refresh_thread(LPVOID) {
    RefreshResult* r = new RefreshResult();
    SOCKET s = net_connect_timeout(g_serverHost.c_str(), g_serverPort, 3000);
    if (s != INVALID_SOCKET) {
        bool ok = false;
        do {
            LineReader rd; rd.s = s;
            if (!net_send_line(s, "HELLO")) break;
            std::string line;
            if (!rd.getline(line, 3000)) break;
            if (line.rfind("HELLO GameMenuServer", 0) != 0) break;
            r->hello = line; // token diterapkan UI thread saat apply
            if (!net_send_line(s, "QUEUE_LIST")) break;
            while (true) {
                if (!rd.getline(line, 5000)) break;
                if (line == "END") { ok = true; break; }
                if (line.rfind("QENTRY ", 0) != 0) break;
                std::string rest = line.substr(7);
                std::vector<std::string> f;
                size_t start = 0;
                while (true) {
                    size_t tab = rest.find('\t', start);
                    if (tab == std::string::npos) { f.push_back(rest.substr(start)); break; }
                    f.push_back(rest.substr(start, tab - start));
                    start = tab + 1;
                }
                if (f.size() != 5) continue;
                QueueEntry e; e.nomor = f[0]; e.nama = f[1]; e.pc = f[2]; e.waktu = f[3]; e.status = f[4];
                r->queue.push_back(e);
            }
            if (!ok) break;
            if (!net_send_line(s, "PENGUMUMAN")) break;
            if (!rd.getline(line, 5000)) break;
            if (line.rfind("PENGUMUMAN", 0) == 0) {
                r->umum = (line.size() > 11) ? line.substr(11) : "";
                while (!r->umum.empty() && r->umum[0] == ' ') r->umum.erase(r->umum.begin());
            }
            if (net_send_line(s, "KECUALI1_LIST")) {
                std::vector<std::string> xl;
                bool xok = false;
                while (rd.getline(line, 5000)) {
                    if (line == "END") { xok = true; break; }
                    if (line.rfind("XITEM ", 0) == 0) xl.push_back(line.substr(6));
                }
                if (xok) { r->hasXl = true; r->xl.swap(xl); }
            }
            if (net_send_line(s, "GAMEEXE_LIST")) {
                std::vector<std::string> gl;
                bool gok = false;
                while (rd.getline(line, 5000)) {
                    if (line == "END") { gok = true; break; }
                    if (line.rfind("XITEM ", 0) == 0) gl.push_back(line.substr(6));
                }
                if (gok) { r->hasGl = true; r->gl.swap(gl); }
            }
            if (net_send_line(s, "KATEGORI_LIST")) {
                std::vector<std::string> kat;
                bool kok = false;
                while (rd.getline(line, 5000)) {
                    if (line == "END") { kok = true; break; }
                    if (line.rfind("KITEM ", 0) == 0) kat.push_back(line.substr(6));
                    else break;
                }
                if (kok) { r->hasKat = true; r->kat.swap(kat); }
            }
            {
                std::string hrg, umm;
                if (net_fetch_sidebar_text(s, rd, "HARGA", hrg)) {
                    r->hasHarga = true; r->harga = hrg;
                }
                if (net_fetch_sidebar_text(s, rd, "PENGUMUMAN_TXT", umm)) {
                    r->hasUmumTxt = true; r->umumTxt = umm;
                }
                std::vector<char> qb; unsigned long long qh = 0;
                if (net_fetch_qris(s, rd, qb, qh)) {
                    r->hasQris = true; r->qrisBytes.swap(qb); r->qrisHash = qh;
                }
            }
            ok = true;
        } while (false);
        closesocket(s);
        r->ok = ok;
    }
    // v8: antrean utang offline dikirim dari thread ini juga (dulu
    // sinkron di UI thread sesudah refresh: file + jaringan per baris).
    if (r->ok && !utang_outbox_empty()) utang_outbox_flush();
    if (!g_hwnd || !PostMessageA(g_hwnd, WM_APP + 42, 0, (LPARAM)r)) {
        delete r;
        InterlockedExchange(&g_refreshBusy, 0);
    }
    return 0;
}
// Apply hasil fetch di UI thread (WM_APP+42). Cepat: assign + invalidate.
static void client_refresh_apply(RefreshResult* r) {
    InterlockedExchange(&g_refreshBusy, 0);
    if (!r) return;
    if (!r->ok) { delete r; return; }
    apply_hello_tokens(r->hello);
    if (r->hasXl) except1_apply_from_server(r->xl);
    if (r->hasGl) gameexe_apply_from_server(r->gl);
    if (r->hasKat && r->kat != g_kategoriServer) {
        // v33 (Plus): kategori pilihan server berubah (Simpan di
        // server) -> dropdown client ikut tanpa restart.
        g_kategoriServer = r->kat;
        fill_categories();
    }
    bool panelChanged = false;
    if (r->hasHarga) {
        if (g_hargaText != r->harga) panelChanged = true;
        g_hargaText = r->harga;
    }
    if (r->hasUmumTxt) {
        if (g_umumText != r->umumTxt) panelChanged = true;
        g_umumText = r->umumTxt;
    }
    if (r->hasQris && r->qrisHash != g_qrisHash) {
        Bitmap* qNew = r->qrisBytes.empty() ? nullptr
            : bitmap_from_memory(r->qrisBytes.data(), r->qrisBytes.size());
        if (r->qrisBytes.empty() || qNew) {
            panelChanged = true;
            delete g_qrisBmp; g_qrisBmp = qNew;
            g_qrisHash = r->qrisHash;
        }
    }
    {
        QueueLock _lock;
        g_queue = r->queue;
    }
    g_tickerText = build_ticker_text(r->umum);
    delete r;
    if (g_hwnd) {
        RECT rc; GetClientRect(g_hwnd, &rc);
        RECT tr = {0, rc.bottom - STATUS_H - BOTTOM_H - ticker_h(), rc.right, rc.bottom - STATUS_H - BOTTOM_H};
        InvalidateRect(g_hwnd, &tr, FALSE);
        if (panelChanged) invalidate_full(g_hwnd);
    }
}
// Mulai refresh di thread latar (tidak block UI). Return false hanya
// kalau tidak terhubung / thread gagal dibuat; data terakhir tetap
// dipakai sampai hasil apply tiba (WM_APP+42).
static bool client_refresh_queue() {
    if (!g_remote) return false;
    if (InterlockedCompareExchange(&g_refreshBusy, 1, 0) != 0) return true; // sudah jalan
    HANDLE h = CreateThread(NULL, 0, client_refresh_thread, NULL, 0, NULL);
    if (!h) { InterlockedExchange(&g_refreshBusy, 0); return false; }
    CloseHandle(h);
    return true;
}
#else
static bool client_refresh_queue() { return false; }
#endif // GM_IS_CLIENT (client_refresh_queue)
// Laporkan 1x main ke server (fire-and-forget, timeout ~2 dtk). Return
// true + plays baru kalau server balas OK <n>.
static bool net_report_played(int id, int* newPlays) {
    if (id <= 0) return false;
    SOCKET s = net_connect_timeout(g_serverHost.c_str(), g_serverPort, 2000);
    if (s == INVALID_SOCKET) return false;
    bool ok = false;
    do {
        char cmd[32];
        snprintf(cmd, sizeof(cmd), "PLAYED %d", id);
        if (!net_send_line(s, cmd)) break;
        LineReader rd; rd.s = s;
        std::string line;
        if (!rd.getline(line, 2000)) break;
        if (line.rfind("OK ", 0) != 0) break; // "ERR" atau jawaban lain
        int n = atoi(line.c_str() + 3);
        if (n < 0) break;
        if (newPlays) *newPlays = n;
        ok = true;
    } while (false);
    closesocket(s);
    return ok;
}

// ---- sisi server ----
// Kirim LIST langsung dari DB (bukan dari g_games di memori — listener
// thread tidak boleh menyentuh vector g_games karena UI thread bisa
// mengubahnya bersamaan). Query di bawah DbLock; pengiriman dilakukan
// SESUDAH kunci dilepas, biar client yang lambat tidak menahan DB.
static bool server_send_list(SOCKET s) {
    std::string out;
    {
        DbLock _lock;
        if (!g_db) return net_send_line(s, "ERR");
        sqlite3_stmt* st = nullptr;
        if (sqlite3_prepare_v2(g_db,
                "SELECT id, name, category, target, cover, params, favorite, plays FROM games "
                "ORDER BY favorite DESC, name COLLATE NOCASE ASC",
                -1, &st, nullptr) != SQLITE_OK) {
            return net_send_line(s, "ERR");
        }
        while (sqlite3_step(st) == SQLITE_ROW) {
            int id = sqlite3_column_int(st, 0);
            const unsigned char* c1 = sqlite3_column_text(st, 1);
            const unsigned char* c2 = sqlite3_column_text(st, 2);
            const unsigned char* c3 = sqlite3_column_text(st, 3);
            const unsigned char* c4 = sqlite3_column_text(st, 4);
            const unsigned char* c5 = sqlite3_column_text(st, 5);
            int fav = sqlite3_column_int(st, 6);
            int plays = sqlite3_column_int(st, 7);
            std::string line = "GAME " + std::to_string(id);
            line += "\t" + proto_sanitize(c1 ? (const char*)c1 : "");
            line += "\t" + proto_sanitize(c2 ? (const char*)c2 : "");
            line += "\t" + proto_sanitize(c3 ? (const char*)c3 : "");
            line += "\t" + proto_sanitize(c4 ? (const char*)c4 : "");
            line += "\t" + proto_sanitize(c5 ? (const char*)c5 : "");
            line += "\t" + std::to_string(fav);
            line += "\t" + std::to_string(plays);
            out += line;
            out += "\n";
        }
        sqlite3_finalize(st);
        out += "END\n";
    } // DbLock dilepas di sini
    return net_send_all(s, out.c_str(), (int)out.size());
}
// Kirim satu file cover (hanya basename, dari folder covers server).
// Nama yang mengandung pemisah path / ".." / terlalu panjang -> ERR.
static bool server_send_cover(SOCKET s, const std::string& name) {
    if (name.empty() || name == "." || name == "..") return net_send_line(s, "ERR");
    if (name.find_first_of("\\/:*?\"<>|") != std::string::npos) return net_send_line(s, "ERR");
    if (name.size() > 200) return net_send_line(s, "ERR");
    std::string path = cover_find(name, "", nullptr); // v49 semua folder covers
    if (path.empty()) return net_send_line(s, "ERR");
    FILE* f = fopen(path.c_str(), "rb");
    if (!f) return net_send_line(s, "ERR");
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < 0 || sz > GM_NET_MAX_COVER) { fclose(f); return net_send_line(s, "ERR"); }
    char hdr[64];
    snprintf(hdr, sizeof(hdr), "COVER %ld", sz);
    if (!net_send_line(s, hdr)) { fclose(f); return false; }
    std::vector<char> buf(8192);
    long left = sz;
    bool ok = true;
    while (left > 0) {
        int chunk = left > (long)buf.size() ? (int)buf.size() : (int)left;
        if (fread(buf.data(), 1, chunk, f) != (size_t)chunk) { ok = false; break; }
        if (!net_send_all(s, buf.data(), chunk)) { ok = false; break; }
        left -= chunk;
    }
    fclose(f);
    return ok;
}
// ---- v33.20: panel kiri client dari server (QRIS / HARGA / PENGUMUMAN) ----
// Baca satu file panel dari folder server sebagai byte mentah.
// Return 1 = ok (data terisi, bisa kosong), 0 = file tidak ada,
// -1 = gagal baca (file ada tapi tidak bisa dibaca).
static int read_sidebar_file_bytes(const char* name, std::vector<char>& out) {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", data_path_read(name).c_str());
    FILE* f = cfg_fopen_baca(path);
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < 0) { fclose(f); return -1; }
    out.resize((size_t)sz);
    bool ok = (sz == 0) || (fread(out.data(), 1, (size_t)sz, f) == (size_t)sz);
    fclose(f);
    if (!ok) { out.clear(); return -1; }
    return 1;
}
// Kirim satu file teks panel (HARGA / PENGUMUMAN_TXT): "<HDR> <n>" + n byte
// mentah (dibaca FRESH tiap request — edit Ade di server langsung berlaku).
// File tidak ada/kosong -> "<HDR> 0" (client menampilkan placeholder).
// File terlalu besar / gagal baca -> "ERR".
static bool server_send_sidebar_file(SOCKET s, const char* fname, const char* hdr) {
    std::vector<char> data;
    int r = read_sidebar_file_bytes(fname, data);
    if (r < 0) return net_send_line(s, "ERR");
    if (r == 1 && (long)data.size() > GM_NET_MAX_SIDEBAR_TEXT) return net_send_line(s, "ERR");
    char h[64];
    snprintf(h, sizeof(h), "%s %ld", hdr, r == 1 ? (long)data.size() : 0L);
    if (!net_send_line(s, h)) return false;
    if (r == 1 && !data.empty() && !net_send_all(s, data.data(), (int)data.size())) return false;
    return true;
}
// Kirim gambar QRIS (qris.png -> qris.jpg -> qris.jpeg, urutan sama seperti
// load_sidebar): "QRIS <n>" + n byte mentah; tidak ada file -> "QRIS 0".
static bool server_send_qris(SOCKET s) {
    const char* cand[] = {"qris.png", "qris.jpg", "qris.jpeg"};
    for (int i = 0; i < 3; i++) {
        std::vector<char> data;
        int r = read_sidebar_file_bytes(cand[i], data);
        if (r < 0) return net_send_line(s, "ERR");
        if (r == 0) continue; // tidak ada, coba berikutnya
        if (data.empty()) continue; // file kosong, coba berikutnya
        if ((long)data.size() > GM_NET_MAX_COVER) return net_send_line(s, "ERR");
        char h[64];
        snprintf(h, sizeof(h), "QRIS %ld", (long)data.size());
        if (!net_send_line(s, h)) return false;
        if (!net_send_all(s, data.data(), (int)data.size())) return false;
        return true;
    }
    return net_send_line(s, "QRIS 0");
}
// ---- v33: antrean PC (antrian.txt, server saja yang baca/tulis) ----
// Format per baris: nomor<TAB>nama<TAB>pc<TAB>waktu<TAB>status
// Nomor otomatis A001, A002, ... Status: MENUNGGU / DIPANGGIL.
static std::string queue_path() {
    return data_path_read("antrian.txt");
}
static void queue_load() { // baca antrian.txt ke g_queue (server start + sebelum kirim)
    QueueLock _lock;
    g_queue.clear();
    FILE* f = fopen(queue_path().c_str(), "r");
    if (!f) return;
    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        std::string rest = line;
        while (!rest.empty() && (rest.back() == '\n' || rest.back() == '\r')) rest.pop_back();
        if (rest.empty()) continue;
        std::vector<std::string> fld;
        size_t start = 0;
        while (true) {
            size_t tab = rest.find('\t', start);
            if (tab == std::string::npos) { fld.push_back(rest.substr(start)); break; }
            fld.push_back(rest.substr(start, tab - start));
            start = tab + 1;
        }
        if (fld.size() != 5) continue;
        QueueEntry e; e.nomor = fld[0]; e.nama = fld[1]; e.pc = fld[2]; e.waktu = fld[3]; e.status = fld[4];
        g_queue.push_back(e);
    }
    fclose(f);
}
static void queue_save_locked() { // tulis g_queue ke antrian.txt (pemanggil sudah pegang QueueLock)
    FILE* f = fopen(data_path_write("antrian.txt").c_str(), "w");
    if (!f) return;
    for (auto& e : g_queue) {
        fprintf(f, "%s\t%s\t%s\t%s\t%s\n", e.nomor.c_str(), e.nama.c_str(), e.pc.c_str(), e.waktu.c_str(), e.status.c_str());
    }
    fclose(f);
}
static std::string queue_next_no_locked() { // nomor otomatis (pemanggil sudah pegang QueueLock)
    int mx = 0;
    for (auto& e : g_queue) {
        if (e.nomor.size() == 4 && e.nomor[0] == 'A') {
            int n = atoi(e.nomor.c_str() + 1);
            if (n > mx) mx = n;
        }
    }
    char b[8]; snprintf(b, sizeof(b), "A%03d", mx + 1);
    return b;
}
static bool queue_add(const std::string& nama, const std::string& pc, std::string& outNo, int& outPos) {
    QueueLock _lock;
    std::string nm = proto_sanitize(nama);
    std::string p = proto_sanitize(pc);
    trim_str(nm); trim_str(p);
    if (nm.empty()) return false;
    if (p.empty()) p = "Bebas";
    if (nm.size() > 40) nm = nm.substr(0, 40);
    if (p.size() > 20) p = p.substr(0, 20);
    SYSTEMTIME st; GetLocalTime(&st);
    char jam[8]; snprintf(jam, sizeof(jam), "%02d:%02d", st.wHour, st.wMinute);
    QueueEntry e;
    e.nomor = queue_next_no_locked();
    e.nama = nm; e.pc = p; e.waktu = jam; e.status = "MENUNGGU";
    g_queue.push_back(e);
    queue_save_locked();
    outNo = e.nomor;
    outPos = (int)g_queue.size();
    return true;
}
static bool queue_leave(const std::string& nomor) { // hapus entri (dipakai QUEUE_LEAVE + Hapus operator)
    QueueLock _lock;
    for (size_t i = 0; i < g_queue.size(); i++) {
        if (g_queue[i].nomor == nomor) {
            g_queue.erase(g_queue.begin() + i);
            queue_save_locked();
            return true;
        }
    }
    return false;
}
static bool queue_call_next() { // Panggil Berikutnya: MENUNGGU pertama -> DIPANGGIL
    QueueLock _lock;
    for (auto& e : g_queue) {
        if (e.status == "MENUNGGU") { e.status = "DIPANGGIL"; queue_save_locked(); return true; }
    }
    return false;
}
static void queue_clear() { // Bersihkan: hapus semua antrean
    QueueLock _lock;
    g_queue.clear();
    queue_save_locked();
}
static bool queue_send_list(SOCKET s) { // kirim QENTRY per baris + END
    queue_load(); // baca ulang file (tangkap edit manual + perubahan dialog operator)
    std::string out;
    {
        QueueLock _lock;
        for (auto& e : g_queue) {
            out += "QENTRY " + e.nomor + "\t" + proto_sanitize(e.nama) + "\t" + proto_sanitize(e.pc) + "\t" + e.waktu + "\t" + e.status + "\n";
        }
    }
    out += "END\n";
    return net_send_all(s, out.c_str(), (int)out.size());
}
static int queue_count() {
    QueueLock _lock;
    return (int)g_queue.size();
}
// Bangun teks ticker dari pengumuman saja (satu baris, jalan kanan-ke-kiri).
// v33.2 (perintah Ade 26 Nov): isi pengumuman tetap jalan di ticker TANPA
// label "PENGUMUMAN: " di depannya.
// v33.14 (perintah Ade 26 Nov): bacaan ANTREAN dihapus dari ticker —
// ticker hanya menampilkan isi pengumuman. Pengumuman kosong = teks kosong
// (strip tetap digambar, kosong). Sistem Antrean PC sendiri tidak berubah
// (QUEUE_LIST tetap diambil untuk dialog Antrean).
static std::string build_ticker_text(const std::string& umum) {
    return umum;
}
// v32: isi teks berjalan ditulis Ade di kotak "Isi teks berjalan"
// Pengaturan tab Umum dekat checkbox, tersimpan teks-berjalan.txt.
// Kosong = ikut isi PENGUMUMAN (perilaku lama). Server yang punya
// teksnya; client menerima lewat jawaban PENGUMUMAN yang sama.
static std::string ticker_source_text() {
    std::string t = read_text_file("teks-berjalan.txt");
    for (char& c : t) if (c == '\n' || c == '\t' || c == '\r') c = ' ';
    trim_str(t);
    if (!t.empty()) return t;
    std::string umum = read_text_file("pengumuman.txt");
    for (char& c : umum) if (c == '\n' || c == '\t' || c == '\r') c = ' ';
    trim_str(umum);
    return umum;
}
// Server: bangun ulang teks ticker (baca fresh).
static void server_refresh_ticker() {
#if GM_IS_SERVER
    g_tickerText = build_ticker_text(ticker_source_text());
#endif
}
// ---- v33: kunci drive (NoViewOnDrive) ----
// Tulis HKCU\...\Policies\Explorer, DWORD NoViewOnDrive = bitmask huruf.
// HANYA NoViewOnDrive (blokir akses), TANPA NoDrives (drive tetap kelihatan).
// OFF = hapus nilai. Reversibel penuh. Refresh Explorer sesudahnya.
// Server TIDAK mengunci drive-nya sendiri (PC operator) — setting ini cuma
// disimpan + dikirim ke client via HELLO; client yang memasang.
// v8: broadcast WM_SETTINGCHANGE ke semua jendela (SendMessageTimeout
// 2 dtk) dulu di UI thread dari timer monitor — satu jendela hung di
// PC warnet cukup buat GameMenu ikut Not Responding. Sekarang thread
// latar; nilai registry-nya sendiri tetap ditulis sinkron (cepat).
static DWORD WINAPI drivelock_broadcast_thread(LPVOID) {
    SendMessageTimeoutA(HWND_BROADCAST, WM_SETTINGCHANGE, 0, (LPARAM)"Policy", SMTO_ABORTIFHUNG, 2000, NULL);
    return 0;
}
static void drivelock_broadcast_async() {
    HANDLE h = CreateThread(NULL, 0, drivelock_broadcast_thread, NULL, 0, NULL);
    if (h) CloseHandle(h);
}
static void apply_drive_lock() {
#if GM_IS_SERVER
    return; // server tidak mengunci drive sendiri
#else
    char letter = drivelock_effective();
    const char* sub = "Software\\Microsoft\\Windows\\CurrentVersion\\Policies\\Explorer";
    HKEY hKey = NULL;
    LONG rc = RegCreateKeyExA(HKEY_CURRENT_USER, sub, 0, NULL, 0, KEY_SET_VALUE | KEY_QUERY_VALUE, NULL, &hKey, NULL);
    if (rc != ERROR_SUCCESS || !hKey) return;
    if (letter) {
        DWORD mask = 1UL << (letter - 'A');
        // baca dulu: tulis hanya kalau berubah (hindari refresh Explorer berulang)
        DWORD cur = 0; DWORD sz = sizeof(cur);
        LONG q = RegQueryValueExA(hKey, "NoViewOnDrive", NULL, NULL, (LPBYTE)&cur, &sz);
        if (q != ERROR_SUCCESS || cur != mask) {
            RegSetValueExA(hKey, "NoViewOnDrive", 0, REG_DWORD, (const BYTE*)&mask, sizeof(mask));
            SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, NULL, NULL);
            drivelock_broadcast_async();
        }
    } else {
        DWORD cur = 0; DWORD sz = sizeof(cur);
        LONG q = RegQueryValueExA(hKey, "NoViewOnDrive", NULL, NULL, (LPBYTE)&cur, &sz);
        if (q == ERROR_SUCCESS) {
            RegDeleteValueA(hKey, "NoViewOnDrive");
            SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, NULL, NULL);
            drivelock_broadcast_async();
        }
    }
    RegCloseKey(hKey);
#endif
}
// Satu koneksi client: baca perintah per baris sampai client putus,
// timeout 10 detik, atau server dimatikan. Socket SELALU ditutup.

// ---- v33: buku utang (utang.txt, server saja yang baca/tulis) ----
// Format per baris: nama<TAB>barang<TAB>harga<TAB>jumlah<TAB>billing<TAB>pc<TAB>jam<TAB>status
// status: BELUM / LUNAS. billing = biaya sewa PC (diisi operator dari server).
// v33.24: kolom ke-9 (opsional) = dibayar (jumlah yang sudah dibayar sebagian);
// baris lama 8 kolom tetap kebaca (dibayar = 0).
static std::string utang_path() {
    // v23 audit: ikut utang-path.txt sebelah exe sama seperti bot
    // Telegram (dulu GameMenu selalu Data\utang.txt, daftar bisa beda)
    std::string pp = std::string(g_exeDir) + "\\utang-path.txt";
    FILE* f = cfg_fopen_baca(pp);
    if (f) {
        char buf[MAX_PATH] = "";
        if (fgets(buf, sizeof(buf), f)) {
            std::string v = buf;
            while (!v.empty() && (v.back()=='\n'||v.back()=='\r'||v.back()==' '||v.back()=='\t')) v.pop_back();
            size_t a = v.find_first_not_of(" \t");
            if (a != std::string::npos) v = v.substr(a);
            fclose(f);
            if (!v.empty()) {
                if (v.size() > 2 && v[1] == ':') return v;
                if (v.rfind("\\\\", 0) == 0) return v;
                return std::string(g_exeDir) + "\\" + v;
            }
        } else fclose(f);
    }
    return data_path_read("utang.txt");
}
static void utang_load() {
    UtangLock _lock;
    g_utang.clear();
    FILE* f = fopen(utang_path().c_str(), "r");
    if (!f) return;
    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        std::string rest = line;
        while (!rest.empty() && (rest.back() == '\n' || rest.back() == '\r')) rest.pop_back();
        if (rest.empty()) continue;
        std::vector<std::string> fld;
        size_t start = 0;
        while (true) {
            size_t tab = rest.find('\t', start);
            if (tab == std::string::npos) { fld.push_back(rest.substr(start)); break; }
            fld.push_back(rest.substr(start, tab - start));
            start = tab + 1;
        }
        if (fld.size() != 8 && fld.size() != 9) continue;
        UtangEntry e;
        e.nama = utang_upper(fld[0]); e.barang = fld[1]; // v33.48: nama tampil huruf besar
        e.harga = atoi(fld[2].c_str()); e.jumlah = atoi(fld[3].c_str());
        e.billing = atoi(fld[4].c_str());
        e.pc = fld[5]; e.jam = fld[6]; e.status = fld[7];
        // v33.24: kolom ke-9 opsional = dibayar (baris lama: 0).
        if (fld.size() == 9) e.dibayar = atoi(fld[8].c_str());
        if (e.dibayar < 0) e.dibayar = 0;
        if (e.dibayar > e.harga * e.jumlah) e.dibayar = e.harga * e.jumlah;
        g_utang.push_back(e);
    }
    fclose(f);
}
static void utang_save_locked() { // pemanggil sudah pegang UtangLock
    FILE* f = fopen(utang_path().c_str(), "w"); // v23 sama dengan bot
    if (!f) return;
    for (auto& e : g_utang) {
        fprintf(f, "%s\t%s\t%d\t%d\t%d\t%s\t%s\t%s\t%d\n",
                e.nama.c_str(), e.barang.c_str(), e.harga, e.jumlah, e.billing,
                e.pc.c_str(), e.jam.c_str(), e.status.c_str(), e.dibayar);
    }
    fclose(f);
}
// Tambah entri utang (PC + jam dari server, status BELUM, billing 0).
// Dipakai UTANG_ADD (client) + dialog server.
// v33.47: jamIn opsional — utang dari antrean offline client membawa jam
// aslinya (waktu ditulis, bukan waktu terkirim); kosong = cap jam server
// seperti biasa.
static bool utang_add(const std::string& nama, const std::string& barang, int harga, int jumlah, const std::string& pc, const std::string& jamIn = "") {
    UtangLock _lock;
    std::string nm = proto_sanitize(nama);
    std::string br = proto_sanitize(barang);
    trim_str(nm); trim_str(br);
    nm = utang_upper(nm); // v33.48: nama utang selalu huruf besar
    if (nm.empty() || br.empty()) return false;
    if (harga < 0) harga = 0;
    if (jumlah < 1) jumlah = 1;
    if (jumlah > 999) jumlah = 999;
    if (nm.size() > 40) nm = nm.substr(0, 40);
    if (br.size() > 40) br = br.substr(0, 40);
    std::string jamStr;
    if (!jamIn.empty()) {
        jamStr = proto_sanitize(jamIn);
        trim_str(jamStr);
        if (jamStr.size() > 15) jamStr = jamStr.substr(0, 15);
    }
    if (jamStr.empty()) {
        SYSTEMTIME st; GetLocalTime(&st);
        // v33.28: jam jadi tanggal+jam ("27/11 10:15") supaya ketahuan kapan
        // utang ditulis. Entri lama (cuma "HH:MM") tetap tampil apa adanya.
        char jam[16]; snprintf(jam, sizeof(jam), "%02d/%02d %02d:%02d", st.wDay, st.wMonth, st.wHour, st.wMinute);
        jamStr = jam;
    }
    UtangEntry e;
    e.nama = nm; e.barang = br; e.harga = harga; e.jumlah = jumlah;
    e.billing = 0; e.pc = pc; e.jam = jamStr; e.status = "BELUM";
    g_utang.push_back(e);
    utang_save_locked();
    return true;
}
static bool utang_set_status(int idx, const char* status) { // LUNAS / BELUM
    UtangLock _lock;
    if (idx < 0 || idx >= (int)g_utang.size()) return false;
    g_utang[idx].status = status;
    utang_save_locked();
    return true;
}
static bool utang_del(int idx) {
    UtangLock _lock;
    if (idx < 0 || idx >= (int)g_utang.size()) return false;
    g_utang.erase(g_utang.begin() + idx);
    utang_save_locked();
    return true;
}
// Kirim daftar utang: UENTRY <nama>\t<barang>\t<harga>\t<jumlah>\t<billing>\t<pc>\t<jam>\t<status> + END.
// filterNama kosong = semua (operator); berisi nama = cuma utang nama itu (client).
// ---- v33.48: nama PC (pc-nama.txt, diisi Ade sendiri) ----
// Satu baris per PC: IP=nama, mis. 192.168.1.4=PC 01. Server memetakan
// kolom PC waktu menampilkan/mengirim daftar utang; IP yang tidak ada di
// daftar (dan "Operator") tampil apa adanya. File dibaca ulang tiap
// panggilan supaya Ade bisa ubah isinya tanpa restart server.
static std::string pc_nama(const std::string& pc) {
    FILE* f = cfg_fopen_baca(data_path_read("pc-nama.txt"));
    if (!f) return pc;
    char line[256];
    std::string out = pc;
    while (fgets(line, sizeof(line), f)) {
        std::string s = line;
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
        size_t eq = s.find('=');
        if (eq == std::string::npos) continue;
        std::string ip = s.substr(0, eq), nm = s.substr(eq + 1);
        trim_str(ip); trim_str(nm);
        if (!ip.empty() && ip == pc && !nm.empty()) { out = nm; break; }
    }
    fclose(f);
    return out;
}
static bool utang_send_list(SOCKET s, const std::string& filterNama) {
    utang_load(); // baca ulang file
    std::string out;
    {
        UtangLock _lock;
        for (auto& e : g_utang) {
            if (!filterNama.empty() && e.nama != filterNama) continue;
            // v33.24: protokol UENTRY TETAP 8 kolom (client tidak berubah).
            // Entri BELUM yang sudah dibayar sebagian dikirim dengan harga =
            // sisa dan jumlah = 1, jadi Total di client = sisa utang sekarang.
            // Entri LUNAS dikirim apa adanya (total historis).
            int sh = e.harga, sj = e.jumlah;
            if (e.status == "BELUM" && e.dibayar > 0) { sh = utang_sisa(e); sj = 1; }
            char lb[512];
            snprintf(lb, sizeof(lb), "UENTRY %s\t%s\t%d\t%d\t%d\t%s\t%s\t%s\n",
                     e.nama.c_str(), e.barang.c_str(), sh, sj, e.billing,
                     pc_nama(e.pc).c_str(), e.jam.c_str(), e.status.c_str());
            out += lb;
        }
    }
    out += "END\n";
    return net_send_all(s, out.c_str(), (int)out.size());
}
// ---- v33: daftar barang (barang.txt, server saja) ----
// Satu nama barang per baris. Client ambil daftar terbaru via BARANG_LIST.
static std::string barang_path() {
    return data_path_read("barang.txt");
}
static void barang_load() {
    BarangLock _lock;
    g_barang.clear();
    auto tambah = [](std::string s) {
        trim_str(s);
        if (s.size() > 40) s = s.substr(0, 40);
        trim_str(s);
        if (s.empty()) return;
        for (auto& b : g_barang) if (_stricmp(b.c_str(), s.c_str()) == 0) return;
        g_barang.push_back(s);
    };
    tambah("Billing"); // v34 Billing default selalu ada
    FILE* f = cfg_fopen_baca(barang_path());
    if (f) {
        char line[256];
        while (fgets(line, sizeof(line), f)) tambah(line);
        fclose(f);
    }
    // v33 (Plus): nama di daftar lambang tab Tagihan (tagihan.txt
    // sebelah exe, salinan Data\ juga dibaca) SELALU ikut daftar
    // barang tiap barang_load() dipanggil. Dulu gabungan cuma
    // terjadi sekali pas Simpan Pengaturan menulis barang.txt;
    // kalau tulisan itu kelewat/gagal/salinannya basi, barang baru
    // (mis. Kopi) tidak pernah muncul di dropdown form Tagihan
    // server/client walau lambangnya sudah kesimpen. Sekarang
    // form server (barang_load tiap dialog Tambah dibuka),
    // BARANG_LIST ke client, dan dialog Daftar Barang semuanya
    // membaca gabungan segar ini tanpa restart.
    const char* tagPaths[2] = {nullptr, nullptr};
    std::string tp1 = std::string(g_exeDir) + "\\tagihan.txt";
    std::string tp2 = data_dir() + "\\tagihan.txt";
    tagPaths[0] = tp1.c_str(); tagPaths[1] = tp2.c_str();
    for (int i = 0; i < 2; i++) {
        FILE* tf = cfg_fopen_baca(tagPaths[i]);
        if (!tf) continue;
        char line[512];
        while (fgets(line, sizeof(line), tf)) {
            std::string ln = line;
            size_t eq = ln.find('=');
            std::string k;
            if (eq == std::string::npos) {
                // v34 baris tanpa "=" (Jus<emoji>): nama bagian awal
                size_t cut = 0;
                while (cut < ln.size() && (unsigned char)ln[cut] < 0x80 &&
                       ln[cut] != ':' && ln[cut] != '\t' &&
                       ln[cut] != '\r' && ln[cut] != '\n') cut++;
                k = ln.substr(0, cut);
            } else k = ln.substr(0, eq);
            trim_str(k);
            if (_stricmp(k.c_str(), "format") == 0 ||
                _stricmp(k.c_str(), "lambang_barang") == 0 ||
                _stricmp(k.c_str(), "lambang_tanggal") == 0 ||
                _stricmp(k.c_str(), "lambang_pc") == 0 ||
                _stricmp(k.c_str(), "emoji_orang") == 0 ||
                _stricmp(k.c_str(), "emoji_tanggal") == 0 ||
                _stricmp(k.c_str(), "emoji_pc") == 0 ||
                _stricmp(k.c_str(), "emoji_barang_lain") == 0) continue;
            tambah(k);
        }
        fclose(tf);
    }
}
static void barang_save_locked() { // pemanggil sudah pegang BarangLock
    // v35: dua salinan (Data\ + sebelah exe) SELALU disamakan.
    // Dulu cuma Data\ yang ditulis; salinan exe basi bisa
    // menghidupkan lagi barang yang sudah dihapus (Jus).
    std::string isi;
    for (auto& b : g_barang) isi += b + "\n";
    const std::string paths[2] = {data_path_write("barang.txt"),
                                  std::string(g_exeDir) + "\\barang.txt"};
    for (auto& path : paths) {
        FILE* f = cfg_fopen_tulis(path, "wb"); // v54 B4
        if (!f) continue;
        for (char c : isi) { if (c == '\n') fputs("\r\n", f); else fputc(c, f); }
        cfg_fclose_tulis(path, f);
    }
}
// v35: hapus/ubah nama barang juga di daftar lambang tagihan.txt
// (dua salinan). Tanpa ini barang_load() menggabung nama lambang
// lagi tiap baca, jadi barang yang dihapus hidup lagi.
static void tagihan_lambang_ubah(const std::string& nama,
                                 const std::string& namaBaru) {
    const std::string paths[2] = {std::string(g_exeDir) + "\\tagihan.txt",
                                  data_dir() + "\\tagihan.txt"};
    for (auto& path : paths) {
        FILE* f = cfg_fopen_baca(path);
        if (!f) continue;
        std::string t; char b[4096]; size_t n;
        while ((n = fread(b, 1, sizeof(b), f)) > 0) t.append(b, n);
        fclose(f);
        std::string out; size_t a = 0; bool berubah = false;
        while (a <= t.size()) {
            size_t e = t.find('\n', a);
            std::string ln = t.substr(a, e == std::string::npos
                                          ? std::string::npos : e - a);
            if (!ln.empty() && ln.back() == '\r') ln.pop_back();
            std::string k; size_t eq = ln.find('=');
            if (eq != std::string::npos) k = ln.substr(0, eq);
            else { size_t cut = 0;
                   while (cut < ln.size() && (unsigned char)ln[cut] < 0x80 &&
                          ln[cut] != ':' && ln[cut] != '\t') cut++;
                   k = ln.substr(0, cut); }
            trim_str(k);
            if (_stricmp(k.c_str(), nama.c_str()) == 0) {
                berubah = true;
                if (!namaBaru.empty()) {
                    std::string v = eq != std::string::npos
                        ? ln.substr(eq + 1) : ln.substr(k.size());
                    trim_str(v);
                    out += namaBaru + "=" + v + "\r\n";
                } // namaBaru kosong = baris dibuang (hapus sengaja)
            } else if (!ln.empty()) out += ln + "\r\n";
            if (e == std::string::npos) break; a = e + 1;
        }
        if (!berubah) continue;
        FILE* w = cfg_fopen_tulis(path, "wb"); // v54 B4 tagihan ikut
        if (w) { fwrite(out.data(), 1, out.size(), w); cfg_fclose_tulis(path, w); }
    }
}
static bool barang_add(const std::string& nama) {
    BarangLock _lock;
    std::string nm = proto_sanitize(nama);
    trim_str(nm);
    if (nm.empty()) return false;
    for (auto& b : g_barang) if (b == nm) return false; // sudah ada
    if (nm.size() > 40) nm = nm.substr(0, 40);
    g_barang.push_back(nm);
    barang_save_locked();
    return true;
}
static bool barang_del(const std::string& nama) {
    BarangLock _lock;
    for (size_t i = 0; i < g_barang.size(); i++) {
        if (g_barang[i] == nama) {
            g_barang.erase(g_barang.begin() + i);
            barang_save_locked();
            tagihan_lambang_ubah(nama, ""); // v35 jangan hidup lagi
            return true;
        }
    }
    return false;
}
static bool barang_send_list(SOCKET s) {
    barang_load();
    std::string out;
    {
        BarangLock _lock;
        for (auto& b : g_barang) out += "BITEM " + b + "\n";
    }
    out += "END\n";
    return net_send_all(s, out.c_str(), (int)out.size());
}
// ---- v33.18: pengecualian 1-game (kecuali-1game.txt, server saja) ----
// Client ambil daftar terbaru via KECUALI1_LIST (XITEM ... + END).
// File dibaca FRESH tiap request — edit Ade berlaku tanpa restart server.
static bool except1_send_list(SOCKET s) {
    except1_load();
    std::string out;
    {
        Except1Lock _lock;
        for (auto& e : g_except1) out += "XITEM " + e + "\n";
    }
    out += "END\n";
    return net_send_all(s, out.c_str(), (int)out.size());
}
// ---- v33.57: daftar proses game (daftar-game.txt, server saja) ----
// Client ambil daftar terbaru via GAMEEXE_LIST (XITEM ... + END).
// File dibaca FRESH tiap request — edit Ade berlaku tanpa restart server.
static bool gameexe_send_list(SOCKET s) {
    gameexe_load();
    std::string out;
    {
        GameexeLock _lock;
        for (auto& e : g_gameexe) out += "XITEM " + e + "\n";
    }
    out += "END\n";
    return net_send_all(s, out.c_str(), (int)out.size());
}
// ---- v33: akun pelanggan (akun.txt, server saja) ----
// Format per baris: nama<TAB>hash<TAB>aktif (aktif 1/0).
// hash = FNV-1a (pw_hash) heksadesimal, sama seperti password Proteksi.
static std::string akun_path() {
    return data_path_read("akun.txt");
}
static void akun_load() {
    AkunLock _lock;
    g_akun.clear();
    FILE* f = cfg_fopen_baca(akun_path());
    if (!f) return;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        std::string rest = line;
        while (!rest.empty() && (rest.back() == '\n' || rest.back() == '\r')) rest.pop_back();
        if (rest.empty()) continue;
        std::vector<std::string> fld;
        size_t start = 0;
        while (true) {
            size_t tab = rest.find('\t', start);
            if (tab == std::string::npos) { fld.push_back(rest.substr(start)); break; }
            fld.push_back(rest.substr(start, tab - start));
            start = tab + 1;
        }
        if (fld.size() != 3) continue;
        Akun a; a.nama = utang_upper(fld[0]); a.hash = fld[1]; a.aktif = atoi(fld[2].c_str()) ? 1 : 0; // v33.48: nama huruf besar
        g_akun.push_back(a);
    }
    fclose(f);
}
static bool akun_save_locked() { // pemanggil sudah pegang AkunLock
    std::string path = data_path_write("akun.txt");
    FILE* f = cfg_fopen_tulis(path, "w"); // v54 B4
    if (!f) return false;
    for (auto& a : g_akun) fprintf(f, "%s\t%s\t%d\n", a.nama.c_str(), a.hash.c_str(), a.aktif);
    return cfg_fclose_tulis(path, f);
}
static bool akun_check(const std::string& nama, const std::string& pass) {
    AkunLock _lock;
    char hex[32];
    snprintf(hex, sizeof(hex), "%016llx", pw_hash(pass.c_str()));
    for (auto& a : g_akun) {
        if (a.nama == nama && a.aktif && a.hash == hex) return true;
    }
    return false;
}
static bool akun_add(const std::string& nama, const std::string& pass) {
    AkunLock _lock;
    std::string nm = proto_sanitize(nama);
    trim_str(nm);
    nm = utang_upper(nm); // v33.48: nama akun selalu huruf besar
    if (nm.empty() || pass.empty()) return false;
    if (nm.size() > 40) nm = nm.substr(0, 40); // v23 potong dulu baru cek
    for (auto& a : g_akun) if (a.nama == nm) return false; // sudah ada
    Akun a; a.nama = nm;
    char hex[32];
    snprintf(hex, sizeof(hex), "%016llx", pw_hash(pass.c_str()));
    a.hash = hex; a.aktif = 1;
    g_akun.push_back(a);
    return akun_save_locked();
}
static bool akun_del(const std::string& nama) {
    AkunLock _lock;
    for (size_t i = 0; i < g_akun.size(); i++) {
        if (g_akun[i].nama == nama) {
            g_akun.erase(g_akun.begin() + i);
            return akun_save_locked();
        }
    }
    return false;
}
static bool akun_set_aktif(const std::string& nama, int aktif) {
    AkunLock _lock;
    for (auto& a : g_akun) {
        if (a.nama == nama) { a.aktif = aktif ? 1 : 0; return akun_save_locked(); }
    }
    return false;
}
static bool akun_reset_pass(const std::string& nama, const std::string& pass) {
    AkunLock _lock;
    if (pass.empty()) return false;
    for (auto& a : g_akun) {
        if (a.nama == nama) {
            char hex[32];
            snprintf(hex, sizeof(hex), "%016llx", pw_hash(pass.c_str()));
            a.hash = hex;
            return akun_save_locked();
        }
    }
    return false;
}

// ---- v33.30: permintaan daftar akun dari client (akun_pending.txt) ----
// Akun yang diminta dari client disimpan di sini (belum aktif) sampai
// operator menyetujui di Kelola Akun. Format per baris: nama<TAB>hash.
// hash = FNV-1a (pw_hash) heksadesimal, sama seperti akun.txt.
// Dikunci dengan g_akunCs yang sama (AkunLock) karena Setujui menyentuh
// kedua daftar sekaligus (pending -> akun aktif).
static std::string akun_pending_path() {
    return data_path_read("akun_pending.txt");
}
static void akun_pending_load() {
    AkunLock _lock;
    g_akunPending.clear();
    FILE* f = cfg_fopen_baca(akun_pending_path());
    if (!f) return;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        std::string rest = line;
        while (!rest.empty() && (rest.back() == '\n' || rest.back() == '\r')) rest.pop_back();
        if (rest.empty()) continue;
        size_t tab = rest.find('\t');
        if (tab == std::string::npos) continue;
        AkunPending a; a.nama = utang_upper(rest.substr(0, tab)); a.hash = rest.substr(tab + 1); // v33.48: nama huruf besar
        if (a.nama.empty() || a.hash.empty()) continue;
        g_akunPending.push_back(a);
    }
    fclose(f);
}
static void akun_pending_save_locked() { // pemanggil sudah pegang AkunLock
    std::string path = data_path_write("akun_pending.txt");
    FILE* f = cfg_fopen_tulis(path, "w"); // v54 B4
    if (!f) return;
    for (auto& a : g_akunPending) fprintf(f, "%s\t%s\n", a.nama.c_str(), a.hash.c_str());
    cfg_fclose_tulis(path, f);
}
// Return: 1 = tersimpan sebagai pending, 0 = tidak valid,
// -1 = nama sudah dipakai (akun aktif maupun sudah menunggu).
static int akun_pending_add(const std::string& nama, const std::string& pass) {
    AkunLock _lock;
    std::string nm = proto_sanitize(nama);
    trim_str(nm);
    nm = utang_upper(nm); // v33.48: nama akun selalu huruf besar
    if (nm.empty() || pass.empty()) return 0;
    if (nm.size() > 40) nm = nm.substr(0, 40);
    for (auto& a : g_akun) if (a.nama == nm) return -1; // sudah jadi akun aktif
    for (auto& a : g_akunPending) if (a.nama == nm) return -1; // sudah menunggu
    AkunPending a; a.nama = nm;
    char hex[32];
    snprintf(hex, sizeof(hex), "%016llx", pw_hash(pass.c_str()));
    a.hash = hex;
    g_akunPending.push_back(a);
    akun_pending_save_locked();
    return 1;
}
static bool akun_pending_del(const std::string& nama) {
    AkunLock _lock;
    for (size_t i = 0; i < g_akunPending.size(); i++) {
        if (g_akunPending[i].nama == nama) {
            g_akunPending.erase(g_akunPending.begin() + i);
            akun_pending_save_locked();
            return true;
        }
    }
    return false;
}
static bool akun_pending_exists(const std::string& nama) {
    AkunLock _lock;
    for (auto& a : g_akunPending) if (a.nama == nama) return true;
    return false;
}
// Setujui: pindahkan permintaan ke akun aktif (aktif=1), hapus dari pending.
// Kalau nama itu ternyata sudah jadi akun aktif (mis. operator sempat
// menambahkannya manual lewat Tambah), permintaan pending-nya cukup dihapus.
static bool akun_pending_approve(const std::string& nama) {
    AkunLock _lock;
    for (size_t i = 0; i < g_akunPending.size(); i++) {
        if (g_akunPending[i].nama == nama) {
            bool sudahAda = false;
            for (auto& a : g_akun) if (a.nama == nama) { sudahAda = true; break; }
            if (!sudahAda) {
                Akun a; a.nama = g_akunPending[i].nama; a.hash = g_akunPending[i].hash; a.aktif = 1;
                g_akun.push_back(a);
                akun_save_locked();
            }
            g_akunPending.erase(g_akunPending.begin() + i);
            akun_pending_save_locked();
            return true;
        }
    }
    return false;
}

// v33.22: password Pengaturan (didefinisikan di bawah, dekat dialog password).
static bool pw_has();
static bool pw_check(const char* s);

static DWORD WINAPI server_client_thread(LPVOID param) {
    SOCKET cs = *(SOCKET*)param;
    delete (SOCKET*)param;
    DWORD to = 10000; // diam >10 dtk -> putus (biar thread tidak bocor)
    setsockopt(cs, SOL_SOCKET, SO_RCVTIMEO, (const char*)&to, sizeof(to));
    setsockopt(cs, SOL_SOCKET, SO_SNDTIMEO, (const char*)&to, sizeof(to));
    LineReader rd; rd.s = cs;
    std::string line;
    // v33.1: IP TCP client (buat kolom PC di buku utang).
    std::string peerIp;
    {
        sockaddr_in addr = {0};
        int alen = sizeof(addr);
        if (getpeername(cs, (sockaddr*)&addr, &alen) == 0) {
            char ipb[64];
            if (inet_ntop(AF_INET, &addr.sin_addr, ipb, sizeof(ipb))) peerIp = ipb;
        }
    }
    while (!g_shuttingDown) {
        if (!rd.getline(line, 10000)) break;
        if (line.empty()) continue;
        if (line == "HELLO") {
            // v33.1: kirim nilai GLOBAL tutup_sesudah_main= (tampilan.txt
            // server) ke SEMUA client. Client lama (v30/v31) cuma cek prefix
            // "HELLO GameMenuServer", token tambahan ini diabaikan.
            int ca = g_closeAfterPlay;
            int mn = g_minimizeAfterPlay; // v33.13: kirim nilai GLOBAL minimize_sesudah_main= ke semua client
            char resp[224];
            char dl[2] = {0, 0};
            if (g_driveLetter) dl[0] = g_driveLetter;
            // v40: MAKSIMAL= ikut dikirim (dulu cuma config
            // per-PC: server maximize, client tidak).
            snprintf(resp, sizeof(resp), "HELLO GameMenuServer 30 CLOSEAFTER=%d MINIMIZE=%d QUEUE=%d ONEGAME=%d DRIVELOCK=%s PWHAS=%d CANCLOSE=%d MAKSIMAL=%d",
                     ca, mn, queue_count(), g_oneGame, dl, pw_has() ? 1 : 0, g_canClose, g_maksimal);
            if (!net_send_line(cs, resp)) break;
        } else if (line == "LIST") {
            if (!server_send_list(cs)) break;
        } else if (line.rfind("PLAYED ", 0) == 0) {
            // PLAYED <id>: id harus angka > 0, kalau bukan -> ERR
            std::string num = line.substr(7);
            trim_str(num);
            bool numOk = !num.empty();
            for (char c : num) if (c < '0' || c > '9') numOk = false;
            int np = 0;
            if (numOk && db_bump_plays(atoi(num.c_str()), &np)) {
                char resp[32];
                snprintf(resp, sizeof(resp), "OK %d", np);
                if (!net_send_line(cs, resp)) break;
            } else {
                if (!net_send_line(cs, "ERR")) break;
            }
        } else if (line.rfind("COVER ", 0) == 0) {
            std::string name = line.substr(6);
            trim_str(name);
            if (!server_send_cover(cs, name)) break;
        } else if (line.rfind("QUEUE_JOIN ", 0) == 0) {
            // QUEUE_JOIN <nama>\t<pc> -> tambah entri, balas QUEUE_OK <nomor> <posisi>
            std::string rest = line.substr(11);
            size_t tab = rest.find('\t');
            std::string nama = (tab == std::string::npos) ? rest : rest.substr(0, tab);
            std::string pc = (tab == std::string::npos) ? "" : rest.substr(tab + 1);
            std::string no; int pos = 0;
            if (queue_add(nama, pc, no, pos)) {
                char resp[64];
                snprintf(resp, sizeof(resp), "QUEUE_OK %s %d", no.c_str(), pos);
                if (!net_send_line(cs, resp)) break;
            } else {
                if (!net_send_line(cs, "ERR")) break;
            }
        } else if (line == "QUEUE_LIST") {
            if (!queue_send_list(cs)) break;
        } else if (line.rfind("QUEUE_LEAVE ", 0) == 0) {
            std::string no = line.substr(12);
            trim_str(no);
            if (!no.empty() && queue_leave(no)) {
                if (!net_send_line(cs, "OK")) break;
            } else {
                if (!net_send_line(cs, "ERR")) break;
            }
        } else if (line == "PENGUMUMAN") {
            // v32: teks berjalan khusus (teks-berjalan.txt) menang,
            // kosong = pengumuman seperti lama
            if (!net_send_line(cs, "PENGUMUMAN " + ticker_source_text())) break;
        } else if (line.rfind("UTANG_ADD ", 0) == 0) {
            // UTANG_ADD <nama>\t<barang>\t<harga>\t<jumlah>[\t<jam>]
            // PC = IP client (v33.1: tanpa reverse-lookup hostname), jam dari server
            // (4 field) atau jam asli kiriman client (5 field, dari antrean offline).
            // Balas OK/ERR.
            std::string rest = line.substr(10);
            std::vector<std::string> fld;
            size_t start = 0;
            while (true) {
                size_t tab = rest.find('\t', start);
                if (tab == std::string::npos) { fld.push_back(rest.substr(start)); break; }
                fld.push_back(rest.substr(start, tab - start));
                start = tab + 1;
            }
            bool ok = false;
            if (fld.size() == 4) {
                ok = utang_add(fld[0], fld[1], atoi(fld[2].c_str()), atoi(fld[3].c_str()), peerIp);
            } else if (fld.size() == 5) {
                // v33.47: kiriman antrean offline — jam harus format "DD/MM HH:MM",
                // kalau tidak, anggap 4 field (cap jam server). Dedup: entri BELUM
                // yang persis sama (nama+barang+harga+jumlah+PC+jam) tidak dimasukkan
                // dua kali (kirim ulang gara-gara balasan hilang) — balas OK.
                std::string jm = fld[4];
                bool jamOk = jm.size() == 11 && jm[2] == '/' && jm[5] == ' ' && jm[8] == ':';
                if (jamOk) {
                    std::string nm = proto_sanitize(fld[0]), br = proto_sanitize(fld[1]);
                    trim_str(nm); trim_str(br);
                    nm = utang_upper(nm); // v33.48: samakan dengan e.nama (huruf besar) sebelum cek dedup
                    int h = atoi(fld[2].c_str()); if (h < 0) h = 0;
                    int j = atoi(fld[3].c_str()); if (j < 1) j = 1; if (j > 999) j = 999;
                    if (nm.size() > 40) nm = nm.substr(0, 40);
                    if (br.size() > 40) br = br.substr(0, 40);
                    bool dupe = false;
                    { UtangLock _lk; for (auto& e : g_utang) {
                        if (e.status == "BELUM" && e.nama == nm && e.barang == br && e.harga == h && e.jumlah == j && e.pc == peerIp && e.jam == jm) { dupe = true; break; }
                    } }
                    ok = dupe ? true : utang_add(fld[0], fld[1], h, j, peerIp, jm);
                } else {
                    ok = utang_add(fld[0], fld[1], atoi(fld[2].c_str()), atoi(fld[3].c_str()), peerIp);
                }
            }
            if (!net_send_line(cs, ok ? "OK" : "ERR")) break;
        } else if (line.rfind("UTANG_LIST", 0) == 0) {
            // UTANG_LIST [nama] -> UENTRY ... + END (filter nama kalau ada)
            std::string nm;
            if (line.size() > 11) nm = line.substr(11);
            trim_str(nm);
            if (!utang_send_list(cs, nm)) break;
        } else if (line == "BARANG_LIST") {
            if (!barang_send_list(cs)) break;
        } else if (line == "KATEGORI_LIST") {
            // v33 (Plus): pilihan kategori baku server -> client.
            // Dibaca segar dari kategori.txt tiap request, jadi
            // sesudah Simpan Pengaturan langsung terkirim.
            std::string out;
            for (auto& c : kategori_pilihan_load(true)) out += "KITEM " + c + "\n";
            out += "END\n";
            if (!net_send_all(cs, out.c_str(), (int)out.size())) break;
        } else if (line == "KECUALI1_LIST") {
            if (!except1_send_list(cs)) break;
        } else if (line == "GAMEEXE_LIST") {
            if (!gameexe_send_list(cs)) break;
        } else if (line == "HARGA") {
            if (!server_send_sidebar_file(cs, "harga.txt", "HARGA")) break;
        } else if (line == "PENGUMUMAN_TXT") {
            if (!server_send_sidebar_file(cs, "pengumuman.txt", "PENGUMUMAN_TXT")) break;
        } else if (line == "QRIS") {
            if (!server_send_qris(cs)) break;
        } else if (line.rfind("UTANG_LOGIN ", 0) == 0) {
            // UTANG_LOGIN <nama>\t<password> -> OK / PENDING / ERR
            // v33.30: akun yang masih menunggu persetujuan operator balas
            // PENDING (bukan ERR) supaya client bisa tampilkan pesan yang
            // jelas ("masih menunggu persetujuan operator").
            std::string rest = line.substr(12);
            size_t tab = rest.find('\t');
            std::string resp = "ERR";
            if (tab != std::string::npos) {
                std::string nm = utang_upper(rest.substr(0, tab)); // v33.48: akun tersimpan huruf besar
                if (akun_check(nm, rest.substr(tab + 1))) resp = "OK";
                else if (akun_pending_exists(nm)) resp = "PENDING";
            }
            if (!net_send_line(cs, resp)) break;
        } else if (line.rfind("UTANG_REGISTER ", 0) == 0) {
            // v33.30: UTANG_REGISTER <nama>\t<password> -> OK / ERR_DUP / ERR
            // Permintaan daftar akun dari client; disimpan sebagai PENDING
            // (belum bisa login) sampai operator menyetujui di Kelola Akun.
            std::string rest = line.substr(15);
            size_t tab = rest.find('\t');
            std::string resp = "ERR";
            if (tab != std::string::npos) {
                int r = akun_pending_add(rest.substr(0, tab), rest.substr(tab + 1));
                resp = (r == 1) ? "OK" : (r == -1) ? "ERR_DUP" : "ERR";
            }
            if (!net_send_line(cs, resp)) break;
        } else if (line.rfind("PW_CHECK ", 0) == 0) {
            // v33.22: PW_CHECK <password> -> OK / ERR (verifikasi password
            // Pengaturan; password hanya ada di server).
            std::string pw = line.substr(9);
            trim_str(pw);
            bool ok = pw_has() && pw_check(pw.c_str());
            if (!net_send_line(cs, ok ? "OK" : "ERR")) break;
        } else {
            if (!net_send_line(cs, "ERR")) break;
        }
    }
    closesocket(cs);
    return 0;
}
// Loop accept (jalan di thread sendiri). Berhenti kalau listen socket
// ditutup (server dimatikan) atau accept error.
static DWORD WINAPI server_accept_thread(LPVOID) {
    while (!g_shuttingDown) {
        SOCKET cs = accept(g_listenSock, NULL, NULL);
        if (cs == INVALID_SOCKET) break; // listen ditutup / error
        SOCKET* p = new SOCKET(cs);
        HANDLE th = CreateThread(NULL, 0, server_client_thread, p, 0, NULL);
        if (!th) { closesocket(cs); delete p; continue; }
        CloseHandle(th); // tidak dilacak: thread selesai sendiri saat client putus
    }
    return 0;
}
// Buka socket listen (sinkron, biar status di WM_CREATE langsung tahu
// berhasil atau tidak), lalu jalankan thread accept. Return false kalau
// port tidak bisa dipakai — server tetap jalan sebagai menu lokal biasa.
static bool server_start_listener() {
    SOCKET ls = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (ls == INVALID_SOCKET) {
        log_launch("NET", "listener: socket gagal", (INT_PTR)WSAGetLastError());
        return false;
    }
    BOOL reuse = TRUE;
    setsockopt(ls, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuse, sizeof(reuse));
    sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons((u_short)g_serverPort);
    if (bind(ls, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        char buf[128];
        snprintf(buf, sizeof(buf), "listener: bind port %d gagal (%d)", g_serverPort, WSAGetLastError());
        log_launch("NET", buf, -1);
        closesocket(ls);
        return false;
    }
    if (listen(ls, 16) == SOCKET_ERROR) {
        log_launch("NET", "listener: listen gagal", (INT_PTR)WSAGetLastError());
        closesocket(ls);
        return false;
    }
    g_listenSock = ls;
    g_listenerThread = CreateThread(NULL, 0, server_accept_thread, NULL, 0, NULL);
    if (!g_listenerThread) {
        log_launch("NET", "listener: CreateThread gagal", -1);
        closesocket(ls);
        g_listenSock = INVALID_SOCKET;
        return false;
    }
    g_serverListening = true;
    char buf[128];
    snprintf(buf, sizeof(buf), "listener: aktif di port %d", g_serverPort);
    log_launch("NET", buf, 0);
    return true;
}
static void server_stop_listener() {
    g_shuttingDown = 1;
    if (g_listenSock != INVALID_SOCKET) {
        closesocket(g_listenSock); // accept() langsung gagal -> thread accept keluar
        g_listenSock = INVALID_SOCKET;
    }
    if (g_listenerThread) {
        WaitForSingleObject(g_listenerThread, 2000);
        CloseHandle(g_listenerThread);
        g_listenerThread = NULL;
    }
    g_serverListening = false;
}

// ---------------- proteksi browser ----------------
static void prot_log_block(const char* title, const char* kw, const char* action) {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s\\proteksi.log", g_exeDir);
    FILE* f = fopen(path, "a");
    if (!f) return;
    SYSTEMTIME st; GetLocalTime(&st);
    fprintf(f, "%04d-%02d-%02d %02d:%02d:%02d | %s | kata: %s | %s\n",
            st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
            title, kw, action);
    fclose(f);
}
static void prot_ensure_defaults() {
    char path[MAX_PATH];
    FILE* f;
    snprintf(path, sizeof(path), "%s", data_path_read("kata-blokir.txt").c_str());
    f = cfg_fopen_baca(path);
    if (!f) {
        snprintf(path, sizeof(path), "%s", data_path_write("kata-blokir.txt").c_str());
        f = fopen(path, "w");
        if (f) {
            fprintf(f, "# Proteksi - kata yang diblokir\n");
            fprintf(f, "# Satu kata per baris. Baris # tidak dibaca.\n");
            fprintf(f, "# Edit file ini sambil aplikasi jalan, langsung berlaku.\n");
            fprintf(f, "porno\nporn\nbokep\nxxx\nhentai\nngentot\n");
            fclose(f);
        }
    } else fclose(f);
    snprintf(path, sizeof(path), "%s", data_path_read("proteksi.txt").c_str());
    f = cfg_fopen_baca(path);
    if (!f) {
        snprintf(path, sizeof(path), "%s", data_path_write("proteksi.txt").c_str());
        f = fopen(path, "w");
        if (f) {
            fprintf(f, "# Proteksi - pengaturan\n");
            fprintf(f, "# aktif= : 1 = proteksi jalan, 0 = mati.\n");
            fprintf(f, "aktif=1\n");
            fprintf(f, "# redirect= : alamat web tujuan sesudah tab diblokir ditutup.\n");
            fprintf(f, "#   Kosong = cuma ditutup, tidak diarahkan ke mana-mana.\n");
            fprintf(f, "#   Contoh: redirect=https://www.google.com\n");
            fprintf(f, "redirect=\n");
            fprintf(f, "# kill= : 0 = tutup tab saja (Ctrl+W), 1 = matikan proses browsernya.\n");
            fprintf(f, "kill=0\n");
            fclose(f);
        }
    } else fclose(f);
}
static void prot_load_config() {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", data_path_read("proteksi.txt").c_str());
    FILE* f = cfg_fopen_baca(path);
    g_protRedirect[0] = 0;
    g_protKill = 0;
    if (!f) return;
    char line[768];
    while (fgets(line, sizeof(line), f)) {
        trim(line);
        if (!line[0] || line[0] == '#') continue;
        if (strncmp(line, "aktif=", 6) == 0) {
            g_protActive = atoi(line + 6) ? 1 : 0;
        } else if (strncmp(line, "redirect=", 9) == 0) {
            strncpy(g_protRedirect, line + 9, sizeof(g_protRedirect) - 1);
            g_protRedirect[sizeof(g_protRedirect) - 1] = 0;
            trim(g_protRedirect);
        } else if (strncmp(line, "kill=", 5) == 0) {
            g_protKill = atoi(line + 5) ? 1 : 0;
        }
    }
    fclose(f);
}
static void prot_save_active() {
    // tulis ulang proteksi.txt dengan nilai aktif terbaru (baris lain dipertahankan)
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", data_path_read("proteksi.txt").c_str());
    FILE* f = cfg_fopen_baca(path);
    char lines[64][768];
    int n = 0;
    int hasAktif = 0;
    if (f) {
        while (fgets(lines[n], sizeof(lines[n]), f) && n < 64) {
            trim(lines[n]);
            if (strncmp(lines[n], "aktif=", 6) == 0) {
                snprintf(lines[n], sizeof(lines[n]), "aktif=%d", g_protActive);
                hasAktif = 1;
            }
            n++;
        }
        fclose(f);
    }
    snprintf(path, sizeof(path), "%s", data_path_write("proteksi.txt").c_str());
    f = fopen(path, "w");
    if (!f) return;
    if (!hasAktif) fprintf(f, "aktif=%d\n", g_protActive);
    for (int i = 0; i < n; i++) fprintf(f, "%s\n", lines[i]);
    fclose(f);
}
static void prot_load_keywords() {
    // v23 audit: kata-blokir-tambahan.txt ikut dimuat (dulu mati total).
    // v30: dua file lama tetap dibaca digabung dedup di sini; tab
    // Proteksi menampilkannya satu kotak, Simpan menulis satu file
    // kata-blokir.txt lalu menghapus file tambahan lama.
    g_protKwCount = 0;
    const char* files[2] = {"kata-blokir.txt", "kata-blokir-tambahan.txt"};
    for (int fi = 0; fi < 2; fi++) {
        char path[MAX_PATH];
        snprintf(path, sizeof(path), "%s", data_path_read(files[fi]).c_str());
        FILE* f = cfg_fopen_baca(path);
        if (!f) continue;
        char line[256];
        while (fgets(line, sizeof(line), f) && g_protKwCount < PROT_MAX_KW) {
            trim(line);
            if (!line[0] || line[0] == '#') continue;
            for (char* p = line; *p; p++) *p = (char)tolower((unsigned char)*p);
            bool ada = false;
            for (int i = 0; i < g_protKwCount; i++)
                if (strcmp(g_protKw[i], line) == 0) ada = true;
            if (ada) continue;
            strncpy(g_protKw[g_protKwCount], line, PROT_MAX_KW_LEN - 1);
            g_protKw[g_protKwCount][PROT_MAX_KW_LEN - 1] = 0;
            g_protKwCount++;
        }
        fclose(f);
    }
}
static void prot_send_ctrl_w() {
    INPUT in[4];
    memset(in, 0, sizeof(in));
    in[0].type = INPUT_KEYBOARD; in[0].ki.wVk = VK_CONTROL;
    in[1].type = INPUT_KEYBOARD; in[1].ki.wVk = 'W';
    in[2].type = INPUT_KEYBOARD; in[2].ki.wVk = 'W'; in[2].ki.dwFlags = KEYEVENTF_KEYUP;
    in[3].type = INPUT_KEYBOARD; in[3].ki.wVk = VK_CONTROL; in[3].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(4, in, sizeof(INPUT));
}
// v8: redirect proteksi dulu Sleep(400-500) di UI thread (timer 1 dtk)
// sebelum ShellExecute. Sekarang jeda + buka URL di thread latar.
struct ProtRedirect { int delayMs; char url[768]; };
static DWORD WINAPI prot_redirect_thread(LPVOID param) {
    ProtRedirect* r = (ProtRedirect*)param;
    Sleep((DWORD)r->delayMs);
    ShellExecuteA(NULL, "open", r->url, NULL, NULL, SW_SHOWNORMAL);
    delete r;
    return 0;
}
static void prot_redirect_async(int delayMs, const char* url) {
    ProtRedirect* r = new ProtRedirect();
    r->delayMs = delayMs;
    strncpy(r->url, url, sizeof(r->url) - 1);
    r->url[sizeof(r->url) - 1] = 0;
    HANDLE h = CreateThread(NULL, 0, prot_redirect_thread, r, 0, NULL);
    if (h) CloseHandle(h);
    else { ShellExecuteA(NULL, "open", url, NULL, NULL, SW_SHOWNORMAL); delete r; }
}
static void prot_scan_once() {
    if (!g_protActive) return;
    if (GetTickCount() - g_protLastAction < PROT_COOLDOWN_MS) return;
    // v53 CPU: cek jendela depan dulu, baru baca config/kata blokir
    // (dulu dibaca tiap 1 dtk walau browser tidak di depan).
    HWND fg = GetForegroundWindow();
    if (!fg || fg == g_hwnd) return;
    char cls[64] = "";
    GetClassNameA(fg, cls, sizeof(cls));
    int isBrowser = (strcmp(cls, "Chrome_WidgetWin_1") == 0) ||
                    (strcmp(cls, "MozillaWindowClass") == 0);
    if (!isBrowser) return;
    prot_load_config();
    prot_load_keywords();
    if (!g_protActive) return;
    char title[512] = "";
    GetWindowTextA(fg, title, sizeof(title));
    if (!title[0]) return;
    char low[512];
    strncpy(low, title, sizeof(low) - 1);
    low[sizeof(low) - 1] = 0;
    for (char* p = low; *p; p++) *p = (char)tolower((unsigned char)*p);
    const char* hit = NULL;
    for (int i = 0; i < g_protKwCount; i++) {
        if (g_protKw[i][0] && strstr(low, g_protKw[i])) { hit = g_protKw[i]; break; }
    }
    if (!hit) return;
    g_protBlocked++;
    g_protLastAction = GetTickCount();
    strncpy(g_protLastTitle, title, sizeof(g_protLastTitle) - 1);
    g_protLastTitle[sizeof(g_protLastTitle) - 1] = 0;
    if (g_protKill) {
        DWORD pid = 0;
        GetWindowThreadProcessId(fg, &pid);
        if (pid) {
            HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, pid);
            if (h) { TerminateProcess(h, 1); CloseHandle(h); }
        }
        if (g_protRedirect[0]) {
            // browser dimatiin dulu, terus alamat redirect dibuka lagi
            prot_redirect_async(500, g_protRedirect);
            prot_log_block(title, hit, "kill proses browser + redirect");
        } else {
            prot_log_block(title, hit, "kill proses browser");
        }
    } else {
        prot_send_ctrl_w();
        if (g_protRedirect[0]) {
            prot_redirect_async(400, g_protRedirect);
            prot_log_block(title, hit, "tutup tab + redirect");
        } else {
            prot_log_block(title, hit, "tutup tab");
        }
    }
    char buf[640];
    snprintf(buf, sizeof(buf), "Diblokir (%d): %s", g_protBlocked, title);
    g_msg = buf;
    RECT rc; GetClientRect(g_hwnd, &rc);
    RECT sr = {0, rc.bottom - STATUS_H, rc.right, rc.bottom};
    InvalidateRect(g_hwnd, &sr, FALSE);
}

// ---------------- drag & drop ----------------
static bool edit_dialog(HWND parent, Game& gm); // dialog Edit Game (didefinisikan di bawah)
static bool settings_dialog(HWND parent); // dialog Pengaturan modal (didefinisikan di bawah)
static void fill_categories();
static void refilter();
static int db_load();
static void on_drop(HDROP hDrop) {
#if GM_IS_CLIENT
    // v30 client: katalog cuma diurus di server — drag&drop tambah game
    // dimatikan di client (biar tidak masuk database lokal fallback).
    DragFinish(hDrop);
    g_msg = "Tambah game hanya bisa di server.";
    invalidate_full(g_hwnd);
    return;
#else
    UINT n = DragQueryFileA(hDrop, 0xFFFFFFFF, NULL, 0);
    int added = 0, skipped = 0;
    std::string lastAdded, firstAddedPath;
    char path[MAX_PATH];
    for (UINT i = 0; i < n; i++) {
        if (DragQueryFileA(hDrop, i, path, sizeof(path)) == 0) continue;
        std::string ext = ext_lower(path);
        if (ext != ".exe" && ext != ".bat") { skipped++; continue; }
        std::string name = base_name_noext(path);
        std::string cover;
        if (ext == ".exe") {
            std::string rel = "covers\\" + sanitize_filename(name) + ".png";
            std::string abs = cover_abs(rel);
            CreateDirectoryA(covers_dir().c_str(), NULL); // v20
            DWORD attr = GetFileAttributesA(abs.c_str());
            if (attr == INVALID_FILE_ATTRIBUTES) {
                if (extract_exe_icon(path, rel)) cover = rel;
            } else {
                cover = rel; // icon sudah ada dari drop sebelumnya
            }
        }
        int before = (int)g_games.size();
        db_add(name.c_str(), "Offline Game", path, cover.c_str());
        db_load();
        if ((int)g_games.size() > before) {
            added++;
            lastAdded = name;
            if (firstAddedPath.empty()) firstAddedPath = path;
        }
        else skipped++;
    }
    DragFinish(hDrop);
    fill_categories();
    refilter();
    char buf[256];
    if (added > 0) snprintf(buf, sizeof(buf), "Ditambah: %s (%d game baru).", lastAdded.c_str(), added);
    else snprintf(buf, sizeof(buf), "Tidak ada game baru (sudah ada / bukan .exe/.bat).");
    g_msg = buf;
    invalidate_full(g_hwnd);
    // kalau cuma 1 game baru: langsung buka dialog Edit Game biar poster
    // / nama / kategori bisa diatur saat itu juga
    if (added == 1 && !firstAddedPath.empty()) {
        for (auto& g : g_games) {
            if (g.target == firstAddedPath) {
                Game edited = g;
                if (edit_dialog(g_hwnd, edited)) {
                    if (db_update_full(edited)) {
                        db_load(); fill_categories(); refilter();
                        g_msg = "Game disimpan.";
                        invalidate_full(g_hwnd);
                    }
                }
                break;
            }
        }
    }
#endif // GM_IS_CLIENT (on_drop dimatikan di client)
}

// ---------------- input dialog ----------------
struct InputDlg {
    HWND hwnd = nullptr, hEdit = nullptr;
    std::string result;
    bool ok = false, done = false;
};
static InputDlg* g_dlg = nullptr;
static LRESULT CALLBACK InputDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == IDOK) {
            char buf[256];
            GetWindowTextA(g_dlg->hEdit, buf, sizeof(buf));
            g_dlg->result = buf;
            g_dlg->ok = true;
            g_dlg->done = true;
        } else if (id == IDCANCEL) {
            g_dlg->ok = false;
            g_dlg->done = true;
        }
        break;
    }
    case WM_CLOSE:
        g_dlg->ok = false;
        g_dlg->done = true;
        break;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}
static bool input_dialog(HWND parent, const char* title, const char* prompt,
                         const std::string& def, std::string& out) {
    static bool registered = false;
    if (!registered) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = InputDlgProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = "GameMenuInputDlg";
        RegisterClassA(&wc);
        registered = true;
    }
    RECT pr; GetWindowRect(parent, &pr);
    int w = 360, h = 150;
    int x = pr.left + ((pr.right - pr.left) - w) / 2;
    int y = pr.top + ((pr.bottom - pr.top) - h) / 2;
    InputDlg dlg;
    g_dlg = &dlg;
    HWND hwnd = CreateWindowA("GameMenuInputDlg", title,
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        x, y, w, h, parent, NULL, GetModuleHandleA(NULL), NULL);
    if (!hwnd) { g_dlg = nullptr; return false; }
    dlg.hwnd = hwnd;
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HWND hP = CreateWindowA("STATIC", prompt, WS_VISIBLE | WS_CHILD, 12, 12, w - 24, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hP, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hEdit = CreateWindowA("EDIT", def.c_str(),
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        12, 36, w - 24, 24, hwnd, NULL, NULL, NULL);
    SendMessageA(dlg.hEdit, WM_SETFONT, (WPARAM)f, TRUE);
    SendMessageA(dlg.hEdit, EM_SETSEL, 0, -1);
    HWND hOk = CreateWindowA("BUTTON", "OK", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        w - 200, h - 48, 88, 26, hwnd, (HMENU)IDOK, NULL, NULL);
    SendMessageA(hOk, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hCancel = CreateWindowA("BUTTON", "Batal", WS_VISIBLE | WS_CHILD,
        w - 100, h - 48, 88, 26, hwnd, (HMENU)IDCANCEL, NULL, NULL);
    SendMessageA(hCancel, WM_SETFONT, (WPARAM)f, TRUE);
    EnableWindow(parent, FALSE);
    ShowWindow(hwnd, SW_SHOW);
    SetFocus(dlg.hEdit);
    MSG m;
    while (!dlg.done && GetMessageA(&m, NULL, 0, 0)) {
        if (m.message == WM_KEYDOWN && (m.wParam == VK_ESCAPE)) { dlg.ok = false; dlg.done = true; continue; }
        if (m.message == WM_KEYDOWN && (m.wParam == VK_RETURN)) {
            char buf[256];
            GetWindowTextA(dlg.hEdit, buf, sizeof(buf));
            dlg.result = buf; dlg.ok = true; dlg.done = true; continue;
        }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    DestroyWindow(hwnd);
    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    g_dlg = nullptr;
    if (!dlg.ok) return false;
    out = dlg.result;
    return true;
}

// ---------------- dialog Edit Game (ala DAT) ----------------
static void draw_cover(Graphics& g, Bitmap* b, int x, int y, int w, int h);
// Hitung ukuran jendela dari ukuran area KLIEN yang diinginkan.
// (Title bar + border bikin area klien ~38px lebih kecil dari ukuran
// jendela — kalau tidak dihitung, tombol bawah dialog jadi tertutup.)
static void dlg_rect(int cw, int ch, int* w, int* h) {
    RECT r = {0, 0, cw, ch};
    AdjustWindowRect(&r, WS_POPUP | WS_CAPTION | WS_SYSMENU, FALSE);
    *w = r.right - r.left;
    *h = r.bottom - r.top;
}
struct EditDlg {
    Game game;
    bool saved = false, done = false;
    HWND hwnd = nullptr;
    HWND hId = nullptr, hCat = nullptr, hName = nullptr, hPath = nullptr, hParams = nullptr;
    HWND hSize = nullptr, hVer = nullptr, hDate = nullptr, hFav = nullptr;
    Bitmap* poster = nullptr;
};
static EditDlg* g_edlg = nullptr;
static std::string fmt_size(unsigned long long n) {
    char b[64];
    if (n >= 1024ULL * 1024 * 1024) snprintf(b, sizeof(b), "%.2f GB", n / 1073741824.0);
    else if (n >= 1024ULL * 1024) snprintf(b, sizeof(b), "%.1f MB", n / 1048576.0);
    else if (n >= 1024) snprintf(b, sizeof(b), "%.1f KB", n / 1024.0);
    else snprintf(b, sizeof(b), "%llu B", n);
    return b;
}
static void edit_refresh_info(EditDlg* d) {
    std::string size = "-", ver = "-", date = "-";
    char pathBuf[MAX_PATH];
    GetWindowTextA(d->hPath, pathBuf, sizeof(pathBuf));
    trim(pathBuf);
    std::string p = pathBuf;
    if (!p.empty() && type_of(p.c_str()) == G_EXE) {
        WIN32_FILE_ATTRIBUTE_DATA fa;
        if (GetFileAttributesExA(p.c_str(), GetFileExInfoStandard, &fa)) {
            unsigned long long sz = ((unsigned long long)fa.nFileSizeHigh << 32) | fa.nFileSizeLow;
            size = fmt_size(sz);
            FILETIME ft = fa.ftLastWriteTime;
            SYSTEMTIME st;
            if (FileTimeToLocalFileTime(&ft, &ft) && FileTimeToSystemTime(&ft, &st)) {
                char b[64];
                snprintf(b, sizeof(b), "%04d.%02d.%02d %02d:%02d:%02d",
                         st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
                date = b;
            }
        }
        DWORD dummy = 0;
        DWORD vs = GetFileVersionInfoSizeA(p.c_str(), &dummy);
        if (vs > 0) {
            std::vector<BYTE> buf(vs);
            if (GetFileVersionInfoA(p.c_str(), 0, vs, buf.data())) {
                VS_FIXEDFILEINFO* ffi = nullptr;
                UINT len = 0;
                if (VerQueryValueA(buf.data(), "\\", (LPVOID*)&ffi, &len) && ffi) {
                    char b[64];
                    snprintf(b, sizeof(b), "%d.%d.%d.%d",
                             HIWORD(ffi->dwFileVersionMS), LOWORD(ffi->dwFileVersionMS),
                             HIWORD(ffi->dwFileVersionLS), LOWORD(ffi->dwFileVersionLS));
                    ver = b;
                }
            }
        }
    }
    SetWindowTextA(d->hSize, size.c_str());
    SetWindowTextA(d->hVer, ver.c_str());
    SetWindowTextA(d->hDate, date.c_str());
}
static void edit_load_poster(EditDlg* d) {
    delete d->poster; d->poster = nullptr;
    if (d->game.cover.empty()) return;
    std::string p = cover_abs(d->game.cover);  // v20: ikut folder covers pilihan (sama kayak grid)
    Bitmap* b = Bitmap::FromFile(W(p).c_str());
    if (b && b->GetLastStatus() == Ok) d->poster = b;
    else delete b;
}
static bool edit_pick_file(HWND owner, const char* filter, const char* title, std::string& out) {
    char buf[MAX_PATH] = "";
    OPENFILENAMEA ofn = {0};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFilter = filter;
    ofn.lpstrFile = buf;
    ofn.nMaxFile = sizeof(buf);
    ofn.lpstrTitle = title;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameA(&ofn)) return false;
    out = buf;
    return true;
}
static LRESULT CALLBACK EditDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    EditDlg* d = g_edlg;
    switch (msg) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        Graphics g(hdc);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        // area poster (12,12,150,178)
        Pen penBd(Color(255, 60, 68, 86), 1);
        g.DrawRectangle(&penBd, 12, 12, 150, 178);
        if (d && d->poster) {
            draw_cover(g, d->poster, 13, 13, 148, 176);
        } else {
            SolidBrush bg(Color(255, 44, 52, 66));
            g.FillRectangle(&bg, 13, 13, 148, 176);
            Font bf(L"Arial", 48, FontStyleBold, UnitPixel);
            SolidBrush tx(Color(255, 160, 170, 190));
            StringFormat sf; sf.SetAlignment(StringAlignmentCenter); sf.SetLineAlignment(StringAlignmentCenter);
            std::string letter = (d && !d->game.name.empty()) ? d->game.name.substr(0, 1) : "?";
            g.DrawString(W(letter).c_str(), -1, &bf, RectF(13, 13, 148, 176), &sf, &tx);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (!d) break;
        if (id == ED_BROWSE) {
            std::string f;
            if (edit_pick_file(hwnd, "Program (*.exe;*.bat)\0*.exe;*.bat\0Semua file (*.*)\0*.*\0",
                               "Pilih file game", f)) {
                SetWindowTextA(d->hPath, f.c_str());
                edit_refresh_info(d);
            }
        } else if (id == ED_POSTER) {
            std::string f;
            if (edit_pick_file(hwnd, "Gambar (*.png;*.jpg;*.jpeg;*.bmp;*.gif)\0*.png;*.jpg;*.jpeg;*.bmp;*.gif\0Semua file (*.*)\0*.*\0",
                               "Pilih poster", f)) {
                std::string ext = ext_lower(f);
                if (ext.empty()) ext = ".png";
                std::string base = sanitize_filename(d->game.name.empty() ? base_name_noext(f) : d->game.name);
                std::string rel = "covers\\" + base + ext;
                std::string abs = cover_abs(rel);
                CreateDirectoryA(covers_dir().c_str(), NULL); // v20
                // 24 Nov 12:17: GDI+ Bitmap::FromFile ngunci file cover yang lagi
                // ditampilin (preview dialog ini + tile di grid). Lepasin dulu
                // sebelum CopyFileA, kalau enggak copy gagal "being used by
                // another process" (yang ngunci itu GameMenu sendiri).
                delete d->poster; d->poster = nullptr;
                for (auto& g : g_games) {
                    if (g.id == d->game.id && g.bmp) { delete g.bmp; g.bmp = nullptr; delete g.bmpScaled; g.bmpScaled = nullptr; g.scaledSrc = nullptr; g.scaledW = g.scaledH = 0; }
                }
                if (CopyFileA(f.c_str(), abs.c_str(), FALSE)) {
                    d->game.cover = rel;
                    edit_load_poster(d);
                    // tile grid ikut ganti ke gambar baru
                    for (auto& g : g_games) {
                        if (g.id == d->game.id) {
                            g.cover = rel;
                            std::string p = cover_abs(rel); // v20
                            Bitmap* b = Bitmap::FromFile(W(p).c_str());
                            if (b && b->GetLastStatus() == Ok) g.bmp = b;
                            else delete b;
                        }
                    }
                    InvalidateRect(hwnd, NULL, FALSE);
                    invalidate_full(g_hwnd);
                } else {
                    DWORD err = GetLastError();
                    char em[256] = "";
                    FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                        NULL, err, 0, em, sizeof(em), NULL);
                    std::string m = "Gagal menyalin gambar poster.\n\nTujuan: " + abs + "\nAlasan: " + em;
                    MessageBoxA(hwnd, m.c_str(), "Change Poster", MB_OK | MB_ICONWARNING);
                    // copy gagal: balikin preview + tile ke gambar lama
                    edit_load_poster(d);
                    for (auto& g : g_games) {
                        if (g.id == d->game.id && !g.cover.empty()) {
                            std::string p = cover_abs(g.cover); // v20
                            Bitmap* b = Bitmap::FromFile(W(p).c_str());
                            if (b && b->GetLastStatus() == Ok) g.bmp = b;
                            else delete b;
                        }
                    }
                    InvalidateRect(hwnd, NULL, FALSE);
                    invalidate_full(g_hwnd);
                }
            }
        } else if (id == ED_ICON) {
            std::string f;
            if (edit_pick_file(hwnd, "Program (*.exe)\0*.exe\0", "Pilih exe buat ambil icon", f)) {
                std::string base = sanitize_filename(d->game.name.empty() ? base_name_noext(f) : d->game.name);
                std::string rel = "covers\\" + base + "-icon.png";
                CreateDirectoryA(covers_dir().c_str(), NULL); // v20
                if (extract_exe_icon(f, rel)) {
                    d->game.cover = rel;
                    edit_load_poster(d);
                    InvalidateRect(hwnd, NULL, FALSE);
                } else {
                    MessageBoxA(hwnd, "Icon tidak ditemukan di file itu.", "Change Icon", MB_OK | MB_ICONWARNING);
                }
            }
        } else if (id == ED_SAVE || id == IDOK) {
            char buf[1024];
            GetWindowTextA(d->hName, buf, sizeof(buf));
            d->game.name = buf; trim_str(d->game.name);
            if (d->game.name.empty()) {
                MessageBoxA(hwnd, "Game Name tidak boleh kosong.", "Edit Game", MB_OK | MB_ICONWARNING);
                SetFocus(d->hName);
                break;
            }
            GetWindowTextA(d->hCat, buf, sizeof(buf));
            d->game.cat = buf; trim_str(d->game.cat);
            if (d->game.cat.empty()) d->game.cat = "Offline Game";
            GetWindowTextA(d->hPath, buf, sizeof(buf));
            d->game.target = buf; trim_str(d->game.target);
            GetWindowTextA(d->hParams, buf, sizeof(buf));
            d->game.params = buf; trim_str(d->game.params);
            d->game.favorite = (SendMessageA(d->hFav, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
            d->saved = true;
            d->done = true;
        } else if (id == IDCANCEL) {
            d->done = true;
        }
        break;
    }
    case WM_CLOSE:
        if (d) d->done = true;
        return 0;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}
static bool edit_dialog(HWND parent, Game& gm) {
    static bool registered = false;
    if (!registered) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = EditDlgProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = "GameMenuEditDlg";
        RegisterClassA(&wc);
        registered = true;
    }
    RECT pr; GetWindowRect(parent, &pr);
    int w, h;
    dlg_rect(620, 462, &w, &h);
    int x = pr.left + ((pr.right - pr.left) - w) / 2;
    int y = pr.top + ((pr.bottom - pr.top) - h) / 2;
    EditDlg dlg;
    dlg.game = gm;
    g_edlg = &dlg;
    HWND hwnd = CreateWindowA("GameMenuEditDlg", "Edit Game",
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        x, y, w, h, parent, NULL, GetModuleHandleA(NULL), NULL);
    if (!hwnd) { g_edlg = nullptr; return false; }
    dlg.hwnd = hwnd;
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    auto label = [&](const char* t, int yy) {
        HWND h = CreateWindowA("STATIC", t, WS_VISIBLE | WS_CHILD, 180, yy, 105, 18, hwnd, NULL, NULL, NULL);
        SendMessageA(h, WM_SETFONT, (WPARAM)f, TRUE);
    };
    // kolom kanan
    label("Game ID", 12);
    dlg.hId = CreateWindowA("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_READONLY,
        290, 10, 100, 24, hwnd, (HMENU)ED_ID, NULL, NULL);
    SendMessageA(dlg.hId, WM_SETFONT, (WPARAM)f, TRUE);
    char idbuf[32];
    snprintf(idbuf, sizeof(idbuf), "%d", gm.id);
    SetWindowTextA(dlg.hId, idbuf);
    label("Category", 44);
    dlg.hCat = CreateWindowA("COMBOBOX", "", WS_VISIBLE | WS_CHILD | CBS_DROPDOWN | WS_VSCROLL,
        290, 42, 300, 160, hwnd, (HMENU)ED_CAT, NULL, NULL);
    SendMessageA(dlg.hCat, WM_SETFONT, (WPARAM)f, TRUE);
    {
        std::vector<std::string> seen = {"Online Game", "Offline Game"};
        for (auto& c : seen) SendMessageA(dlg.hCat, CB_ADDSTRING, 0, (LPARAM)c.c_str());
        // v18: pilihan kategori baku (kategori.txt) ikut jadi pilihan,
        // tetap bisa ketik manual nama lain
#if GM_IS_SERVER
        for (auto& c : kategori_pilihan_load(true)) {
#else
        for (auto& c : kategori_pilihan_load(false)) {
#endif
            bool dup = false;
            for (auto& e : seen) if (kategori_sama(e, c)) { dup = true; break; }
            if (!dup) {
                seen.push_back(c);
                SendMessageA(dlg.hCat, CB_ADDSTRING, 0, (LPARAM)c.c_str());
            }
        }
        for (auto& g : g_games) {
            if (std::find(seen.begin(), seen.end(), g.cat) == seen.end()) {
                seen.push_back(g.cat);
                SendMessageA(dlg.hCat, CB_ADDSTRING, 0, (LPARAM)g.cat.c_str());
            }
        }
        SendMessageA(dlg.hCat, CB_SETCURSEL, -1, 0);
        SetWindowTextA(dlg.hCat, gm.cat.c_str());
    }
    label("Game Name", 76);
    dlg.hName = CreateWindowA("EDIT", gm.name.c_str(), WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        290, 74, 300, 24, hwnd, (HMENU)ED_NAME, NULL, NULL);
    SendMessageA(dlg.hName, WM_SETFONT, (WPARAM)f, TRUE);
    label("Game Path", 108);
    dlg.hPath = CreateWindowA("EDIT", gm.target.c_str(), WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        290, 106, 210, 24, hwnd, (HMENU)ED_PATH, NULL, NULL);
    SendMessageA(dlg.hPath, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hBr = CreateWindowA("BUTTON", "Browse...",
        WS_VISIBLE | WS_CHILD, 506, 106, 84, 24, hwnd, (HMENU)ED_BROWSE, NULL, NULL);
    SendMessageA(hBr, WM_SETFONT, (WPARAM)f, TRUE);
    label("Command Params", 140);
    dlg.hParams = CreateWindowA("EDIT", gm.params.c_str(), WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        290, 138, 300, 24, hwnd, (HMENU)ED_PARAMS, NULL, NULL);
    SendMessageA(dlg.hParams, WM_SETFONT, (WPARAM)f, TRUE);
    label("Game Size", 172);
    dlg.hSize = CreateWindowA("STATIC", "-", WS_VISIBLE | WS_CHILD, 290, 172, 300, 18, hwnd, (HMENU)ED_SIZE, NULL, NULL);
    SendMessageA(dlg.hSize, WM_SETFONT, (WPARAM)f, TRUE);
    label("Game Version", 204);
    dlg.hVer = CreateWindowA("STATIC", "-", WS_VISIBLE | WS_CHILD, 290, 204, 300, 18, hwnd, (HMENU)ED_VER, NULL, NULL);
    SendMessageA(dlg.hVer, WM_SETFONT, (WPARAM)f, TRUE);
    label("Update Date", 236);
    dlg.hDate = CreateWindowA("STATIC", "-", WS_VISIBLE | WS_CHILD, 290, 236, 300, 18, hwnd, (HMENU)ED_DATE, NULL, NULL);
    SendMessageA(dlg.hDate, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hNote = CreateWindowA("STATIC", "Ukuran / versi / tanggal dibaca dari file target.",
        WS_VISIBLE | WS_CHILD, 180, 268, 410, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hNote, WM_SETFONT, (WPARAM)f, TRUE);
    // kolom kiri bawah poster
    dlg.hFav = CreateWindowA("BUTTON", "Favorite", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
        12, 198, 150, 20, hwnd, (HMENU)ED_FAV, NULL, NULL);
    SendMessageA(dlg.hFav, WM_SETFONT, (WPARAM)f, TRUE);
    SendMessageA(dlg.hFav, BM_SETCHECK, gm.favorite ? BST_CHECKED : BST_UNCHECKED, 0);
    HWND hPoster = CreateWindowA("BUTTON", "Change Poster",
        WS_VISIBLE | WS_CHILD, 12, 224, 150, 28, hwnd, (HMENU)ED_POSTER, NULL, NULL);
    SendMessageA(hPoster, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hIcon = CreateWindowA("BUTTON", "Change Icon",
        WS_VISIBLE | WS_CHILD, 12, 258, 150, 28, hwnd, (HMENU)ED_ICON, NULL, NULL);
    SendMessageA(hIcon, WM_SETFONT, (WPARAM)f, TRUE);
    // tombol bawah
    HWND hSave = CreateWindowA("BUTTON", "Save to Local",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 390, 420, 110, 30, hwnd, (HMENU)ED_SAVE, NULL, NULL);
    SendMessageA(hSave, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hCancel = CreateWindowA("BUTTON", "Cancel",
        WS_VISIBLE | WS_CHILD, 510, 420, 90, 30, hwnd, (HMENU)IDCANCEL, NULL, NULL);
    SendMessageA(hCancel, WM_SETFONT, (WPARAM)f, TRUE);
    edit_load_poster(&dlg);
    edit_refresh_info(&dlg);
    EnableWindow(parent, FALSE);
    ShowWindow(hwnd, SW_SHOW);
    SetFocus(dlg.hName);
    MSG m;
    while (!dlg.done && GetMessageA(&m, NULL, 0, 0)) {
        if (m.message == WM_KEYDOWN && m.wParam == VK_ESCAPE) { dlg.done = true; continue; }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    DestroyWindow(hwnd);
    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    delete dlg.poster;
    g_edlg = nullptr;
    if (!dlg.saved) return false;
    gm = dlg.game;
    return true;
}

// ---------------- dialog Pengaturan Proteksi (terpisah dari menu game) ----------------
// Pengaturan proteksi disimpan di kata-blokir.txt + proteksi.txt (file terpisah
// di sebelah exe). Dialog ini baca/tulis kedua file itu, jadi Ade bisa atur
// on/off, kata blokir, redirect, dan kill dari satu tempat — atau edit file
// txt-nya langsung, sama saja.
static bool cfg_is_locked(); static void cfg_lock_apply(bool lock,bool buatBackup=true); // v23
static void kata_blokir_tambahan_hapus(); // v30 definisi di helper config bawah
struct ProtDlg {
    bool saved = false, done = false;
    HWND hwnd = nullptr;
    HWND hActive = nullptr, hList = nullptr, hNew = nullptr, hRedirect = nullptr;
    HWND hKill0 = nullptr, hKill1 = nullptr, hCount = nullptr, hLast = nullptr;
    int blocked = 0;
    std::string lastTitle;
};
static ProtDlg* g_pdlg = nullptr;
static void prot_write_files(int active, const char* redirect, int kill,
                             const std::vector<std::string>& words) {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", data_path_write("kata-blokir.txt").c_str());
    FILE* f = fopen(path, "w");
    if (f) {
        fprintf(f, "# Proteksi - kata yang diblokir\n");
        fprintf(f, "# Satu kata per baris. Baris # tidak dibaca.\n");
        fprintf(f, "# Edit file ini sambil aplikasi jalan, langsung berlaku.\n");
        for (auto& w : words) if (!w.empty()) fprintf(f, "%s\n", w.c_str());
        fclose(f);
    }
    snprintf(path, sizeof(path), "%s", data_path_write("proteksi.txt").c_str());
    f = fopen(path, "w");
    if (f) {
        fprintf(f, "# Proteksi - pengaturan\n");
        fprintf(f, "# aktif= : 1 = proteksi jalan, 0 = mati.\n");
        fprintf(f, "aktif=%d\n", active);
        fprintf(f, "# redirect= : alamat web tujuan sesudah tab diblokir ditutup.\n");
        fprintf(f, "#   Kosong = cuma ditutup, tidak diarahkan ke mana-mana.\n");
        fprintf(f, "#   Contoh: redirect=https://www.google.com\n");
        fprintf(f, "redirect=%s\n", redirect);
        fprintf(f, "# kill= : 0 = tutup tab saja (Ctrl+W), 1 = matikan proses browsernya.\n");
        fprintf(f, "kill=%d\n", kill);
        fclose(f);
    }
}
static LRESULT CALLBACK ProtDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    ProtDlg* d = g_pdlg;
    switch (msg) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (!d) break;
        if (id == PD_ADD) {
            char buf[128];
            GetWindowTextA(d->hNew, buf, sizeof(buf));
            std::string w = buf;
            trim_str(w);
            for (char& c : w) c = (char)tolower((unsigned char)c);
            if (!w.empty()) {
                int found = (int)SendMessageA(d->hList, LB_FINDSTRINGEXACT, 0, (LPARAM)w.c_str());
                if (found < 0) SendMessageA(d->hList, LB_ADDSTRING, 0, (LPARAM)w.c_str());
                SetWindowTextA(d->hNew, "");
                SetFocus(d->hNew);
            }
        } else if (id == PD_DEL) {
            int sel = (int)SendMessageA(d->hList, LB_GETCURSEL, 0, 0);
            if (sel >= 0) SendMessageA(d->hList, LB_DELETESTRING, sel, 0);
        } else if (id == PD_SAVE || id == IDOK) {
            int active = (SendMessageA(d->hActive, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
            char rbuf[512];
            GetWindowTextA(d->hRedirect, rbuf, sizeof(rbuf));
            std::string red = rbuf;
            trim_str(red);
            int kill = (SendMessageA(d->hKill1, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
            std::vector<std::string> words;
            int n = (int)SendMessageA(d->hList, LB_GETCOUNT, 0, 0);
            for (int i = 0; i < n; i++) {
                char wb[128];
                SendMessageA(d->hList, LB_GETTEXT, i, (LPARAM)wb);
                std::string w = wb;
                trim_str(w);
                if (!w.empty()) words.push_back(w);
            }
            { bool wl=cfg_is_locked(); if(wl)cfg_lock_apply(false);
              prot_write_files(active, red.c_str(), kill, words);
              kata_blokir_tambahan_hapus(); // v30 daftar sudah gabungan, file tambahan lama jangan hidup lagi
              if(wl)cfg_lock_apply(true,false); } // v23 simpan proteksi saat terkunci
            g_protActive = active;
            strncpy(g_protRedirect, red.c_str(), sizeof(g_protRedirect) - 1);
            g_protRedirect[sizeof(g_protRedirect) - 1] = 0;
            g_protKill = kill;
            g_protKwCount = 0;
            for (auto& w : words) {
                if (g_protKwCount >= PROT_MAX_KW) break;
                strncpy(g_protKw[g_protKwCount], w.c_str(), PROT_MAX_KW_LEN - 1);
                g_protKw[g_protKwCount][PROT_MAX_KW_LEN - 1] = 0;
                g_protKwCount++;
            }
            d->saved = true;
            d->done = true;
        } else if (id == IDCANCEL) {
            d->done = true;
        }
        break;
    }
    case WM_CLOSE:
        if (d) d->done = true;
        return 0;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}
static bool prot_settings_dialog(HWND parent) {
    static bool registered = false;
    if (!registered) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = ProtDlgProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = "GameMenuProtDlg";
        RegisterClassA(&wc);
        registered = true;
    }
    prot_load_config();
    prot_load_keywords();
    RECT pr; GetWindowRect(parent, &pr);
    int w, h;
    dlg_rect(560, 482, &w, &h);
    int x = pr.left + ((pr.right - pr.left) - w) / 2;
    int y = pr.top + ((pr.bottom - pr.top) - h) / 2;
    ProtDlg dlg;
    dlg.blocked = g_protBlocked;
    dlg.lastTitle = g_protLastTitle;
    g_pdlg = &dlg;
    HWND hwnd = CreateWindowA("GameMenuProtDlg", "Pengaturan Proteksi",
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        x, y, w, h, parent, NULL, GetModuleHandleA(NULL), NULL);
    if (!hwnd) { g_pdlg = nullptr; return false; }
    dlg.hwnd = hwnd;
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    dlg.hActive = CreateWindowA("BUTTON", "Proteksi aktif",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 12, 200, 20, hwnd, (HMENU)PD_ACTIVE, NULL, NULL);
    SendMessageA(dlg.hActive, WM_SETFONT, (WPARAM)f, TRUE);
    SendMessageA(dlg.hActive, BM_SETCHECK, g_protActive ? BST_CHECKED : BST_UNCHECKED, 0);
    HWND hL1 = CreateWindowA("STATIC", "Kata yang diblokir:",
        WS_VISIBLE | WS_CHILD, 12, 42, 200, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL1, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hList = CreateWindowA("LISTBOX", NULL,
        WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL,
        12, 64, 300, 180, hwnd, (HMENU)PD_LIST, NULL, NULL);
    SendMessageA(dlg.hList, WM_SETFONT, (WPARAM)f, TRUE);
    for (int i = 0; i < g_protKwCount; i++)
        SendMessageA(dlg.hList, LB_ADDSTRING, 0, (LPARAM)g_protKw[i]);
    dlg.hNew = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        12, 252, 200, 24, hwnd, (HMENU)PD_NEW, NULL, NULL);
    SendMessageA(dlg.hNew, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hAdd = CreateWindowA("BUTTON", "Tambah",
        WS_VISIBLE | WS_CHILD, 220, 252, 92, 24, hwnd, (HMENU)PD_ADD, NULL, NULL);
    SendMessageA(hAdd, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hDel = CreateWindowA("BUTTON", "Hapus",
        WS_VISIBLE | WS_CHILD, 220, 282, 92, 24, hwnd, (HMENU)PD_DEL, NULL, NULL);
    SendMessageA(hDel, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hL2 = CreateWindowA("STATIC", "Redirect (alamat web tujuan):",
        WS_VISIBLE | WS_CHILD, 330, 42, 210, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL2, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hRedirect = CreateWindowA("EDIT", g_protRedirect,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        330, 64, 210, 24, hwnd, (HMENU)PD_REDIRECT, NULL, NULL);
    SendMessageA(dlg.hRedirect, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hL3 = CreateWindowA("STATIC", "Kalau ketangkep:",
        WS_VISIBLE | WS_CHILD, 330, 102, 210, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL3, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hKill0 = CreateWindowA("BUTTON", "Tutup tab saja (Ctrl+W)",
        WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON | WS_GROUP,
        330, 124, 210, 20, hwnd, (HMENU)PD_KILL0, NULL, NULL);
    SendMessageA(dlg.hKill0, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hKill1 = CreateWindowA("BUTTON", "Matikan proses browser",
        WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON,
        330, 148, 210, 20, hwnd, (HMENU)PD_KILL1, NULL, NULL);
    SendMessageA(dlg.hKill1, WM_SETFONT, (WPARAM)f, TRUE);
    SendMessageA(g_protKill ? dlg.hKill1 : dlg.hKill0, BM_SETCHECK, BST_CHECKED, 0);
    char cbuf[128];
    snprintf(cbuf, sizeof(cbuf), "Diblokir: %d kali", dlg.blocked);
    dlg.hCount = CreateWindowA("STATIC", cbuf, WS_VISIBLE | WS_CHILD, 330, 190, 210, 18, hwnd, (HMENU)PD_COUNT, NULL, NULL);
    SendMessageA(dlg.hCount, WM_SETFONT, (WPARAM)f, TRUE);
    std::string lastTxt = "Terakhir: " + (dlg.lastTitle.empty() ? std::string("-") : dlg.lastTitle);
    dlg.hLast = CreateWindowA("STATIC", lastTxt.c_str(), WS_VISIBLE | WS_CHILD, 330, 212, 210, 36, hwnd, (HMENU)PD_LAST, NULL, NULL);
    SendMessageA(dlg.hLast, WM_SETFONT, (WPARAM)f, TRUE);
#if GM_IS_SERVER
    const char* protNote = "Pengaturan disimpan di kata-blokir.txt dan proteksi.txt di folder Data. Edit file itu langsung juga bisa.";
#else
    const char* protNote = "Pengaturan disimpan di kata-blokir.txt dan proteksi.txt di folder Data. Edit file itu langsung juga bisa.";
#endif
    HWND hNote = CreateWindowA("STATIC",
        protNote,
        WS_VISIBLE | WS_CHILD, 12, 330, 528, 32, hwnd, NULL, NULL, NULL);
    SendMessageA(hNote, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hSave = CreateWindowA("BUTTON", "Simpan",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 340, 440, 100, 30, hwnd, (HMENU)PD_SAVE, NULL, NULL);
    SendMessageA(hSave, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hCancel = CreateWindowA("BUTTON", "Batal",
        WS_VISIBLE | WS_CHILD, 450, 440, 90, 30, hwnd, (HMENU)IDCANCEL, NULL, NULL);
    SendMessageA(hCancel, WM_SETFONT, (WPARAM)f, TRUE);
    { // v23 skala DPI subdialog proteksi (dulu kepotong di 125%)
        typedef UINT (WINAPI *GetDpiForWindowFn)(HWND);
        HMODULE u32 = GetModuleHandleA("user32.dll");
        GetDpiForWindowFn fn = u32 ? (GetDpiForWindowFn)GetProcAddress(u32,"GetDpiForWindow") : nullptr;
        double sc = fn ? fn(parent)/96.0 : 1.0;
        if (sc > 1.01) {
            std::vector<HWND> kids;
            for (HWND k=GetWindow(hwnd,GW_CHILD); k; k=GetWindow(k,GW_HWNDNEXT)) kids.push_back(k);
            for (HWND k: kids) { RECT r; GetWindowRect(k,&r); MapWindowPoints(NULL,hwnd,(LPPOINT)&r,2);
                SetWindowPos(k,NULL,(int)(r.left*sc),(int)(r.top*sc),
                    (int)((r.right-r.left)*sc),(int)((r.bottom-r.top)*sc),
                    SWP_NOZORDER|SWP_NOACTIVATE); }
            RECT wr; GetWindowRect(hwnd,&wr);
            SetWindowPos(hwnd,NULL,0,0,(int)((wr.right-wr.left)*sc),(int)((wr.bottom-wr.top)*sc),
                SWP_NOMOVE|SWP_NOZORDER);
        }
    }
    EnableWindow(parent, FALSE);
    ShowWindow(hwnd, SW_SHOW);
    SetFocus(dlg.hNew);
    MSG m;
    while (!dlg.done && GetMessageA(&m, NULL, 0, 0)) {
        if (m.message == WM_KEYDOWN && m.wParam == VK_ESCAPE) { dlg.done = true; continue; }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    DestroyWindow(hwnd);
    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    g_pdlg = nullptr;
    return dlg.saved;
}

// ---------------- password tombol Pengaturan (password.txt) ----------------
// Password disimpan sebagai hash (bukan tulisan aslinya) di password.txt
// sebelah exe. Kalau lupa password, hapus saja file password.txt itu,
// tombol Pengaturan kebuka lagi tanpa password.
static unsigned long long pw_hash(const char* s) {
    unsigned long long h = 14695981039346656037ULL; // FNV-1a 64-bit
    while (*s) { h ^= (unsigned char)*s++; h *= 1099511628211ULL; }
    return h;
}
// v51: password cocok salinan MANA PUN diterima. Akar v50:
// pw_read_hash ambil hash pertama tidak kosong (Data\ dulu);
// salinan Data basi/beda (siklus kunci/backup/pulih) menutupi
// hash asli sebelah exe, password Ade yang tidak pernah diganti
// ditolak. Sekarang semua salinan dibaca: Data\, sebelah exe,
// backup-config semua tanggal, folder lama server (cfg_sumber).
// Backup hanya dipakai kalau Data+exe dua-duanya tidak terbaca,
// supaya password yang sengaja diganti/dihapus tidak hidup lagi
// dari backup. Hash bagus tidak pernah ditimpa kosong: pw_set
// menulis DUA salinan (Data+exe) + verifikasi baca-ulang.
static std::vector<std::string> pw_hashes(bool* anyFile) {
    std::vector<std::string> out;
    if (anyFile) *anyFile = false;
    std::vector<std::string> paths = cfg_sumber("password.txt");
    std::string dataP = data_dir() + "\\password.txt";
    std::string exeP = std::string(g_exeDir) + "\\password.txt";
    bool utamaTerbaca = false;
    for (size_t i = 0; i < paths.size(); i++) {
        WIN32_FILE_ATTRIBUTE_DATA fa;
        if (GetFileAttributesExA(paths[i].c_str(), GetFileExInfoStandard, &fa) &&
            !(fa.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
            (fa.nFileSizeHigh || fa.nFileSizeLow) && anyFile) *anyFile = true;
        FILE* f = cfg_fopen_baca(paths[i]);
        if (!f) continue;
        char buf[128]; bool dapat = false;
        while (fgets(buf, sizeof(buf), f)) {
            trim(buf);
            if (buf[0]) { out.push_back(buf); dapat = true; break; }
        }
        fclose(f);
        if (dapat && (_stricmp(paths[i].c_str(), dataP.c_str()) == 0 ||
                      _stricmp(paths[i].c_str(), exeP.c_str()) == 0))
            utamaTerbaca = true;
    }
    if (utamaTerbaca) {
        // buang hash backup/folder lama: yang berlaku Data+exe
        std::vector<std::string> utama;
        for (int k = 0; k < 2; k++) {
            FILE* f = cfg_fopen_baca(k == 0 ? dataP : exeP);
            if (!f) continue;
            char buf[128];
            while (fgets(buf, sizeof(buf), f)) {
                trim(buf);
                if (buf[0]) { utama.push_back(buf); break; }
            }
            fclose(f);
        }
        if (!utama.empty()) return utama;
    }
    return out;
}
static bool pw_has() {
    bool anyFile = false;
    if (!pw_hashes(&anyFile).empty()) return true;
    return anyFile; // file ada tapi terkunci deny: tetap sudah diatur
}
static bool pw_check(const char* s) {
    bool anyFile = false;
    std::vector<std::string> hs = pw_hashes(&anyFile);
    if (hs.empty()) return !anyFile; // belum ada password -> kebuka
    char hex[32];
    snprintf(hex, sizeof(hex), "%016llx", pw_hash(s));
    for (auto& h : hs) if (_stricmp(h.c_str(), hex) == 0) return true;
    return false;
}
static bool pw_set(const char* s) {
    std::string paths[2] = {data_path_write("password.txt"),
                            std::string(g_exeDir) + "\\password.txt"};
    if (!s || !s[0]) {
        // hapus eksplisit: dua salinan utama + salinan backup,
        // supaya password lama tidak hidup lagi dari backup.
        for (int i = 0; i < 2; i++) {
            SetFileAttributesA(paths[i].c_str(), FILE_ATTRIBUTE_NORMAL);
            remove(paths[i].c_str());
        }
        for (auto& p : cfg_sumber("password.txt")) {
            SetFileAttributesA(p.c_str(), FILE_ATTRIBUTE_NORMAL);
            remove(p.c_str());
        }
        return !pw_has();
    }
    char hex[32];
    snprintf(hex, sizeof(hex), "%016llx", pw_hash(s));
    bool ok = false;
    for (int i = 0; i < 2; i++) {
        DWORD a = GetFileAttributesA(paths[i].c_str());
        if (a != INVALID_FILE_ATTRIBUTES)
            SetFileAttributesA(paths[i].c_str(), a & ~FILE_ATTRIBUTE_READONLY);
        FILE* f = fopen(paths[i].c_str(), "w");
        if (!f) continue;
        fprintf(f, "%s\n", hex);
        if (fclose(f) != 0) continue;
        // verifikasi baca-ulang: hash bagus tidak ditimpa kosong
        FILE* r = fopen(paths[i].c_str(), "r");
        char buf[128] = "";
        if (r) { if (!fgets(buf, sizeof(buf), r)) buf[0] = 0; fclose(r); }
        trim(buf);
        if (_stricmp(buf, hex) == 0) ok = true;
    }
    return ok;
}
#if GM_IS_CLIENT
// v33.22: verifikasi password Pengaturan ke server (didefinisikan di bawah,
// dekat net_utang_cmd). Return 1 benar / 0 salah / -1 tidak terjangkau.
static int net_pw_check(const char* pw);
// true selama dialog password client memakai verifikasi server.
static bool g_pwCheckRemote = false;
#endif
struct PwDlg {
    bool done = false, ok = false;
    HWND hEdit = nullptr;
};
static PwDlg* g_pwdlg = nullptr;
static LRESULT CALLBACK PwDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    PwDlg* d = g_pwdlg;
    switch (msg) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (!d) break;
        if (id == IDOK) {
            char buf[128];
            GetWindowTextA(d->hEdit, buf, sizeof(buf));
#if GM_IS_CLIENT
            if (g_pwCheckRemote) {
                // v33.22: verifikasi password ke server (bukan password lokal).
                int r = net_pw_check(buf); // 1 benar, 0 salah, -1 tidak terjangkau
                if (r == 1) { d->ok = true; d->done = true; }
                else if (r == 0) {
                    MessageBoxA(hwnd, "Password salah.", "Pengaturan", MB_OK | MB_ICONWARNING);
                    SetWindowTextA(d->hEdit, "");
                    SetFocus(d->hEdit);
                } else {
                    MessageBoxA(hwnd, "Server tidak terjangkau — pengaturan terkunci.",
                        "Pengaturan", MB_OK | MB_ICONWARNING);
                    d->done = true;
                }
            } else if (pw_check(buf)) { d->ok = true; d->done = true; }
            else {
                MessageBoxA(hwnd, "Password salah.", "Pengaturan", MB_OK | MB_ICONWARNING);
                SetWindowTextA(d->hEdit, "");
                SetFocus(d->hEdit);
            }
#else
            if (pw_check(buf)) { d->ok = true; d->done = true; }
            else {
                MessageBoxA(hwnd, "Password salah.", "Pengaturan", MB_OK | MB_ICONWARNING);
                SetWindowTextA(d->hEdit, "");
                SetFocus(d->hEdit);
            }
#endif
        } else if (id == IDCANCEL) {
            d->done = true;
        }
        break;
    }
    case WM_CLOSE:
        if (d) d->done = true;
        return 0;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}
static bool pw_prompt(HWND parent) {
#if GM_IS_CLIENT
    // v33.26: JANGAN lewati dialog kalau sedang cek remote ke server.
    // Client tidak pernah punya password.txt lokal, jadi early-return
    // lama membuat dialog password client TIDAK PERNAH muncul (bug
    // v33.22 — update + restart berkali-kali tidak ngaruh). Di server
    // g_pwCheckRemote selalu false, jadi perilaku server tidak berubah.
    // v33.47: kalau server pernah bilang ada password (cache pwhas=1) tapi
    // server sedang mati, pengaturan TETAP terkunci (jangan buka tanpa
    // password cuma gara-gara server tidak terjangkau).
    if (!pw_has() && !g_pwCheckRemote) {
        if (g_pwHasFromServer && g_pwHasServer) {
            MessageBoxA(parent, "Server tidak terjangkau — pengaturan terkunci.", "Pengaturan", MB_OK | MB_ICONWARNING);
            return false;
        }
        return true;
    }
#else
    if (!pw_has()) return true;
#endif
    static bool registered = false;
    if (!registered) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = PwDlgProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = "GameMenuPwDlg";
        RegisterClassA(&wc);
        registered = true;
    }
    RECT pr; GetWindowRect(parent, &pr);
    int w, h;
    dlg_rect(360, 122, &w, &h);
    int x = pr.left + ((pr.right - pr.left) - w) / 2;
    int y = pr.top + ((pr.bottom - pr.top) - h) / 2;
    PwDlg dlg;
    g_pwdlg = &dlg;
    HWND hwnd = CreateWindowA("GameMenuPwDlg", "Password Pengaturan",
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        x, y, w, h, parent, NULL, GetModuleHandleA(NULL), NULL);
    if (!hwnd) { g_pwdlg = nullptr; return false; }
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HWND hL = CreateWindowA("STATIC", "Masukkan password pengaturan:",
        WS_VISIBLE | WS_CHILD, 12, 14, 320, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hEdit = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL,
        12, 38, 320, 24, hwnd, NULL, NULL, NULL);
    SendMessageA(dlg.hEdit, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hOk = CreateWindowA("BUTTON", "OK",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 132, 80, 90, 30, hwnd, (HMENU)IDOK, NULL, NULL);
    SendMessageA(hOk, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hCancel = CreateWindowA("BUTTON", "Batal",
        WS_VISIBLE | WS_CHILD, 232, 80, 90, 30, hwnd, (HMENU)IDCANCEL, NULL, NULL);
    SendMessageA(hCancel, WM_SETFONT, (WPARAM)f, TRUE);
    EnableWindow(parent, FALSE);
    ShowWindow(hwnd, SW_SHOW);
    SetFocus(dlg.hEdit);
    MSG m;
    while (!dlg.done && GetMessageA(&m, NULL, 0, 0)) {
        if (m.message == WM_KEYDOWN && m.wParam == VK_ESCAPE) { dlg.done = true; continue; }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    DestroyWindow(hwnd);
    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    g_pwdlg = nullptr;
    return dlg.ok;
}

// v43: Pengaturan client balik terbatas, pw_prompt_client dipakai lagi
#if GM_IS_CLIENT
// v33.22: apakah server memasang password Pengaturan? (token HELLO PWHAS
// terakhir atau server-cache.txt; fallback lokal kalau belum pernah dengar
// dari server — client normalnya tidak punya password.txt).
static bool pw_has_effective() {
    if (g_pwHasFromServer) return g_pwHasServer ? true : false;
    return pw_has();
}
// v33.22: minta password Pengaturan client ke SERVER (client tidak menyimpan
// atau memeriksa password sendiri). Return true kalau server belum memasang
// password (PWHAS=0) atau password yang diketik benar. Return false kalau
// password salah / batal / server tidak terjangkau.
static bool pw_prompt_client(HWND parent) {
    // Segarkan token PWHAS dari server (koneksi HELLO singkat).
    bool reached = false;
    {
        SOCKET s = net_connect_timeout(g_serverHost.c_str(), g_serverPort, 2000);
        if (s != INVALID_SOCKET) {
            LineReader rd; rd.s = s;
            if (net_send_line(s, "HELLO")) {
                std::string line;
                if (rd.getline(line, 3000) && line.rfind("HELLO GameMenuServer", 0) == 0) {
                    apply_hello_tokens(line);
                    reached = true;
                }
            }
            closesocket(s);
        }
    }
    if (!reached && !g_pwHasFromServer) {
        // belum pernah tahu status password server + server tidak terjangkau
        MessageBoxA(parent, "Server tidak terjangkau — pengaturan terkunci.",
            "Pengaturan", MB_OK | MB_ICONWARNING);
        return false;
    }
    if (!pw_has_effective()) return true; // server belum pasang password
    if (!reached) {
        // server memasang password (dari cache) tapi sekarang tidak terjangkau
        MessageBoxA(parent, "Server tidak terjangkau — pengaturan terkunci.",
            "Pengaturan", MB_OK | MB_ICONWARNING);
        return false;
    }
    g_pwCheckRemote = true;
    bool ok = pw_prompt(parent);
    g_pwCheckRemote = false;
    return ok;
}
#endif // GM_IS_CLIENT (pw_prompt_client)

// ---------------- dialog Pengaturan (semua pengaturan di satu tempat) ----------------
// Isinya: ukuran poster (Perbesaran, Lebar, Tinggi), Skin, Proteksi on/off
// (+ tombol ke Pengaturan Proteksi), dan Password buat tombol ini sendiri.
// Dibuka dari tombol "Pengaturan" di bar bawah — kalau password sudah
// diatur, harus masukin password dulu (pw_prompt).
// v33.22: di CLIENT dialog ini dikunci password server (pw_prompt_client)
// + isinya terbatas (cuma tab Tampilan + checkbox "Tampilkan teks berjalan").
// Di SERVER tetap 5 tab lengkap + pw_prompt lokal.
static void save_skin();
static void load_skin(); // v23 Batal pulihkan skin
// v2 gabungan: saklar ON/OFF chat (modul ChatGabung.c). Nilai
// tersimpan di chat-onoff.txt sebelah exe gabungan (isi on/off,
// default ON, bisa diedit manual). Berlaku langsung tanpa restart.
extern "C" int ChatGabungGetOn(void);
extern "C" void ChatGabungSetOn(int on);
static bool chat_onoff_read() {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s\\chat-onoff.txt", g_exeDir);
    FILE* fp = cfg_fopen_baca(path);
    if (!fp) return true; // default ON
    char buf[64] = "";
    size_t n = fread(buf, 1, sizeof(buf) - 1, fp);
    fclose(fp);
    buf[n] = 0;
    char* q = buf;
    while (*q == ' ' || *q == '\t' || *q == '\r' || *q == '\n') q++;
    if (_strnicmp(q, "off", 3) == 0 || q[0] == '0' ||
        _strnicmp(q, "mati", 4) == 0) return false;
    return true;
}


// ---- v15: helper config dialog lengkap + proteksi file ----
static std::string cfg_read_any(const char* name){
  std::string p=data_path_read(name); FILE* f=cfg_fopen_baca(p);
  if(!f){p=std::string(g_exeDir)+"\\"+name; f=cfg_fopen_baca(p);}
  if(!f) return ""; std::string out; char b[4096]; size_t n;
  while((n=fread(b,1,sizeof(b),f))>0) out.append(b,n); fclose(f);
  std::string r; for(char c:out) if(c!='\r') r+=c; return r;
}
// v30: kata blokir utama + tambahan DIGABUNG jadi satu daftar
// (Ade 14 Des 01:47: "gabungin aja ngapain ada 2"). File lama
// dua-duanya dibaca, baris komentar/kosong dilewati, dedup
// case-insensitive, urutan kemunculan pertama dipertahankan.
static std::string kata_blokir_gabung(){
  std::vector<std::string> kata;
  const char* files[2]={"kata-blokir.txt","kata-blokir-tambahan.txt"};
  for(int fi=0;fi<2;fi++){
    std::string t=cfg_read_any(files[fi]); size_t a=0;
    while(a<=t.size()){ size_t e=t.find('\n',a);
      std::string ln=t.substr(a,e==std::string::npos?std::string::npos:e-a);
      trim_str(ln);
      if(!ln.empty()&&ln[0]!='#'){
        bool ada=false;
        for(auto &k:kata) if(_stricmp(k.c_str(),ln.c_str())==0) ada=true;
        if(!ada) kata.push_back(ln);
      }
      if(e==std::string::npos)break; a=e+1; }
  }
  std::string out; for(auto &k:kata) out+=k+"\n"; return out;
}
// v30: sesudah gabungan tersimpan ke kata-blokir.txt, file
// tambahan lama dihapus (Data + sebelah exe) biar kata yang
// sudah dihapus Ade tidak hidup lagi pas dibaca ulang.
static void kata_blokir_tambahan_hapus(){
  remove(data_path_write("kata-blokir-tambahan.txt").c_str());
  remove((std::string(g_exeDir)+"\\kata-blokir-tambahan.txt").c_str());
}
static std::string cfg_read_exe(const char* name){
  // v23: file tab Chat/Tagihan/Jaringan dibaca sebelah exe saja,
  // sama dengan pembaca ChatGabung (salinan basi di Data\ tidak menutupi)
  std::string p=std::string(g_exeDir)+"\\"+name; FILE* f=cfg_fopen_baca(p);
  if(!f) return ""; std::string out; char b[4096]; size_t n;
  while((n=fread(b,1,sizeof(b),f))>0) out.append(b,n); fclose(f);
  std::string r; for(char c:out) if(c!='\r') r+=c; return r;
}
// v39: g_saveFail dideklarasikan di atas (sebelum save_tampilan).
static bool cfg_write_any(const char* name,const std::string& txt,bool exeDir=false){
  // v23 audit: isi sama dengan di disk = tidak ditulis ulang.
  // v34: bandingkan salinan yang BENAR-BENAR akan ditulis.
  // Dulu selalu cfg_read_any (Data\ dulu) walau exeDir=true, jadi
  // kalau salinan Data\ kebetulan sama dengan isi baru, tulisan ke
  // sebelah exe dilewati dan salinan exe (yang dibaca dialog
  // Tagihan + bot) tetap basi -- baris lambang bisa hilang.
  { std::string cur=exeDir?cfg_read_exe(name):cfg_read_any(name);
    std::string norm; for(char c:txt) if(c!='\r') norm+=c;
    if(cur==norm) return true; }
  std::string p=exeDir?std::string(g_exeDir)+"\\"+name:data_path_write(name);
  FILE* f=fopen(p.c_str(),"wb");
  if(!f){ if(g_saveFail.find(name)==std::string::npos){ if(!g_saveFail.empty())g_saveFail+=", "; g_saveFail+=name; } return false; }
  std::string out; for(char c:txt){ if(c=='\n') out+="\r\n"; else if(c!='\r') out+=c; }
  bool ok=fwrite(out.data(),1,out.size(),f)==out.size();
  if(fclose(f)!=0) ok=false;
  if(!ok && g_saveFail.find(name)==std::string::npos){ if(!g_saveFail.empty())g_saveFail+=", "; g_saveFail+=name; }
  return ok;
}
static std::string cfg_first_line(const std::string& t){
  size_t e=t.find('\n'); std::string r=e==std::string::npos?t:t.substr(0,e); trim_str(r); return r;
}
static std::string cfg_line_n(const std::string& t,int idx){
  size_t a=0; for(int i=0;;i++){ size_t e=t.find('\n',a); if(i==idx){std::string r=t.substr(a,e==std::string::npos?std::string::npos:e-a); trim_str(r); return r;} if(e==std::string::npos) return ""; a=e+1; }
}
static std::string scramble_enc(const std::string& in){
  static const char* key="GameMenuPlus"; std::string out="ENC1:"; char h[4];
  for(size_t i=0;i<in.size();i++){ snprintf(h,sizeof(h),"%02x",(unsigned char)(in[i]^key[i%12])); out+=h; } return out;
}
static std::string scramble_dec(const std::string& in){
  if(in.rfind("ENC1:",0)!=0) return in; static const char* key="GameMenuPlus"; std::string out;
  for(size_t i=5;i+1<in.size();i+=2){ unsigned int v=0; if(sscanf(in.substr(i,2).c_str(),"%02x",&v)!=1) break; out+=(char)(v^key[((i-5)/2)%12]); } return out;
}
static const char* CFG_LOCK_FILES[]={"tampilan.txt","skin.txt","harga.txt","pengumuman.txt","proteksi.txt","kata-blokir.txt","kata-blokir-tambahan.txt","kecuali-1game.txt","daftar-game.txt","password.txt","barang.txt","akun.txt","akun_pending.txt","pc-nama.txt","qris.png","qris.jpg","qris.jpeg","telegram.txt","server.txt","nama-pc.txt","nama-operator.txt","mode.txt","chat-onoff.txt","call-interval.txt","utang-path.txt","tagihan.txt","inbox-port.txt","kategori.txt","covers-path.txt","teks-berjalan.txt",nullptr};
static bool cfg_is_locked(){ return file_exists((std::string(g_exeDir)+"\\config-lock.txt").c_str()); }
static void cfg_icacls(const std::string& path,bool deny,bool tree=false){
  std::string cmd="icacls \""+path+"\" "+(deny?"/deny *S-1-1-0:(R,W,D)":"/remove:d *S-1-1-0")+(tree?" /T /C":"")+" >nul 2>&1";
  STARTUPINFOA si={sizeof(si)}; PROCESS_INFORMATION pi={}; si.dwFlags=STARTF_USESHOWWINDOW; si.wShowWindow=SW_HIDE;
  std::string c="cmd.exe /c "+cmd;
  if(CreateProcessA(NULL,(LPSTR)c.c_str(),NULL,NULL,FALSE,CREATE_NO_WINDOW,NULL,NULL,&si,&pi)){ WaitForSingleObject(pi.hProcess,5000); CloseHandle(pi.hThread); CloseHandle(pi.hProcess); }
}
// v52: kunci = deny BACA+tulis+hapus Everyone (dulu cuma W,D,
// file terkunci masih bisa dibuka/dibaca user biasa -- Ade
// 14 Des 22:22). Program tetap bisa baca: fopen gagal karena
// deny -> deny file itu dicabut sebentar, file dibuka, deny
// dipasang lagi selagi handle terbuka (ACL dicek saat open).
// Admin tetap bisa bobol (take ownership/icacls) -- jujur,
// ini penghalang user biasa, bukan enkripsi.
// v53 CPU: isi file config di-cache per path (kunci mtime+ukuran).
// Dulu tiap baca file terkunci spawn cmd+icacls 2x; poll proteksi
// 1 dtk + ticker 3 dtk + panel bikin belasan spawn/detik (CPU 4%).
// Isi berubah (mtime/ukuran beda) = cache gugur, baca ulang.
// Atribut file tetap terbaca walau deny-read (file_exists jalan).
struct CfgBacaCache{ unsigned long long mtime=0; unsigned long long size=0; std::string isi; };
static std::map<std::string,CfgBacaCache> g_cfgBacaCache;
static std::mutex g_cfgBacaMutex;
static FILE* cfg_tmpfile_isi(const std::string& isi){
  FILE* t=tmpfile();
  if(!t){
    // v54 B2: tmpfile() msvcrt bikin file di root drive CWD,
    // ditolak user biasa -> semua config kebaca kosong,
    // password benar ditolak, ensure-default bisa menimpa
    // daftar-game/proteksi/kategori. Fallback %TEMP% dengan
    // FILE_FLAG_DELETE_ON_CLOSE (hilang sendiri saat fclose).
    char dir[MAX_PATH]; DWORD dn=GetTempPathA(sizeof(dir),dir);
    char tmp[MAX_PATH];
    if(dn&&dn<sizeof(dir)&&GetTempFileNameA(dir,"gmp",0,tmp)){
      HANDLE h=CreateFileA(tmp,GENERIC_READ|GENERIC_WRITE,0,NULL,
        CREATE_ALWAYS,FILE_ATTRIBUTE_TEMPORARY|FILE_FLAG_DELETE_ON_CLOSE,NULL);
      if(h!=INVALID_HANDLE_VALUE){
        int fd=_open_osfhandle((intptr_t)h,_O_BINARY);
        if(fd>=0) t=_fdopen(fd,"w+b");
        else CloseHandle(h);
      }
    }
    if(!t) return nullptr;
  }
  if(!isi.empty()&&fwrite(isi.data(),1,isi.size(),t)!=isi.size()){fclose(t);return nullptr;}
  rewind(t); return t;
}
// v54 B4: tulis file config yang mungkin terkunci deny (R,W,D)
// + readonly. Dulu barang/akun/akun_pending ditulis fopen polos,
// gagal diam-diam saat terkunci (perubahan hilang sesudah
// restart). Sekarang deny+readonly file itu saja dicabut
// sebentar, sesudah fclose dipasang lagi -- hanya kalau marker
// kunci masih ada (kalau pemanggil sudah unlock semua, relock
// urusan pemanggil, pola wl yang sama seperti B1).
static FILE* cfg_fopen_tulis(const std::string& path,const char* mode){
  FILE* f=fopen(path.c_str(),mode);
  if(f) return f;
  if(!cfg_is_locked()) return nullptr;
  cfg_icacls(path,false);
  DWORD a=GetFileAttributesA(path.c_str());
  if(a!=INVALID_FILE_ATTRIBUTES) SetFileAttributesA(path.c_str(),a&~FILE_ATTRIBUTE_READONLY);
  f=fopen(path.c_str(),mode);
  if(!f){ // gagal juga: pasang lagi biar tidak bolong
    if(a!=INVALID_FILE_ATTRIBUTES) SetFileAttributesA(path.c_str(),FILE_ATTRIBUTE_HIDDEN|FILE_ATTRIBUTE_SYSTEM|FILE_ATTRIBUTE_READONLY);
    cfg_icacls(path,true);
  }
  return f;
}
static bool cfg_fclose_tulis(const std::string& path,FILE* f){
  bool ok=fclose(f)==0;
  { std::lock_guard<std::mutex> lk(g_cfgBacaMutex); g_cfgBacaCache.erase(path); } // isi berubah, cache baca gugur
  if(cfg_is_locked()&&file_exists(path.c_str())){
    SetFileAttributesA(path.c_str(),FILE_ATTRIBUTE_HIDDEN|FILE_ATTRIBUTE_SYSTEM|FILE_ATTRIBUTE_READONLY);
    cfg_icacls(path,true);
  }
  return ok;
}
static FILE* cfg_fopen_baca(const std::string& path){
  WIN32_FILE_ATTRIBUTE_DATA fad;
  bool statOk=GetFileAttributesExA(path.c_str(),GetFileExInfoStandard,&fad)!=0
    &&!(fad.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY);
  unsigned long long mt=0,sz=0;
  if(statOk){ mt=((unsigned long long)fad.ftLastWriteTime.dwHighDateTime<<32)|fad.ftLastWriteTime.dwLowDateTime;
    sz=((unsigned long long)fad.nFileSizeHigh<<32)|fad.nFileSizeLow; }
  if(statOk){ std::lock_guard<std::mutex> lk(g_cfgBacaMutex);
    auto it=g_cfgBacaCache.find(path);
    if(it!=g_cfgBacaCache.end()&&it->second.mtime==mt&&it->second.size==sz)
      return cfg_tmpfile_isi(it->second.isi); }
  FILE* f=fopen(path.c_str(),"rb");
  if(!f){
    if(!cfg_is_locked()||!file_exists(path.c_str())) return nullptr;
    cfg_icacls(path,false);
    f=fopen(path.c_str(),"rb");
    cfg_icacls(path,true);
    if(!f) return nullptr;
  }
  std::string isi; char b[8192]; size_t n;
  while((n=fread(b,1,sizeof(b),f))>0) isi.append(b,n);
  fclose(f);
  if(statOk){ std::lock_guard<std::mutex> lk(g_cfgBacaMutex);
    CfgBacaCache c; c.mtime=mt; c.size=sz; c.isi=isi; g_cfgBacaCache[path]=c; }
  return cfg_tmpfile_isi(isi);
}
static Bitmap* qris_bitmap_baca(const char* path){
  FILE* f=cfg_fopen_baca(path);
  if(!f) return nullptr;
  std::vector<char> qb; char buf[8192]; size_t n;
  while((n=fread(buf,1,sizeof(buf),f))>0) qb.insert(qb.end(),buf,buf+n);
  fclose(f);
  if(qb.empty()) return nullptr;
  return bitmap_from_memory(qb.data(),qb.size());
}
// v44: cache client (games_cache.txt, server-cache.txt) ditulis
// program tiap refresh/HELLO, jadi TIDAK dikunci deny/readonly
// (tulis normal harus jalan) — cukup hidden+system supaya tidak
// kelihatan/diutak-atik user biasa. Config lain kunci penuh.
static void cfg_hide_cache_files(bool hide){
  static const char* cacheFiles[]={"games_cache.txt","server-cache.txt",nullptr};
  for(int i=0;cacheFiles[i];i++){
    std::string paths[2]={data_dir()+"\\"+cacheFiles[i],std::string(g_exeDir)+"\\"+cacheFiles[i]};
    for(auto &path:paths){ if(!file_exists(path.c_str())) continue;
      if(hide) SetFileAttributesA(path.c_str(),FILE_ATTRIBUTE_HIDDEN|FILE_ATTRIBUTE_SYSTEM);
      else SetFileAttributesA(path.c_str(),FILE_ATTRIBUTE_NORMAL);
    }
  }
}
// v45: folder Data\backup-config ikut dikunci seperti config
// (Ade: backup bisa diedit lalu ditimpa ke file asli). Seluruh
// isi rekursif: hidden+system+readonly + NTFS deny tulis/hapus
// (icacls /T). Buka Kunci membuka semuanya lagi. Backup baru
// tetap bisa dibuat program: sebelum bikin backup, kunci backup
// dibuka sebentar oleh cfg_lock_apply lalu dikunci lagi sesudah.
static void cfg_backup_attrs(const std::string& path,bool lock){
  WIN32_FIND_DATAA fd; HANDLE h=FindFirstFileA((path+"\\*").c_str(),&fd);
  if(h!=INVALID_HANDLE_VALUE){
    do{
      if(strcmp(fd.cFileName,".")==0||strcmp(fd.cFileName,"..")==0) continue;
      if(fd.dwFileAttributes&FILE_ATTRIBUTE_REPARSE_POINT) continue;
      std::string child=path+"\\"+fd.cFileName;
      if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY) cfg_backup_attrs(child,lock);
      else SetFileAttributesA(child.c_str(),lock?(FILE_ATTRIBUTE_HIDDEN|FILE_ATTRIBUTE_SYSTEM|FILE_ATTRIBUTE_READONLY):FILE_ATTRIBUTE_NORMAL);
    }while(FindNextFileA(h,&fd));
    FindClose(h);
  }
  SetFileAttributesA(path.c_str(),lock?(FILE_ATTRIBUTE_HIDDEN|FILE_ATTRIBUTE_SYSTEM|FILE_ATTRIBUTE_READONLY):FILE_ATTRIBUTE_NORMAL);
}
static void cfg_backup_lock_apply(bool lock){
  std::string bak=data_dir()+"\\backup-config";
  if(GetFileAttributesA(bak.c_str())==INVALID_FILE_ATTRIBUTES) return;
  if(lock){ cfg_backup_attrs(bak,true); cfg_icacls(bak,true,true); }
  else { cfg_icacls(bak,false,true); cfg_backup_attrs(bak,false); }
}
static bool g_tgLockSkip=false; // v47 telegram gagal diverifikasi: jangan dikunci
static void cfg_lock_apply(bool lock,bool buatBackup){
  ensure_data_dir();
  g_tgLockSkip=false;
  if(lock){
    if(buatBackup){
    cfg_backup_lock_apply(false); // v45: buka sebentar biar backup baru bisa ditulis walau backup lama terkunci
    SYSTEMTIME st; GetLocalTime(&st); char ts[64]; snprintf(ts,sizeof(ts),"%04d%02d%02d-%02d%02d%02d",st.wYear,st.wMonth,st.wDay,st.wHour,st.wMinute,st.wSecond);
    std::string bak=data_dir()+"\\backup-config"; CreateDirectoryA(bak.c_str(),NULL); bak+="\\"+std::string(ts); CreateDirectoryA(bak.c_str(),NULL);
    for(int i=0;CFG_LOCK_FILES[i];i++){ if(strcmp(CFG_LOCK_FILES[i],"telegram.txt")==0) continue; // v23 token tidak dibackup plaintext
      std::string src=cfg_read_any(CFG_LOCK_FILES[i]); if(!src.empty()||file_exists(data_path_read(CFG_LOCK_FILES[i]).c_str())){ FILE* f=fopen((bak+"\\"+CFG_LOCK_FILES[i]).c_str(),"wb"); if(f){fwrite(src.data(),1,src.size(),f);fclose(f);} } }
    }
#if GM_IS_SERVER
    // v44: token hanya di server; client tidak menyentuh telegram.txt
    // sama sekali (file sisa di folder client boleh dihapus manual).
    // v47: relock saat file masih readonly+deny bikin tulisan ENC1
    // gagal diam-diam. Cabut deny/atribut telegram dulu, tulis,
    // verifikasi baca-ulang decode tidak kosong; gagal = telegram
    // TIDAK ikut dikunci (token plain tetap terbaca, /utang hidup).
    { std::string tp=std::string(g_exeDir)+"\\telegram.txt";
      cfg_icacls(tp,false); SetFileAttributesA(tp.c_str(),FILE_ATTRIBUTE_NORMAL); }
    std::string tg=cfg_read_exe("telegram.txt");
    if(!tg.empty()){ std::string a=cfg_line_n(tg,0),b=cfg_line_n(tg,1);
      std::string pa=scramble_dec(a),pb=scramble_dec(b);
      if(a.rfind("ENC1:",0)!=0) a=scramble_enc(a); if(!b.empty()&&b.rfind("ENC1:",0)!=0) b=scramble_enc(b);
      bool wok=cfg_write_any("telegram.txt",a+"\n"+b+"\n",true);
      std::string rb=cfg_read_exe("telegram.txt");
      if(!wok||scramble_dec(cfg_line_n(rb,0))!=pa||scramble_dec(cfg_line_n(rb,1))!=pb){
        // tulis ulang plain + jangan kunci telegram kali ini
        cfg_write_any("telegram.txt",pa+"\n"+pb+"\n",true);
        g_tgLockSkip=true;
      } }
  }
#else
  }
#endif
  for(int i=0;CFG_LOCK_FILES[i];i++){
#if GM_IS_CLIENT
    if(strcmp(CFG_LOCK_FILES[i],"telegram.txt")==0) continue; // v44 token urusan server
#endif
    if(lock&&g_tgLockSkip&&strcmp(CFG_LOCK_FILES[i],"telegram.txt")==0) continue; // v47
    std::string paths[2]={data_dir()+"\\"+CFG_LOCK_FILES[i],std::string(g_exeDir)+"\\"+CFG_LOCK_FILES[i]};
    for(auto &path:paths){ if(!file_exists(path.c_str())) continue;
      if(lock){ SetFileAttributesA(path.c_str(),FILE_ATTRIBUTE_HIDDEN|FILE_ATTRIBUTE_SYSTEM|FILE_ATTRIBUTE_READONLY); cfg_icacls(path,true); }
      else {
        // v47: Buka Kunci dulu SetFileAttributes NORMAL sebelum
        // deny dicabut -- atribut hidden/system/readonly bisa
        // gagal berubah selagi deny (W,D) masih nempel, file
        // tetap ilang dari folder walau status terbuka.
        // Sekarang deny dicabut dulu, atribut dinormalkan,
        // diverifikasi, diulang sekali kalau masih nempel.
        cfg_icacls(path,false);
        SetFileAttributesA(path.c_str(),FILE_ATTRIBUTE_NORMAL);
        DWORD a=GetFileAttributesA(path.c_str());
        if(a!=INVALID_FILE_ATTRIBUTES && (a&(FILE_ATTRIBUTE_HIDDEN|FILE_ATTRIBUTE_SYSTEM|FILE_ATTRIBUTE_READONLY))){
          cfg_icacls(path,false);
          SetFileAttributesA(path.c_str(),FILE_ATTRIBUTE_NORMAL);
        }
      }
    }
  }
  cfg_hide_cache_files(lock); // v44 games_cache/server-cache ikut sembunyi
  cfg_backup_lock_apply(lock); // v45 Data\backup-config + isinya ikut kunci/buka
#if GM_IS_SERVER
  if(!lock){
    // v47: decrypt telegram SESUDAH deny/atribut dicabut loop di
    // atas. Dulu decrypt ditulis duluan selagi file readonly+deny,
    // gagal diam-diam, file nyangkut ENC1 setengah jalan.
    std::string tg=cfg_read_exe("telegram.txt");
    if(!tg.empty()) cfg_write_any("telegram.txt",scramble_dec(cfg_line_n(tg,0))+"\n"+scramble_dec(cfg_line_n(tg,1))+"\n",true);
  }
#endif
  std::string st=std::string(g_exeDir)+"\\config-lock.txt";
  if(lock){ FILE* f=fopen(st.c_str(),"w"); if(f){fprintf(f,"locked=1\n");fclose(f);} SetFileAttributesA(st.c_str(),FILE_ATTRIBUTE_HIDDEN|FILE_ATTRIBUTE_SYSTEM|FILE_ATTRIBUTE_READONLY); }
  else { SetFileAttributesA(st.c_str(),FILE_ATTRIBUTE_NORMAL); remove(st.c_str()); }
}

// v34: daftar lambang TIDAK boleh menghilangkan barang lama.
// Screenshot Ade 14 Des 02:15: sesudah nambahin, Billing hilang
// dari kotak (tinggal Jajanan/Es/Kopi). Akar: default
// Billing/Jajanan/Es cuma diisi kalau tagihan.txt kosong TOTAL
// (lamb.empty()&&tc.empty()), dan Simpan menulis isi kotak saja
// -- sekali Billing kelewat dari kotak/file, hilang permanen.
// Sekarang baca + simpan MENGGABUNG semua nama lama+baru dedup
// (nama sama: nilai terbaru menang, urutan pertama dipertahankan)
// dari DUA salinan tagihan.txt (sebelah exe + Data\), dan
// Billing default SELALU ada. Hapus sengaja di kotak tetap
// dihormati buat nama selain Billing (nama yang ada di kotak
// awal dialog tapi dihapus Ade tidak dihidupkan lagi).
static bool lambang_reserved(const std::string& k){
  return _stricmp(k.c_str(),"format")==0||
         _stricmp(k.c_str(),"lambang_barang")==0||
         _stricmp(k.c_str(),"lambang_tanggal")==0||
         _stricmp(k.c_str(),"lambang_pc")==0||
         _stricmp(k.c_str(),"emoji_orang")==0||
         _stricmp(k.c_str(),"emoji_tanggal")==0||
         _stricmp(k.c_str(),"emoji_pc")==0||
         _stricmp(k.c_str(),"emoji_barang_lain")==0;
}
static void lambang_parse_into(const std::string& t,
    std::vector<std::pair<std::string,std::string>>& out){
  size_t a=0;
  while(a<=t.size()){ size_t e=t.find('\n',a);
    std::string ln=t.substr(a,e==std::string::npos?std::string::npos:e-a);
    size_t eq=ln.find('=');
    if(eq==std::string::npos){
      // v34 akar Jus hilang: Ade nambah baris tanpa "=" (mis.
      // "Jus<emoji>" / "susu<emoji>"). Simpan lama menulis baris
      // itu apa adanya, tapi baca ulang membuang baris tanpa "="
      // -> buka lagi Jus tidak ada. Sekarang baris tanpa "="
      // dipecah: nama = bagian awal, sisa = emoji, lalu
      // disimpan normal sebagai Nama=emoji.
      std::string tr=ln; trim_str(tr);
      if(tr.empty()||tr[0]=='#'||tr[0]==';'){ if(e==std::string::npos)break; a=e+1; continue; }
      size_t cut=0;
      while(cut<tr.size()&&(unsigned char)tr[cut]<0x80&&
            tr[cut]!=':'&&tr[cut]!='\t') cut++;
      std::string k=tr.substr(0,cut), v=cut<tr.size()?tr.substr(cut):"";
      trim_str(k); trim_str(v);
      if(!v.empty()&&(v[0]==':'||v[0]=='\t')){ v=v.substr(1); trim_str(v); }
      // nama bisa mengandung spasi di tengah; spasi pemisah emoji
      // di ujung nama dibuang trim_str di atas.
      if(!k.empty()&&!lambang_reserved(k)){
        bool ada=false;
        for(auto &p:out) if(_stricmp(p.first.c_str(),k.c_str())==0){
          if(!v.empty()) p.second=v; ada=true; break; }
        if(!ada) out.push_back({k,v});
      }
      if(e==std::string::npos)break; a=e+1; continue;
    }
    {
      std::string k=ln.substr(0,eq), v=ln.substr(eq+1);
      trim_str(k); trim_str(v);
      if(!k.empty()&&k[0]!='#'&&k[0]!=';'&&!lambang_reserved(k)){
        bool ada=false;
        for(auto &p:out) if(_stricmp(p.first.c_str(),k.c_str())==0){
          p.second=v; ada=true; break; } // nilai terbaru menang
        if(!ada) out.push_back({k,v});
      }
    }
    if(e==std::string::npos)break; a=e+1; }
}
static std::string lambang_lines(
    const std::vector<std::pair<std::string,std::string>>& v){
  std::string out; for(auto &p:v) out+=p.first+"="+p.second+"\n"; return out;
}
// Gabungan dua salinan tagihan.txt di disk + Billing default.
static std::vector<std::pair<std::string,std::string>> lambang_disk_gabung(){
  std::vector<std::pair<std::string,std::string>> v;
  lambang_parse_into(cfg_read_exe("tagihan.txt"),v);
  { std::string p=data_dir()+"\\tagihan.txt";
    FILE* f=cfg_fopen_baca(p);
    if(f){ std::string t; char b[4096]; size_t n;
      while((n=fread(b,1,sizeof(b),f))>0) t.append(b,n); fclose(f);
      std::string r; for(char c:t) if(c!='\r') r+=c;
      lambang_parse_into(r,v); } }
  // v35: nama yang cuma ada di barang.txt (dua salinan) ikut
  // tampil di daftar lambang. Screenshot Ade 14 Des 02:28:
  // daftar lambang cuma Es/Kopi, Billing/Jajanan hilang padahal
  // masih ada di barang.txt/dropdown. Yang tidak dihapus Ade
  // tidak boleh hilang; hapus sengaja dibersihkan dari dua
  // file sekaligus (lihat Simpan + barang_del), jadi nama
  // yang benar-benar dihapus tidak hidup lagi dari sini.
  { const std::string bp[2]={data_dir()+"\\barang.txt",
                             std::string(g_exeDir)+"\\barang.txt"};
    for(auto &path:bp){ FILE* f=cfg_fopen_baca(path); if(!f) continue;
      std::string t; char b[4096]; size_t n;
      while((n=fread(b,1,sizeof(b),f))>0) t.append(b,n); fclose(f);
      size_t a=0;
      while(a<=t.size()){ size_t e=t.find('\n',a);
        std::string ln=t.substr(a,e==std::string::npos?std::string::npos:e-a);
        size_t tab=ln.find('\t'); if(tab!=std::string::npos) ln=ln.substr(0,tab);
        trim_str(ln); if(ln.size()>40) ln=ln.substr(0,40); trim_str(ln);
        if(!ln.empty()){
          bool ada=false;
          for(auto &p:v) if(_stricmp(p.first.c_str(),ln.c_str())==0) ada=true;
          if(!ada){
            std::string em="\xF0\x9F\x93\xA6"; // paket
            if(_stricmp(ln.c_str(),"Billing")==0) em="\xF0\x9F\x95\x90";
            else if(_stricmp(ln.c_str(),"Jajanan")==0) em="\xF0\x9F\x8D\xBF";
            else if(_stricmp(ln.c_str(),"Es")==0) em="\xF0\x9F\xA7\x8A";
            else if(_stricmp(ln.c_str(),"Kopi")==0) em="\xE2\x98\x95";
            else if(_stricmp(ln.c_str(),"Jus")==0) em="\xF0\x9F\xA7\x83";
            v.push_back({ln,em}); } }
        if(e==std::string::npos)break; a=e+1; } } }
  bool adaBilling=false;
  for(auto &p:v) if(_stricmp(p.first.c_str(),"Billing")==0) adaBilling=true;
  if(!adaBilling) v.insert(v.begin(),{"Billing","\xF0\x9F\x95\x90"});
  return v;
}

struct SetDlg {
    bool saved = false, done = false;
    HWND hwnd = nullptr;
    HWND hTab = nullptr;
    int curTab = 0;
    HWND tabCtl[8][180]; // v24 grid emoji 111 tombol
    int tabN[8] = {0,0,0,0,0,0,0,0};
    // v21: scroll dialog + skala DPI. tabBase = rect kontrol sesudah
    // diskala DPI (koordinat client dialog, scrollY=0).
    RECT tabBase[8][180];
    bool baseReady = false;
    int scrollY = 0; int scrollTab[8]={0,0,0,0,0,0,0,0}; int wheelAcc=0;
    int viewTop = 36, viewBot = 472; // area isi di antara tab dan tombol bawah (diskala)
    int prevX = 12, prevY = 216, prevW = 60, prevH = 24; // kotak preview background (diskala)
    HFONT hFontScaled = nullptr;
    HFONT hListFont = nullptr; // v27 font monospace kotak daftar
    HWND hApply = nullptr, hSave = nullptr, hCancel = nullptr;
    HWND hZoom = nullptr, hZoomPct = nullptr, hW = nullptr, hH = nullptr;
    HWND hSkin0 = nullptr, hSkin1 = nullptr, hProt = nullptr;
    HWND hPw1 = nullptr, hPw2 = nullptr, hPwStatus = nullptr;
    HWND hClose = nullptr;
    HWND hCloseAfter = nullptr;
    HWND hMinimize = nullptr; // v33.13: checkbox "Minimize ke taskbar saat game diklik"
    HWND hTicker = nullptr; // v33.16: checkbox "Tampilkan teks berjalan" (dikembalikan dari v33.14)
    HWND hChatOn = nullptr; // v2: checkbox "Chat aktif" (saklar ON/OFF chat)
    bool chatOnPrev = true; // nilai sebelum dialog dibuka (buat Batal)
    HWND hBgWLab = nullptr, hBgW = nullptr, hBgHLab = nullptr, hBgH = nullptr;
    HWND hDb = nullptr;
    HWND hPanelW = nullptr, hPanelQr = nullptr;
    HWND hPanelQris = nullptr, hPanelHarga = nullptr, hPanelUmum = nullptr;
    HWND hPanelBuka = nullptr, hMaximal = nullptr;
    HWND hDriveLock = nullptr, hDriveLetter = nullptr, hOneGame = nullptr;
    COLORREF bgColor = RGB(27, 27, 47);
    bool bgCustom = false;
    char bgImageFile[MAX_PATH] = "";
    char dbPath[MAX_PATH] = "";
    bool bgImage = false;
    int bgW = 100, bgH = 100;
    Bitmap* bgThumb = nullptr;
    HWND hJudul=nullptr,hHarga=nullptr,hUmumTxt=nullptr,hDaftarGame=nullptr,hKecuali=nullptr,hTickerTxt=nullptr; // v32
    HWND hKata=nullptr,hRedirect=nullptr,hKill=nullptr,hLockStatus=nullptr;
    HWND hCovers=nullptr,hKategori=nullptr,hKatPilih=nullptr,hGamesInfo=nullptr;
    HWND hMode=nullptr,hServerIp=nullptr,hPort=nullptr,hInboxPort=nullptr,hNamaPc=nullptr,hPcNama=nullptr;
    HWND hToken=nullptr,hChatId=nullptr,hOperator=nullptr,hCallInt=nullptr,hTokenDel=nullptr; bool origEnc=false;
    HWND hTagFmt0=nullptr,hTagFmt1=nullptr,hTagIcon=nullptr,hTagDate=nullptr,hTagPc=nullptr,hTagLambang=nullptr,hUtangPath=nullptr;
    HWND hTagEmojiOrang=nullptr,hTagEmojiTgl=nullptr,hTagEmojiPc=nullptr,hTagEmojiLain=nullptr; // v19
    HWND hTagEmojiPick[4]={}; // v24 tombol Pilih per kotak ikon (target eksplisit)
    double dpiScale=1.0; // v24 skala popup Pilih emoji ikut dialog
    HWND hBgImgPath=nullptr,hQrisPath=nullptr; // v20 kotak path latar/QRIS
    HWND hTagFocus=nullptr; // v22 kotak emoji terakhir fokus (tujuan pemilih emoji)
    // v23 snapshot buat Batal/ESC/X: nilai global saat dialog dibuka
    int snapZoom=0,snapW=0,snapH=0,snapSkin=0,snapCanClose=1,snapCloseAfter=0,
        snapMinimize=0,snapTicker=1,snapPanelW=240,snapPanelQr=0,snapPanelQris=1,
        snapPanelHarga=1,snapPanelUmum=1,snapPanelBuka=1,snapMaksimal=1,
        snapOneGame=0,snapProt=0,snapBgW=100,snapBgH=100,snapPort=18899;
    char snapDrive=0; bool snapBgCustom=false,snapBgImage=false;
    COLORREF snapBgColor=RGB(27,27,47);
    std::string snapJudul,snapBgFile,snapServer,snapDbPath,snapHarga,snapUmum,snapTickerText; // v32
    // v23 backup file hasil browse (latar/QRIS) buat Batal
    std::string bakBgPath,bakBgData,bakQrisPath,bakQrisData;
    bool bakBgAda=false,bakBgSudah=false,bakQrisAda=false,bakQrisSudah=false;
    HWND hEmojiBtns[EMOJI_PICK_N]={}; HFONT hEmojiFont=nullptr; // v22
    std::string origToken,origChatId,origKategori;
    std::string origLambang; // v34 isi kotak lambang pas dialog dibuka
};
static Bitmap* load_thumb(const char* file) {
    if (!file || !file[0]) return nullptr;
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s\\%s", g_exeDir, file);
    Bitmap* b = Bitmap::FromFile(W(path).c_str());
    if (b->GetLastStatus() != Ok) { delete b; return nullptr; }
    return b;
}
static SetDlg* g_sdlg = nullptr;
// tab di dialog Pengaturan: daftarkan kontrol ke tab-nya, tampilkan
// hanya kontrol tab aktif (tab lain di-hide, bukan di-destroy).
static void tab_reg(SetDlg* d, int t, HWND h) {
    if (t < 0 || t > 7 || !h) return;
    if (d->tabN[t] < 180) d->tabCtl[t][d->tabN[t]++] = h;
}
static int setdlg_content_bot(SetDlg* d, int t) {
    int bot = d->viewTop;
    if (d->baseReady)
        for (int j = 0; j < d->tabN[t]; j++)
            if ((int)d->tabBase[t][j].bottom > bot) bot = (int)d->tabBase[t][j].bottom;
    return bot + 8;
}
static int setdlg_max_scroll(SetDlg* d) {
    int m = setdlg_content_bot(d, d->curTab) - d->viewBot;
    return m > 0 ? m : 0;
}
// v21: terapkan scrollY ke kontrol tab aktif: geser dari rect dasar,
// sembunyikan yang keluar area isi (di atas tab / di bawah tombol),
// biar tidak menimpa tab control dan tombol Terapkan/Simpan/Batal.
static void setdlg_apply_scroll(SetDlg* d) {
    if (!d->baseReady) return;
    int maxS = setdlg_max_scroll(d);
    if (d->scrollY > maxS) d->scrollY = maxS;
    if (d->scrollY < 0) d->scrollY = 0;
    // v25 akar screenshot Ade 14 Des 01:15 (kontrol tumpang tindih/
    // berbayang sesudah scroll): kontrol digeser satu-satu tanpa
    // SWP_NOCOPYBITS dan parent cuma InvalidateRect(FALSE) tanpa
    // erase, jadi gambar kontrol di posisi lama tidak pernah
    // dihapus (WS_CLIPCHILDREN menahan cat parent di bawah anak).
    // Kontrol yang tampil sebagian juga menimpa tab/tombol bawah.
    // Fix: sembunyikan dulu yang keluar area, geser sisanya batch
    // DeferWindowPos + NOCOPYBITS, clip region kontrol yang
    // kepotong area isi, lalu RedrawWindow erase semua anak.
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < d->tabN[i]; j++) {
            HWND h = d->tabCtl[i][j];
            if (i != d->curTab) { ShowWindow(h, SW_HIDE); continue; }
            RECT r = d->tabBase[i][j];
            int y = (int)r.top - d->scrollY;
            int hh = (int)(r.bottom - r.top);
            if (!(y + hh > d->viewTop && y < d->viewBot))
                ShowWindow(h, SW_HIDE);
        }
    HDWP hdwp = BeginDeferWindowPos(200);
    for (int j = 0; j < d->tabN[d->curTab]; j++) {
        HWND h = d->tabCtl[d->curTab][j];
        RECT r = d->tabBase[d->curTab][j];
        int y = (int)r.top - d->scrollY;
        int ww = (int)(r.right - r.left), hh = (int)(r.bottom - r.top);
        if (!(y + hh > d->viewTop && y < d->viewBot)) continue;
        // clip bagian yang keluar area isi (di atas tab / di bawah
        // tombol) tanpa mengubah layout dalam kontrol
        int clipTop = d->viewTop - y; if (clipTop < 0) clipTop = 0;
        int clipBot = d->viewBot - y; if (clipBot > hh) clipBot = hh;
        if (clipTop > 0 || clipBot < hh) {
            HRGN rgn = CreateRectRgn(0, clipTop, ww, clipBot);
            if (rgn) SetWindowRgn(h, rgn, FALSE); // rgn milik window
        } else SetWindowRgn(h, NULL, FALSE);
        if (hdwp) {
            HDWP nh = DeferWindowPos(hdwp, h, NULL, (int)r.left, y, ww, hh,
                SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOCOPYBITS);
            if (nh) hdwp = nh;
            else { EndDeferWindowPos(hdwp); hdwp = nullptr;
                   SetWindowPos(h, NULL, (int)r.left, y, ww, hh,
                       SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOCOPYBITS); }
        } else SetWindowPos(h, NULL, (int)r.left, y, ww, hh,
                       SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOCOPYBITS);
    }
    if (hdwp) EndDeferWindowPos(hdwp);
    if (d->hwnd) {
        SCROLLINFO si; si.cbSize = sizeof(si);
        si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
        si.nMin = 0; si.nMax = setdlg_content_bot(d, d->curTab);
        si.nPage = (UINT)(d->viewBot - d->viewTop);
        si.nPos = d->scrollY;
        SetScrollInfo(d->hwnd, SB_VERT, &si, TRUE);
        ShowScrollBar(d->hwnd, SB_VERT, maxS > 0);
        RedrawWindow(d->hwnd, NULL, NULL,
            RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW);
    }
}
static void tab_show(SetDlg* d, int t) {
    if (t < 0 || t > 7) t = 0;
    d->scrollTab[d->curTab] = d->scrollY; // v23 posisi scroll per tab diingat
    d->curTab = t;
    d->scrollY = d->scrollTab[t];
    d->wheelAcc = 0;
    if (d->baseReady) { setdlg_apply_scroll(d); return; }
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < d->tabN[i]; j++)
            ShowWindow(d->tabCtl[i][j], i == t ? SW_SHOW : SW_HIDE);
}
// Terapkan isi dialog ke jendela utama (TANPA menyimpan ke file dan TANPA
// menutup dialog) — dipakai tombol Terapkan, dan juga oleh Simpan.
static std::string dlg_text_utf8(HWND h);
static void set_apply(SetDlg* d) {
    int zoom = (int)SendMessageA(d->hZoom, TBM_GETPOS, 0, 0);
    if (zoom < 50) zoom = 50; if (zoom > 200) zoom = 200;
    g_zoom = zoom;
    char wb[16], hb[16];
    GetWindowTextA(d->hW, wb, sizeof(wb));
    GetWindowTextA(d->hH, hb, sizeof(hb));
    int w = atoi(wb), h = atoi(hb);
    if (w < 60) w = 60; if (w > 400) w = 400;
    if (h < 60) h = 60; if (h > 400) h = 400;
    g_baseW = w; g_baseH = h;
    { char b[16]; snprintf(b,sizeof(b),"%d",w); SetWindowTextA(d->hW,b);
      snprintf(b,sizeof(b),"%d",h); SetWindowTextA(d->hH,b); } // v23 clamp kelihatan
    g_skin = (SendMessageA(d->hSkin1, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
#if GM_IS_SERVER
    // v43 audit: proteksi + umum global milik server; di client
    // kontrolnya tidak tampil, Terapkan/Simpan client TIDAK boleh
    // menimpa nilai global dari kontrol tersembunyi basi.
    g_protActive = (SendMessageA(d->hProt, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    if (IsWindowEnabled(d->hClose)) g_canClose = (SendMessageA(d->hClose, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    // v33.1: checkbox "tutup sesudah main" — GLOBAL. Server: nilai ini yang
    // dikirim ke semua client via HELLO CLOSEAFTER (server sendiri tidak
    // pernah auto-close). Client: setting lokal kalau tidak terhubung.
    // Kalau kontrol di-disable (client terhubung + server kirim CLOSEAFTER),
    // nilai lokal TIDAK disentuh.
    if (IsWindowEnabled(d->hCloseAfter)) {
        g_closeAfterPlay = (SendMessageA(d->hCloseAfter, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    }
    // v33.13: checkbox "minimize ke taskbar" — GLOBAL (pola sama seperti
    // hCloseAfter). Kalau kontrol di-disable (client terhubung + server
    // kirim MINIMIZE), nilai lokal TIDAK disentuh.
    if (IsWindowEnabled(d->hMinimize)) {
        g_minimizeAfterPlay = (SendMessageA(d->hMinimize, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    }
#endif // GM_IS_SERVER (proteksi + umum global)
    // v33.16: teks berjalan pengumuman (per-client, tampilan sendiri;
    // dikembalikan dari v33.14 — yang dihapus cuma bacaan antrean-nya).
    g_tickerOn = (SendMessageA(d->hTicker, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    // v2: saklar chat berlaku langsung (tulis chat-onoff.txt + terapkan)
    if (d->hChatOn) {
        int on = (SendMessageA(d->hChatOn, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
        if (on != ChatGabungGetOn() || on != (chat_onoff_read() ? 1 : 0))
            ChatGabungSetOn(on);
    }
    apply_close_lock();
    g_bgColor = d->bgColor;
    g_bgCustom = d->bgCustom;
    if (d->hBgImgPath) { // v20: ketik manual nama file latar di kotak
        char bpb[MAX_PATH] = ""; GetWindowTextA(d->hBgImgPath, bpb, sizeof(bpb));
        std::string bp = bpb; trim_str(bp);
        if (bp != d->bgImageFile) {
            if (bp.empty()) {
                d->bgImageFile[0] = 0; d->bgImage = false;
            } else {
                std::string src = bp;
                bool ada = GetFileAttributesA(src.c_str()) != INVALID_FILE_ATTRIBUTES;
                if (!ada) { src = std::string(g_exeDir) + "\\" + bp;
                    ada = GetFileAttributesA(src.c_str()) != INVALID_FILE_ATTRIBUTES; }
                if (!ada) {
                    MessageBoxA(d->hwnd, "File gambar latar tidak ketemu. Nama lama tetap dipakai.",
                        "Pengaturan", MB_OK | MB_ICONWARNING);
                    SetWindowTextA(d->hBgImgPath, d->bgImageFile);
                } else if (src.find_first_of("\\/") != std::string::npos &&
                           _stricmp(src.c_str(), (std::string(g_exeDir)+"\\"+bp).c_str()) != 0) {
                    // path lengkap: salin ke sebelah exe seperti browse
                    const char* dot = strrchr(bp.c_str(), '.');
                    std::string ext = dot ? dot : ".jpg";
                    for (auto& ch : ext) ch = (char)tolower((unsigned char)ch);
                    std::string dstName = "background" + ext;
                    std::string dst = std::string(g_exeDir) + "\\" + dstName;
                    if (CopyFileA(src.c_str(), dst.c_str(), FALSE)) {
                        strncpy(d->bgImageFile, dstName.c_str(), sizeof(d->bgImageFile) - 1);
                        d->bgImageFile[sizeof(d->bgImageFile) - 1] = 0;
                        d->bgImage = true; d->bgCustom = false;
                        SetWindowTextA(d->hBgImgPath, d->bgImageFile);
                    } else MessageBoxA(d->hwnd, "Gagal menyalin gambar latar.",
                        "Pengaturan", MB_OK | MB_ICONWARNING);
                } else {
                    strncpy(d->bgImageFile, bp.c_str(), sizeof(d->bgImageFile) - 1);
                    d->bgImageFile[sizeof(d->bgImageFile) - 1] = 0;
                    d->bgImage = true; d->bgCustom = false;
                }
            }
        }
    }
    g_bgImage = d->bgImage;
    strncpy(g_bgImageFile, d->bgImageFile, sizeof(g_bgImageFile) - 1);
    g_bgImageFile[sizeof(g_bgImageFile) - 1] = 0;
    char bwb[16], bhb[16];
    GetWindowTextA(d->hBgW, bwb, sizeof(bwb));
    GetWindowTextA(d->hBgH, bhb, sizeof(bhb));
    int bw = atoi(bwb), bh = atoi(bhb);
    if (bw < 10) bw = 10; if (bw > 300) bw = 300;
    if (bh < 10) bh = 10; if (bh > 300) bh = 300;
    g_bgW = bw; g_bgH = bh;
    { char b[16]; snprintf(b,sizeof(b),"%d",bw); SetWindowTextA(d->hBgW,b);
      snprintf(b,sizeof(b),"%d",bh); SetWindowTextA(d->hBgH,b); }
#if GM_IS_SERVER
    // panel kiri + maximize (24 Nov 10:56, dari dialog Pengaturan)
    // v43: client TIDAK membaca panel/maximal dari dialog --
    // panel kiri milik server, maximize client diatur server
    // saja (MAKSIMAL= dua arah v42); checkbox client disabled.
    char pbw[16], pqr[16];
    GetWindowTextA(d->hPanelW, pbw, sizeof(pbw));
    GetWindowTextA(d->hPanelQr, pqr, sizeof(pqr));
    int pw = atoi(pbw); if (pw < 200) pw = 200; if (pw > 500) pw = 500;
    SIDEBAR_W = pw;
    int pq = atoi(pqr); if (pq < 0) pq = 0; if (pq > 220) pq = 220;
    if (pq > 0 && pq < 80) pq = 80; // v23 efektif minimum 80, jangan simpan 1-79
    g_panelQr = pq;
    { char b[16]; snprintf(b,sizeof(b),"%d",pw); SetWindowTextA(d->hPanelW,b);
      snprintf(b,sizeof(b),"%d",pq); SetWindowTextA(d->hPanelQr,b); }
    g_panelQris = (SendMessageA(d->hPanelQris, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    g_panelHarga = (SendMessageA(d->hPanelHarga, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    g_panelUmum = (SendMessageA(d->hPanelUmum, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    g_panelBuka = (SendMessageA(d->hPanelBuka, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    { int mk = (SendMessageA(d->hMaximal, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
      // v38: langsung maximize/restore pas Terapkan/Simpan dari
      // keadaan jendela ASLI. v37 hanya jalan kalau mk != g_maksimal,
      // jadi maksimal=1 yang sudah tersimpan + jendela normal =
      // centang+Simpan diam saja (laporan Ade 14 Des 03:02).
      g_maksimal = mk;
      // v40: Terapkan juga menulis maksimal= ke disk dua
      // salinan (dulu cuma memori: checkbox kecentang tapi
      // disk 0, restart balik normal -- laporan Ade).
      maksimal_tulis_disk(mk, "pengaturan");
      if (g_hwnd && mk && !IsZoomed(g_hwnd)) force_maximize(g_hwnd, "pengaturan");
      else if (g_hwnd && !mk && IsZoomed(g_hwnd)) ShowWindow(g_hwnd, SW_RESTORE); }
#endif // GM_IS_SERVER (panel kiri + maximize)
#if !GM_IS_CLIENT
    // v33: 1-game + kunci drive (server saja; client pakai nilai server,
    // kontrolnya di-disable di dialog jadi blok ini tidak pernah jalan di client)
    if (IsWindowEnabled(d->hOneGame)) {
        g_oneGame = (SendMessageA(d->hOneGame, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    }
    if (IsWindowEnabled(d->hDriveLock)) {
        bool lockOn = (SendMessageA(d->hDriveLock, BM_GETCHECK, 0, 0) == BST_CHECKED);
        char lb[8] = "";
        GetWindowTextA(d->hDriveLetter, lb, sizeof(lb));
        char c = lb[0];
        if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
        // huruf C (drive sistem) selalu ditolak; kosong = mati
        if (lockOn && !(c >= 'A' && c <= 'Z' && c != 'C')) {
            MessageBoxA(d->hwnd,"Kunci drive butuh huruf drive selain C (mis. F). Kunci drive dimatikan.","Pengaturan",MB_OK|MB_ICONWARNING);
            SendMessageA(d->hDriveLock,BM_SETCHECK,BST_UNCHECKED,0);
            g_driveLetter = 0;
        } else if (lockOn) { g_driveLetter = c; char b[2]={c,0}; SetWindowTextA(d->hDriveLetter,b); }
        else g_driveLetter = 0;
    }
#endif
    // folder database (server/client): kalau berubah, buka ulang database
    // di folder baru — daftar game + statistik ikut pindah.
    // v30 client: pengaturan Database dimatikan (kontrolnya di-disable di
    // dialog), jadi blok ini tidak pernah jalan di client.
#if !GM_IS_CLIENT
    if (d->hDb) {
        char dbp[MAX_PATH];
        GetWindowTextA(d->hDb, dbp, sizeof(dbp));
        std::string np = dbp;
        trim_str(np); // v23 spasi awal juga dibuang
        while (!np.empty() && np.back() == '\\') np.pop_back();
        if (np != g_dbPathCfg) {
            std::string tujuan = np.empty() ? std::string(g_exeDir) : np;
            bool adaDb = file_exists((tujuan+"\\games.db").c_str());
            if (!adaDb && MessageBoxA(d->hwnd,
                ("Folder database baru tidak punya games.db:\n"+tujuan+
                 "\n\nDatabase lama TIDAK disalin, daftar game mulai kosong di folder itu. Lanjut?").c_str(),
                "Folder Database", MB_YESNO|MB_ICONQUESTION) != IDYES) {
                SetWindowTextA(d->hDb, g_dbPathCfg.c_str());
            } else {
                g_dbPathCfg = np;
                db_reopen();
            }
        }
    }
#endif
    // v23 Terapkan juga judul + isi HARGA/PENGUMUMAN (dulu cuma Simpan)
    if (d->hJudul) {
        char jb[256] = ""; GetWindowTextA(d->hJudul, jb, sizeof(jb));
        std::string j = jb; trim_str(j);
        if (j.size() > 200) j = j.substr(0, 200);
        g_judul = j.empty() ? "GameMenu+" : j;
        update_display_title(); SetWindowTextA(g_hwnd, g_displayTitle.c_str());
    }
#if GM_IS_SERVER
    if (d->hHarga) g_hargaText = dlg_text_utf8(d->hHarga);
    if (d->hUmumTxt) g_umumText = dlg_text_utf8(d->hUmumTxt);
    if (d->hTickerTxt) { // v32 Terapkan langsung tampil di strip
        std::string t = dlg_text_utf8(d->hTickerTxt);
        for (char& c : t) if (c == '\n' || c == '\t' || c == '\r') c = ' ';
        trim_str(t);
        if (t.empty()) { t = g_umumText;
            for (char& c : t) if (c == '\n' || c == '\t' || c == '\r') c = ' ';
            trim_str(t); }
        g_tickerText = build_ticker_text(t);
        g_tickerOff = 0;
    }
#endif
    load_bg_image();
    // sinkronkan bar bawah + skin di jendela utama
    SendMessageA(hZoom, TBM_SETPOS, TRUE, g_zoom);
    SendMessageA(hSkin, CB_SETCURSEL, g_skin, 0);
    apply_tile_size();
    invalidate_full(g_hwnd);
}

static std::string dlg_text(HWND h){ if(!h) return ""; int n=GetWindowTextLengthA(h); std::string s(n+1,'\0'); GetWindowTextA(h,&s[0],n+1); s.resize(n); std::string r; for(char c:s) if(c!='\r') r+=c; return r; }
// v27: EDIT multiline Windows cuma memutus baris di CRLF. Isi file
// config di disk pakai LF saja (cfg_write_any), jadi kotak daftar
// ANSI (daftar/kecuali 1-game, kata blokir, kategori, mapping PC)
// tampil nyatu satu baris susah dibaca (screenshot Ade 14 Des
// 01:28). Normalisasi semua akhir baris jadi CRLF sebelum masuk
// kotak. dlg_text membuang \r lagi pas Simpan, file tetap LF.
static std::string to_crlf(const std::string& s){
  std::string r; r.reserve(s.size()+16);
  for(size_t i=0;i<s.size();i++){
    if(s[i]=='\r'){ r+="\r\n"; if(i+1<s.size()&&s[i+1]=='\n') i++; }
    else if(s[i]=='\n') r+="\r\n";
    else r+=s[i];
  }
  return r;
}
static bool dlg_check(HWND h){ return h && SendMessageA(h,BM_GETCHECK,0,0)==BST_CHECKED; }
// v19: edit emoji WIDE (UTF-16) <-> file UTF-8. Edit ANSI lama merusak
// emoji daftar lambang (tampil mojibake satu baris: byte UTF-8 dibaca
// codepage ANSI + newline \n tanpa \r tidak jadi baris baru di EDIT
// multiline). Semua kotak emoji/lambang tab Tagihan pakai jalur ini.
static std::wstring utf8_to_w(const std::string& s){
  std::string t; for(size_t i=0;i<s.size();i++){ if(s[i]=='\n' && (i==0||s[i-1]!='\r')) t+='\r'; t+=s[i]; }
  if(t.empty()) return L"";
  int n=MultiByteToWideChar(CP_UTF8,0,t.c_str(),(int)t.size(),NULL,0);
  if(n<=0) return L"";
  std::wstring w(n,L'\0');
  MultiByteToWideChar(CP_UTF8,0,t.c_str(),(int)t.size(),&w[0],n);
  return w;
}
static std::string dlg_text_utf8(HWND h){
  if(!h) return "";
  int n=GetWindowTextLengthW(h); if(n<=0) return "";
  std::wstring w(n+1,L'\0'); GetWindowTextW(h,&w[0],n+1); w.resize(n);
  int m=WideCharToMultiByte(CP_UTF8,0,w.c_str(),n,NULL,0,NULL,NULL);
  if(m<=0) return "";
  std::string s(m,'\0'); WideCharToMultiByte(CP_UTF8,0,w.c_str(),n,&s[0],m,NULL,NULL);
  std::string r; for(char c:s) if(c!='\r') r+=c; return r;
}


// v26: impor/ekspor file txt (notepad) buat kotak daftar di
// Pengaturan. Ade 14 Des 01:26: kata blokir tidak bisa upload
// notepad. Format satu isi per baris. Impor MENGGABUNG ke daftar
// yang sudah ada di kotak (dobel dilewati, yang lama tidak
// hilang), baru tersimpan permanen sesudah klik Simpan
// Pengaturan. Ekspor menulis isi kotak ke file txt pilihan.
// keyMode 0 = dedup satu baris penuh, 1 = dedup nama sebelum =
// (lambang Nama=emoji, mapping IP=nama; baris tanpa = dilewati).
static std::string ie_key(std::string ln,int keyMode){
  trim_str(ln);
  if(keyMode==1){ size_t eq=ln.find('='); if(eq!=std::string::npos) ln=ln.substr(0,eq); trim_str(ln); }
  for(char &c:ln) c=(char)tolower((unsigned char)c);
  return ln;
}
static std::vector<std::string> ie_lines(const std::string& t){
  std::vector<std::string> v; size_t a=0;
  while(a<=t.size()){ size_t e=t.find('\n',a);
    std::string ln=t.substr(a,e==std::string::npos?std::string::npos:e-a);
    trim_str(ln); if(!ln.empty()) v.push_back(ln);
    if(e==std::string::npos)break; a=e+1; }
  return v;
}
static void ie_set_box(HWND box,bool wide,const std::vector<std::string>& v){
  std::string t; for(auto &ln:v) t+=ln+"\r\n";
  if(wide) SetWindowTextW(box,utf8_to_w(t).c_str());
  else SetWindowTextA(box,t.c_str());
}
static void ie_import(HWND hwnd,HWND box,bool wide,int keyMode,const char* nama){
  wchar_t file[MAX_PATH]=L"";
  std::wstring initDir=utf8_to_w(g_exeDir);
  std::wstring ttl=utf8_to_w(std::string("Impor ")+nama+" dari file txt (satu per baris)");
  OPENFILENAMEW ofn={0}; ofn.lStructSize=sizeof(ofn); ofn.hwndOwner=hwnd;
  ofn.lpstrFilter=L"File teks (*.txt)\0*.txt\0Semua file (*.*)\0*.*\0\0";
  ofn.lpstrFile=file; ofn.nMaxFile=MAX_PATH; ofn.lpstrInitialDir=initDir.c_str();
  ofn.lpstrTitle=ttl.c_str();
  ofn.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_HIDEREADONLY|OFN_NOCHANGEDIR;
  if(!GetOpenFileNameW(&ofn)||!file[0]) return;
  FILE* f=_wfopen(file,L"rb");
  if(!f){ MessageBoxA(hwnd,"File tidak bisa dibaca.","Impor txt",MB_OK|MB_ICONWARNING); return; }
  std::string raw; char bb[8192]; size_t nn;
  while((nn=fread(bb,1,sizeof(bb),f))>0) raw.append(bb,nn);
  fclose(f);
  std::string isi;
  if(raw.size()>=2&&(unsigned char)raw[0]==0xFF&&(unsigned char)raw[1]==0xFE){
    // notepad UTF-16LE -> UTF-8
    int wn=(int)(raw.size()-2)/2;
    int m=WideCharToMultiByte(CP_UTF8,0,(const wchar_t*)(raw.data()+2),wn,NULL,0,NULL,NULL);
    if(m>0){ isi.resize(m); WideCharToMultiByte(CP_UTF8,0,(const wchar_t*)(raw.data()+2),wn,&isi[0],m,NULL,NULL); }
  } else {
    isi=raw;
    if(isi.size()>=3&&(unsigned char)isi[0]==0xEF&&(unsigned char)isi[1]==0xBB&&(unsigned char)isi[2]==0xBF)
      isi=isi.substr(3); // BOM UTF-8 notepad
  }
  std::vector<std::string> hasil=ie_lines(wide?dlg_text_utf8(box):dlg_text(box));
  std::vector<std::string> keys;
  for(auto &ln:hasil) keys.push_back(ie_key(ln,keyMode));
  int tambah=0,dobel=0,lewat=0;
  for(auto &ln:ie_lines(isi)){
    if(ln[0]=='#'||ln[0]==';'){ lewat++; continue; }
    if(keyMode==1&&ln.find('=')==std::string::npos){ lewat++; continue; }
    std::string k=ie_key(ln,keyMode); bool ada=false;
    for(auto &x:keys) if(x==k) ada=true;
    if(ada){ dobel++; continue; }
    keys.push_back(k); hasil.push_back(ln); tambah++;
  }
  ie_set_box(box,wide,hasil);
  char msg[256];
  snprintf(msg,sizeof(msg),"Impor %s: %d baris baru masuk, %d dobel dilewati, %d baris kosong/komentar/tidak sah dilewati.\n\nKlik Simpan Pengaturan biar tersimpan permanen.",nama,tambah,dobel,lewat);
  MessageBoxA(hwnd,msg,"Impor txt",MB_OK|MB_ICONINFORMATION);
}
static void ie_export(HWND hwnd,HWND box,bool wide,const char* nama,const char* fileAwal){
  std::vector<std::string> v=ie_lines(wide?dlg_text_utf8(box):dlg_text(box));
  if(v.empty()){ MessageBoxA(hwnd,"Kotaknya kosong, tidak ada yang diekspor.","Ekspor txt",MB_OK|MB_ICONWARNING); return; }
  wchar_t file[MAX_PATH]=L"";
  std::wstring wawal=utf8_to_w(fileAwal);
  if(wawal.size()<MAX_PATH) wcscpy(file,wawal.c_str());
  std::wstring initDir=utf8_to_w(g_exeDir);
  std::wstring ttl=utf8_to_w(std::string("Ekspor ")+nama+" ke file txt");
  OPENFILENAMEW ofn={0}; ofn.lStructSize=sizeof(ofn); ofn.hwndOwner=hwnd;
  ofn.lpstrFilter=L"File teks (*.txt)\0*.txt\0Semua file (*.*)\0*.*\0\0";
  ofn.lpstrFile=file; ofn.nMaxFile=MAX_PATH; ofn.lpstrInitialDir=initDir.c_str();
  ofn.lpstrTitle=ttl.c_str(); ofn.lpstrDefExt=L"txt";
  ofn.Flags=OFN_PATHMUSTEXIST|OFN_OVERWRITEPROMPT|OFN_HIDEREADONLY|OFN_NOCHANGEDIR;
  if(!GetSaveFileNameW(&ofn)||!file[0]) return;
  FILE* f=_wfopen(file,L"wb");
  if(!f){ MessageBoxA(hwnd,"File tidak bisa ditulis.","Ekspor txt",MB_OK|MB_ICONWARNING); return; }
  for(auto &ln:v) fprintf(f,"%s\r\n",ln.c_str());
  fclose(f);
  char msg[192];
  snprintf(msg,sizeof(msg),"Ekspor %s beres: %d baris tertulis ke file txt pilihan.",nama,(int)v.size());
  MessageBoxA(hwnd,msg,"Ekspor txt",MB_OK|MB_ICONINFORMATION);
}

// v22: pemilih emoji bawaan tab Tagihan + paste emoji yang benar.
// Akar bug screenshot Ade 14 Des 00:26 (copy-paste tidak kesimpen,
// baris Kopi= kosong, ikon tampil kotak): loop pesan dialog masih
// ANSI (GetMessageA/DispatchMessageA) sehingga emoji dari panel
// emoji Windows/paste hilang sebelum masuk kotak EDIT wide, dan
// font DEFAULT_GUI_FONT tidak punya glyph emoji (kotak). Fix:
// loop dialog Pengaturan jadi wide, kotak emoji di-subclass buat
// WM_PASTE baca CF_UNICODETEXT sendiri, font Segoe UI Emoji, plus
// grid tombol emoji umum warnet (klik = masuk ke kotak fokus).
static const char* EMOJI_PICK[EMOJI_PICK_N]={
  "\xE2\x98\x95",
  "\xF0\x9F\xA7\x8A",
  "\xF0\x9F\x8D\xBF",
  "\xF0\x9F\x95\x90",
  "\xF0\x9F\x91\xA4",
  "\xF0\x9F\x97\x93\xEF\xB8\x8F",
  "\xF0\x9F\x96\xA5\xEF\xB8\x8F",
  "\xF0\x9F\x93\xA6",
  "\xF0\x9F\xA5\xA4",
  "\xF0\x9F\x8D\x9C",
  "\xF0\x9F\x8D\x94",
  "\xF0\x9F\x8D\x9F",
  "\xF0\x9F\x8D\xA9",
  "\xF0\x9F\x8D\xAB",
  "\xF0\x9F\x8D\xAC",
  "\xF0\x9F\x8D\xAA",
  "\xF0\x9F\xA7\x8B",
  "\xF0\x9F\x8D\xB5",
  "\xF0\x9F\x8E\xAE",
  "\xF0\x9F\x96\xB1\xEF\xB8\x8F",
  "\xE2\x8C\xA8\xEF\xB8\x8F",
  "\xF0\x9F\x8E\xA7",
  "\xF0\x9F\x93\xB1",
  "\xF0\x9F\x92\xBB",
  "\xF0\x9F\x96\xA8\xEF\xB8\x8F",
  "\xF0\x9F\x94\x8B",
  "\xE2\x8F\xB0",
  "\xF0\x9F\x93\x85",
  "\xF0\x9F\x92\xB0",
  "\xF0\x9F\x92\xB5",
  "\xF0\x9F\xAA\x99",
  "\xE2\xAD\x90",
  "\xF0\x9F\x94\xA5",
  "\xE2\x9D\xA4\xEF\xB8\x8F",
  "\xE2\x9C\x85",
  "\xF0\x9F\x94\x94",
  "\xF0\x9F\x8D\x8E",
  "\xF0\x9F\x8D\x90",
  "\xF0\x9F\x8D\x8A",
  "\xF0\x9F\x8D\x8B",
  "\xF0\x9F\x8D\x89",
  "\xF0\x9F\x8D\x87",
  "\xF0\x9F\x8D\x93",
  "\xF0\x9F\xAB\x90",
  "\xF0\x9F\x8D\x92",
  "\xF0\x9F\x8D\x91",
  "\xF0\x9F\xA5\xAD",
  "\xF0\x9F\x8D\x8D",
  "\xF0\x9F\xA5\xA5",
  "\xF0\x9F\xA5\x9D",
  "\xF0\x9F\x8D\x85",
  "\xF0\x9F\xA5\x91",
  "\xF0\x9F\x8D\x86",
  "\xF0\x9F\xA5\x94",
  "\xF0\x9F\xA5\x95",
  "\xF0\x9F\x8C\xBD",
  "\xF0\x9F\x8C\xB6\xEF\xB8\x8F",
  "\xF0\x9F\xA5\x92",
  "\xF0\x9F\xA5\xAC",
  "\xF0\x9F\xA5\xA6",
  "\xF0\x9F\xA7\x84",
  "\xF0\x9F\xA7\x85",
  "\xF0\x9F\x8D\x84",
  "\xF0\x9F\xA5\x9C",
  "\xF0\x9F\x8D\x9E",
  "\xF0\x9F\xA5\x90",
  "\xF0\x9F\xA5\x96",
  "\xF0\x9F\xA5\xA8",
  "\xF0\x9F\xA7\x80",
  "\xF0\x9F\xA5\x9A",
  "\xF0\x9F\x8D\xB3",
  "\xF0\x9F\xA5\x9E",
  "\xF0\x9F\xA7\x87",
  "\xF0\x9F\xA5\x93",
  "\xF0\x9F\x8D\x97",
  "\xF0\x9F\x8D\x96",
  "\xF0\x9F\x8C\xAD",
  "\xF0\x9F\x8D\x95",
  "\xF0\x9F\xAB\x93",
  "\xF0\x9F\xA5\xAA",
  "\xF0\x9F\x8C\xAE",
  "\xF0\x9F\x8C\xAF",
  "\xF0\x9F\xA5\x97",
  "\xF0\x9F\x8D\xB2",
  "\xF0\x9F\xA5\xA3",
  "\xF0\x9F\x8D\x9D",
  "\xF0\x9F\x8D\x9C",
  "\xF0\x9F\x8D\xA3",
  "\xF0\x9F\x8D\xA4",
  "\xF0\x9F\x8D\xA6",
  "\xF0\x9F\x8D\xA7",
  "\xF0\x9F\x8D\xA8",
  "\xF0\x9F\x8D\xB0",
  "\xF0\x9F\x8E\x82",
  "\xF0\x9F\x8D\xAE",
  "\xF0\x9F\x8D\xAF",
  "\xF0\x9F\xA5\x9B",
  "\xF0\x9F\x8D\xBC",
  "\xF0\x9F\x8D\xB5",
  "\xF0\x9F\xA7\x83",
  "\xF0\x9F\xA5\xA4",
  "\xF0\x9F\xA7\x8B",
  "\xF0\x9F\x8D\xBA",
  "\xF0\x9F\x8D\xBB",
  "\xF0\x9F\xA5\x82",
  "\xF0\x9F\x8D\xB7",
  "\xF0\x9F\xA5\x83",
  "\xF0\x9F\x8D\xB8",
  "\xF0\x9F\x8D\xB9",
  "\xF0\x9F\xA7\x89",
  "\xF0\x9F\x8D\xBE",
};
static WNDPROC g_emojiOldProc[8]={}; static HWND g_emojiHwnd[8]={};
// v23: target pemilih emoji dicatat di subclass edit sendiri
// (WM_SETFOCUS/klik), bukan cuma EN_SETFOCUS ke parent ANSI, dan
// seleksi/kursor disimpan sebelum fokus pindah ke tombol grid.
// Akar v22 (Ade 14 Des 00:39: grid ada tapi klik emoji tidak
// nambah di kotak ikon): klik tombol grid merebut fokus dari
// kotak ikon, seleksi "semua" hasil EN_SETFOCUS hilang, dan kotak
// tujuan bisa tersembunyi sesudah dialog di-scroll ke grid --
// sisipan tidak kelihatan / tidak masuk ke kotak yang dimaksud.
static HWND g_emojiTarget=nullptr;
static DWORD g_emojiSel0=0, g_emojiSel1=0; static bool g_emojiSelValid=false;
static void emoji_record_target(HWND h,bool saveSel){
  if(g_emojiTarget!=h&&!saveSel) g_emojiSelValid=false; // v23 seleksi basi
  g_emojiTarget=h;
  if(g_sdlg) g_sdlg->hTagFocus=h;
  if(saveSel){
    DWORD a=0,b=0; SendMessageW(h,EM_GETSEL,(WPARAM)&a,(LPARAM)&b);
    g_emojiSel0=a; g_emojiSel1=b; g_emojiSelValid=true;
  }
}
static LRESULT CALLBACK emoji_edit_proc(HWND h,UINT m,WPARAM w,LPARAM l){
  WNDPROC old=nullptr;
  for(int i=0;i<8;i++) if(g_emojiHwnd[i]==h) old=g_emojiOldProc[i];
  if(m==WM_SETFOCUS) emoji_record_target(h,false);
  if(m==WM_KILLFOCUS) emoji_record_target(h,true);
  if(m==WM_PASTE){
    if(OpenClipboard(h)){
      std::wstring txt;
      HANDLE hd=GetClipboardData(CF_UNICODETEXT);
      if(hd){ const wchar_t* p=(const wchar_t*)GlobalLock(hd); if(p){ txt=p; GlobalUnlock(hd); } }
      if(txt.empty()){
        HANDLE ha=GetClipboardData(CF_TEXT);
        if(ha){ const char* p=(const char*)GlobalLock(ha);
          if(p){ std::string a=p; GlobalUnlock(ha);
            int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,a.c_str(),(int)a.size(),NULL,0);
            UINT cp=n>0?CP_UTF8:CP_ACP;
            n=MultiByteToWideChar(cp,0,a.c_str(),(int)a.size(),NULL,0);
            if(n>0){ txt.assign(n,L'\0'); MultiByteToWideChar(cp,0,a.c_str(),(int)a.size(),&txt[0],n); } } }
      }
      CloseClipboard();
      if(!txt.empty()){
        bool multi=(GetWindowLongW(h,GWL_STYLE)&ES_MULTILINE)!=0;
        std::wstring out;
        for(size_t i=0;i<txt.size();i++){
          if(txt[i]==L'\r'||txt[i]==L'\n'){
            if(!multi) continue;
            if(txt[i]==L'\r'&&i+1<txt.size()&&txt[i+1]==L'\n') i++;
            out+=L"\r\n";
          } else out+=txt[i];
        }
        SendMessageW(h,EM_REPLACESEL,TRUE,(LPARAM)out.c_str());
        return 0;
      }
    }
    // v23: clipboard gagal/kosong = serahkan ke proc lama
  }
  if(m==WM_UNICHAR && w==UNICODE_NOCHAR) return TRUE; // v23 dukung Unicode
  if(m==WM_UNICHAR && w!=UNICODE_NOCHAR){
    wchar_t buf[3]={0,0,0};
    if(w>=0x10000){ DWORD v=(DWORD)w-0x10000; buf[0]=(wchar_t)(0xD800+(v>>10)); buf[1]=(wchar_t)(0xDC00+(v&0x3FF)); }
    else buf[0]=(wchar_t)w;
    SendMessageW(h,EM_REPLACESEL,TRUE,(LPARAM)buf);
    return TRUE;
  }
  LRESULT r=old?CallWindowProcW(old,h,m,w,l):DefWindowProcW(h,m,w,l);
  // sesudah klik/ketik, kursor pindah: catat posisi terbaru buat grid
  if(m==WM_LBUTTONDOWN||m==WM_LBUTTONUP||m==WM_KEYUP) emoji_record_target(h,true);
  return r;
}
static void emoji_edit_install(HWND h){
  for(int i=0;i<8;i++) if(!g_emojiHwnd[i]){
    g_emojiHwnd[i]=h;
    g_emojiOldProc[i]=(WNDPROC)SetWindowLongPtrW(h,GWLP_WNDPROC,(LONG_PTR)emoji_edit_proc);
    return;
  }
}
static void emoji_edit_uninstall_all(){
  for(int i=0;i<8;i++){ g_emojiHwnd[i]=nullptr; g_emojiOldProc[i]=nullptr; }
  g_emojiTarget=nullptr; g_emojiSelValid=false;
}
// v24: grid emoji di BAWAH tab Tagihan sekarang KHUSUS daftar
// lambang (sisip di kursor tersimpan, mis. sesudah "Kopi=";
// belum ada kursor lambang = sisip di akhir daftar). Akar laporan
// Ade 14 Des 01:02 (susu masuk daftar lambang tapi kotak ikon
// tidak berubah): jalur lama bergantung kotak terakhir diklik/
// fokus, jadi emoji selalu masuk ke kotak terakhir itu (daftar
// lambang), bukan ke kotak ikon yang dimaksud -- dan kotak ikon
// harus di-scroll pergi buat mencapai grid. Kotak ikon sekarang
// punya tombol Pilih sendiri di sebelahnya (popup, target
// eksplisit, SetWindowText langsung) di bawah.
static void emoji_insert_pick(int idx){
  SetDlg* d=g_sdlg;
  if(!d||idx<0||idx>=EMOJI_PICK_N) return;
  HWND tgt=d->hTagLambang;
  if(!tgt||!IsWindow(tgt)) return;
  std::wstring em=utf8_to_w(EMOJI_PICK[idx]);
  if(g_emojiSelValid&&g_emojiTarget==tgt)
    SendMessageW(tgt,EM_SETSEL,g_emojiSel0,g_emojiSel1);
  else {
    int n=GetWindowTextLengthW(tgt);
    SendMessageW(tgt,EM_SETSEL,n,n);
  }
  SendMessageW(tgt,EM_REPLACESEL,TRUE,(LPARAM)em.c_str());
  DWORD a=0,b=0; SendMessageW(tgt,EM_GETSEL,(WPARAM)&a,(LPARAM)&b);
  g_emojiSel0=a; g_emojiSel1=b; g_emojiSelValid=true;
  g_emojiTarget=tgt; d->hTagFocus=tgt;
  if(d->baseReady){
    for(int j=0;j<d->tabN[7];j++) if(d->tabCtl[7][j]==tgt){
      RECT r=d->tabBase[7][j]; int hh=(int)(r.bottom-r.top);
      int y=(int)r.top-d->scrollY;
      if(y<d->viewTop) d->scrollY=(int)r.top-d->viewTop;
      else if(y+hh>d->viewBot) d->scrollY=(int)r.bottom-d->viewBot;
      setdlg_apply_scroll(d);
      break;
    }
  }
  ShowWindow(tgt,SW_SHOW);
  SetFocus(tgt);
  SendMessageW(tgt,EM_SETSEL,g_emojiSel1,g_emojiSel1);
  SendMessageW(tgt,EM_SCROLLCARET,0,0);
}
// v23: tombol grid tidak boleh merebut fokus (MA_NOACTIVATE) dan
// kliknya ditangani langsung di WM_LBUTTONDOWN, jadi seleksi/
// kursor kotak tujuan tidak hilang sebelum emoji dimasukkan.
static WNDPROC g_emojiBtnOld[EMOJI_PICK_N]={};
static HWND g_emojiBtnHwnd[EMOJI_PICK_N]={};
static LRESULT CALLBACK emoji_btn_proc(HWND h,UINT m,WPARAM w,LPARAM l){
  int idx=-1; WNDPROC old=nullptr;
  for(int i=0;i<EMOJI_PICK_N;i++)
    if(g_emojiBtnHwnd[i]==h){ idx=i; old=g_emojiBtnOld[i]; }
  if(m==WM_MOUSEACTIVATE) return MA_NOACTIVATE;
  if(m==WM_LBUTTONDOWN){ if(idx>=0) emoji_insert_pick(idx); return 0; }
  if(m==WM_LBUTTONUP) return 0;
  if(m==WM_KEYDOWN&&(w==VK_SPACE||w==VK_RETURN)){
    if(idx>=0) emoji_insert_pick(idx); return 0;
  }
  return old?CallWindowProcW(old,h,m,w,l):DefWindowProcW(h,m,w,l);
}
static void emoji_btn_install(HWND h,int idx){
  if(idx<0||idx>=EMOJI_PICK_N) return;
  g_emojiBtnHwnd[idx]=h;
  g_emojiBtnOld[idx]=(WNDPROC)SetWindowLongPtrW(h,GWLP_WNDPROC,(LONG_PTR)emoji_btn_proc);
}
static void emoji_btn_uninstall_all(){
  for(int i=0;i<EMOJI_PICK_N;i++){ g_emojiBtnHwnd[i]=nullptr; g_emojiBtnOld[i]=nullptr; }
}
// v24: popup Pilih emoji per kotak ikon. Tombol Pilih di sebelah
// kotak Ikon orang/kalender/komputer/barang lain membuka popup
// ini dengan TARGET EKSPLISIT kotak itu; klik emoji langsung
// SetWindowTextW ke kotak tersebut (isi lama diganti), popup
// tutup, fokus balik ke kotak. Tidak bergantung fokus terakhir,
// tidak perlu scroll dialog ke grid bawah.
#define EMOJI_POP_BTN0 1000
#define EMOJI_POP_CLEAR 1100
#define EMOJI_POP_CANCEL 1101
struct EmojiPop {
  HWND hwnd=nullptr, target=nullptr, owner=nullptr;
  bool done=false;
  // v24 scroll: 111 emoji tidak muat sekali tampil di 1366x768
  // scaling 125%, jadi area tombol di-scroll (wheel + scrollbar),
  // tombol Kosongkan/Batal tetap nempel di bawah.
  HWND btns[EMOJI_PICK_N]={};
  bool insert=false; // v25 sisip di kursor daftar lambang (bukan ganti isi kotak)
  int bw=40,bh=38,gap=4,cols=6,rows=0;
  int scrollY=0, wheelAcc=0, viewH=0, contentH=0;
};
static EmojiPop* g_emojiPop=nullptr;
static void emoji_pop_apply_scroll(EmojiPop* p){
  if(!p||!p->hwnd) return;
  int maxS=p->contentH-p->viewH; if(maxS<0) maxS=0;
  if(p->scrollY>maxS) p->scrollY=maxS;
  if(p->scrollY<0) p->scrollY=0;
  // v25 repaint bersih sama dialog Pengaturan: sembunyikan yang
  // keluar area, NOCOPYBITS, clip tombol kepotong tepi/footer,
  // erase parent+anak (dulu gambar lama bisa berbayang).
  for(int i=0;i<EMOJI_PICK_N;i++){
    if(!p->btns[i]) continue;
    int row=i/p->cols;
    int y=p->gap+row*(p->bh+p->gap)-p->scrollY;
    if(!(y+p->bh>0&&y<p->viewH)) ShowWindow(p->btns[i],SW_HIDE);
  }
  for(int i=0;i<EMOJI_PICK_N;i++){
    if(!p->btns[i]) continue;
    int col=i%p->cols, row=i/p->cols;
    int x=p->gap+col*(p->bw+p->gap);
    int y=p->gap+row*(p->bh+p->gap)-p->scrollY;
    if(!(y+p->bh>0&&y<p->viewH)) continue;
    int clipTop=-y; if(clipTop<0) clipTop=0;
    int clipBot=p->viewH-y; if(clipBot>p->bh) clipBot=p->bh;
    if(clipTop>0||clipBot<p->bh){
      HRGN rgn=CreateRectRgn(0,clipTop,p->bw,clipBot);
      if(rgn) SetWindowRgn(p->btns[i],rgn,FALSE);
    } else SetWindowRgn(p->btns[i],NULL,FALSE);
    SetWindowPos(p->btns[i],NULL,x,y,p->bw,p->bh,
      SWP_NOZORDER|SWP_NOACTIVATE|SWP_SHOWWINDOW|SWP_NOCOPYBITS);
  }
  SCROLLINFO si; si.cbSize=sizeof(si);
  si.fMask=SIF_RANGE|SIF_PAGE|SIF_POS;
  si.nMin=0; si.nMax=p->contentH; si.nPage=(UINT)p->viewH; si.nPos=p->scrollY;
  SetScrollInfo(p->hwnd,SB_VERT,&si,TRUE);
  ShowScrollBar(p->hwnd,SB_VERT,maxS>0);
  RedrawWindow(p->hwnd,NULL,NULL,
    RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN|RDW_UPDATENOW);
}
static LRESULT CALLBACK EmojiPopProc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam){
  EmojiPop* p=g_emojiPop;
  switch(msg){
  case WM_COMMAND: {
    int id=LOWORD(wParam);
    if(p && id>=EMOJI_POP_BTN0 && id<EMOJI_POP_BTN0+EMOJI_PICK_N){
      std::wstring em=utf8_to_w(EMOJI_PICK[id-EMOJI_POP_BTN0]);
      if(p->target && IsWindow(p->target)){
        if(p->insert){
          // v25 sisip di kursor daftar lambang tersimpan (mis.
          // sesudah "Kopi="); belum ada kursor = di akhir daftar
          if(g_emojiSelValid&&g_emojiTarget==p->target)
            SendMessageW(p->target,EM_SETSEL,g_emojiSel0,g_emojiSel1);
          else { int n=GetWindowTextLengthW(p->target);
                 SendMessageW(p->target,EM_SETSEL,n,n); }
          SendMessageW(p->target,EM_REPLACESEL,TRUE,(LPARAM)em.c_str());
          DWORD a=0,b=0; SendMessageW(p->target,EM_GETSEL,(WPARAM)&a,(LPARAM)&b);
          g_emojiSel0=a; g_emojiSel1=b; g_emojiSelValid=true;
          g_emojiTarget=p->target;
        } else {
          SetWindowTextW(p->target,em.c_str()); // ganti isi kotak ikon
          SendMessageW(p->target,EM_SETSEL,0,-1);
        }
      }
      p->done=true; DestroyWindow(hwnd); return 0;
    }
    if(p && id==EMOJI_POP_CLEAR){
      if(p->target && IsWindow(p->target)) SetWindowTextW(p->target,L"");
      p->done=true; DestroyWindow(hwnd); return 0;
    }
    if(id==EMOJI_POP_CANCEL || id==IDCANCEL){
      if(p) p->done=true;
      DestroyWindow(hwnd); return 0;
    }
    break;
  }
  case WM_MOUSEWHEEL: {
    if(p){
      int delta=(short)HIWORD(wParam);
      p->wheelAcc+=delta;
      int steps=p->wheelAcc/120;
      p->wheelAcc-=steps*120;
      if(steps){ p->scrollY-=steps*(p->bh+p->gap); emoji_pop_apply_scroll(p); }
    }
    return 0;
  }
  case WM_VSCROLL: {
    if(p){
      int line=p->bh+p->gap;
      switch(LOWORD(wParam)){
      case SB_LINEUP:   p->scrollY-=line; break;
      case SB_LINEDOWN: p->scrollY+=line; break;
      case SB_PAGEUP:   p->scrollY-=p->viewH; break;
      case SB_PAGEDOWN: p->scrollY+=p->viewH; break;
      case SB_TOP:      p->scrollY=0; break;
      case SB_BOTTOM:   p->scrollY=p->contentH; break;
      case SB_THUMBTRACK: case SB_THUMBPOSITION: {
        SCROLLINFO si; si.cbSize=sizeof(si); si.fMask=SIF_TRACKPOS;
        GetScrollInfo(hwnd,SB_VERT,&si);
        p->scrollY=si.nTrackPos; break;
      }
      }
      emoji_pop_apply_scroll(p);
    }
    return 0;
  }
  case WM_KEYDOWN:
    if(wParam==VK_ESCAPE){ if(p) p->done=true; DestroyWindow(hwnd); return 0; }
    if(p&&(wParam==VK_PRIOR||wParam==VK_NEXT||wParam==VK_HOME||wParam==VK_END)){
      if(wParam==VK_PRIOR) p->scrollY-=p->viewH;
      if(wParam==VK_NEXT)  p->scrollY+=p->viewH;
      if(wParam==VK_HOME)  p->scrollY=0;
      if(wParam==VK_END)   p->scrollY=p->contentH;
      emoji_pop_apply_scroll(p); return 0;
    }
    break;
  case WM_CLOSE:
    if(p) p->done=true;
    DestroyWindow(hwnd); return 0;
  case WM_DESTROY:
    if(p) p->done=true;
    return 0;
  }
  return DefWindowProcW(hwnd,msg,wParam,lParam);
}
static void emoji_pick_popup(SetDlg* d,HWND target,HWND anchor,const wchar_t* title,bool insert=false){
  if(!d||!target||!IsWindow(target)||!IsWindowEnabled(target)) return;
  static bool reg=false;
  if(!reg){
    WNDCLASSW wc={}; wc.lpfnWndProc=EmojiPopProc;
    wc.hInstance=GetModuleHandleW(NULL);
    wc.hCursor=LoadCursor(NULL,IDC_ARROW);
    wc.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1);
    wc.lpszClassName=L"GameMenuEmojiPop";
    RegisterClassW(&wc); reg=true;
  }
  double sc=d->dpiScale>0?d->dpiScale:1.0;
  int bw=(int)(40*sc+0.5), bh=(int)(38*sc+0.5), gap=(int)(4*sc+0.5);
  int cols=6, rows=(EMOJI_PICK_N+cols-1)/cols;
  int contentH=gap+rows*(bh+gap);
  int footerH=(int)(40*sc+0.5);
  // v24: tinggi popup dibatasi area kerja monitor (1366x768
  // scaling 125% tidak kepotong); sisa emoji di-scroll.
  RECT work={0,0,1024,768};
  HMONITOR mon=MonitorFromWindow(d->hwnd,MONITOR_DEFAULTTONEAREST);
  MONITORINFO mi; mi.cbSize=sizeof(mi);
  if(mon&&GetMonitorInfo(mon,&mi)) work=mi.rcWork;
  int maxClientH=(int)((work.bottom-work.top)*0.85);
  int viewH=contentH;
  if(viewH+footerH>maxClientH) viewH=maxClientH-footerH;
  if(viewH<bh+gap) viewH=bh+gap;
  int cw=gap+cols*(bw+gap), ch=viewH+footerH;
  RECT wr={0,0,cw,ch};
  AdjustWindowRect(&wr,WS_POPUP|WS_CAPTION|WS_SYSMENU|WS_VSCROLL,FALSE);
  int ww=wr.right-wr.left, wh=wr.bottom-wr.top;
  RECT ar; GetWindowRect(anchor?anchor:target,&ar);
  int x=ar.right-ww, y=ar.bottom+(int)(2*sc+0.5);
  if(x<work.left) x=work.left;
  if(x+ww>work.right) x=work.right-ww;
  if(y+wh>work.bottom) y=ar.top-wh-(int)(2*sc+0.5);
  if(y<work.top) y=work.top;
  EmojiPop pop; pop.target=target; pop.owner=d->hwnd; pop.insert=insert;
  pop.bw=bw; pop.bh=bh; pop.gap=gap; pop.cols=cols; pop.rows=rows;
  pop.viewH=viewH; pop.contentH=contentH;
  g_emojiPop=&pop;
  HWND hwnd=CreateWindowExW(WS_EX_TOPMOST,L"GameMenuEmojiPop",title,
    WS_POPUP|WS_CAPTION|WS_SYSMENU|WS_VSCROLL|WS_CLIPCHILDREN,
    x,y,ww,wh,d->hwnd,NULL,GetModuleHandleW(NULL),NULL);
  if(!hwnd){ g_emojiPop=nullptr; return; }
  pop.hwnd=hwnd;
  for(int i=0;i<EMOJI_PICK_N;i++){
    int col=i%cols, row=i/cols;
    HWND b=CreateWindowW(L"BUTTON",utf8_to_w(EMOJI_PICK[i]).c_str(),
      WS_VISIBLE|WS_CHILD|BS_PUSHBUTTON|WS_TABSTOP,
      gap+col*(bw+gap),gap+row*(bh+gap),bw,bh,
      hwnd,(HMENU)(INT_PTR)(EMOJI_POP_BTN0+i),NULL,NULL);
    pop.btns[i]=b;
    if(d->hEmojiFont) SendMessageW(b,WM_SETFONT,(WPARAM)d->hEmojiFont,TRUE);
  }
  int by=viewH+(int)(5*sc+0.5); // footer tetap, tidak ikut scroll
  HWND hClear=CreateWindowW(L"BUTTON",L"Kosongkan",
    WS_VISIBLE|WS_CHILD|BS_PUSHBUTTON|WS_TABSTOP,
    gap,by,(int)(110*sc+0.5),(int)(30*sc+0.5),
    hwnd,(HMENU)(INT_PTR)EMOJI_POP_CLEAR,NULL,NULL);
  HWND hCancel=CreateWindowW(L"BUTTON",L"Batal",
    WS_VISIBLE|WS_CHILD|BS_PUSHBUTTON|WS_TABSTOP,
    cw-gap-(int)(90*sc+0.5),by,(int)(90*sc+0.5),(int)(30*sc+0.5),
    hwnd,(HMENU)(INT_PTR)EMOJI_POP_CANCEL,NULL,NULL);
  if(insert) ShowWindow(hClear,SW_HIDE); // Kosongkan menghapus seluruh daftar lambang, jangan
  if(d->hFontScaled){
    SendMessageW(hClear,WM_SETFONT,(WPARAM)d->hFontScaled,TRUE);
    SendMessageW(hCancel,WM_SETFONT,(WPARAM)d->hFontScaled,TRUE);
  }
  emoji_pop_apply_scroll(&pop);
  EnableWindow(d->hwnd,FALSE);
  ShowWindow(hwnd,SW_SHOW);
  SetForegroundWindow(hwnd);
  MSG m;
  while(!pop.done && GetMessageW(&m,NULL,0,0)){
    if(m.message==WM_KEYDOWN && m.wParam==VK_ESCAPE &&
       (m.hwnd==hwnd || IsChild(hwnd,m.hwnd))){
      pop.done=true; DestroyWindow(hwnd); break;
    }
    // v24: wheel di atas tombol emoji diteruskan ke popup (scroll)
    if(m.message==WM_MOUSEWHEEL && m.hwnd && m.hwnd!=hwnd &&
       IsChild(hwnd,m.hwnd)){
      SendMessageW(hwnd,WM_MOUSEWHEEL,m.wParam,m.lParam); continue;
    }
    if(IsDialogMessageW(hwnd,&m)) continue;
    TranslateMessage(&m);
    DispatchMessageW(&m);
  }
  if(IsWindow(hwnd)) DestroyWindow(hwnd);
  g_emojiPop=nullptr;
  EnableWindow(d->hwnd,TRUE);
  if(IsWindow(target)){ SetFocus(target);
    if(insert&&g_emojiSelValid&&g_emojiTarget==target){
      SendMessageW(target,EM_SETSEL,g_emojiSel1,g_emojiSel1);
      SendMessageW(target,EM_SCROLLCARET,0,0);
    } }
  SetForegroundWindow(d->hwnd);
  if(IsWindow(target)){
    g_emojiTarget=target; d->hTagFocus=target;
    SetFocus(target);
    SendMessageW(target,EM_SETSEL,0,-1);
  }
}
static bool set_validate(SetDlg* d){
#if GM_IS_CLIENT
  // v43: yang divalidasi di sini (token/redirect/port) semua
  // tab server, tidak tampil di client -- jangan sampai nilai
  // lokal basi menghalangi Simpan tampilan client.
  (void)d; return true;
#endif
  // v23: nilai tidak sah ditolak sebelum dialog tutup, bukan diam-diam
  std::string tok=dlg_text(d->hToken), cid=dlg_text(d->hChatId);
  trim_str(tok); trim_str(cid);
  if(!dlg_check(d->hTokenDel)){
    if(!tok.empty()&&tok.find('*')==std::string::npos&&
       (tok.find(':')==std::string::npos||tok.find(' ')!=std::string::npos)){
      MessageBoxA(d->hwnd,"Token Telegram tidak sah (harus ada tanda : dan tanpa spasi).","Pengaturan",MB_OK|MB_ICONWARNING);
      return false; }
    if(!cid.empty()&&cid.find('*')==std::string::npos){
      size_t a=(cid[0]=='-')?1:0; bool ok=cid.size()>a;
      for(size_t i=a;i<cid.size();i++) if(cid[i]<'0'||cid[i]>'9') ok=false;
      if(!ok){ MessageBoxA(d->hwnd,"Chat ID harus angka (boleh diawali -).","Pengaturan",MB_OK|MB_ICONWARNING); return false; } }
  }
  { std::string r=dlg_text(d->hRedirect); trim_str(r);
    if(!r.empty()&&r.rfind("http://",0)!=0&&r.rfind("https://",0)!=0){
      MessageBoxA(d->hwnd,"Redirect harus diawali http:// atau https:// (atau kosongkan).","Pengaturan",MB_OK|MB_ICONWARNING);
      return false; } }
  { std::string k=dlg_text(d->hKata);
    int n=0; size_t a=0; bool panjang=false;
    while(a<=k.size()){ size_t e=k.find('\n',a);
      std::string ln=k.substr(a,e==std::string::npos?std::string::npos:e-a);
      trim_str(ln); if(!ln.empty()&&ln[0]!='#'){ n++; if(ln.size()>63) panjang=true; }
      if(e==std::string::npos)break; a=e+1; }
    if(panjang||n>600)
      MessageBoxA(d->hwnd,"Kata blokir: yang lebih dari 63 huruf terpotong, maksimal 600 kata yang dipakai.","Pengaturan",MB_OK|MB_ICONWARNING); }
  int p=atoi(dlg_text(d->hPort).c_str()), ip2=atoi(dlg_text(d->hInboxPort).c_str());
  if(p>=1&&p<=65535&&ip2>=1&&ip2<=65535&&p==ip2){
    MessageBoxA(d->hwnd,"Port GameMenu dan port inbox chat tidak boleh sama.","Pengaturan",MB_OK|MB_ICONWARNING);
    return false; }
  return true;
}
static void set_save_extra(SetDlg* d){
  bool wasLocked=cfg_is_locked(); if(wasLocked) cfg_lock_apply(false);
  std::string judul=dlg_text(d->hJudul); trim_str(judul);
  if(judul.size()>200) judul=judul.substr(0,200);
  g_judul=judul.empty()?"GameMenu+":judul; update_display_title(); SetWindowTextA(g_hwnd,g_displayTitle.c_str());
#if GM_IS_CLIENT
  // v43 audit simpan client: HANYA judul (tab Tampilan) yang
  // ditulis jalur ini (lewat save_tampilan sesudahnya).
  // Semua di bawah milik server/global dan TIDAK tampil di
  // client: harga/pengumuman/teks-berjalan, daftar/kecuali
  // 1-game, kata-blokir + proteksi, kategori, jaringan
  // (server.txt/port/inbox/nama-pc/pc-nama), telegram token+
  // Chat ID, nama operator, call-interval, tagihan/lambang,
  // barang, utang-path, covers-path. Simpan client tidak
  // boleh menulis ulang file itu dari nilai lokal basi
  // (termasuk remove nama-pc.txt kalau kotak kosong).
  if(wasLocked) cfg_lock_apply(true,false);
  return;
#endif
#if GM_IS_SERVER
  // v23: harga/pengumuman/daftar/kecuali milik server; client tidak
  // menulis file lokalnya (bisa mengalahkan default kalau jadi server)
  cfg_write_any("harga.txt",dlg_text_utf8(d->hHarga)); cfg_write_any("pengumuman.txt",dlg_text_utf8(d->hUmumTxt)); cfg_write_any("teks-berjalan.txt",dlg_text_utf8(d->hTickerTxt)); // v32
  cfg_write_any("daftar-game.txt",dlg_text(d->hDaftarGame)); cfg_write_any("kecuali-1game.txt",dlg_text(d->hKecuali));
  gameexe_load(); except1_load(); // penjaga 1-game server langsung pakai daftar baru
#endif
  cfg_write_any("kata-blokir.txt",dlg_text(d->hKata)); kata_blokir_tambahan_hapus(); // v30 satu file
  { std::string r=dlg_text(d->hRedirect); trim_str(r); strncpy(g_protRedirect,r.c_str(),sizeof(g_protRedirect)-1); g_protRedirect[sizeof(g_protRedirect)-1]=0; g_protKill=dlg_check(d->hKill)?1:0;
    char buf[768]; snprintf(buf,sizeof(buf),"aktif=%d\nredirect=%s\nkill=%d\n",g_protActive,g_protRedirect,g_protKill); cfg_write_any("proteksi.txt",buf); }
  // v26: kotak Barang Tagihan tab Database DIHAPUS (Ade: sudah ada
  // di tab Tagihan, ngapain lagi di situ). Simpan Pengaturan dari
  // tab Database TIDAK menulis/menimpa barang.txt lagi; nama barang
  // baru dari daftar lambang tab Tagihan digabung di bawah (yang
  // lama tidak hilang). Hapus/ubah nama barang tetap lewat dialog
  // Daftar Barang di jendela Tagihan server.
#if GM_IS_SERVER
  // v17: akun diubah lewat form (tombol Tambah/Simpan/Hapus), bukan teks mentah.
  { // kategori: rename urutan sama; baris ekstra = kategori baru (kategori.txt)
    std::string old=d->origKategori, nw=dlg_text(d->hKategori);
    auto lines=[](std::string t){ std::vector<std::string> v; size_t a=0; while(a<=t.size()){size_t e=t.find('\n',a); std::string r=t.substr(a,e==std::string::npos?std::string::npos:e-a); trim_str(r); if(!r.empty())v.push_back(r); if(e==std::string::npos)break; a=e+1;} return v; };
    auto ov=lines(old), nv=lines(nw);
    // v18: pilihan baku ikut diganti nama / ditambah, tanpa dobel
    auto pilihan=kategori_pilihan_load(true); bool pilihanBerubah=false;
    if(nv.size()<ov.size()){
      MessageBoxA(d->hwnd,"Baris kategori berkurang, kategori tidak diubah biar tidak salah sasaran. Hapus pilihan lewat tombol Hapus Pilihan.","Pengaturan",MB_OK|MB_ICONWARNING);
    }
    if(nv.size()==ov.size()){
      // v23 audit: validasi dulu (bawaan/duplikat/target ada ditolak),
      // rename dua fase nama sementara + DbLock + cek hasil DB,
      // tukar baris Action<->Sport tidak lagi menggabung semua game
      struct Ren{std::string dari,ke;}; std::vector<Ren> rens; bool batal=false;
      for(size_t i=0;i<ov.size()&&!batal;i++) if(!kategori_sama(ov[i],nv[i])){
        if(kategori_sama(ov[i],"All Game")||kategori_sama(ov[i],"Online Game")||kategori_sama(ov[i],"Offline Game")||
           kategori_sama(nv[i],"All Game")||kategori_sama(nv[i],"Online Game")||kategori_sama(nv[i],"Offline Game")){
          MessageBoxA(d->hwnd,"Kategori bawaan Online/Offline/All Game tidak bisa diganti nama.","Pengaturan",MB_OK|MB_ICONWARNING); batal=true; break; }
        for(size_t j=0;j<nv.size();j++) if(j!=i&&kategori_sama(nv[j],nv[i])){
          MessageBoxA(d->hwnd,("Nama kategori \""+nv[i]+"\" sudah ada, rename dibatalkan biar game tidak nyatu.").c_str(),"Pengaturan",MB_OK|MB_ICONWARNING); batal=true; break; }
        if(!batal) rens.push_back({ov[i],nv[i]});
      }
      if(!batal&&!rens.empty()){
        bool dbOk=true;
        if(g_db){ DbLock _lk;
          auto upd=[&](const std::string& ke,const std::string& dari){
            sqlite3_stmt* st=nullptr;
            if(sqlite3_prepare_v2(g_db,"UPDATE games SET category=? WHERE category=?",-1,&st,nullptr)!=SQLITE_OK) return false;
            sqlite3_bind_text(st,1,ke.c_str(),-1,SQLITE_TRANSIENT);
            sqlite3_bind_text(st,2,dari.c_str(),-1,SQLITE_TRANSIENT);
            int rc=sqlite3_step(st); sqlite3_finalize(st);
            return rc==SQLITE_DONE; };
          for(size_t i=0;i<rens.size()&&dbOk;i++)
            dbOk=upd("__gm_rename_"+std::to_string(i)+"__",rens[i].dari);
          for(size_t i=0;i<rens.size()&&dbOk;i++)
            dbOk=upd(rens[i].ke,"__gm_rename_"+std::to_string(i)+"__");
        }
        if(!dbOk) MessageBoxA(d->hwnd,"Gagal menyimpan rename kategori ke database.","Pengaturan",MB_OK|MB_ICONWARNING);
        else {
          for(auto &r:rens){
            for(auto &g:g_games) if(kategori_sama(g.cat,r.dari)) g.cat=r.ke;
            for(auto &c:pilihan) if(kategori_sama(c,r.dari)){ c=r.ke; pilihanBerubah=true; }
          }
          d->origKategori=nw;
        }
      }
    }
    if(nv.size()>ov.size()) for(size_t i=ov.size();i<nv.size();i++){
      if(kategori_sama(nv[i],"All Game")||kategori_sama(nv[i],"Online Game")||kategori_sama(nv[i],"Offline Game")) continue;
      bool ada=false; for(auto &c:pilihan) if(kategori_sama(c,nv[i])) ada=true;
      if(!ada){ pilihan.push_back(nv[i]); pilihanBerubah=true; }
    }
    if(pilihanBerubah) kategori_pilihan_save(pilihan);
    fill_categories();
  }
#endif
  { // v23 audit: mode peran dipaksa exe server/client, kotak cuma
    // tampilan; mode.txt tidak ditulis (format lama nama komputer aman)
    std::string ip=dlg_text(d->hServerIp); trim_str(ip);
    if(!ip.empty()){g_serverHost=ip; cfg_write_any("server.txt",ip+"\n",true);}
    else MessageBoxA(d->hwnd,"IP server kosong, IP lama tetap dipakai.","Pengaturan",MB_OK|MB_ICONWARNING);
    int p=atoi(dlg_text(d->hPort).c_str());
    if(p>=1&&p<=65535) g_serverPort=p;
    else MessageBoxA(d->hwnd,"Port GameMenu harus 1-65535, port lama tetap dipakai.","Pengaturan",MB_OK|MB_ICONWARNING);
    int ip2=atoi(dlg_text(d->hInboxPort).c_str());
    if(ip2>=1&&ip2<=65535){ char b[32]; snprintf(b,sizeof(b),"%d\n",ip2); cfg_write_any("inbox-port.txt",b,true); }
    else MessageBoxA(d->hwnd,"Port inbox chat harus 1-65535, port lama tetap dipakai.","Pengaturan",MB_OK|MB_ICONWARNING);
    std::string npc=dlg_text(d->hNamaPc); trim_str(npc);
    if(!npc.empty()&&npc[0]!=';') cfg_write_any("nama-pc.txt",npc+"\n",true);
    else remove((std::string(g_exeDir)+"\\nama-pc.txt").c_str()); // kosong = nama komputer
#if GM_IS_SERVER
    cfg_write_any("pc-nama.txt",dlg_text(d->hPcNama));
    { // chat membaca pc-nama di folder file Tagihan: salin ke sana juga
      std::string up=dlg_text_utf8(d->hUtangPath); trim_str(up);
      if(!up.empty()){ size_t sl=up.find_last_of("\\/");
        if(sl!=std::string::npos){ std::string dir=up.substr(0,sl);
          std::string tujuan=(dir.size()>2&&dir[1]==':')?dir+"\\pc-nama.txt"
                             :std::string(g_exeDir)+"\\"+dir+"\\pc-nama.txt";
          FILE* f=fopen(tujuan.c_str(),"wb");
          if(f){ std::string isi=dlg_text(d->hPcNama);
            for(char c:isi){ if(c=='\n')fputs("\r\n",f); else if(c!='\r')fputc(c,f); }
            fclose(f); } } } }
#endif
    std::string tok=dlg_text(d->hToken), cid=dlg_text(d->hChatId); trim_str(tok); trim_str(cid);
    if(dlg_check(d->hTokenDel)){ tok=""; cid=""; }
    else {
      if(tok.empty()||tok.find('*')!=std::string::npos) tok=d->origToken;
      if(cid.empty()||cid.find('*')!=std::string::npos) cid=d->origChatId;
    }
    { std::string wtok=tok,wcid=cid;
      // v47 GUARD: token valid di disk tidak boleh ditimpa kosong/
      // invalid dari dialog (origToken kosong karena file tidak
      // terbaca saat dialog dibuka -> Simpan mengosongkan
      // telegram.txt -> poll server mati, /utang tidak dibalas).
      // Hapus token hanya lewat checkbox Hapus token.
      if(!dlg_check(d->hTokenDel)){
        std::string disk=cfg_read_exe("telegram.txt");
        std::string dtok=scramble_dec(cfg_line_n(disk,0));
        std::string dcid=scramble_dec(cfg_line_n(disk,1));
        bool tokOk=tok.find(':')!=std::string::npos&&tok.find(' ')==std::string::npos;
        bool cidOk=!cid.empty()&&cid.find_first_not_of("-0123456789")==std::string::npos;
        if(!tokOk&&dtok.find(':')!=std::string::npos){ tok=dtok; wtok=tok; }
        if(!cidOk&&!dcid.empty()&&dcid.find_first_not_of("-0123456789")==std::string::npos){ cid=dcid; wcid=cid; }
      }
      if(d->origEnc&&!cfg_is_locked()&&!tok.empty()){ wtok=scramble_enc(tok); wcid=cid.empty()?cid:scramble_enc(cid); }
      cfg_write_any("telegram.txt",wtok+"\n"+wcid+"\n",true); }
    d->origToken=tok; d->origChatId=cid;
    std::string op=dlg_text_utf8(d->hOperator); trim_str(op);
    cfg_write_any("nama-operator.txt",op.empty()?std::string(""):op+"\n",true);
    { std::string civ=dlg_text(d->hCallInt); trim_str(civ);
      bool angka=!civ.empty(); for(char c:civ) if(c<'0'||c>'9') angka=false;
      int ci=angka?atoi(civ.c_str()):0;
      if(!angka||ci<3||ci>30)
        MessageBoxA(d->hwnd,"Interval panggilan harus angka 3-30, nilai lama tetap dipakai.","Pengaturan",MB_OK|MB_ICONWARNING);
      else { char b[32]; snprintf(b,sizeof(b),"%d\n",ci);
        cfg_write_any("call-interval.txt",b,true); SetWindowTextA(d->hCallInt,b); } }
  }
  { std::string t="format="; t+=dlg_check(d->hTagFmt0)?"ringkas\n":"detail\n";
    t+="lambang_barang="+std::string(dlg_check(d->hTagIcon)?"1\n":"0\n");
    t+="lambang_tanggal="+std::string(dlg_check(d->hTagDate)?"1\n":"0\n");
    t+="lambang_pc="+std::string(dlg_check(d->hTagPc)?"1\n":"0\n");
    { std::string e;
      e=dlg_text_utf8(d->hTagEmojiOrang); trim_str(e); t+="emoji_orang="+e+"\n";
      e=dlg_text_utf8(d->hTagEmojiTgl);   trim_str(e); t+="emoji_tanggal="+e+"\n";
      e=dlg_text_utf8(d->hTagEmojiPc);    trim_str(e); t+="emoji_pc="+e+"\n";
      e=dlg_text_utf8(d->hTagEmojiLain);  trim_str(e); t+="emoji_barang_lain="+e+"\n";
    }
    // v34: simpan = gabung isi kotak + nama lama di dua salinan
    // tagihan.txt dedup, Billing default selalu ada. Nama yang
    // ada di kotak awal dialog tapi dihapus Ade dihormati
    // (kecuali Billing); nama lama yang kelewat dari kotak
    // karena salinan basi tidak hilang lagi.
    std::vector<std::pair<std::string,std::string>> lambGab;
    std::vector<std::string> lambHapus; // v35 dihapus sengaja di kotak
    { std::vector<std::pair<std::string,std::string>> kotak, awal;
      lambang_parse_into(dlg_text_utf8(d->hTagLambang),kotak);
      lambang_parse_into(d->origLambang,awal);
      auto diKotak=[&](const std::string& k){
        for(auto &p:kotak) if(_stricmp(p.first.c_str(),k.c_str())==0) return true;
        return false; };
      auto diAwal=[&](const std::string& k){
        for(auto &p:awal) if(_stricmp(p.first.c_str(),k.c_str())==0) return true;
        return false; };
      for(auto &p:lambang_disk_gabung()){
        if(diKotak(p.first)) continue;          // nilai kotak menang
        if(diAwal(p.first)&&_stricmp(p.first.c_str(),"Billing")!=0){
          lambHapus.push_back(p.first);
          continue; }                            // dihapus sengaja
        lambGab.push_back(p);                    // nama lama dipertahankan
      }
      for(auto &p:kotak){
        bool ada=false;
        for(auto &q:lambGab) if(_stricmp(q.first.c_str(),p.first.c_str())==0){
          q.second=p.second; ada=true; break; }
        if(!ada) lambGab.push_back(p);
      }
      bool adaBilling=false;
      for(auto &p:lambGab) if(_stricmp(p.first.c_str(),"Billing")==0) adaBilling=true;
      if(!adaBilling) lambGab.insert(lambGab.begin(),{"Billing","\xF0\x9F\x95\x90"});
      t+=lambang_lines(lambGab);
      d->origLambang=lambang_lines(lambGab); }
    cfg_write_any("tagihan.txt",t,true);
    cfg_write_any("tagihan.txt",t,false); // v34 salinan Data\ disamakan
    { // v34 verifikasi persisten: baca ulang salinan exe, semua
      // nama gabungan wajib ada; kalau tidak, laporkan gagal
      // simpan (dialog tetap terbuka) bukan hilang diam-diam.
      std::vector<std::pair<std::string,std::string>> cek;
      lambang_parse_into(cfg_read_exe("tagihan.txt"),cek);
      for(auto &p:lambGab){
        bool ada=false;
        for(auto &q:cek) if(_stricmp(q.first.c_str(),p.first.c_str())==0) ada=true;
        if(!ada&&g_saveFail.find("tagihan.txt")==std::string::npos){
          if(!g_saveFail.empty()) g_saveFail+=", ";
          g_saveFail+="tagihan.txt"; } } }
#if GM_IS_SERVER
    { // v26: daftar barang/lambang cukup di tab Tagihan. Nama di
      // daftar lambang (sebelum =) yang belum ada digabung ke
      // barang.txt supaya langsung muncul di dropdown barang form
      // Tagihan; isi barang.txt lama TIDAK dihapus/ditimpa hilang
      // (gabung saja, dedup case-insensitive, maks 40 huruf sama
      // aturan lama). Kosongkan daftar lambang tidak mengosongkan
      // barang.txt.
      // v35: nama yang dihapus sengaja dari daftar lambang juga
      // dibuang dari barang.txt. Dulu barang.txt lama digabung
      // utuh tanpa kecuali, jadi Jus yang sudah dihapus di
      // server tetap terkirim ke client (BARANG_LIST) dan
      // Muat Ulang client tidak pernah menghilangkannya.
      std::string lama=cfg_read_any("barang.txt"), bersih;
      auto dihapus=[&](const std::string& k){
        for(auto &h:lambHapus) if(_stricmp(h.c_str(),k.c_str())==0) return true;
        return false; };
      std::vector<std::string> ada;
      auto tambah=[&](std::string ln){
        size_t tab=ln.find('\t'); if(tab!=std::string::npos) ln=ln.substr(0,tab);
        trim_str(ln); if(ln.size()>40) ln=ln.substr(0,40);
        if(ln.empty()||dihapus(ln)) return; // v35 hapus sengaja
        for(auto &x:ada) if(_stricmp(x.c_str(),ln.c_str())==0) return;
        ada.push_back(ln); bersih+=ln+"\n"; };
      tambah("Billing"); // v34 Billing selalu ada di barang.txt
      size_t a=0; while(a<=lama.size()){ size_t e=lama.find('\n',a);
        tambah(lama.substr(a,e==std::string::npos?std::string::npos:e-a));
        if(e==std::string::npos)break; a=e+1; }
      // v34: nama dari gabungan lambang lama+baru (bukan kotak saja)
      for(auto &p:lambGab) tambah(p.first);
      cfg_write_any("barang.txt",bersih);
      { // v33 (Plus): salinan lama sebelah exe disamakan juga,
        // biar tidak ada barang.txt basi yang menang kalau
        // salinan Data\\ hilang/berpindah.
        FILE* bf=fopen((std::string(g_exeDir)+"\\barang.txt").c_str(),"wb");
        if(bf){ for(char c:bersih){ if(c=='\n')fputs("\r\n",bf); else if(c!='\r')fputc(c,bf); } fclose(bf); } }
      barang_load(); }
#endif
    std::string up=dlg_text(d->hUtangPath); trim_str(up); cfg_write_any("utang-path.txt",up+"\n",true);
  }
#if GM_IS_SERVER
  { // v20: folder covers pilihan (sama dengan bawaan = kosong, ikut database)
    std::string cv=dlg_text(d->hCovers); trim_str(cv);
    while(!cv.empty() && cv.back()=='\\') cv.pop_back();
    std::string def=std::string(g_dbDir[0]?g_dbDir:g_exeDir)+"\\covers";
    cfg_write_any("covers-path.txt", _stricmp(cv.c_str(),def.c_str())==0 ? std::string("\n") : cv+"\n"); // v23 Data\\ sama lokasi baca
    if(!cv.empty()&&_stricmp(cv.c_str(),def.c_str())!=0&&
       !(cv.size()>2&&cv[1]==':')&&cv.rfind("\\\\",0)!=0)
      MessageBoxA(d->hwnd,"Folder covers harus path lengkap (mis. F:\\covers).","Pengaturan",MB_OK|MB_ICONWARNING);
    if(!CreateDirectoryA(covers_dir().c_str(), NULL)&&GetLastError()!=ERROR_ALREADY_EXISTS)
      MessageBoxA(d->hwnd,"Folder covers tidak bisa dibuat/dipakai, poster bisa kosong.","Pengaturan",MB_OK|MB_ICONWARNING);
    free_bitmaps(); load_covers(); invalidate_full(g_hwnd);
  }
#endif
  load_sidebar(); prot_load_keywords();
  if(wasLocked) cfg_lock_apply(true,false);
}
// v23: Batal/ESC/X satu jalur: pulihkan snapshot saat dialog dibuka
// + file terakhir tersimpan, termasuk skin/latar/judul/chat/harga,
// dan file latar/QRIS hasil browse dikembalikan dari backup.
static void set_cancel(SetDlg* d){
  if(!d) return;
  if (ChatGabungGetOn() != (d->chatOnPrev ? 1 : 0)) {
      bool wl=cfg_is_locked(); if(wl) cfg_lock_apply(false,false);
      ChatGabungSetOn(d->chatOnPrev ? 1 : 0); // v44 chat-onoff terkunci
      if(wl) cfg_lock_apply(true,false);
  }
#if GM_IS_CLIENT
  int maksSebelum = g_maksimal; // v43 maximize client milik server
#endif
  load_tampilan();
#if GM_IS_CLIENT
  g_maksimal = maksSebelum; // load_tampilan baca disk, jangan timpa nilai server
#endif
  load_skin();
  // snapshot menang atas file (file bisa belum ada / kunci belum ada)
  g_zoom=d->snapZoom; g_baseW=d->snapW; g_baseH=d->snapH; g_skin=d->snapSkin;
  g_canClose=d->snapCanClose; g_closeAfterPlay=d->snapCloseAfter;
  g_minimizeAfterPlay=d->snapMinimize; g_tickerOn=d->snapTicker;
  SIDEBAR_W=d->snapPanelW; g_panelQr=d->snapPanelQr;
  g_panelQris=d->snapPanelQris; g_panelHarga=d->snapPanelHarga;
  g_panelUmum=d->snapPanelUmum; g_panelBuka=d->snapPanelBuka;
#if GM_IS_SERVER
  g_maksimal=d->snapMaksimal; // v38 Batal balikin dari keadaan asli
  maksimal_tulis_disk(d->snapMaksimal, "batal"); // v40 disk ikut balik
  if (g_hwnd && d->snapMaksimal && !IsZoomed(g_hwnd)) force_maximize(g_hwnd, "batal");
  else if (g_hwnd && !d->snapMaksimal && IsZoomed(g_hwnd)) ShowWindow(g_hwnd, SW_RESTORE);
#endif // GM_IS_SERVER: v43 Batal client tidak sentuh maksimal/jendela
  g_oneGame=d->snapOneGame;
  g_protActive=d->snapProt; g_driveLetter=d->snapDrive;
  g_bgColor=d->snapBgColor; g_bgCustom=d->snapBgCustom;
  g_bgImage=d->snapBgImage; g_bgW=d->snapBgW; g_bgH=d->snapBgH;
  strncpy(g_bgImageFile,d->snapBgFile.c_str(),sizeof(g_bgImageFile)-1);
  g_bgImageFile[sizeof(g_bgImageFile)-1]=0;
  g_judul=d->snapJudul.empty()?"GameMenu+":d->snapJudul;
  update_display_title(); SetWindowTextA(g_hwnd,g_displayTitle.c_str());
#if GM_IS_SERVER
  // v43: jaringan/database/isi panel+ticker milik server;
  // Batal client tidak menimpa nilai dari server yang bisa
  // saja baru masuk selama dialog kebuka.
  g_serverHost=d->snapServer; g_serverPort=d->snapPort;
  g_dbPathCfg=d->snapDbPath;
  g_hargaText=d->snapHarga; g_umumText=d->snapUmum; g_tickerText=d->snapTickerText; g_tickerOff=0; // v32
#endif
  // pulihkan file browse yang sudah tertimpa
  auto pulih=[&](const std::string& path,const std::string& data,bool ada,bool sudah){
    if(!sudah||path.empty()) return;
    bool wl=cfg_is_locked(); if(wl) cfg_lock_apply(false);
    if(ada){ FILE* f=fopen(path.c_str(),"wb");
      if(f){ fwrite(data.data(),1,data.size(),f); fclose(f); } }
    else remove(path.c_str());
    if(wl) cfg_lock_apply(true,false);
  };
  pulih(d->bakBgPath,d->bakBgData,d->bakBgAda,d->bakBgSudah);
#if GM_IS_SERVER
  pulih(d->bakQrisPath,d->bakQrisData,d->bakQrisAda,d->bakQrisSudah);
  db_reopen(); // v43 client: database dari server, Batal jangan buka ulang lokal
  prot_load_config();
  prot_load_keywords();
#endif
  load_bg_image();
  load_sidebar();
  apply_close_lock();
  SendMessageA(hZoom, TBM_SETPOS, TRUE, g_zoom);
  SendMessageA(hSkin, CB_SETCURSEL, g_skin, 0);
  apply_tile_size();
  invalidate_full(g_hwnd);
  d->done = true;
}
static LRESULT CALLBACK SetDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    SetDlg* d = g_sdlg;
    switch (msg) {
    case WM_PAINT: {
        // preview background (kotak di (12,216)-(72,240), tab Tampilan):
        // gambar kalau ada, kalau tidak warna. Hanya digambar di tab 0.
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        // v21: kotak preview ikut skala DPI + scroll dialog.
        int pvY = d ? d->prevY - d->scrollY : 216;
        RECT r = {d ? d->prevX : 12, pvY,
                  (d ? d->prevX + d->prevW : 72), pvY + (d ? d->prevH : 24)};
        if (d && d->curTab == 0 && pvY >= d->viewTop - 2 &&
            pvY + d->prevH <= d->viewBot + 2) {
            if (d->bgThumb) {
                Graphics g(hdc);
                g.DrawImage(d->bgThumb, Rect(r.left, r.top, r.right - r.left, r.bottom - r.top));
            } else {
                HBRUSH br = CreateSolidBrush(d->bgColor);
                FillRect(hdc, &r, br);
                DeleteObject(br);
            }
            FrameRect(hdc, &r, (HBRUSH)GetStockObject(BLACK_BRUSH));
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_MOUSEWHEEL: {
        // v21: wheel di dialog Pengaturan menggeser isi tab aktif
        // (kalau isi lebih tinggi dari area dialog).
        if (d && d->baseReady) {
            int delta = (short)HIWORD(wParam);
            
            d->wheelAcc += delta;
            int steps = d->wheelAcc / 120;
            d->wheelAcc -= steps * 120;
            if (steps) {
                d->scrollY -= steps * 40;
                setdlg_apply_scroll(d);
            }
        }
        break;
    }
    case WM_VSCROLL: {
        if (d && d->baseReady) {
            int page = d->viewBot - d->viewTop;
            switch (LOWORD(wParam)) {
            case SB_LINEUP:   d->scrollY -= 40; break;
            case SB_LINEDOWN: d->scrollY += 40; break;
            case SB_PAGEUP:   d->scrollY -= page; break;
            case SB_PAGEDOWN: d->scrollY += page; break;
            case SB_THUMBTRACK: {
                SCROLLINFO si; si.cbSize = sizeof(si); si.fMask = SIF_TRACKPOS;
                GetScrollInfo(hwnd, SB_VERT, &si);
                d->scrollY = si.nTrackPos; break;
            }
            }
            setdlg_apply_scroll(d);
        }
        break;
    }
    case WM_HSCROLL: {
        if (d && (HWND)lParam == d->hZoom) {
            int pos = (int)SendMessageA(d->hZoom, TBM_GETPOS, 0, 0);
            if (pos < 50) pos = 50; if (pos > 200) pos = 200;
            char b[16]; snprintf(b, sizeof(b), "%d%%", pos);
            SetWindowTextA(d->hZoomPct, b);
        }
        break;
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (!d) break;
#if GM_IS_CLIENT
        // v43 audit: tombol tab server (proteksi/password/QRIS/
        // database/covers/kategori/kunci file/impor-ekspor/
        // emoji Tagihan/path Tagihan) tidak tampil di client;
        // handler-nya sekalian dimatikan biar tidak ada jalur
        // tulis config server dari dialog client.
        if (id == ST_PROTSET || id == ST_DBSET || id == ST_PWSAVE ||
            id == ST_QRISFILE || id == ST_COVERS_OPEN ||
            id == ST_COVERS_BROWSE || id == ST_UTANG_BROWSE ||
            id == ST_KAT_TAMBAH || id == ST_KAT_HAPUS ||
            id == ST_LOCKFILES || id == ST_UNLOCKFILES ||
            id == ST_TAG_LAMBANG_PICK ||
            (id >= ST_TAG_EMOJI_PICK_ORANG && id <= ST_TAG_EMOJI_PICK_LAIN) ||
            (id >= ST_IMPEXP0 && id < ST_IMPEXP0 + 12) ||
            (id >= ST_EMOJI_PICK0 && id < ST_EMOJI_PICK0 + EMOJI_PICK_N))
            break;
#endif
        // v22: catat kotak emoji yang sedang fokus; kotak ikon
        // satu-baris diseleksi semua biar emoji pilihan mengganti lama.
        if (HIWORD(wParam) == EN_SETFOCUS &&
            (id == ST_TAG_LAMBANG || id == ST_TAG_EMOJI_ORANG ||
             id == ST_TAG_EMOJI_TGL || id == ST_TAG_EMOJI_PC ||
             id == ST_TAG_EMOJI_LAIN)) {
            d->hTagFocus = (HWND)lParam;
            g_emojiTarget = (HWND)lParam; // v23 sinkron subclass
            if (id != ST_TAG_LAMBANG)
                SendMessageW((HWND)lParam, EM_SETSEL, 0, -1);
            break;
        }
        // v23: klik tombol pemilih emoji (jalur keyboard/cadangan;
        // klik mouse ditangani subclass tombol tanpa rebut fokus).
        if (HIWORD(wParam) == EN_SETFOCUS && (id == ST_TOKEN || id == ST_CHATID)) {
            SendMessageA((HWND)lParam, EM_SETSEL, 0, -1); // bintang terseleksi, ketik = ganti
            break;
        }
        if (id == ST_CHATON && HIWORD(wParam) == BN_CLICKED) {
            bool on = dlg_check(d->hChatOn);
            bool wl = cfg_is_locked(); if (wl) cfg_lock_apply(false);
            ChatGabungSetOn(on ? 1 : 0);
            if (wl) cfg_lock_apply(true,false);
            d->chatOnPrev = on; // berlaku langsung, Batal tidak mengembalikan
            break;
        }
        // v24: tombol Pilih di sebelah tiap kotak ikon membuka popup
        // dengan target eksplisit kotak itu (SetWindowText langsung).
        if (id >= ST_TAG_EMOJI_PICK_ORANG && id <= ST_TAG_EMOJI_PICK_LAIN &&
            HIWORD(wParam) == BN_CLICKED) {
            HWND tgt[4] = {d->hTagEmojiOrang, d->hTagEmojiTgl,
                           d->hTagEmojiPc, d->hTagEmojiLain};
            const wchar_t* ttl[4] = {L"Pilih Ikon orang", L"Pilih Ikon kalender",
                                     L"Pilih Ikon komputer", L"Pilih Ikon barang lain"};
            int k = id - ST_TAG_EMOJI_PICK_ORANG;
            emoji_pick_popup(d, tgt[k], (HWND)lParam, ttl[k]);
            break;
        }
        if (id == ST_TAG_LAMBANG_PICK && HIWORD(wParam) == BN_CLICKED) {
            // v25 popup emoji scroll yang sama, mode sisip di
            // kursor daftar lambang (grid 111 tombol di tab dihapus)
            emoji_pick_popup(d, d->hTagLambang, (HWND)lParam,
                             L"Pilih emoji lambang", true);
            break;
        }
        if (id >= ST_IMPEXP0 && id < ST_IMPEXP0 + 12 && HIWORD(wParam) == BN_CLICKED) {
            // v26 impor/ekspor txt semua kotak daftar (audit Ade
            // 01:26): kata blokir, daftar/kecuali 1-game,
            // kategori, mapping nama PC, lambang barang. Akun tidak
            // (isi password), HARGA/PENGUMUMAN teks bebas tidak.
            // v30 kata blokir satu daftar (utama+tambahan digabung).
            struct IeDef{ HWND box; bool wide; int keyMode; const char* nama; const char* fileAwal; };
            IeDef defs[6] = {
                {d->hKata,       false, 0, "kata blokir",          "kata-blokir.txt"},
                {d->hDaftarGame, false, 0, "daftar game 1-game",   "daftar-game.txt"},
                {d->hKecuali,    false, 0, "pengecualian 1-game",  "kecuali-1game.txt"},
                {d->hKategori,   false, 0, "kategori game",        "kategori.txt"},
                {d->hPcNama,     false, 1, "mapping nama PC",      "pc-nama.txt"},
                {d->hTagLambang, true,  1, "lambang barang",       "lambang-barang.txt"},
            };
            int k = (id - ST_IMPEXP0) / 2;
            if ((id - ST_IMPEXP0) % 2 == 0)
                ie_import(hwnd, defs[k].box, defs[k].wide, defs[k].keyMode, defs[k].nama);
            else
                ie_export(hwnd, defs[k].box, defs[k].wide, defs[k].nama, defs[k].fileAwal);
            break;
        }
        if (id >= ST_EMOJI_PICK0 && id < ST_EMOJI_PICK0 + EMOJI_PICK_N) {
            emoji_insert_pick(id - ST_EMOJI_PICK0);
            break;
        }
        if (id == ST_BG) {
            // buka pemilih warna Windows (warna menang, gambar dihapus)
            static COLORREF customColors[16] = {0};
            CHOOSECOLOR cc = {0};
            cc.lStructSize = sizeof(cc);
            cc.hwndOwner = hwnd;
            cc.rgbResult = d->bgColor;
            cc.lpCustColors = customColors;
            cc.Flags = CC_FULLOPEN | CC_RGBINIT;
            if (ChooseColorA(&cc)) {
                d->bgColor = cc.rgbResult;
                d->bgCustom = true;
                d->bgImage = false;
                d->bgImageFile[0] = 0;
                if (d->hBgImgPath) SetWindowTextA(d->hBgImgPath, "");
                if (d->bgThumb) { delete d->bgThumb; d->bgThumb = nullptr; }
                EnableWindow(d->hBgWLab, FALSE);
                EnableWindow(d->hBgW, FALSE);
                EnableWindow(d->hBgHLab, FALSE);
                EnableWindow(d->hBgH, FALSE);
                InvalidateRect(hwnd, NULL, FALSE); // v21 preview ikut skala/scroll
            }
        } else if (id == ST_BGIMG) {
            // pilih gambar background (gambar menang atas warna)
            char file[MAX_PATH] = "";
            OPENFILENAMEA ofn = {0};
            ofn.lStructSize = sizeof(ofn);
            ofn.hwndOwner = hwnd;
            ofn.lpstrFilter = "Gambar (*.jpg;*.png;*.bmp;*.gif)\0*.jpg;*.jpeg;*.png;*.bmp;*.gif\0Semua file (*.*)\0*.*\0\0";
            ofn.lpstrFile = file;
            ofn.nMaxFile = sizeof(file);
            ofn.lpstrInitialDir = g_exeDir;
            ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
            if (GetOpenFileNameA(&ofn)) {
                const char* dot = strrchr(file, '.');
                char ext[16] = "";
                if (dot) {
                    strncpy(ext, dot, sizeof(ext) - 1);
                    ext[sizeof(ext) - 1] = 0;
                    for (char* p = ext; *p; p++) *p = (char)tolower((unsigned char)*p);
                }
                char dstName[MAX_PATH];
                snprintf(dstName, sizeof(dstName), "background%s", ext);
                char dstPath[MAX_PATH];
                snprintf(dstPath, sizeof(dstPath), "%s\\%s", g_exeDir, dstName);
                // v23 backup buat Batal; file sama = sukses; validasi gambar
                if (!d->bakBgSudah) { d->bakBgPath=dstPath; d->bakBgSudah=true;
                    FILE* bf=fopen(dstPath,"rb"); d->bakBgAda=bf!=nullptr;
                    if(bf){ char bb[8192]; size_t nn; while((nn=fread(bb,1,sizeof(bb),bf))>0) d->bakBgData.append(bb,nn); fclose(bf); } }
                bool sameFile = _stricmp(file, dstPath) == 0;
                if (!sameFile && !CopyFileA(file, dstPath, FALSE)) {
                    MessageBoxA(hwnd, "Gagal menyalin gambar.", "Pengaturan", MB_OK | MB_ICONWARNING);
                } else if (!load_thumb(dstName)) {
                    MessageBoxA(hwnd, "File itu bukan gambar yang bisa dibaca.", "Pengaturan", MB_OK | MB_ICONWARNING);
                } else {
                    strncpy(d->bgImageFile, dstName, sizeof(d->bgImageFile) - 1);
                    d->bgImageFile[sizeof(d->bgImageFile) - 1] = 0;
                    d->bgImage = true;
                    d->bgCustom = false;
                    if (d->hBgImgPath) SetWindowTextA(d->hBgImgPath, d->bgImageFile);
                    if (d->bgThumb) { delete d->bgThumb; d->bgThumb = nullptr; }
                    d->bgThumb = load_thumb(d->bgImageFile);
                    EnableWindow(d->hBgWLab, TRUE);
                    EnableWindow(d->hBgW, TRUE);
                    EnableWindow(d->hBgHLab, TRUE);
                    EnableWindow(d->hBgH, TRUE);
                    InvalidateRect(hwnd, NULL, FALSE); // v23 preview ikut DPI/scroll
                }
            }
        } else if (id == ST_BGDEF) {
            d->bgCustom = false;
            d->bgImage = false;
            d->bgImageFile[0] = 0;
            if (d->hBgImgPath) SetWindowTextA(d->hBgImgPath, "");
            if (d->bgThumb) { delete d->bgThumb; d->bgThumb = nullptr; }
            EnableWindow(d->hBgWLab, FALSE);
            EnableWindow(d->hBgW, FALSE);
            EnableWindow(d->hBgHLab, FALSE);
            EnableWindow(d->hBgH, FALSE);
            InvalidateRect(hwnd, NULL, FALSE); // v23 preview ikut DPI/scroll
        } else if (id == ST_PROTSET) {
            prot_settings_dialog(hwnd);
            // v23 segarkan kotak tab Proteksi biar Simpan Pengaturan
            // tidak menimpa perubahan dialog Proteksi dengan nilai basi
            SendMessageA(d->hProt,BM_SETCHECK,g_protActive?BST_CHECKED:BST_UNCHECKED,0);
            SetWindowTextA(d->hKata,to_crlf(kata_blokir_gabung()).c_str()); // v27 CRLF, v30 gabungan
            SetWindowTextA(d->hRedirect,g_protRedirect);
            SendMessageA(d->hKill,BM_SETCHECK,g_protKill?BST_CHECKED:BST_UNCHECKED,0);
        } else if (id == ST_DBSET) {
#if GM_IS_CLIENT
            // v30 client: tombol ini di-disable di dialog; kalau sampai
            // kepencet, abaikan saja (database hanya diurus di server).
            break;
#else
            // pilih folder database (misal folder share di server)
            BROWSEINFOA bi = {0};
            bi.hwndOwner = hwnd;
            bi.pszDisplayName = d->dbPath;
            bi.lpszTitle = "Pilih folder database (di server, biar semua client pakai satu database)";
            bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
            LPITEMIDLIST pidl = SHBrowseForFolderA(&bi);
            if (pidl) {
                char folder[MAX_PATH];
                if (SHGetPathFromIDListA(pidl, folder) && folder[0]) {
                    SetWindowTextA(d->hDb, folder);
                }
                CoTaskMemFree(pidl);
            }
#endif // GM_IS_CLIENT (ST_DBSET hanya server)
        } else if (id == ST_PWSAVE) {
            char p1[128], p2[128];
            GetWindowTextA(d->hPw1, p1, sizeof(p1));
            GetWindowTextA(d->hPw2, p2, sizeof(p2));
            if (p1[0] == 0 && p2[0] == 0) {
                if (pw_has() && MessageBoxA(hwnd,
                    "Hapus password Pengaturan? Dialog Pengaturan jadi bisa dibuka tanpa password.",
                    "Hapus Password", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                    bool wl=cfg_is_locked(); if(wl)cfg_lock_apply(false);
                    bool okpw=pw_set(""); if(wl)cfg_lock_apply(true,false);
                    if(!okpw) MessageBoxA(hwnd,"Gagal menghapus password.","Pengaturan",MB_OK|MB_ICONWARNING);
                }
                SetWindowTextA(d->hPwStatus, pw_has() ? "Password: sudah diatur" : "Password: belum diatur");
            } else if (strcmp(p1, p2) == 0) {
                bool wl=cfg_is_locked(); if(wl)cfg_lock_apply(false);
                bool okpw=pw_set(p1); if(wl)cfg_lock_apply(true,false);
                if(!okpw) MessageBoxA(hwnd,"Gagal menyimpan password.","Pengaturan",MB_OK|MB_ICONWARNING);
                SetWindowTextA(d->hPwStatus, pw_has() ? "Password: sudah diatur" : "Password: belum diatur");
            } else {
                MessageBoxA(hwnd, "Password baru tidak sama dengan ulangannya.",
                    "Pengaturan", MB_OK | MB_ICONWARNING);
            }
            SetWindowTextA(d->hPw1, "");
            SetWindowTextA(d->hPw2, "");
        } else if (id == ST_QRISFILE) {
            char file[MAX_PATH]=""; OPENFILENAMEA ofn={0}; ofn.lStructSize=sizeof(ofn); ofn.hwndOwner=hwnd;
            ofn.lpstrFilter="Gambar QRIS (*.png;*.jpg)\0*.png;*.jpg;*.jpeg\0\0"; ofn.lpstrFile=file; ofn.nMaxFile=sizeof(file); ofn.Flags=OFN_FILEMUSTEXIST|OFN_NOCHANGEDIR;
            if(GetOpenFileNameA(&ofn)){ const char* dot=strrchr(file,'.');
              std::string dst=data_path_write(dot&&_stricmp(dot,".png")==0?"qris.png":"qris.jpg");
              // v23 backup buat Batal + unlock + cek hasil + ekstensi lama dibuang
              if(!d->bakQrisSudah){ d->bakQrisPath=dst; d->bakQrisSudah=true;
                FILE* bf=cfg_fopen_baca(dst); d->bakQrisAda=bf!=nullptr; // v54 B3: QRIS terkunci tetap kebaca buat backup Batal
                if(bf){ char bb[8192]; size_t nn; while((nn=fread(bb,1,sizeof(bb),bf))>0) d->bakQrisData.append(bb,nn); fclose(bf); } }
              bool wl=cfg_is_locked(); if(wl)cfg_lock_apply(false);
              bool okc=_stricmp(file,dst.c_str())==0 || CopyFileA(file,dst.c_str(),FALSE);
              if(okc){ const char* lain[3]={"qris.png","qris.jpg","qris.jpeg"};
                for(int i=0;i<3;i++){ std::string lp=data_path_write(lain[i]);
                  if(_stricmp(lp.c_str(),dst.c_str())!=0) remove(lp.c_str()); } }
              if(wl)cfg_lock_apply(true,false);
              if(!okc) MessageBoxA(hwnd,"Gagal menyalin gambar QRIS.","Pengaturan",MB_OK|MB_ICONWARNING);
              else { if(d->hQrisPath) SetWindowTextA(d->hQrisPath,dst.c_str()); load_sidebar(); } }
        } else if (id == ST_COVERS_OPEN) {
            std::string cp=dlg_text(d->hCovers); ShellExecuteA(hwnd,"open",cp.c_str(),NULL,NULL,SW_SHOW);
        } else if (id == ST_COVERS_BROWSE) {
            // v20: Cari folder covers di ujung kotak, hasil masuk kotak
            char disp[MAX_PATH] = "";
            BROWSEINFOA bi = {0};
            bi.hwndOwner = hwnd;
            bi.pszDisplayName = disp;
            bi.lpszTitle = "Pilih folder covers (poster game)";
            bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
            LPITEMIDLIST pidl = SHBrowseForFolderA(&bi);
            if (pidl) {
                char folder[MAX_PATH];
                if (SHGetPathFromIDListA(pidl, folder) && folder[0])
                    SetWindowTextA(d->hCovers, folder);
                CoTaskMemFree(pidl);
            }
        } else if (id == ST_UTANG_BROWSE) {
            // v20: Cari file Tagihan di ujung kotak, hasil masuk kotak.
            // File boleh belum ada (baru dibuat pas ada utang pertama),
            // jadi tanpa OFN_FILEMUSTEXIST.
            wchar_t file[MAX_PATH] = L"";
            std::string cur = dlg_text_utf8(d->hUtangPath); trim_str(cur);
            std::wstring wcur = utf8_to_w(cur);
            if (!wcur.empty() && wcur.size() < MAX_PATH) wcscpy(file, wcur.c_str());
            std::wstring initDir = utf8_to_w(g_exeDir);
            size_t sl = cur.find_last_of("\\/");
            if (sl != std::string::npos && cur.size() > 2 && cur[1] == ':')
                initDir = utf8_to_w(cur.substr(0, sl));
            OPENFILENAMEW ofn = {0};
            ofn.lStructSize = sizeof(ofn);
            ofn.hwndOwner = hwnd;
            ofn.lpstrFilter = L"File Tagihan (*.txt)\0*.txt\0Semua file (*.*)\0*.*\0\0";
            ofn.lpstrFile = file;
            ofn.nMaxFile = MAX_PATH;
            ofn.lpstrInitialDir = initDir.c_str();
            ofn.lpstrTitle = L"Pilih file Tagihan";
            ofn.Flags = OFN_PATHMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
            if (GetOpenFileNameW(&ofn) && file[0])
                SetWindowTextW(d->hUtangPath, file);
        } else if (id == ST_KAT_TAMBAH || id == ST_KAT_HAPUS) {
#if GM_IS_SERVER
            // v18: tambah/hapus pilihan kategori baku (kategori.txt).
            // Langsung tersimpan, tidak nunggu tombol Simpan dialog.
            std::string nama = dlg_text(d->hKatPilih); trim_str(nama);
            bool ok = false; std::string pesan;
            if (nama.empty()) {
                pesan = id == ST_KAT_TAMBAH
                    ? "Ketik nama pilihan baru dulu di kotak pilihan, lalu klik Tambah Pilihan."
                    : "Pilih dulu pilihan yang mau dihapus dari daftar.";
            } else if (kategori_sama(nama, "All Game") ||
                       kategori_sama(nama, "Online Game") ||
                       kategori_sama(nama, "Offline Game")) {
                pesan = nama + " itu kategori bawaan program, tidak bisa ditambah/dihapus dari pilihan.";
            } else {
                auto pilihan = kategori_pilihan_load(true);
                int at = -1;
                for (int i = 0; i < (int)pilihan.size(); i++)
                    if (kategori_sama(pilihan[i], nama)) { at = i; break; }
                if (id == ST_KAT_TAMBAH && at >= 0) {
                    pesan = "Pilihan \"" + pilihan[at] + "\" sudah ada.";
                    SendMessageA(d->hKatPilih, CB_SETCURSEL, at, 0);
                } else if (id == ST_KAT_HAPUS && at < 0) {
                    pesan = "\"" + nama + "\" tidak ada di daftar pilihan. Kategori game tidak diubah.";
                } else if (id == ST_KAT_HAPUS &&
                    MessageBoxA(hwnd, ("Hapus pilihan \"" + pilihan[at] +
                        "\"?\nGame yang memakai kategori ini tidak dihapus dan tidak diubah.").c_str(),
                        "Hapus Pilihan Kategori", MB_YESNO | MB_ICONQUESTION) != IDYES) {
                    // batal: tidak ada yang berubah
                } else {
                    std::string tersimpan = nama;
                    if (id == ST_KAT_TAMBAH) pilihan.push_back(nama);
                    else { tersimpan = pilihan[at]; pilihan.erase(pilihan.begin() + at); }
                    bool wl = cfg_is_locked(); if (wl) cfg_lock_apply(false);
                    ok = kategori_pilihan_save(pilihan);
                    if (wl) cfg_lock_apply(true,false);
                    if (!ok) {
                        pesan = "Gagal menyimpan kategori.txt.";
                    } else {
                        // segarkan combobox pilihan
                        SendMessageA(d->hKatPilih, CB_RESETCONTENT, 0, 0);
                        for (auto& c : pilihan)
                            SendMessageA(d->hKatPilih, CB_ADDSTRING, 0, (LPARAM)c.c_str());
                        if (id == ST_KAT_TAMBAH) {
                            SendMessageA(d->hKatPilih, CB_SETCURSEL,
                                (int)pilihan.size() - 1, 0);
                            // ikut tampil di daftar kategori kiri (dan
                            // origKategori, biar urutan rename Simpan
                            // tetap sejajar)
                            std::string kiri = dlg_text(d->hKategori);
                            bool ada = false; size_t a = 0;
                            while (a <= kiri.size()) {
                                size_t e = kiri.find('\n', a);
                                std::string ln = kiri.substr(a, e == std::string::npos ? std::string::npos : e - a);
                                trim_str(ln);
                                if (kategori_sama(ln, nama)) ada = true;
                                if (e == std::string::npos) break;
                                a = e + 1;
                            }
                            if (!ada) {
                                if (!kiri.empty() && kiri.back() != '\n') kiri += "\n";
                                kiri += nama + "\n";
                                SetWindowTextA(d->hKategori, to_crlf(kiri).c_str()); // v27 CRLF
                                if (!d->origKategori.empty() && d->origKategori.back() != '\n')
                                    d->origKategori += "\n";
                                d->origKategori += nama + "\n";
                            }
                            pesan = "Pilihan \"" + nama + "\" ditambah.";
                        } else {
                            SetWindowTextA(d->hKatPilih, "");
                            // baris di daftar kiri ikut hilang hanya
                            // kalau tidak ada game yang memakai kategori
                            // itu; kalau masih dipakai, barisnya tetap
                            // (buat ganti nama) dan game tidak disentuh
                            bool dipakai = false;
                            for (auto& g : g_games)
                                if (kategori_sama(g.cat, tersimpan)) { dipakai = true; break; }
                            if (!dipakai) {
                                auto buang = [&](std::string t) {
                                    std::string r; size_t a = 0;
                                    while (a <= t.size()) {
                                        size_t e = t.find('\n', a);
                                        std::string ln = t.substr(a, e == std::string::npos ? std::string::npos : e - a);
                                        std::string tr = ln; trim_str(tr);
                                        if (!tr.empty() && !kategori_sama(tr, tersimpan)) r += tr + "\n";
                                        if (e == std::string::npos) break;
                                        a = e + 1;
                                    }
                                    return r;
                                };
                                SetWindowTextA(d->hKategori, to_crlf(buang(dlg_text(d->hKategori))).c_str()); // v27 CRLF
                                d->origKategori = buang(d->origKategori);
                            }
                            pesan = "Pilihan \"" + tersimpan + "\" dihapus. Game tidak dihapus/diubah.";
                        }
                        fill_categories();
                    }
                }
            }
            if (!pesan.empty())
                MessageBoxA(hwnd, pesan.c_str(), "Pilihan Kategori",
                    MB_OK | (ok ? MB_ICONINFORMATION : MB_ICONWARNING));
#endif
        } else if (id == ST_LOCKFILES || id == ST_UNLOCKFILES) {
            if(id==ST_LOCKFILES && !pw_has()){ MessageBoxA(hwnd,"Atur password Pengaturan dulu sebelum kunci file.","Pengaturan",MB_OK|MB_ICONWARNING); }
            else if(pw_prompt(hwnd)){ cfg_lock_apply(id==ST_LOCKFILES);
              SetWindowTextA(d->hLockStatus,cfg_is_locked()?"File config: TERKUNCI":"File config: terbuka (bisa diedit dari folder)"); }
        } else if (id == ST_APPLY) {
            if (!set_validate(d)) break;
            // Terapkan: langsung keliatan di menu utama, dialog tetap kebuka,
            // belum disimpan ke file (Simpan yang menyimpan)
            g_saveFail.clear(); // v40 Terapkan menulis maksimal=
            { bool wl=cfg_is_locked(); if(wl)cfg_lock_apply(false);
              set_apply(d);
              if(wl)cfg_lock_apply(true,false); }
            if (!g_saveFail.empty()) {
                MessageBoxA(hwnd, ("Gagal menulis file: "+g_saveFail+
                    "\nBuka maximize belum tersimpan ke disk.").c_str(),
                    "Pengaturan", MB_OK | MB_ICONWARNING);
                g_saveFail.clear();
            }
            { char gi[128]; snprintf(gi,sizeof(gi),"Daftar game: %d game",(int)g_games.size());
              if(d->hGamesInfo) SetWindowTextA(d->hGamesInfo,gi); }
            g_msg = "Diterapkan (belum disimpan).";
            RECT rc; GetClientRect(g_hwnd, &rc);
            RECT sr = {0, rc.bottom - STATUS_H, rc.right, rc.bottom};
            InvalidateRect(g_hwnd, &sr, FALSE);
        } else if (id == ST_SAVE || id == IDOK) {
            if (!set_validate(d)) break;
            // v23 audit: unlock membungkus SEMUA simpan (dulu
            // save_skin/save_tampilan jalan sesudah relock di
            // set_save_extra, gagal diam-diam saat terkunci)
            g_saveFail.clear();
            bool wl = cfg_is_locked(); if (wl) cfg_lock_apply(false);
            set_apply(d);
            set_save_extra(d);
            save_skin();
#if GM_IS_SERVER
            prot_save_active(); // v43 proteksi milik server
#endif
            save_tampilan();
            if (wl) cfg_lock_apply(true,false);
            if (!g_saveFail.empty()) {
                MessageBoxA(hwnd, ("Gagal menulis file: "+g_saveFail+
                    "\nPengaturan belum tersimpan penuh, dialog tetap terbuka.").c_str(),
                    "Pengaturan", MB_OK | MB_ICONWARNING);
                break;
            }
            d->saved = true;
            d->done = true;
        } else if (id == IDCANCEL) {
            set_cancel(d);
        }
        break;
    }
    case WM_NOTIFY: {
        // ganti tab: tampilkan hanya kontrol tab yang dipilih
        LPNMHDR nm = (LPNMHDR)lParam;
        if (d && nm->hwndFrom == d->hTab && nm->code == TCN_SELCHANGE) {
            int t = (int)SendMessageA(d->hTab, TCM_GETCURSEL, 0, 0);
#if GM_IS_CLIENT
            // v43: tab client cuma 2 (Tampilan, Umum); Umum =
            // tab internal 2. Tab server lain tidak ada di
            // tab control client, tidak bisa dipilih.
            if (t == 1) t = 2;
            else if (t != 0) t = -1;
#endif
            if (t >= 0 && t < 8) {
                tab_show(d, t);
                InvalidateRect(hwnd, NULL, FALSE);
            }
        }
        break;
    }
    case WM_CLOSE:
        // v23: X = Batal penuh (dulu Terapkan tetap hidup di memori)
        if (d) set_cancel(d);
        return 0;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}
static bool settings_dialog(HWND parent) {
    // v43: Pengaturan client BALIK tapi TERBATAS kayak kemarin
    // (v13/v33.22): cuma tab Tampilan + Umum (teks berjalan +
    // Chat aktif), dikunci password server (pw_prompt_client).
    // v41/v42 salah menghapus total. Server tetap 8 tab.
    static bool registered = false;
    if (!registered) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = SetDlgProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = "GameMenuSetDlg";
        RegisterClassA(&wc);
        registered = true;
    }
    RECT pr; GetWindowRect(parent, &pr);
    // v21: dialog diskala ikut DPI monitor (scaling Windows 125% di
    // PC Ade: font DEFAULT_GUI_FONT ikut membesar, tapi koordinat
    // kontrol tetap px fisik karena manifest PerMonitorV2 -> teks
    // kepotong kotak). Semua kontrol dibuat di koordinat 96dpi lalu
    // diskala sekaligus di bawah; ukuran dialog dibatasi area kerja
    // monitor supaya muat 1366x768 (640x520 x1,25 = 800x650).
    double dpiScale = 1.0;
    {
        typedef UINT (WINAPI *GetDpiForWindowFn)(HWND);
        HMODULE u32 = GetModuleHandleA("user32.dll");
        GetDpiForWindowFn fn = u32 ? (GetDpiForWindowFn)GetProcAddress(u32, "GetDpiForWindow") : nullptr;
        UINT dpi = fn ? fn(parent) : 0;
        if (!dpi) { HDC dc = GetDC(parent); if (dc) { dpi = (UINT)GetDeviceCaps(dc, LOGPIXELSX); ReleaseDC(parent, dc); } }
        if (dpi >= 72 && dpi <= 480) dpiScale = dpi / 96.0;
    }
    RECT work = pr;
    {
        HMONITOR mon = MonitorFromWindow(parent, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi; mi.cbSize = sizeof(mi);
        if (mon && GetMonitorInfoA(mon, &mi)) work = mi.rcWork;
    }
    // jangan sampai dialog lebih besar dari area kerja: kecilkan skala
    // (isi tetap bisa di-scroll, lihat setdlg_apply_scroll).
    if (660 * dpiScale > (work.right - work.left)) dpiScale = (work.right - work.left) / 660.0;
    if (565 * dpiScale > (work.bottom - work.top)) dpiScale = (work.bottom - work.top) / 565.0;
    if (dpiScale < 0.6) dpiScale = 0.6;
    int cw = (int)(640 * dpiScale + 0.5), ch = (int)(520 * dpiScale + 0.5);
    int w, h;
    dlg_rect(cw, ch, &w, &h);
    // v25 dlg_rect tidak menghitung WS_VSCROLL: scrollbar makan
    // lebar client, kontrol kanan (tombol Pilih x562+63) kepotong
    // di screenshot Ade. Tambah lebar scrollbar ke jendela.
    w += GetSystemMetrics(SM_CXVSCROLL);
    int x = work.left + ((work.right - work.left) - w) / 2;
    int y = work.top + ((work.bottom - work.top) - h) / 2;
    if (x < work.left) x = work.left;
    if (y < work.top) y = work.top;
    SetDlg dlg;
    dlg.dpiScale = dpiScale; // v24 popup Pilih emoji ikut skala
    dlg.bgColor = g_bgColor;
    dlg.bgCustom = g_bgCustom;
    dlg.bgImage = g_bgImage;
    dlg.bgW = g_bgW;
    dlg.bgH = g_bgH;
    strncpy(dlg.dbPath, g_dbPathCfg.c_str(), sizeof(dlg.dbPath) - 1);
    dlg.dbPath[sizeof(dlg.dbPath) - 1] = 0;
    strncpy(dlg.bgImageFile, g_bgImageFile, sizeof(dlg.bgImageFile) - 1);
    dlg.bgImageFile[sizeof(dlg.bgImageFile) - 1] = 0;
    dlg.bgThumb = load_thumb(dlg.bgImageFile);
    // v40: checkbox dari DISK, bukan memori basi.
#if GM_IS_SERVER
    maksimal_sinkron_disk("buka-pengaturan");
#endif // v43 client: g_maksimal dari server/cache/startup, dialog tidak sinkron disk
    // v23 snapshot Batal
    dlg.snapZoom=g_zoom; dlg.snapW=g_baseW; dlg.snapH=g_baseH; dlg.snapSkin=g_skin;
    dlg.snapCanClose=g_canClose; dlg.snapCloseAfter=g_closeAfterPlay;
    dlg.snapMinimize=g_minimizeAfterPlay; dlg.snapTicker=g_tickerOn;
    dlg.snapPanelW=SIDEBAR_W; dlg.snapPanelQr=g_panelQr;
    dlg.snapPanelQris=g_panelQris; dlg.snapPanelHarga=g_panelHarga;
    dlg.snapPanelUmum=g_panelUmum; dlg.snapPanelBuka=g_panelBuka;
    dlg.snapMaksimal=g_maksimal; dlg.snapOneGame=g_oneGame;
    dlg.snapProt=g_protActive; dlg.snapDrive=g_driveLetter;
    dlg.snapBgColor=g_bgColor; dlg.snapBgCustom=g_bgCustom;
    dlg.snapBgImage=g_bgImage; dlg.snapBgW=g_bgW; dlg.snapBgH=g_bgH;
    dlg.snapJudul=g_judul; dlg.snapBgFile=g_bgImageFile;
    dlg.snapServer=g_serverHost; dlg.snapPort=g_serverPort;
    dlg.snapDbPath=g_dbPathCfg; dlg.snapHarga=g_hargaText; dlg.snapUmum=g_umumText; dlg.snapTickerText=g_tickerText; // v32
    g_sdlg = &dlg;
    HWND hwnd = CreateWindowA("GameMenuSetDlg", "Pengaturan",
        WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VSCROLL | WS_CLIPCHILDREN,
        x, y, w, h, parent, NULL, GetModuleHandleA(NULL), NULL);
    if (!hwnd) { g_sdlg = nullptr; return false; }
    dlg.hwnd = hwnd;
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    // --- tab control: 5 tab (Tampilan, Database, Proteksi, Panel Kiri, Umum) ---
    // Isi tiap tab dibuat di bawah (area konten y=40..306); tombol
    // Terapkan/Simpan/Batal di bawah tab, selalu kelihatan.
    dlg.hTab = CreateWindowA(WC_TABCONTROL, "",
        WS_VISIBLE | WS_CHILD | TCS_TABS,
        12, 8, 616, 24, hwnd, (HMENU)ST_TAB, NULL, NULL);
    SendMessageA(dlg.hTab, WM_SETFONT, (WPARAM)f, TRUE);
    {
#if GM_IS_CLIENT
        const char* tabNames[2] = {"Tampilan", "Umum"}; // v43 terbatas kayak kemarin
        for (int i = 0; i < 2; i++) {
#else
        const char* tabNames[8] = {"Tampilan", "Panel Kiri", "Umum", "Proteksi", "Database", "Jaringan", "Chat", "Tagihan"};
        for (int i = 0; i < 8; i++) {
#endif
            TCITEMA ti = {0};
            ti.mask = TCIF_TEXT;
            ti.pszText = (LPSTR)tabNames[i];
            TabCtrl_InsertItem(dlg.hTab, i, &ti);
        }
    }
    // ===== TAB 0: Tampilan =====
    HWND hL1 = CreateWindowA("STATIC", "Ukuran Poster",
        WS_VISIBLE | WS_CHILD, 12, 40, 200, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL1, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, hL1);
    HWND hL2 = CreateWindowA("STATIC", "Perbesaran:",
        WS_VISIBLE | WS_CHILD, 12, 66, 80, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL2, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, hL2);
    dlg.hZoom = CreateWindowA(TRACKBAR_CLASSA, "",
        WS_VISIBLE | WS_CHILD | TBS_HORZ | TBS_AUTOTICKS,
        92, 62, 220, 26, hwnd, (HMENU)ST_ZOOM, NULL, NULL);
    SendMessageA(dlg.hZoom, TBM_SETRANGE, TRUE, MAKELPARAM(50, 200));
    SendMessageA(dlg.hZoom, TBM_SETPOS, TRUE, g_zoom);
    SendMessageA(dlg.hZoom, TBM_SETPAGESIZE, 0, 10);
    SendMessageA(dlg.hZoom, TBM_SETLINESIZE, 0, 5);
    tab_reg(&dlg, 0, dlg.hZoom);
    char pct[16];
    snprintf(pct, sizeof(pct), "%d%%", g_zoom);
    dlg.hZoomPct = CreateWindowA("STATIC", pct,
        WS_VISIBLE | WS_CHILD, 318, 66, 50, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(dlg.hZoomPct, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, dlg.hZoomPct);
    HWND hL3 = CreateWindowA("STATIC", "Lebar:",
        WS_VISIBLE | WS_CHILD, 12, 98, 45, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL3, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, hL3);
    char wb[16], hb[16];
    snprintf(wb, sizeof(wb), "%d", g_baseW);
    snprintf(hb, sizeof(hb), "%d", g_baseH);
    dlg.hW = CreateWindowA("EDIT", wb,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER | ES_AUTOHSCROLL,
        60, 94, 60, 24, hwnd, (HMENU)ST_W, NULL, NULL);
    SendMessageA(dlg.hW, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, dlg.hW);
    HWND hL4 = CreateWindowA("STATIC", "Tinggi:",
        WS_VISIBLE | WS_CHILD, 140, 98, 45, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL4, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, hL4);
    dlg.hH = CreateWindowA("EDIT", hb,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER | ES_AUTOHSCROLL,
        190, 94, 60, 24, hwnd, (HMENU)ST_H, NULL, NULL);
    SendMessageA(dlg.hH, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, dlg.hH);
    HWND hL5 = CreateWindowA("STATIC", "(pixel, 60-400)",
        WS_VISIBLE | WS_CHILD, 260, 98, 180, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL5, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, hL5);
    HWND hL6 = CreateWindowA("STATIC", "Tampilan",
        WS_VISIBLE | WS_CHILD, 12, 134, 200, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL6, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, hL6);
    HWND hL7 = CreateWindowA("STATIC", "Skin:",
        WS_VISIBLE | WS_CHILD, 12, 158, 45, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL7, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, hL7);
    dlg.hSkin0 = CreateWindowA("BUTTON", "Gelap",
        WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON | WS_GROUP,
        60, 158, 80, 20, hwnd, (HMENU)ST_SKIN0, NULL, NULL);
    SendMessageA(dlg.hSkin0, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, dlg.hSkin0);
    dlg.hSkin1 = CreateWindowA("BUTTON", "Terang",
        WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON,
        150, 158, 80, 20, hwnd, (HMENU)ST_SKIN1, NULL, NULL);
    SendMessageA(dlg.hSkin1, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, dlg.hSkin1);
    SendMessageA(g_skin ? dlg.hSkin1 : dlg.hSkin0, BM_SETCHECK, BST_CHECKED, 0);
    HWND hLbg = CreateWindowA("STATIC", "Background",
        WS_VISIBLE | WS_CHILD, 12, 192, 200, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLbg, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, hLbg);
    // kotak preview background digambar di WM_PAINT (12,216)-(72,240)
    HWND hBg = CreateWindowA("BUTTON", "Pilih Warna...",
        WS_VISIBLE | WS_CHILD, 84, 216, 100, 26, hwnd, (HMENU)ST_BG, NULL, NULL);
    SendMessageA(hBg, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, hBg);
    HWND hBgImg = CreateWindowA("BUTTON", "Cari Gambar...", // v20
        WS_VISIBLE | WS_CHILD, 194, 216, 110, 26, hwnd, (HMENU)ST_BGIMG, NULL, NULL);
    SendMessageA(hBgImg, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, hBgImg);
    HWND hBgDef = CreateWindowA("BUTTON", "Ikuti Skin",
        WS_VISIBLE | WS_CHILD, 314, 216, 90, 26, hwnd, (HMENU)ST_BGDEF, NULL, NULL);
    SendMessageA(hBgDef, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, hBgDef);
    dlg.hBgWLab = CreateWindowA("STATIC", "Lebar:",
        WS_VISIBLE | WS_CHILD, 12, 248, 50, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(dlg.hBgWLab, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, dlg.hBgWLab);
    char bwb[16]; snprintf(bwb, sizeof(bwb), "%d", dlg.bgW);
    dlg.hBgW = CreateWindowA("EDIT", bwb,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, 70, 246, 60, 22, hwnd, (HMENU)ST_BGW, NULL, NULL);
    SendMessageA(dlg.hBgW, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, dlg.hBgW);
    HWND hLbg2p = CreateWindowA("STATIC", "%",
        WS_VISIBLE | WS_CHILD, 135, 248, 20, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLbg2p, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, hLbg2p);
    dlg.hBgHLab = CreateWindowA("STATIC", "Tinggi:",
        WS_VISIBLE | WS_CHILD, 170, 248, 50, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(dlg.hBgHLab, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, dlg.hBgHLab);
    char bhb[16]; snprintf(bhb, sizeof(bhb), "%d", dlg.bgH);
    dlg.hBgH = CreateWindowA("EDIT", bhb,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, 225, 246, 60, 22, hwnd, (HMENU)ST_BGH, NULL, NULL);
    SendMessageA(dlg.hBgH, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, dlg.hBgH);
    HWND hLbg2q = CreateWindowA("STATIC", "%",
        WS_VISIBLE | WS_CHILD, 290, 248, 20, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLbg2q, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, hLbg2q);
    // v37: Buka maximize di tab Tampilan, langsung berlaku pas
    // Terapkan/Simpan (tidak nunggu restart lagi).
#if GM_IS_CLIENT
    // v43: maximize TETAP KELIHATAN di client tapi mati --
    // diatur dari server saja (MAKSIMAL= dua arah v42).
    dlg.hMaximal = CreateWindowA("BUTTON", "Buka maximize (diatur dari server)",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 312, 380, 20, hwnd, (HMENU)ST_MAXIMAL, NULL, NULL);
#else
    dlg.hMaximal = CreateWindowA("BUTTON", "Buka maximize (PC nyala langsung maximize)",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 312, 340, 20, hwnd, (HMENU)ST_MAXIMAL, NULL, NULL);
#endif
    SendMessageA(dlg.hMaximal, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 0, dlg.hMaximal);
    SendMessageA(dlg.hMaximal, BM_SETCHECK, g_maksimal ? BST_CHECKED : BST_UNCHECKED, 0);
#if GM_IS_CLIENT
    EnableWindow(dlg.hMaximal, FALSE);
#endif
    EnableWindow(dlg.hBgWLab, dlg.bgImage);
    EnableWindow(dlg.hBgW, dlg.bgImage);
    EnableWindow(dlg.hBgHLab, dlg.bgImage);
    EnableWindow(dlg.hBgH, dlg.bgImage);
    // ===== TAB 2: Umum =====
    HWND hLgm = CreateWindowA("STATIC", "GameMenu",
        WS_VISIBLE | WS_CHILD, 12, 40, 200, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLgm, WM_SETFONT, (WPARAM)f, TRUE);
tab_reg(&dlg, 2, hLgm);
    dlg.hClose = CreateWindowA("BUTTON", "GameMenu bisa ditutup (tombol X)",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 64, 320, 20, hwnd, (HMENU)ST_CLOSE, NULL, NULL);
    SendMessageA(dlg.hClose, WM_SETFONT, (WPARAM)f, TRUE);
tab_reg(&dlg, 2, dlg.hClose);
    SendMessageA(dlg.hClose, BM_SETCHECK, can_close_effective() ? BST_CHECKED : BST_UNCHECKED, 0);
#if GM_IS_CLIENT
    if (g_canCloseFromServer)
        SetWindowTextA(dlg.hClose, "GameMenu bisa ditutup (tombol X) (diatur dari server)");
#endif
    // v31: tutup menu sesudah game dibuka (client saja; server di-disable)
    dlg.hCloseAfter = CreateWindowA("BUTTON", "Tutup GameMenu sesudah game dibuka",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 92, 600, 20, hwnd, (HMENU)ST_CLOSEAFTER, NULL, NULL);
    SendMessageA(dlg.hCloseAfter, WM_SETFONT, (WPARAM)f, TRUE);
tab_reg(&dlg, 2, dlg.hCloseAfter);
    SendMessageA(dlg.hCloseAfter, BM_SETCHECK, g_closeAfterPlay ? BST_CHECKED : BST_UNCHECKED, 0);
#if GM_IS_SERVER
    // v33.1 GLOBAL: checkbox ini pengatur buat SEMUA client (nilai dikirim
    // via HELLO CLOSEAFTER). Server sendiri tidak pernah auto-close (jalur
    // auto-close client-only) — checkbox ini bukan buat server.
    SetWindowTextA(dlg.hCloseAfter, "Tutup GameMenu client sesudah game dibuka");
#elif GM_IS_CLIENT
    // v32: kalau terhubung ke server dan server mengirim CLOSEAFTER, tampilkan
    // nilai server dan kunci kontrol (diatur dari server); kalau tidak,
    // tampilkan nilai lokal dan bisa diubah seperti v31.
    if (g_closeAfterFromServer) { // v23 cache server juga kunci
        SendMessageA(dlg.hCloseAfter, BM_SETCHECK, g_closeAfterServer ? BST_CHECKED : BST_UNCHECKED, 0);
        EnableWindow(dlg.hCloseAfter, FALSE);
        SetWindowTextA(dlg.hCloseAfter, "Tutup GameMenu sesudah game dibuka (diatur dari server)");
    }
#endif
    // v33.13: minimize ke taskbar sesudah game dibuka (GLOBAL, pola sama
    // seperti hCloseAfter: server pengatur buat semua client via HELLO
    // MINIMIZE; client pakai nilai server selama terhubung, kalau tidak
    // terhubung pakai nilai lokal).
    dlg.hMinimize = CreateWindowA("BUTTON", "Minimize ke taskbar saat game diklik",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 120, 600, 20, hwnd, (HMENU)ST_MINIMIZE, NULL, NULL);
    SendMessageA(dlg.hMinimize, WM_SETFONT, (WPARAM)f, TRUE);
tab_reg(&dlg, 2, dlg.hMinimize);
    SendMessageA(dlg.hMinimize, BM_SETCHECK, g_minimizeAfterPlay ? BST_CHECKED : BST_UNCHECKED, 0);
#if GM_IS_SERVER
    // v33.13 GLOBAL: checkbox ini pengatur buat SEMUA client (nilai dikirim
    // via HELLO MINIMIZE). Server sendiri tidak pernah auto-minimize.
    SetWindowTextA(dlg.hMinimize, "Minimize GameMenu client ke taskbar saat game diklik");
#elif GM_IS_CLIENT
    // kalau terhubung ke server dan server mengirim MINIMIZE, tampilkan
    // nilai server dan kunci kontrol (diatur dari server); kalau tidak,
    // tampilkan nilai lokal dan bisa diubah.
    if (g_minimizeFromServer) { // v23 cache server juga kunci
        SendMessageA(dlg.hMinimize, BM_SETCHECK, g_minimizeServer ? BST_CHECKED : BST_UNCHECKED, 0);
        EnableWindow(dlg.hMinimize, FALSE);
        SetWindowTextA(dlg.hMinimize, "Minimize ke taskbar saat game diklik (diatur dari server)");
    }
#endif
    // v33.16: teks berjalan pengumuman (per-client, tampilan sendiri) —
    // checkbox dikembalikan dari v33.14 dengan label baru tanpa "antrean"
    // (bacaan antrean tetap dihapus dari ticker, v33.14).
#if GM_IS_CLIENT
    // v43 Umum client cuma 2 checkbox: ticker naik ke atas
    dlg.hTicker = CreateWindowA("BUTTON", "Tampilkan teks berjalan",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 64, 300, 20, hwnd, (HMENU)ST_TICKER, NULL, NULL);
#else
    dlg.hTicker = CreateWindowA("BUTTON", "Tampilkan teks berjalan",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 148, 300, 20, hwnd, (HMENU)ST_TICKER, NULL, NULL);
#endif
    SendMessageA(dlg.hTicker, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 2, dlg.hTicker);
    SendMessageA(dlg.hTicker, BM_SETCHECK, g_tickerOn ? BST_CHECKED : BST_UNCHECKED, 0);
    // v2 gabungan: saklar ON/OFF chat di tab Umum (server + client).
    // OFF client = tombol+jendela chat sembunyi, poll inbox berhenti.
    // OFF server = poll Telegram + inbox HTTP berhenti, GameMenu tetap
    // jalan. Berlaku langsung saat Terapkan/Simpan, tanpa restart.
    dlg.chatOnPrev = ChatGabungGetOn()!=0; // v23 keadaan memori
#if GM_IS_CLIENT
    // v43: di client Chat aktif tampil di tab Umum (kayak
    // kemarin), bukan tab Chat. Satu kontrol, tidak dobel.
    dlg.hChatOn = CreateWindowA("BUTTON", "Chat aktif (ON/OFF chat)",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 92, 360, 20, hwnd, (HMENU)ST_CHATON, NULL, NULL);
    SendMessageA(dlg.hChatOn, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 2, dlg.hChatOn);
    SendMessageA(dlg.hChatOn, BM_SETCHECK, dlg.chatOnPrev ? BST_CHECKED : BST_UNCHECKED, 0);
    HWND hChatNote = CreateWindowA("STATIC",
        "Klik centang = chat langsung ON/OFF, tanpa restart.\r\n"
        "Tersimpan di chat-onoff.txt sebelah program (isi on/off).",
        WS_VISIBLE | WS_CHILD, 12, 116, 560, 32, hwnd, NULL, NULL, NULL);
    SendMessageA(hChatNote, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 2, hChatNote);
#else
    dlg.hChatOn = CreateWindowA("BUTTON", "Chat aktif (ON/OFF chat)",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 40, 360, 20, hwnd, (HMENU)ST_CHATON, NULL, NULL);
    SendMessageA(dlg.hChatOn, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 6, dlg.hChatOn);
    SendMessageA(dlg.hChatOn, BM_SETCHECK, dlg.chatOnPrev ? BST_CHECKED : BST_UNCHECKED, 0);
    HWND hChatNote = CreateWindowA("STATIC",
        "Klik centang = chat langsung ON/OFF, tanpa restart.\r\n"
        "Tersimpan di chat-onoff.txt sebelah program (isi on/off).",
        WS_VISIBLE | WS_CHILD, 12, 64, 560, 32, hwnd, NULL, NULL, NULL);
    SendMessageA(hChatNote, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 6, hChatNote);
#endif
#if GM_IS_CLIENT
    // v15: semua tab tampil di client; pengaturan global server terkunci.
    EnableWindow(dlg.hClose, FALSE);
#endif
    // ===== TAB 3: Proteksi + Password + Keamanan Game =====
    HWND hL8 = CreateWindowA("STATIC", "Proteksi",
        WS_VISIBLE | WS_CHILD, 12, 40, 200, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL8, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, hL8);
    dlg.hProt = CreateWindowA("BUTTON", "Proteksi aktif",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 64, 200, 20, hwnd, (HMENU)ST_PROT, NULL, NULL);
    SendMessageA(dlg.hProt, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, dlg.hProt);
    SendMessageA(dlg.hProt, BM_SETCHECK, g_protActive ? BST_CHECKED : BST_UNCHECKED, 0);
    HWND hProtSet = CreateWindowA("BUTTON", "Pengaturan Proteksi...",
        WS_VISIBLE | WS_CHILD, 12, 92, 180, 26, hwnd, (HMENU)ST_PROTSET, NULL, NULL);
    SendMessageA(hProtSet, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, hProtSet);
    HWND hL9 = CreateWindowA("STATIC", "Password Pengaturan",
        WS_VISIBLE | WS_CHILD, 12, 132, 200, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL9, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, hL9);
    HWND hL10 = CreateWindowA("STATIC", "Password baru:",
        WS_VISIBLE | WS_CHILD, 12, 156, 100, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL10, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, hL10);
    dlg.hPw1 = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL,
        120, 152, 140, 24, hwnd, (HMENU)ST_PW1, NULL, NULL);
    SendMessageA(dlg.hPw1, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, dlg.hPw1);
    HWND hL11 = CreateWindowA("STATIC", "Ulangi:",
        WS_VISIBLE | WS_CHILD, 270, 156, 50, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL11, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, hL11);
    dlg.hPw2 = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL,
        320, 152, 120, 24, hwnd, (HMENU)ST_PW2, NULL, NULL);
    SendMessageA(dlg.hPw2, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, dlg.hPw2);
    HWND hPwSave = CreateWindowA("BUTTON", "Atur Password",
        WS_VISIBLE | WS_CHILD, 12, 184, 120, 26, hwnd, (HMENU)ST_PWSAVE, NULL, NULL);
    SendMessageA(hPwSave, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, hPwSave);
    dlg.hPwStatus = CreateWindowA("STATIC", pw_has() ? "Password: sudah diatur" : "Password: belum diatur",
        WS_VISIBLE | WS_CHILD, 140, 188, 300, 18, hwnd, (HMENU)ST_PWSTATUS, NULL, NULL);
    SendMessageA(dlg.hPwStatus, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, dlg.hPwStatus);
    HWND hNote1 = CreateWindowA("STATIC", "Kosongkan kedua kolom lalu Atur Password buat hapus password.",
        WS_VISIBLE | WS_CHILD, 12, 216, 436, 16, hwnd, NULL, NULL, NULL);
    SendMessageA(hNote1, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, hNote1);
#if GM_IS_SERVER
    const char* pwNote = "Kalau lupa password, hapus file password.txt di folder Data.";
#else
    const char* pwNote = "Password diatur di server; client memverifikasi ke server.";
#endif
#if GM_IS_CLIENT
    EnableWindow(dlg.hPw1,FALSE); EnableWindow(dlg.hPw2,FALSE); EnableWindow(hPwSave,FALSE);
#endif
    HWND hNote2 = CreateWindowA("STATIC", pwNote,
        WS_VISIBLE | WS_CHILD, 12, 234, 436, 16, hwnd, NULL, NULL, NULL);
    SendMessageA(hNote2, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, hNote2);
    // v33: Keamanan Game — 1-game + kunci drive (server saja; client cuma lihat)
    HWND hLsec = CreateWindowA("STATIC", "Keamanan Game",
        WS_VISIBLE | WS_CHILD, 12, 254, 200, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLsec, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, hLsec);
    dlg.hOneGame = CreateWindowA("BUTTON", "Cuma 1 game yang jalan (berlaku semua client)",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 276, 340, 20, hwnd, (HMENU)ST_ONEGAME, NULL, NULL);
    SendMessageA(dlg.hOneGame, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, dlg.hOneGame);
    dlg.hDriveLock = CreateWindowA("BUTTON", "Kunci drive game di client (server tidak dikunci)",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 300, 340, 20, hwnd, (HMENU)ST_DRIVELOCK, NULL, NULL);
    SendMessageA(dlg.hDriveLock, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, dlg.hDriveLock);
    HWND hLdl = CreateWindowA("STATIC", "Huruf:",
        WS_VISIBLE | WS_CHILD, 355, 304, 40, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLdl, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, hLdl);
    char dlb[2] = {0, 0};
#if GM_IS_SERVER
    SendMessageA(dlg.hOneGame, BM_SETCHECK, g_oneGame ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageA(dlg.hDriveLock, BM_SETCHECK, g_driveLetter ? BST_CHECKED : BST_UNCHECKED, 0);
    if (g_driveLetter) dlb[0] = g_driveLetter;
#else
    // client: nilai dari server (atau cache), kontrol di-disable
    SendMessageA(dlg.hOneGame, BM_SETCHECK, onegame_enabled() ? BST_CHECKED : BST_UNCHECKED, 0);
    EnableWindow(dlg.hOneGame, FALSE);
    char dlc = drivelock_effective();
    SendMessageA(dlg.hDriveLock, BM_SETCHECK, dlc ? BST_CHECKED : BST_UNCHECKED, 0);
    EnableWindow(dlg.hDriveLock, FALSE);
    if (dlc) dlb[0] = dlc;
#endif
    dlg.hDriveLetter = CreateWindowA("EDIT", dlb,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | ES_UPPERCASE,
        400, 300, 30, 20, hwnd, (HMENU)ST_DRIVELETTER, NULL, NULL);
    SendMessageA(dlg.hDriveLetter, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 3, dlg.hDriveLetter);
#if GM_IS_CLIENT
    EnableWindow(dlg.hDriveLetter, FALSE);
#endif
    // ===== TAB 4: Database =====
    HWND hLdb = CreateWindowA("STATIC", "Database (server/client):",
        WS_VISIBLE | WS_CHILD, 12, 40, 300, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLdb, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 4, hLdb);
    dlg.hDb = CreateWindowA("EDIT", dlg.dbPath,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        12, 64, 300, 24, hwnd, (HMENU)ST_DB, NULL, NULL);
    SendMessageA(dlg.hDb, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 4, dlg.hDb);
    HWND hDbSet = CreateWindowA("BUTTON", "Cari Folder...", // v20 nama sama tombol Cari lain, posisi tetap di ujung kotak
        WS_VISIBLE | WS_CHILD, 320, 62, 120, 26, hwnd, (HMENU)ST_DBSET, NULL, NULL);
    SendMessageA(hDbSet, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 4, hDbSet);
    HWND hLdb2 = CreateWindowA("STATIC",
        "Kosong = di sebelah exe. Isi folder server biar sama.",
        WS_VISIBLE | WS_CHILD, 12, 94, 436, 16, hwnd, NULL, NULL, NULL);
    SendMessageA(hLdb2, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 4, hLdb2);
#if GM_IS_CLIENT
    // v30 client: pengaturan Database hanya di server — matikan kontrolnya
    EnableWindow(dlg.hDb, FALSE);
    EnableWindow(hDbSet, FALSE);
    SetWindowTextA(hLdb, "Database: hanya di server (client ambil dari server).");
    SetWindowTextA(hLdb2, "Alamat server diatur di tab Jaringan.");
#endif
    // ===== TAB 1: Panel Kiri =====
    HWND hLpanel = CreateWindowA("STATIC", "Panel Kiri (QRIS / HARGA / PENGUMUMAN)",
        WS_VISIBLE | WS_CHILD, 12, 40, 300, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLpanel, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 1, hLpanel);
    HWND hLpw = CreateWindowA("STATIC", "Lebar panel:",
        WS_VISIBLE | WS_CHILD, 12, 64, 85, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLpw, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 1, hLpw);
    char plw[16]; snprintf(plw, sizeof(plw), "%d", SIDEBAR_W);
    dlg.hPanelW = CreateWindowA("EDIT", plw,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER | ES_AUTOHSCROLL,
        100, 60, 55, 24, hwnd, (HMENU)ST_PANELW, NULL, NULL);
    SendMessageA(dlg.hPanelW, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 1, dlg.hPanelW);
    HWND hLpq = CreateWindowA("STATIC", "Ukuran QR:",
        WS_VISIBLE | WS_CHILD, 170, 64, 75, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLpq, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 1, hLpq);
    char pqr2[16]; snprintf(pqr2, sizeof(pqr2), "%d", g_panelQr);
    dlg.hPanelQr = CreateWindowA("EDIT", pqr2,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER | ES_AUTOHSCROLL,
        250, 60, 55, 24, hwnd, (HMENU)ST_PANELQR, NULL, NULL);
    SendMessageA(dlg.hPanelQr, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 1, dlg.hPanelQr);
    HWND hLpq2 = CreateWindowA("STATIC", "(0 = 200 tetap)",
        WS_VISIBLE | WS_CHILD, 315, 64, 130, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLpq2, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 1, hLpq2);
    dlg.hPanelQris = CreateWindowA("BUTTON", "Tampilkan QRIS",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 92, 120, 20, hwnd, (HMENU)ST_PANELQRIS, NULL, NULL);
    SendMessageA(dlg.hPanelQris, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 1, dlg.hPanelQris);
    SendMessageA(dlg.hPanelQris, BM_SETCHECK, g_panelQris ? BST_CHECKED : BST_UNCHECKED, 0);
    dlg.hPanelHarga = CreateWindowA("BUTTON", "Tampilkan HARGA",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 140, 92, 130, 20, hwnd, (HMENU)ST_PANELHARGA, NULL, NULL);
    SendMessageA(dlg.hPanelHarga, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 1, dlg.hPanelHarga);
    SendMessageA(dlg.hPanelHarga, BM_SETCHECK, g_panelHarga ? BST_CHECKED : BST_UNCHECKED, 0);
    dlg.hPanelUmum = CreateWindowA("BUTTON", "Tampilkan PENGUMUMAN",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 280, 92, 165, 20, hwnd, (HMENU)ST_PANELUMUM, NULL, NULL);
    SendMessageA(dlg.hPanelUmum, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 1, dlg.hPanelUmum);
    SendMessageA(dlg.hPanelUmum, BM_SETCHECK, g_panelUmum ? BST_CHECKED : BST_UNCHECKED, 0);
    dlg.hPanelBuka = CreateWindowA("BUTTON", "Panel terbuka tiap dibuka",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, 12, 120, 200, 20, hwnd, (HMENU)ST_PANELBUKA, NULL, NULL);
    SendMessageA(dlg.hPanelBuka, WM_SETFONT, (WPARAM)f, TRUE);
    tab_reg(&dlg, 1, dlg.hPanelBuka);
    SendMessageA(dlg.hPanelBuka, BM_SETCHECK, g_panelBuka ? BST_CHECKED : BST_UNCHECKED, 0);
    // v37: checkbox Buka maximize pindah ke tab Tampilan (di bawah),
    // Ade nyari di Tampilan, dulu nyangkut di Panel Kiri.

    // ===== v15: kontrol tambahan semua tab =====
    auto mkLab=[&](int tab,const char* txt,int x,int y,int w){ HWND h=CreateWindowA("STATIC",txt,WS_VISIBLE|WS_CHILD,x,y,w,18,hwnd,NULL,NULL,NULL); SendMessageA(h,WM_SETFONT,(WPARAM)f,TRUE); tab_reg(&dlg,tab,h); return h; };
    auto mkEdit=[&](int tab,int id,const std::string& val,int x,int y,int w,int hgt,bool multi=false,bool pass=false){
      DWORD st=WS_VISIBLE|WS_CHILD|WS_BORDER|ES_AUTOHSCROLL; if(multi)st|=ES_MULTILINE|ES_AUTOVSCROLL|WS_VSCROLL|WS_HSCROLL|ES_WANTRETURN; if(pass)st|=ES_PASSWORD;
      HWND h=CreateWindowA("EDIT",(multi?to_crlf(val):val).c_str(),st,x,y,w,hgt,hwnd,(HMENU)(INT_PTR)id,NULL,NULL); SendMessageA(h,WM_SETFONT,(WPARAM)f,TRUE); tab_reg(&dlg,tab,h);
      if(multi) SendMessageA(h,EM_LIMITTEXT,60000,0); // v23 jangan terpotong 30rb diam-diam
      return h; };
    auto mkBtn=[&](int tab,int id,const char* txt,int x,int y,int w){ HWND h=CreateWindowA("BUTTON",txt,WS_VISIBLE|WS_CHILD,x,y,w,26,hwnd,(HMENU)(INT_PTR)id,NULL,NULL); SendMessageA(h,WM_SETFONT,(WPARAM)f,TRUE); tab_reg(&dlg,tab,h); return h; };
    auto mkChk=[&](int tab,int id,const char* txt,int x,int y,int w,bool on){ HWND h=CreateWindowA("BUTTON",txt,WS_VISIBLE|WS_CHILD|BS_AUTOCHECKBOX,x,y,w,20,hwnd,(HMENU)(INT_PTR)id,NULL,NULL); SendMessageA(h,WM_SETFONT,(WPARAM)f,TRUE); tab_reg(&dlg,tab,h); SendMessageA(h,BM_SETCHECK,on?BST_CHECKED:BST_UNCHECKED,0); return h; };
    // v19: edit wide buat emoji (nilai UTF-8 dari file -> UTF-16 di kotak)
    auto mkEditU=[&](int tab,int id,const std::string& val,int x,int y,int w,int hgt,bool multi=false){
      DWORD st=WS_VISIBLE|WS_CHILD|WS_BORDER|ES_AUTOHSCROLL; if(multi)st|=ES_MULTILINE|ES_AUTOVSCROLL|WS_VSCROLL|WS_HSCROLL|ES_WANTRETURN;
      HWND h=CreateWindowW(L"EDIT",utf8_to_w(val).c_str(),st,x,y,w,hgt,hwnd,(HMENU)(INT_PTR)id,NULL,NULL);
      SendMessageW(h,WM_SETFONT,(WPARAM)f,TRUE); tab_reg(&dlg,tab,h);
      if(multi) SendMessageW(h,EM_LIMITTEXT,60000,0); // v27 sama mkEdit
      emoji_edit_install(h); return h; }; // v22 paste emoji CF_UNICODETEXT
    // Tampilan: judul
    mkLab(0,"Judul jendela:",12,282,110); dlg.hJudul=mkEdit(0,ST_JUDUL,g_judul,125,278,200,24); SendMessageA(dlg.hJudul,EM_LIMITTEXT,200,0);
    // v20: kotak nama file gambar latar + tombol Cari di ujungnya
    // (tombolnya sama dengan Cari Gambar di atas, hasil masuk kotak)
    mkLab(0,"Gambar latar:",335,282,85);
    dlg.hBgImgPath=mkEdit(0,ST_BGIMG_PATH,dlg.bgImageFile,422,278,130,24);
    mkBtn(0,ST_BGIMG,"Cari...",557,277,70);
    // Panel Kiri: harga/pengumuman/qris
    mkLab(1,"Isi HARGA:",12,152,200);
#if GM_IS_CLIENT
    dlg.hHarga=mkEditU(1,ST_HARGA,g_hargaText,12,172,300,130,true);
#else
    dlg.hHarga=mkEditU(1,ST_HARGA,cfg_read_any("harga.txt"),12,172,300,130,true);
#endif
    mkLab(1,"Isi PENGUMUMAN:",325,152,200);
#if GM_IS_CLIENT
    dlg.hUmumTxt=mkEditU(1,ST_UMUMTXT,g_umumText,325,172,300,130,true);
#else
    dlg.hUmumTxt=mkEditU(1,ST_UMUMTXT,cfg_read_any("pengumuman.txt"),325,172,300,130,true);
#endif
    // v20: kotak path gambar QRIS + tombol Cari di ujungnya
    mkLab(1,"Gambar QRIS:",12,316,90);
    { std::string qp; const char* cand[3]={"qris.png","qris.jpg","qris.jpeg"};
      for(int i=0;i<3;i++){ std::string c=data_path_read(cand[i]);
        if(GetFileAttributesA(c.c_str())!=INVALID_FILE_ATTRIBUTES){ qp=c; break; } }
      dlg.hQrisPath=mkEdit(1,ST_QRIS_PATH,qp,105,312,420,24); }
    HWND hQrisBrowse=mkBtn(1,ST_QRISFILE,"Cari...",530,311,85);
    mkLab(1,"Gambar QRIS yang dipilih disalin ke folder Data.",12,342,400);
#if GM_IS_CLIENT
    // v23: isi panel milik server, client cuma lihat nilai efektif
    EnableWindow(dlg.hHarga,FALSE); EnableWindow(dlg.hUmumTxt,FALSE);
    EnableWindow(dlg.hQrisPath,FALSE); EnableWindow(hQrisBrowse,FALSE);
#endif
    // Umum: daftar/kecuali
    HWND hDaftarLab=mkLab(2,"Daftar game 1-game (satu exe per baris):",12,186,300); dlg.hDaftarGame=mkEdit(2,ST_DAFTARGAME,cfg_read_any("daftar-game.txt"),12,206,300,192,true); // v28 naik, celah kosong diisi
    HWND hDaftarImp=mkBtn(2,ST_IMPEXP0+2,"Impor txt",12,406,145); HWND hDaftarExp=mkBtn(2,ST_IMPEXP0+3,"Ekspor txt",167,406,145);
#if GM_IS_CLIENT
    EnableWindow(dlg.hDaftarGame,FALSE); EnableWindow(hDaftarImp,FALSE); EnableWindow(hDaftarExp,FALSE); // milik server
#endif
    HWND hKecualiLab=mkLab(2,"Pengecualian 1-game:",325,186,200); dlg.hKecuali=mkEdit(2,ST_KECUALI,cfg_read_any("kecuali-1game.txt"),325,206,300,192,true);
    HWND hKecualiImp=mkBtn(2,ST_IMPEXP0+4,"Impor txt",325,406,145); HWND hKecualiExp=mkBtn(2,ST_IMPEXP0+5,"Ekspor txt",480,406,145);
#if GM_IS_CLIENT
    EnableWindow(dlg.hKecuali,FALSE); EnableWindow(hKecualiImp,FALSE); EnableWindow(hKecualiExp,FALSE); // milik server
#endif
    // v32: kotak isi teks berjalan di sebelah checkbox tab Umum
    // (Ade 14 Des 01:56 "nulisnya di mana ini"). Dulu isinya cuma
    // dari PENGUMUMAN tab Panel Kiri, tidak kelihatan hubungannya.
    // Kosong = ikut PENGUMUMAN. Milik server; client lihat nilai
    // efektif dari server, kotak terkunci.
    HWND hTickerTxtLab=mkLab(2,"Isi teks berjalan:",325,148,110);
#if GM_IS_CLIENT
    dlg.hTickerTxt=mkEditU(2,ST_TICKERTXT,g_tickerText,440,144,185,24);
    EnableWindow(dlg.hTickerTxt,FALSE);
#else
    dlg.hTickerTxt=mkEditU(2,ST_TICKERTXT,cfg_read_any("teks-berjalan.txt"),440,144,185,24);
#endif
    SendMessageW(dlg.hTickerTxt,EM_LIMITTEXT,500,0);
    // Proteksi: kata, redirect, kill, kunci file
    // v30: satu kotak kata blokir (utama+tambahan digabung dedup,
    // Ade 14 Des 01:47 "gabungin aja ngapain ada 2"). Nambah kata
    // tinggal tambah baris di kotak ini. Simpan = satu file
    // kata-blokir.txt, file tambahan lama dihapus.
    mkLab(3,"Kata blokir (satu per baris):",460,40,165); dlg.hKata=mkEdit(3,ST_KATABLOKIR,kata_blokir_gabung(),460,60,165,186,true);
    mkBtn(3,ST_IMPEXP0+0,"Impor txt",460,252,80); mkBtn(3,ST_IMPEXP0+1,"Ekspor txt",545,252,80);
    mkLab(3,"Redirect sesudah diblokir:",12,334,190); dlg.hRedirect=mkEdit(3,ST_REDIRECT,g_protRedirect,205,330,300,24); // v28 dulu y308 menimpa Kunci drive
    dlg.hKill=mkChk(3,ST_KILL,"Matikan browser (bukan cuma tutup tab)",12,362,320,g_protKill!=0);
    mkLab(3,"Proteksi file config folder:",12,390,220);
    mkBtn(3,ST_LOCKFILES,"Kunci File",12,410,110); mkBtn(3,ST_UNLOCKFILES,"Buka Kunci",132,410,110);
    dlg.hLockStatus=mkLab(3,cfg_is_locked()?"File config: TERKUNCI":"File config: terbuka (bisa diedit dari folder)",255,414,360);
    mkLab(3,"Terkunci = disembunyikan + tidak bisa diedit user biasa + token teracak. Admin bisa bobol.",12,442,610); // v28 dipendekkan biar tidak kepotong
    // Database: covers/kategori/games.
    // v26: kotak Barang Tagihan dihapus dari sini (daftar barang/
    // lambang cukup di tab Tagihan).
    // v29: form Akun pelanggan + Persetujuan akun baru DIHAPUS dari
    // sini (Ade 14 Des 01:39-01:40: "ini bukannya sama" dengan
    // dialog Kelola Akun Pelanggan, "yang di Pengaturan yang
    // dihapus"). Akun pelanggan cukup satu tempat: dialog Kelola
    // Akun (tombol Kelola Akun di jendela Tagihan server). Layout
    // dirapikan: folder covers naik, kotak kategori lebih tinggi.
    mkLab(4,"Folder covers:",12,122,110);
    { dlg.hCovers=mkEdit(4,ST_COVERS,covers_dir(),125,118,325,24); }
    // v20: tombol Cari di ujung kotak folder covers + Buka foldernya.
    // Kosongkan/samakan bawaan pas Simpan = ikut folder database lagi.
    HWND hCoversBrowse=mkBtn(4,ST_COVERS_BROWSE,"Cari...",455,117,80);
    HWND hCoversOpen=mkBtn(4,ST_COVERS_OPEN,"Buka",540,117,80);
#if GM_IS_CLIENT
    EnableWindow(dlg.hCovers,FALSE); EnableWindow(hCoversBrowse,FALSE); EnableWindow(hCoversOpen,FALSE); /* client ambil cover dari server */
#endif
    // v31: label petunjuk akun dihapus (Ade 14 Des 01:51 "ga usah
    // itu"), info Daftar game dilebarkan penuh.
    { char gi[128]; snprintf(gi,sizeof(gi),"Daftar game: %d game",(int)g_games.size()); dlg.hGamesInfo=mkLab(4,gi,12,150,610); }
    mkLab(4,"Kategori game (baris baru = kategori baru):",12,182,300);
    mkLab(4,"Pilihan kategori baku (bisa ditambah/dihapus):",325,182,300);
    { std::string cats; std::vector<std::string> seen;
      auto addcat=[&](const std::string& c){ if(c.empty())return; for(auto &e:seen) if(kategori_sama(e,c)) return; seen.push_back(c); cats+=c+"\n"; };
      addcat("Online Game"); addcat("Offline Game");
#if GM_IS_SERVER
      auto pilihan=kategori_pilihan_load(true);
#else
      auto pilihan=kategori_pilihan_load(false);
#endif
      for(auto &c:pilihan) addcat(c);
      for(auto &g:g_games) addcat(g.cat);
      dlg.origKategori=cats; dlg.hKategori=mkEdit(4,ST_KATEGORI,cats,12,202,300,190,true);
      // v18: combobox pilihan baku - pilih dari daftar atau ketik nama
      // baru, lalu Tambah Pilihan / Hapus Pilihan (langsung tersimpan
      // ke kategori.txt). Hapus pilihan tidak menghapus game.
      dlg.hKatPilih=CreateWindowA("COMBOBOX","",WS_VISIBLE|WS_CHILD|CBS_DROPDOWN|WS_VSCROLL,325,200,300,190,hwnd,(HMENU)ST_KAT_PILIH,NULL,NULL);
      SendMessageA(dlg.hKatPilih,WM_SETFONT,(WPARAM)f,TRUE); tab_reg(&dlg,4,dlg.hKatPilih);
      for(auto &c:pilihan) SendMessageA(dlg.hKatPilih,CB_ADDSTRING,0,(LPARAM)c.c_str());
      if(!pilihan.empty()) SendMessageA(dlg.hKatPilih,CB_SETCURSEL,0,0); }
    HWND hKatImp=mkBtn(4,ST_IMPEXP0+6,"Impor txt",12,398,145); HWND hKatExp=mkBtn(4,ST_IMPEXP0+7,"Ekspor txt",167,398,145);
    HWND hKatTambah=mkBtn(4,ST_KAT_TAMBAH,"Tambah Pilihan",325,232,145);
    HWND hKatHapus=mkBtn(4,ST_KAT_HAPUS,"Hapus Pilihan",480,232,145);
    mkLab(4,"Ketik nama baru lalu Tambah Pilihan.",325,268,300);
    mkLab(4,"Hapus pilihan tidak menghapus game.",325,286,300);
#if GM_IS_CLIENT
    EnableWindow(dlg.hKategori,FALSE); EnableWindow(dlg.hKatPilih,FALSE);
    EnableWindow(hKatTambah,FALSE); EnableWindow(hKatHapus,FALSE); EnableWindow(hKatImp,FALSE); EnableWindow(hKatExp,FALSE);
#endif
    // Jaringan
    mkLab(5,"Mode program ini:",12,40,170);
#if GM_IS_SERVER
    dlg.hMode=mkEdit(5,ST_MODE,"server (exe server)",190,36,200,24);
#else
    dlg.hMode=mkEdit(5,ST_MODE,"client (exe client)",190,36,200,24);
#endif
    EnableWindow(dlg.hMode,FALSE);
    mkLab(5,"IP server (restart):",12,72,170); dlg.hServerIp=mkEdit(5,ST_SERVERIP,g_serverHost,190,68,200,24);
    mkLab(5,"Port GameMenu (restart):",12,104,170); {char b[32];snprintf(b,sizeof(b),"%d",g_serverPort); dlg.hPort=mkEdit(5,ST_PORT,b,190,100,100,24);}
    mkLab(5,"Port inbox chat:",12,136,170); {std::string v=cfg_first_line(cfg_read_exe("inbox-port.txt")); if(v.empty())v="18900"; dlg.hInboxPort=mkEdit(5,ST_INBOXPORT,v,190,132,100,24);}
    mkLab(5,"(port inbox berlaku sesudah restart)",300,136,300);
    mkLab(5,"Nama PC ini:",12,168,170); { std::string npc=cfg_read_exe("nama-pc.txt"); std::string first; size_t a=0;
      while(a<=npc.size()){ size_t e=npc.find('\n',a); std::string ln=npc.substr(a,e==std::string::npos?std::string::npos:e-a); trim_str(ln);
        if(!ln.empty()&&ln[0]!=';'){ first=ln; break; } if(e==std::string::npos)break; a=e+1; }
      dlg.hNamaPc=mkEdit(5,ST_NAMAPC,first,190,164,200,24); }
    mkLab(5,"(kosong = nama komputer)",400,168,220);
    mkLab(5,"Mapping nama PC (IP=nama, satu per baris):",12,204,360); dlg.hPcNama=mkEdit(5,ST_PCNAMA,cfg_read_any("pc-nama.txt"),12,224,400,148,true);
    HWND hPcImp=mkBtn(5,ST_IMPEXP0+8,"Impor txt",12,376,195); HWND hPcExp=mkBtn(5,ST_IMPEXP0+9,"Ekspor txt",217,376,195);
#if GM_IS_CLIENT
    EnableWindow(dlg.hPcNama,FALSE); EnableWindow(hPcImp,FALSE); EnableWindow(hPcExp,FALSE); mkLab(5,"(mapping diatur dari server)",420,204,200); // v28 dulu right=640 kepotong
#endif
    // Chat
#if GM_IS_SERVER
    { std::string tg=cfg_read_exe("telegram.txt"); dlg.origEnc=cfg_line_n(tg,0).rfind("ENC1:",0)==0; dlg.origToken=scramble_dec(cfg_line_n(tg,0)); dlg.origChatId=scramble_dec(cfg_line_n(tg,1)); }
#endif // v44: client tidak membaca telegram.txt (token hanya di server)
    mkLab(6,"Token Telegram (bintang = tetap):",12,104,265); // v28 label dipendekkan
    dlg.hToken=mkEdit(6,ST_TOKEN,dlg.origToken.empty()?"":"********",280,100,320,24,false,true); // v47: dulu baris ini ke-comment, kotak token tidak pernah dibuat
    mkLab(6,"Chat ID Telegram (bintang = tetap):",12,136,260); dlg.hChatId=mkEdit(6,ST_CHATID,dlg.origChatId.empty()?"":"********",280,132,200,24,false,true);
    mkLab(6,"Nama operator:",12,168,170); dlg.hOperator=mkEditU(6,ST_OPERATOR,cfg_first_line(cfg_read_exe("nama-operator.txt")),190,164,220,24);
    mkLab(6,"Interval panggilan (3-30 dtk):",12,200,220); {std::string v=cfg_first_line(cfg_read_exe("call-interval.txt")); if(v.empty())v="5"; dlg.hCallInt=mkEdit(6,ST_CALLINT,v,240,196,70,24);}
    dlg.hTokenDel=mkChk(6,ST_TOKEN_DEL,"Hapus token + Chat ID (chat Telegram mati)",12,232,420,false);
    mkLab(6,"Tab Chat/Tagihan berlaku sesudah Simpan (chat ON/OFF langsung).",12,262,560);
    // Tagihan
    mkLab(7,"Format daftar Tagihan:",12,40,220);
    dlg.hTagFmt0=CreateWindowA("BUTTON","Ringkas per orang",WS_VISIBLE|WS_CHILD|BS_AUTORADIOBUTTON|WS_GROUP,12,64,180,20,hwnd,(HMENU)ST_TAG_FMT0,NULL,NULL);
    SendMessageA(dlg.hTagFmt0,WM_SETFONT,(WPARAM)f,TRUE); tab_reg(&dlg,7,dlg.hTagFmt0);
    dlg.hTagFmt1=CreateWindowA("BUTTON","Detail per entri",WS_VISIBLE|WS_CHILD|BS_AUTORADIOBUTTON,200,64,180,20,hwnd,(HMENU)ST_TAG_FMT1,NULL,NULL);
    SendMessageA(dlg.hTagFmt1,WM_SETFONT,(WPARAM)f,TRUE); tab_reg(&dlg,7,dlg.hTagFmt1);
    { std::string tc=cfg_read_exe("tagihan.txt");
      auto tcval=[&](const char* key)->std::string{ // v23 parse per baris sama bot
        size_t a2=0; while(a2<tc.size()){ size_t e2=tc.find('\n',a2);
          std::string ln=tc.substr(a2,e2==std::string::npos?std::string::npos:e2-a2);
          size_t eq2=ln.find('=');
          if(eq2!=std::string::npos){ std::string k=ln.substr(0,eq2),v=ln.substr(eq2+1);
            trim_str(k); trim_str(v);
            if(_stricmp(k.c_str(),key)==0) return v; }
          if(e2==std::string::npos)break; a2=e2+1; } return ""; };
      auto tcbool=[&](const char* key){ std::string v=tcval(key);
        return !(_stricmp(v.c_str(),"0")==0||_stricmp(v.c_str(),"off")==0||
                 _stricmp(v.c_str(),"false")==0||_stricmp(v.c_str(),"tidak")==0||
                 _stricmp(v.c_str(),"mati")==0); };
      bool ringkas=_stricmp(tcval("format").c_str(),"ringkas")==0;
      SendMessageA(ringkas?dlg.hTagFmt0:dlg.hTagFmt1,BM_SETCHECK,BST_CHECKED,0);
      dlg.hTagIcon=mkChk(7,ST_TAG_ICON,"Lambang barang",12,96,180,tcbool("lambang_barang"));
      dlg.hTagDate=mkChk(7,ST_TAG_DATE,"Lambang tanggal kalender",200,96,220,tcbool("lambang_tanggal"));
      dlg.hTagPc=mkChk(7,ST_TAG_PC,"Lambang PC komputer",430,96,195,tcbool("lambang_pc"));
      std::string lamb; size_t a=0;
      std::string emOrang="\xF0\x9F\x91\xA4", emTgl="\xF0\x9F\x97\x93\xEF\xB8\x8F",
                  emPc="\xF0\x9F\x96\xA5\xEF\xB8\x8F", emLain="\xF0\x9F\x93\xA6";
      while(a<tc.size()){size_t e=tc.find('\n',a); std::string ln=tc.substr(a,e==std::string::npos?std::string::npos:e-a);
        if(!ln.empty()&&ln.back()=='\r') ln.pop_back();
        size_t eq=ln.find('=');
        if(eq!=std::string::npos){
          std::string k=ln.substr(0,eq), v=ln.substr(eq+1); trim_str(k); trim_str(v);
          if(k=="emoji_orang") emOrang=v;
          else if(k=="emoji_tanggal") emTgl=v;
          else if(k=="emoji_pc") emPc=v;
          else if(k=="emoji_barang_lain") emLain=v;
          // baris lambang diambil dari gabungan di bawah (v34)
        }
        if(e==std::string::npos)break; a=e+1;}
      // v34: gabung semua nama lama dari dua salinan tagihan.txt
      // dedup + Billing default selalu ada (dulu default cuma
      // kalau file kosong total, Billing bisa hilang permanen).
      { auto gab=lambang_disk_gabung();
        if(tc.empty()&&gab.size()==1){ // belum pernah ada file: default lengkap
          gab.push_back({"Jajanan","\xF0\x9F\x8D\xBF"});
          gab.push_back({"Es","\xF0\x9F\xA7\x8A"}); }
        lamb=lambang_lines(gab); }
      dlg.origLambang=lamb;
      mkLab(7,"Daftar lambang barang (Nama=emoji, satu per baris):",12,128,320);
      dlg.hTagLambang=mkEditU(7,ST_TAG_LAMBANG,lamb,12,148,320,118,true);
      mkBtn(7,ST_IMPEXP0+10,"Impor txt",12,270,155); mkBtn(7,ST_IMPEXP0+11,"Ekspor txt",177,270,155);
      // v19: semua ikon Tagihan bisa diganti sendiri (kosong = tanpa ikon)
      mkLab(7,"Ikon Tagihan (klik Pilih di sebelah kotak):",348,128,280);
      mkLab(7,"Ikon orang:",348,152,150);      dlg.hTagEmojiOrang=mkEditU(7,ST_TAG_EMOJI_ORANG,emOrang,505,148,52,24);
      dlg.hTagEmojiPick[0]=mkBtn(7,ST_TAG_EMOJI_PICK_ORANG,"Pilih",562,147,63);
      mkLab(7,"Ikon kalender:",348,184,150);   dlg.hTagEmojiTgl=mkEditU(7,ST_TAG_EMOJI_TGL,emTgl,505,180,52,24);
      dlg.hTagEmojiPick[1]=mkBtn(7,ST_TAG_EMOJI_PICK_TGL,"Pilih",562,179,63);
      mkLab(7,"Ikon komputer:",348,216,150);   dlg.hTagEmojiPc=mkEditU(7,ST_TAG_EMOJI_PC,emPc,505,212,52,24);
      dlg.hTagEmojiPick[2]=mkBtn(7,ST_TAG_EMOJI_PICK_PC,"Pilih",562,211,63);
      mkLab(7,"Ikon barang lain:",348,248,150);dlg.hTagEmojiLain=mkEditU(7,ST_TAG_EMOJI_LAIN,emLain,505,244,52,24);
      dlg.hTagEmojiPick[3]=mkBtn(7,ST_TAG_EMOJI_PICK_LAIN,"Pilih",562,243,63);
      mkLab(7,"Klik Pilih, klik emoji, Simpan, /utang lagi.",348,276,275);
    }
    mkLab(7,"Path file Tagihan:",12,312,160); dlg.hUtangPath=mkEditU(7,ST_UTANGPATH,cfg_first_line(cfg_read_exe("utang-path.txt")),180,308,355,24);
    mkBtn(7,ST_UTANG_BROWSE,"Cari...",545,307,80); // v20 tombol Cari di ujung kotak, v28 right=625
    mkLab(7,"Kosong = Data\\utang.txt. Perintah Telegram tetap /utang.",12,340,500);
    // v25 grid 111 tombol emoji di bawah tab DIHAPUS: bikin isi
    // tab Tagihan 624px (area isi cuma 472) jadi wajib scroll
    // dialog, dan scroll itu yang rusak berbayang di screenshot
    // Ade 14 Des 01:15. Sekarang satu tombol membuka popup emoji
    // 111 yang sama (bisa scroll di popup), mode sisip di kursor
    // daftar lambang. Isi tab berakhir y=390, muat tanpa scroll.
    // Copy-paste emoji + panel emoji Windows (Win+.) tetap jalan.
    mkLab(7,"Lambang barang: klik di daftar (mis. belakang Kopi=), lalu:",12,368,380);
    mkBtn(7,ST_TAG_LAMBANG_PICK,"Pilih emoji lambang...",400,364,225);
    SendMessageW(dlg.hTagEmojiOrang,EM_LIMITTEXT,16,0);
    SendMessageW(dlg.hTagEmojiTgl,EM_LIMITTEXT,16,0);
    SendMessageW(dlg.hTagEmojiPc,EM_LIMITTEXT,16,0);
    SendMessageW(dlg.hTagEmojiLain,EM_LIMITTEXT,16,0);
#if GM_IS_CLIENT
    // v23: Tagihan diatur dari server saja, client tidak mengedit
    for(int i=0;i<dlg.tabN[7];i++) EnableWindow(dlg.tabCtl[7][i],FALSE);
    mkLab(7,"(diatur dari server)",430,40,195);
#endif
#if GM_IS_CLIENT
    // v43 Umum client HANYA teks berjalan + Chat aktif.
    // Kontrol umum global/server (bisa ditutup X, tutup
    // sesudah main, minimize, daftar/kecuali 1-game, isi
    // teks berjalan) dikeluarkan dari daftar tab Umum dan
    // disembunyikan permanen di dialog client.
    {
        HWND sembunyi[] = {dlg.hClose, dlg.hCloseAfter, dlg.hMinimize,
            hDaftarLab, dlg.hDaftarGame, hDaftarImp, hDaftarExp,
            hKecualiLab, dlg.hKecuali, hKecualiImp, hKecualiExp,
            hTickerTxtLab, dlg.hTickerTxt};
        for (HWND sh : sembunyi) if (sh) ShowWindow(sh, SW_HIDE);
        int w2 = 0;
        for (int j = 0; j < dlg.tabN[2]; j++) {
            HWND c = dlg.tabCtl[2][j]; bool buang = false;
            for (HWND sh : sembunyi) if (c == sh) buang = true;
            if (!buang) dlg.tabCtl[2][w2++] = c;
        }
        dlg.tabN[2] = w2;
    }
#endif
    // ----- tombol bawah: selalu kelihatan (tidak masuk tab) -----
    HWND hApply = CreateWindowA("BUTTON", "Terapkan",
        WS_VISIBLE | WS_CHILD, 320, 478, 100, 26, hwnd, (HMENU)ST_APPLY, NULL, NULL);
    SendMessageA(hApply, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hSave = CreateWindowA("BUTTON", "Simpan",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 430, 478, 100, 26, hwnd, (HMENU)ST_SAVE, NULL, NULL);
    SendMessageA(hSave, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hCancel = CreateWindowA("BUTTON", "Batal",
        WS_VISIBLE | WS_CHILD, 540, 478, 90, 26, hwnd, (HMENU)IDCANCEL, NULL, NULL);
    SendMessageA(hCancel, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hApply = hApply; dlg.hSave = hSave; dlg.hCancel = hCancel;
    // v21: skala semua kontrol + font ikut DPI, catat rect dasar buat
    // scroll, sesuaikan lebar tab + posisi tombol bawah ke ukuran
    // client sebenarnya (kalau dialog dikecilkan area kerja).
    {
        if (dpiScale != 1.0) {
            LOGFONTA lf; GetObjectA(f, sizeof(lf), &lf);
            lf.lfHeight = (LONG)(lf.lfHeight * dpiScale);
            dlg.hFontScaled = CreateFontIndirectA(&lf);
        }
        HFONT useFont = dlg.hFontScaled ? dlg.hFontScaled : f;
        // kumpulkan anak dulu (EnumChildWindows sambil SetWindowPos aman,
        // tapi daftar eksplisit lebih jelas)
        std::vector<HWND> kids;
        for (HWND k = GetWindow(hwnd, GW_CHILD); k; k = GetWindow(k, GW_HWNDNEXT)) kids.push_back(k);
        for (HWND k : kids) {
            RECT r; GetWindowRect(k, &r);
            MapWindowPoints(NULL, hwnd, (LPPOINT)&r, 2);
            int nx = (int)(r.left * dpiScale + 0.5), ny = (int)(r.top * dpiScale + 0.5);
            int nw = (int)((r.right - r.left) * dpiScale + 0.5);
            int nh = (int)((r.bottom - r.top) * dpiScale + 0.5);
            SetWindowPos(k, NULL, nx, ny, nw, nh, SWP_NOZORDER | SWP_NOACTIVATE);
            SendMessageA(k, WM_SETFONT, (WPARAM)useFont, TRUE);
        }
        // v22: font emoji buat kotak lambang/ikon + tombol pemilih
        // (font GUI bawaan tampil kotak buat emoji). GDI tampil
        // monokrom, tapi glyph-nya ada; di Telegram tetap berwarna.
        dlg.hEmojiFont = CreateFontW(-(int)(16 * dpiScale + 0.5),0,0,0,FW_NORMAL,
            FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,DEFAULT_PITCH,L"Segoe UI Emoji");
        if (!dlg.hEmojiFont)
            dlg.hEmojiFont = CreateFontW(-(int)(16 * dpiScale + 0.5),0,0,0,FW_NORMAL,
                FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,
                CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,DEFAULT_PITCH,L"Segoe UI Symbol");
        if (dlg.hEmojiFont) {
            HWND eb[5] = {dlg.hTagLambang,dlg.hTagEmojiOrang,dlg.hTagEmojiTgl,
                          dlg.hTagEmojiPc,dlg.hTagEmojiLain};
            for (int i = 0; i < 5; i++)
                if (eb[i]) SendMessageW(eb[i], WM_SETFONT, (WPARAM)dlg.hEmojiFont, TRUE);
            for (int i = 0; i < EMOJI_PICK_N; i++)
                if (dlg.hEmojiBtns[i])
                    SendMessageW(dlg.hEmojiBtns[i], WM_SETFONT, (WPARAM)dlg.hEmojiFont, TRUE);
        }
        // v27: font monospace terbaca buat semua kotak daftar
        // satu-per-baris + HARGA/PENGUMUMAN (tab Umum/Proteksi/
        // Database/Jaringan/Panel Kiri). Kotak lambang tetap
        // font emoji di atas. Consolas ada di Win7+, fallback
        // Courier New kalau gagal dibuat.
        dlg.hListFont = CreateFontA(-(int)(15 * dpiScale + 0.5),0,0,0,FW_NORMAL,
            FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,FIXED_PITCH|FF_MODERN,"Consolas");
        if (!dlg.hListFont)
            dlg.hListFont = CreateFontA(-(int)(15 * dpiScale + 0.5),0,0,0,FW_NORMAL,
                FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,
                CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,FIXED_PITCH|FF_MODERN,"Courier New");
        if (dlg.hListFont) {
            HWND lb[7] = {dlg.hDaftarGame,dlg.hKecuali,dlg.hKata,
                          dlg.hKategori,dlg.hPcNama,dlg.hHarga,dlg.hUmumTxt};
            for (int i = 0; i < 7; i++)
                if (lb[i]) SendMessageA(lb[i], WM_SETFONT, (WPARAM)dlg.hListFont, TRUE);
        }
        // v25: anak tidak mengecat area saudara (anti berbayang)
        for (HWND k : kids) {
            LONG_PTR st0=GetWindowLongPtrA(k,GWL_STYLE);
            if (!(st0&WS_CLIPSIBLINGS)) SetWindowLongPtrA(k,GWL_STYLE,st0|WS_CLIPSIBLINGS);
        }
        // v23: Tab keyboard pindah kontrol (dulu tidak ada WS_TABSTOP)
        for (HWND k : kids) {
            char cls[64]=""; GetClassNameA(k,cls,sizeof(cls));
            if (_stricmp(cls,"Edit")==0||_stricmp(cls,"Button")==0||
                _stricmp(cls,"ComboBox")==0||_stricmp(cls,"ListBox")==0||
                _stricmp(cls,"msctls_trackbar32")==0||_stricmp(cls,"SysTabControl32")==0) {
                LONG_PTR st=GetWindowLongPtrA(k,GWL_STYLE);
                if (!(st&WS_TABSTOP)) SetWindowLongPtrA(k,GWL_STYLE,st|WS_TABSTOP);
            }
        }
        RECT crc; GetClientRect(hwnd, &crc);
        dlg.viewTop = (int)(36 * dpiScale + 0.5);
        dlg.viewBot = crc.bottom - (int)(48 * dpiScale + 0.5);
        dlg.prevX = (int)(12 * dpiScale + 0.5); dlg.prevY = (int)(216 * dpiScale + 0.5);
        dlg.prevW = (int)(60 * dpiScale + 0.5); dlg.prevH = (int)(24 * dpiScale + 0.5);
        // tab selebar client, tombol bawah nempel bawah-kanan
        SetWindowPos(dlg.hTab, NULL, (int)(12 * dpiScale + 0.5), (int)(8 * dpiScale + 0.5),
                     crc.right - (int)(24 * dpiScale + 0.5), (int)(24 * dpiScale + 0.5),
                     SWP_NOZORDER | SWP_NOACTIVATE);
        int bh = (int)(26 * dpiScale + 0.5), by = crc.bottom - (int)(42 * dpiScale + 0.5);
        SetWindowPos(hCancel, NULL, crc.right - (int)(102 * dpiScale + 0.5), by,
                     (int)(90 * dpiScale + 0.5), bh, SWP_NOZORDER | SWP_NOACTIVATE);
        SetWindowPos(hSave, NULL, crc.right - (int)(212 * dpiScale + 0.5), by,
                     (int)(100 * dpiScale + 0.5), bh, SWP_NOZORDER | SWP_NOACTIVATE);
        SetWindowPos(hApply, NULL, crc.right - (int)(322 * dpiScale + 0.5), by,
                     (int)(100 * dpiScale + 0.5), bh, SWP_NOZORDER | SWP_NOACTIVATE);
        for (int i = 0; i < 8; i++)
            for (int j = 0; j < dlg.tabN[i]; j++) {
                RECT r; GetWindowRect(dlg.tabCtl[i][j], &r);
                MapWindowPoints(NULL, hwnd, (LPPOINT)&r, 2);
                dlg.tabBase[i][j] = r;
            }
        dlg.baseReady = true;
    }
    tab_show(&dlg, 0);
    EnableWindow(parent, FALSE);
    ShowWindow(hwnd, SW_SHOW);
    MSG m;
    // v22: loop WIDE - loop ANSI lama membuang emoji dari panel
    // emoji Windows/paste sebelum masuk kotak EDIT wide tab Tagihan.
    while (!dlg.done && GetMessageW(&m, NULL, 0, 0)) {
        if (m.message == WM_KEYDOWN && m.wParam == VK_ESCAPE) {
            SendMessageA(hwnd, WM_COMMAND, IDCANCEL, 0); continue; } // v23 ESC=Batal
        // v23 navigasi keyboard: Tab/Enter/panah radio jalan
        if (IsDialogMessageW(hwnd, &m)) continue;
        // v21: wheel yang mendarat di kontrol anak (fokus) diteruskan
        // ke dialog buat scroll isi tab, kecuali kontrol yang memang
        // scroll sendiri (edit multiline, listbox, combobox).
        if (m.message == WM_MOUSEWHEEL && m.hwnd && m.hwnd != hwnd && IsChild(hwnd, m.hwnd)) {
            char cls[64] = ""; GetClassNameA(m.hwnd, cls, sizeof(cls));
            bool own = (_stricmp(cls, "ListBox") == 0 || _stricmp(cls, "ComboBox") == 0);
            if (!own && _stricmp(cls, "Edit") == 0)
                own = (GetWindowLongA(m.hwnd, GWL_STYLE) & ES_MULTILINE) != 0;
            if (!own) { SendMessageA(hwnd, WM_MOUSEWHEEL, m.wParam, m.lParam); continue; }
        }
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    DestroyWindow(hwnd);
    emoji_btn_uninstall_all();
    emoji_edit_uninstall_all();
    if (dlg.hEmojiFont) { DeleteObject(dlg.hEmojiFont); dlg.hEmojiFont = nullptr; }
    if (dlg.hFontScaled) { DeleteObject(dlg.hFontScaled); dlg.hFontScaled = nullptr; }
    if (dlg.hListFont) { DeleteObject(dlg.hListFont); dlg.hListFont = nullptr; }
    EnableWindow(parent, TRUE);
    // v38: owner tadi DISABLE selama dialog modal; tegaskan maximize
    // sekali lagi sesudah owner aktif (jaring pengaman kalau
    // ShowWindow pas dialog kebuka tidak nempel di mesin Ade).
#if GM_IS_SERVER
    if (g_maksimal && !IsZoomed(parent)) force_maximize(parent, "sesudah-pengaturan");
#endif // v43 client: tutup dialog tidak memaksa maximize (milik server)
    SetForegroundWindow(parent);
    g_sdlg = nullptr;
    if (dlg.bgThumb) { delete dlg.bgThumb; dlg.bgThumb = nullptr; }
    return dlg.saved;
}

// ---------------- dialog Statistik (game paling sering dimainin) ----------------
struct StatDlg {
    bool done = false;
    HWND hList = nullptr;
};
static StatDlg* g_stdlg = nullptr;
// v33.9: Statistik jadi TABLE 2 kolom (Game | Dimainkan) — ListView report,
// meniru pola ListView antrean/utang yang sudah ada. Data + urutan SAMA seperti
// sebelumnya (nama + jumlah main); yang berubah cuma tampilan: nama di kiri,
// jumlah main ("N Kali") rata tengah di kolom Dimainkan.
static void fill_stats_list(HWND hList) {
    ListView_DeleteAllItems(hList);
#if GM_IS_CLIENT
    // v30 client: angka dari g_games di memori (sudah di-refresh dari
    // server pas dialog dibuka — lihat stats_dialog). Urutkan seperti server.
    std::vector<int> idx;
    for (int i = 0; i < (int)g_games.size(); i++)
        if (g_games[i].plays > 0) idx.push_back(i);
    std::sort(idx.begin(), idx.end(), [](int a, int b) {
        if (g_games[a].plays != g_games[b].plays) return g_games[a].plays > g_games[b].plays;
        std::string na = g_games[a].name, nb = g_games[b].name;
        std::transform(na.begin(), na.end(), na.begin(), ::tolower);
        std::transform(nb.begin(), nb.end(), nb.begin(), ::tolower);
        return na < nb;
    });
    int row = 0;
    for (int i : idx) {
        LVITEMA it = {0};
        it.mask = LVIF_TEXT;
        it.iItem = row;
        it.pszText = (LPSTR)g_games[i].name.c_str();
        ListView_InsertItem(hList, &it);
        char cnt[32];
        snprintf(cnt, sizeof(cnt), "%d Kali", g_games[i].plays);
        ListView_SetItemText(hList, row, 1, cnt);
        row++;
    }
    if (row == 0) {
        LVITEMA it = {0};
        it.mask = LVIF_TEXT;
        it.iItem = 0;
        it.pszText = (LPSTR)"Belum ada game yang dimainkan.";
        ListView_InsertItem(hList, &it);
    }
#else
    if (!g_db) return;
    DbLock _lock; // v30: serialisasi akses SQLite
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(g_db,
            "SELECT name, category, plays FROM games WHERE plays>0 "
            "ORDER BY plays DESC, name COLLATE NOCASE ASC",
            -1, &st, nullptr) != SQLITE_OK) return;
    int row = 0;
    while (sqlite3_step(st) == SQLITE_ROW) {
        const char* nm = (const char*)sqlite3_column_text(st, 0);
        LVITEMA it = {0};
        it.mask = LVIF_TEXT;
        it.iItem = row;
        it.pszText = (LPSTR)(nm ? nm : "");
        ListView_InsertItem(hList, &it);
        char cnt[32];
        snprintf(cnt, sizeof(cnt), "%d Kali", sqlite3_column_int(st, 2));
        ListView_SetItemText(hList, row, 1, cnt);
        row++;
    }
    sqlite3_finalize(st);
    if (row == 0) {
        LVITEMA it = {0};
        it.mask = LVIF_TEXT;
        it.iItem = 0;
        it.pszText = (LPSTR)"Belum ada game yang dimainkan.";
        ListView_InsertItem(hList, &it);
    }
#endif
}
static LRESULT CALLBACK StatDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    StatDlg* d = g_stdlg;
    switch (msg) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == ST_RESET) {
#if GM_IS_CLIENT
            // v30 client: Reset dimatikan (tombolnya di-disable di dialog;
            // kalau sampai kepencet, abaikan — reset hanya di server).
            break;
#else
            // Reset pakai password (lihat statistik bebas, yang dikunci resetnya)
            if (!pw_prompt(hwnd)) break;
            if (MessageBoxA(hwnd, "Reset semua hitungan jadi 0?",
                    "Statistik", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                // dulu: hasil UPDATE tidak dicek — kalau database tidak bisa
                // ditulis (misal folder server read-only buat client), reset
                // gagal diam-diam dan daftar tetap segitu walau diklik berkali-kali
                if (!db_exec("UPDATE games SET plays=0")) {
                    MessageBoxA(hwnd,
                        "Reset gagal: database tidak bisa ditulis.\n"
                        "Cek izin folder database di server — client harus bisa menulis (bukan read-only),\n"
                        "dan pastikan tidak ada client lain yang sedang mengunci database.",
                        "Statistik", MB_OK | MB_ICONWARNING);
                } else {
                    for (auto& g : g_games) g.plays = 0;
                    fill_stats_list(d->hList);
                }
            }
#endif // GM_IS_CLIENT (Reset hanya server)
        } else if (id == IDCANCEL) {
            if (d) d->done = true;
        }
        break;
    }
    case WM_ERASEBKGND: {
        // v33.9: latar dialog gelap ikut skin (seperti preview table yang
        // di-OK Ade). Skin terang -> perilaku lama (DefWindowProc).
        if (!g_skin) {
            Pal P = palDark();
            HBRUSH br = CreateSolidBrush(RGB(P.topbar.GetR(), P.topbar.GetG(), P.topbar.GetB()));
            RECT rc; GetClientRect(hwnd, &rc);
            FillRect((HDC)wParam, &rc, br);
            DeleteObject(br);
            return 1;
        }
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    case WM_CTLCOLORSTATIC: {
        // v33.9: label dialog (judul + baris database) gelap ikut skin —
        // brush topbar OPAQUE + teks headTx (pola yang sama dengan v33.7
        // di jendela utama). Skin terang -> perilaku lama.
        if (!g_skin) {
            HDC hdc = (HDC)wParam;
            Pal P = palDark();
            SetBkMode(hdc, OPAQUE);
            SetBkColor(hdc, RGB(P.topbar.GetR(), P.topbar.GetG(), P.topbar.GetB()));
            SetTextColor(hdc, RGB(P.headTx.GetR(), P.headTx.GetG(), P.headTx.GetB()));
            if (!g_hTopBrush) update_ctl_brushes();
            return (LRESULT)g_hTopBrush;
        }
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    case WM_CLOSE:
        if (d) d->done = true;
        return 0;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}
static void stats_dialog(HWND parent) {
    static bool registered = false;
    if (!registered) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = StatDlgProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = "GameMenuStatDlg";
        RegisterClassA(&wc);
        registered = true;
    }
    RECT pr; GetWindowRect(parent, &pr);
    int w, h;
    dlg_rect(460, 384, &w, &h);
    int x = pr.left + ((pr.right - pr.left) - w) / 2;
    int y = pr.top + ((pr.bottom - pr.top) - h) / 2;
    StatDlg dlg;
    g_stdlg = &dlg;
    HWND hwnd = CreateWindowA("GameMenuStatDlg", "Statistik Game",
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        x, y, w, h, parent, NULL, GetModuleHandleA(NULL), NULL);
    if (!hwnd) { g_stdlg = nullptr; return; }
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HWND hL = CreateWindowA("STATIC", "Game yang paling sering dimainkan:",
        WS_VISIBLE | WS_CHILD, 12, 12, 436, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL, WM_SETFONT, (WPARAM)f, TRUE);
    // v33.9: Statistik jadi TABLE — ListView report 2 kolom (Game | Dimainkan),
    // pola yang sama dengan ListView antrean/utang. Kolom "Dimainkan" rata tengah.
    // v33.15: "N Kali" di tengah kolom (perintah Ade 26 Nov "3 kali mainya aja
    // yang dirubah kolom tetap sama tapi di tengah jagn di pinggir") — lebar
    // kolom tetap 120, kolom Game (296, rata kiri) tidak berubah.
    // v33.10: + LVS_EX_GRIDLINES — garis grid horizontal (antar baris) +
    // vertikal (pemisah kolom) HARUS kelihatan seperti di preview table yang
    // di-OK Ade; v33.9 kehilangan garis grid itu (kelihatan seperti list biasa).
    dlg.hList = CreateWindowA(WC_LISTVIEWA, "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | LVS_REPORT | LVS_SINGLESEL,
        12, 36, 436, 260, hwnd, NULL, NULL, NULL);
    SendMessageA(dlg.hList, WM_SETFONT, (WPARAM)f, TRUE);
    ListView_SetExtendedListViewStyle(dlg.hList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    {
        const char* cols[2] = {"Game", "Dimainkan"};
        int widths[2] = {296, 120};
        int fmts[2] = {LVCFMT_LEFT, LVCFMT_CENTER};
        for (int i = 0; i < 2; i++) {
            LVCOLUMNA c = {0};
            c.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_FMT;
            c.fmt = fmts[i];
            c.pszText = (LPSTR)cols[i];
            c.cx = widths[i];
            ListView_InsertColumn(dlg.hList, i, &c);
        }
    }
    // v33.9: tabel gelap ikut skin (seperti preview yang di-OK Ade).
    // DarkMode_Explorer (best-effort, Win10 1809+) menggelapkan header +
    // baris; warna eksplisit tile/teks terang jadi penjamin kalau tema gagal.
    if (!g_skin) {
        SetWindowTheme(dlg.hList, L"DarkMode_Explorer", NULL);
        Pal P = palDark();
        ListView_SetBkColor(dlg.hList, RGB(P.tile.GetR(), P.tile.GetG(), P.tile.GetB()));
        ListView_SetTextBkColor(dlg.hList, RGB(P.tile.GetR(), P.tile.GetG(), P.tile.GetB()));
        ListView_SetTextColor(dlg.hList, RGB(P.nameTx.GetR(), P.nameTx.GetG(), P.nameTx.GetB()));
    } else {
        SetWindowTheme(dlg.hList, NULL, NULL);
    }
#if GM_IS_CLIENT
    // v30 client: ambil angka terbaru dari server dulu (kalau server tidak
    // terjangkau, pakai angka terakhir yang sudah ada — jangan kosongkan).
    client_refresh_from_server();
#endif
    fill_stats_list(dlg.hList);
    HWND hReset = CreateWindowA("BUTTON", "Reset Semua",
        WS_VISIBLE | WS_CHILD, 12, 310, 100, 30, hwnd, (HMENU)ST_RESET, NULL, NULL);
    SendMessageA(hReset, WM_SETFONT, (WPARAM)f, TRUE);
#if GM_IS_CLIENT
    EnableWindow(hReset, FALSE); // v30 client: Reset hanya di server
#endif
    HWND hClose = CreateWindowA("BUTTON", "Tutup",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 348, 310, 100, 30, hwnd, (HMENU)IDCANCEL, NULL, NULL);
    SendMessageA(hClose, WM_SETFONT, (WPARAM)f, TRUE);
    // biar ketahuan database mana yang dipakai (server / lokal) — kalau
    // client pakai database lokal sendiri, klik game di client tidak akan
    // kelihatan di statistik server
    char dbLine[600];
#if GM_IS_CLIENT
    if (g_remote)
        snprintf(dbLine, sizeof(dbLine), "Server: %s:%d", g_serverHost.c_str(), g_serverPort);
    else
        snprintf(dbLine, sizeof(dbLine), "Database lokal (server %s:%d tidak terjangkau)",
                 g_serverHost.c_str(), g_serverPort);
#else
    snprintf(dbLine, sizeof(dbLine), "Database: %s", g_dbOpenPath[0] ? g_dbOpenPath : "(tidak ada)");
#endif
    HWND hDb = CreateWindowA("STATIC", dbLine,
        WS_VISIBLE | WS_CHILD, 12, 344, 436, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hDb, WM_SETFONT, (WPARAM)f, TRUE);
    EnableWindow(parent, FALSE);
    ShowWindow(hwnd, SW_SHOW);
    MSG m;
    while (!dlg.done && GetMessageA(&m, NULL, 0, 0)) {
        if (m.message == WM_KEYDOWN && m.wParam == VK_ESCAPE) { dlg.done = true; continue; }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    DestroyWindow(hwnd);
    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    g_stdlg = nullptr;
}

// ---------------- paint ----------------
// Kotak tombol buka/tutup: di pinggir panel, tengah vertikal.
static RECT sidebar_toggle_rect() {
    RECT rc; GetClientRect(g_hwnd, &rc);
    int top = TOP_H, bot = grid_bottom(rc);
    int midY = (top + bot) / 2;
    int x0 = g_sidebarOpen ? SIDEBAR_W - 2 : 0;
    RECT r = {x0, midY - 24, x0 + 26, midY + 24};
    return r;
}
static void draw_sidebar_toggle(Graphics& g, RECT& rc, const Pal& P) {
    (void)rc;
    RECT r = sidebar_toggle_rect();
    SolidBrush b(P.tile);
    g.FillRectangle(&b, (INT)r.left, (INT)r.top, (INT)(r.right - r.left), (INT)(r.bottom - r.top));
    Pen ln(P.border, 1);
    g.DrawRectangle(&ln, (INT)r.left, (INT)r.top, (INT)(r.right - r.left), (INT)(r.bottom - r.top));
    Font f(L"Arial", 18, FontStyleBold, UnitPixel);
    SolidBrush tx(P.nameTx);
    StringFormat sf; sf.SetAlignment(StringAlignmentCenter); sf.SetLineAlignment(StringAlignmentCenter);
    RectF rf((REAL)r.left, (REAL)r.top, (REAL)(r.right - r.left), (REAL)(r.bottom - r.top));
    g.DrawString(g_sidebarOpen ? L"«" : L"»", -1, &f, rf, &sf, &tx);
}
// gambar isi harga.txt sebagai TABEL 3 kolom: durasi rata kiri, "Rp." di kolom
// sendiri (rata semua ke bawah), angka harga rata kanan. Jadi "Rp."-nya lurus.
// Pemisah durasi/harga: '|' dulu, kalau tidak ada '=' , kalau tidak ada ':'.
// Baris tanpa pemisah digambar biasa (rata kiri). Contoh: "1 Jam | Rp. 4.000"
static void draw_price_table(Graphics& g, int y, int h, const std::string& txt, const Pal& P) {
    auto trim_s = [](std::string s) {
        size_t a = s.find_first_not_of(" \t\r");
        if (a == std::string::npos) return std::string("");
        size_t b = s.find_last_not_of(" \t\r");
        return s.substr(a, b - a + 1);
    };
    struct Row { std::string left, cur, amt; };
    std::vector<Row> rows;
    size_t pos = 0;
    while (pos <= txt.size()) {
        size_t eol = txt.find('\n', pos);
        std::string line = txt.substr(pos, eol == std::string::npos ? std::string::npos : eol - pos);
        size_t sep = line.find('|');
        if (sep == std::string::npos) sep = line.find('=');
        if (sep == std::string::npos) sep = line.find(':');
        Row r;
        r.left = trim_s(sep == std::string::npos ? line : line.substr(0, sep));
        std::string right = sep == std::string::npos ? "" : trim_s(line.substr(sep + 1));
        // pisah "Rp. 2.000" -> "Rp." + "2.000" (biar Rp-nya rata)
        std::string cur, amt;
        if (right.size() >= 2 && (right[0] == 'R' || right[0] == 'r') &&
            (right[1] == 'p' || right[1] == 'P')) {
            size_t ci = 2;
            if (ci < right.size() && right[ci] == '.') ci++;
            while (ci < right.size() && (right[ci] == ' ' || right[ci] == '\t')) ci++;
            cur = trim_s(right.substr(0, ci));
            amt = trim_s(right.substr(ci));
        }
        if (amt.empty()) { cur = ""; amt = right; } // tanpa "Rp" -> kolom angka
        r.cur = cur; r.amt = amt;
        rows.push_back(r);
        if (eol == std::string::npos) break;
        pos = eol + 1;
    }
    Font f(L"Arial", 13, FontStyleRegular, UnitPixel);
    SolidBrush tx(P.nameTx);
    StringFormat sfL; sfL.SetAlignment(StringAlignmentNear); sfL.SetLineAlignment(StringAlignmentNear);
    StringFormat sfR; sfR.SetAlignment(StringAlignmentFar); sfR.SetLineAlignment(StringAlignmentNear);
    REAL lh = f.GetHeight(&g);
    // lebar angka terlebar -> kolom "Rp." dapat tempat tetap
    REAL wMax = 0;
    for (auto& r : rows) {
        if (r.amt.empty()) continue;
        RectF lay(0, 0, 10000, 10000), bnd;
        g.MeasureString(W(r.amt).c_str(), -1, &f, lay, &bnd);
        if (bnd.Width > wMax) wMax = bnd.Width;
    }
    REAL rightX = (REAL)(SIDEBAR_W - 16);   // ujung kanan angka
    REAL curRight = rightX - wMax - 8;       // ujung kanan kolom "Rp."
    REAL cy = (REAL)y;
    for (auto& r : rows) {
        if (cy + lh > (REAL)(y + h) + 1) break; // kepotong batas seksi, berhenti
        bool hasPrice = !r.amt.empty();
        if (!r.left.empty() || hasPrice) {
            REAL lw = hasPrice ? (curRight - 16) : (REAL)(SIDEBAR_W - 32);
            RectF rL(16, cy, lw, lh);
            g.DrawString(W(r.left).c_str(), -1, &f, rL, &sfL, &tx);
            if (hasPrice) {
                RectF rA(16, cy, rightX - 16, lh);
                g.DrawString(W(r.amt).c_str(), -1, &f, rA, &sfR, &tx);
                if (!r.cur.empty()) {
                    RectF rC(16, cy, curRight - 16, lh);
                    g.DrawString(W(r.cur).c_str(), -1, &f, rC, &sfR, &tx);
                }
            }
        }
        cy += lh;
    }
}
static Bitmap* scaled_bitmap(Bitmap* src, int w, int h,
                             Bitmap*& cache, Bitmap*& cacheSrc,
                             int& cacheW, int& cacheH); // v12, definisi di bawah draw_cover
static void draw_sidebar(Graphics& g, RECT& rc, const Pal& P) {
    int top = TOP_H;
    int bot = grid_bottom(rc);
    if (bot <= top + 60) return;
    SolidBrush panelBg(P.tile); // sewarna tile game di sampingnya (ikuti skin)
    g.FillRectangle(&panelBg, 0, top, SIDEBAR_W, bot - top);
    Pen sep(P.border, 1);
    g.DrawLine(&sep, SIDEBAR_W - 1, top, SIDEBAR_W - 1, bot);
    // header bar sewarna bar atas aplikasi (ikuti skin) + teks abu terang
    auto header = [&](int y, const char* txt) {
        SolidBrush b(P.topbar);
        g.FillRectangle(&b, 8, y, SIDEBAR_W - 16, 30);
        Font f(L"Arial", 15, FontStyleBold, UnitPixel);
        SolidBrush tx(P.headTx);
        StringFormat sf; sf.SetAlignment(StringAlignmentCenter); sf.SetLineAlignment(StringAlignmentCenter);
        RectF rf(8, (REAL)y, (REAL)(SIDEBAR_W - 16), 30);
        g.DrawString(W(txt).c_str(), -1, &f, rf, &sf, &tx);
    };
    // header kecil (24 Nov 10:44, perintah Ade: "kecilin kotak nya sama
    // tulisannya" — cuma buat QRIS + PENGUMUMAN yang dicentang Ade di
    // screenshot; HARGA tetap pakai header biasa)
    auto header_small = [&](int y, const char* txt) {
        SolidBrush b(P.topbar);
        g.FillRectangle(&b, 8, y, SIDEBAR_W - 16, 24);
        Font f(L"Arial", 13, FontStyleBold, UnitPixel);
        SolidBrush tx(P.headTx);
        StringFormat sf; sf.SetAlignment(StringAlignmentCenter); sf.SetLineAlignment(StringAlignmentCenter);
        RectF rf(8, (REAL)y, (REAL)(SIDEBAR_W - 16), 24);
        g.DrawString(W(txt).c_str(), -1, &f, rf, &sf, &tx);
    };
    // isi teks (wrap); kalau file kosong -> tulisan petunjuk abu-abu
    auto body = [&](int y, int h, const std::string& txt, const char* emptyMsg) {
        Font f(L"Arial", 13, FontStyleRegular, UnitPixel);
        StringFormat sf; sf.SetAlignment(StringAlignmentNear); sf.SetLineAlignment(StringAlignmentNear);
        RectF rf(16, (REAL)y, (REAL)(SIDEBAR_W - 32), (REAL)h);
        if (txt.empty()) {
            SolidBrush gr(P.placeTx);
            g.DrawString(W(emptyMsg).c_str(), -1, &f, rf, &sf, &gr);
        } else {
            SolidBrush tx(P.nameTx);
            g.DrawString(W(txt).c_str(), -1, &f, rf, &sf, &tx);
        }
    };
    int y = top + 10;
    // Hitung hargaH dulu (dipakai seksi HARGA di bawah)
    int hargaH = 110;
    if (!g_hargaText.empty()) {
        Font bf0(L"Arial", 13, FontStyleRegular, UnitPixel);
        int lines0 = 1;
        for (char c : g_hargaText) if (c == '\n') lines0++;
        if (g_hargaText.back() == '\n') lines0--; // baris kosong di akhir (enter terakhir di harga.txt) tidak dihitung — 24 Nov 10:40: naikin PENGUMUMAN
        hargaH = (int)(bf0.GetHeight(&g) * lines0) + 8;
        if (hargaH < 40) hargaH = 40;
        if (hargaH > 200) hargaH = 200;
    }
    // Ukuran QR: panel_qr= kalau diisi (80-220), kalau 0 = 200 TETAP
    // seperti awal (24 Nov 10:38, perintah Ade: "balikin aja ukuran
    // qrisnya kaya awal"). Adaptif DICABUT — QR kecil tidak bisa di-scan.
    int qrSize;
    if (g_panelQr > 0) { qrSize = g_panelQr; if (qrSize < 80) qrSize = 80; if (qrSize > 220) qrSize = 220; }
    else { qrSize = 200; }
    if (g_panelQris) {
    header_small(y, "QRIS"); y += 28;
    int qx = (SIDEBAR_W - qrSize) / 2;
    if (g_qrisBmp) {
        static Bitmap* s_qrisScaled = nullptr; static Bitmap* s_qrisSrc = nullptr;
        static int s_qrisW = 0, s_qrisH = 0;
        Bitmap* qs = scaled_bitmap(g_qrisBmp, qrSize, qrSize,
                                   s_qrisScaled, s_qrisSrc, s_qrisW, s_qrisH);
        if (qs) g.DrawImage(qs, qx, y); else draw_cover(g, g_qrisBmp, qx, y, qrSize, qrSize);
        Pen qb(P.border, 1);
        g.DrawRectangle(&qb, qx, y, qrSize, qrSize);
    } else {
        Pen db(P.border, 1);
        db.SetDashStyle(DashStyleDash);
        g.DrawRectangle(&db, qx, y, qrSize, qrSize);
        Font f(L"Arial", 12, FontStyleRegular, UnitPixel);
        SolidBrush gr(P.placeTx);
        StringFormat sf; sf.SetAlignment(StringAlignmentCenter); sf.SetLineAlignment(StringAlignmentCenter);
        RectF rf((REAL)qx + 12, (REAL)y, (REAL)(qrSize - 24), (REAL)qrSize);
#if GM_IS_SERVER
        g.DrawString(L"Taruh file qris.png\n di folder Data", -1, &f, rf, &sf, &gr);
#else
        g.DrawString(L"Taruh file qris.png\n di folder Data", -1, &f, rf, &sf, &gr);
#endif
    }
    y += qrSize + 8;
    {
        Font f(L"Arial", 11, FontStyleRegular, UnitPixel);
        SolidBrush gr(P.placeTx);
        StringFormat sf; sf.SetAlignment(StringAlignmentCenter); sf.SetLineAlignment(StringAlignmentNear);
        RectF rf(8, (REAL)y, (REAL)(SIDEBAR_W - 16), 18);
        g.DrawString(L"Scan QRIS untuk bayar", -1, &f, rf, &sf, &gr);
    }
    y += 16; // jeda habis teks "Scan QRIS" (dikecilin dari 26, 24 Nov 10:16)
    }
    if (g_panelHarga) {
    header(y, "HARGA"); y += 34;
    if (!g_hargaText.empty()) {
        draw_price_table(g, y, hargaH, g_hargaText, P);
    } else {
#if GM_IS_SERVER
        body(y, hargaH, g_hargaText, "Taruh file harga.txt di folder Data");
#else
        body(y, hargaH, g_hargaText, "Taruh file harga.txt di folder Data");
#endif
    }
    y += hargaH; // jeda ke PENGUMUMAN = 0 (24 Nov 10:40, perintah Ade: "pengumumannya aja naikin" — tabel harga sendiri masih ada padding 8px di bawah, jadi tidak mepet)
    }
    if (g_panelUmum && y + 38 < bot) {
        header_small(y, "PENGUMUMAN"); y += 28;
        int sisa = bot - y - 10;
#if GM_IS_SERVER
        if (sisa > 30) body(y, sisa, g_umumText, "Taruh file pengumuman.txt di folder Data");
#else
        if (sisa > 30) body(y, sisa, g_umumText, "Taruh file pengumuman.txt di folder Data");
#endif
    }
}
static int hit_tile(int mx, int my) {
    RECT rc; GetClientRect(g_hwnd, &rc);
    int gridTop = TOP_H + 8;
    if (my < gridTop || my >= grid_bottom(rc)) return -1;
    if (mx < grid_x0()) return -1; // klik di panel kiri, bukan tile
    for (int vi = 0; vi < (int)g_view.size(); vi++) {
        int col = vi % g_cols, row = vi / g_cols;
        int x = grid_x0() + MARGIN + col * (tile_w() + GAP);
        int y = gridTop + row * (tile_h() + GAP) - g_scroll;
        if (mx >= x && mx < x + tile_w() && my >= y && my < y + tile_h()) return vi;
    }
    return -1;
}
// v13: rect tile ke-vi (geometri sama hit_tile) buat invalidate hover saja.
static bool tile_rect(int vi, RECT* out) {
    if (vi < 0 || vi >= (int)g_view.size() || g_cols <= 0) return false;
    int col = vi % g_cols, row = vi / g_cols;
    int x = grid_x0() + MARGIN + col * (tile_w() + GAP);
    int y = TOP_H + 8 + row * (tile_h() + GAP) - g_scroll;
    *out = {x, y, x + tile_w(), y + tile_h()};
    return true;
}
static void draw_cover(Graphics& g, Bitmap* b, int x, int y, int w, int h) {
    UINT bw = b->GetWidth(), bh = b->GetHeight();
    if (!bw || !bh) return;
    double sa = (double)bw / bh, da = (double)w / h;
    int sx = 0, sy = 0, sw = (int)bw, sh = (int)bh;
    if (sa > da) { sw = (int)(bh * da); sx = ((int)bw - sw) / 2; }
    else { sh = (int)(bw / da); sy = ((int)bh - sh) / 2; }
    g.DrawImage(b, Rect(x, y, w, h), sx, sy, sw, sh, UnitPixel);
}
// v12: bitmap hasil scale+crop persis ukuran tujuan, di-cache.
// Sekali scale kualitas tinggi, paint berikutnya tinggal blit 1:1.
static Bitmap* scaled_bitmap(Bitmap* src, int w, int h,
                             Bitmap*& cache, Bitmap*& cacheSrc,
                             int& cacheW, int& cacheH) {
    if (!src || w <= 0 || h <= 0) return nullptr;
    if (cache && cacheSrc == src && cacheW == w && cacheH == h) return cache;
    delete cache; cache = nullptr; cacheSrc = nullptr; cacheW = cacheH = 0;
    Bitmap* nb = new Bitmap(w, h, PixelFormat32bppARGB);
    if (!nb || nb->GetLastStatus() != Ok) { delete nb; return nullptr; }
    Graphics gg(nb);
    gg.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    gg.SetSmoothingMode(SmoothingModeAntiAlias);
    gg.SetPixelOffsetMode(PixelOffsetModeHalf);
    draw_cover(gg, src, 0, 0, w, h);
    gg.Flush(FlushIntentionSync);
    if (nb->GetLastStatus() != Ok) { delete nb; return nullptr; }
    cache = nb; cacheSrc = src; cacheW = w; cacheH = h;
    return cache;
}
static Bitmap* cover_scaled(Game& gm, int w, int h) {
    return scaled_bitmap(gm.bmp, w, h, gm.bmpScaled, gm.scaledSrc,
                         gm.scaledW, gm.scaledH);
}
// v9 anti-kedip strip: child strip atas/bawah dipaksa paint SINKRON
// di dalam paint parent penuh (restore/aktivasi). Dulu parent paint
// GDI+ selesai duluan, child strip paint antre sesudahnya di UI
// thread -> strip kelihatan kosong (putih v5, gelap v6-v8) sesaat.
// GameMenu lama tidak kedip karena tidak ada thread/jendela chat di
// proses yang sama yang ikut antre; gabungan harus menutup celah ini.
static BOOL CALLBACK paint_strip_child_cb(HWND child, LPARAM lp) {
    RECT* prc = (RECT*)lp;
    RECT cr; GetWindowRect(child, &cr);
    POINT pt = {cr.left, cr.top};
    ScreenToClient(GetParent(child), &pt);
    int y = pt.y;
    if (y < TOP_H || y >= prc->bottom - STATUS_H - BOTTOM_H - 40)
        RedrawWindow(child, NULL, NULL,
                     RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE);
    return TRUE;
}
static void paint_strip_children_now(HWND hwnd, RECT& rc) {
    EnumChildWindows(hwnd, paint_strip_child_cb, (LPARAM)&rc);
}
static void on_paint(HWND hwnd) {
    DWORD paintT0 = GetTickCount(); // v12: log permanen paint >50ms
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    RECT rc; GetClientRect(hwnd, &rc);
    if (rc.right <= 0 || rc.bottom <= 0) { EndPaint(hwnd, &ps); return; }
    Pal P = g_skin ? palLight() : palDark();
    // v33.7 (CPU server 28,4%): hormati rect update (ps.rcPaint). Sebelumnya
    // tiap WM_PAINT menggambar ulang SELURUH jendela (semua tile + gambar,
    // 20x/detik karena ticker 50ms) — itu yang membebani CPU. Sekarang hanya
    // bagian yang benar-benar berubah yang digambar ulang, dan blit hanya
    // rect update itu.
    RECT upd = ps.rcPaint;
    auto intersects = [&](const RECT& r) {
        return r.left < upd.right && r.right > upd.left &&
               r.top < upd.bottom && r.bottom > upd.top;
    };
    // v3 anti-kedip: buffer layar DIPAKAI ULANG (dulu Bitmap sebesar
    // jendela dialokasi + diisi penuh TIAP WM_PAINT — ticker 100 ms =
    // 10x/detik alokasi ~8 MB + fill seluruh jendela di PC warnet lemah,
    // UI thread jenuh, DWM menampilkan jendela putih/berbayang dan
    // repaint tidak pernah mengejar). Sekarang buffer hanya dibuat ulang
    // kalau ukuran jendela berubah, dan gambar di-clip ke rect update:
    // paint ticker/status cuma menggambar strip kecil itu.
    static Bitmap* s_buf = nullptr;
    static int s_bufW = 0, s_bufH = 0;
    static bool s_bufValid = false; // v5: s_buf = frame lengkap terakhir
    if (!s_buf || s_bufW != rc.right || s_bufH != rc.bottom) {
        delete s_buf;
        s_buf = new Bitmap(rc.right, rc.bottom, PixelFormat32bppARGB);
        s_bufW = rc.right; s_bufH = rc.bottom;
        s_bufValid = false;
    }
    Bitmap& buf = *s_buf;
    // v5 anti-putih pas restore: dulu paint pertama sesudah restore
    // menggambar ulang SEMUA tile+cover GDI+ dari nol ke buffer dan
    // blit hanya di akhir — selama itu jendela kelihatan PUTIH kosong
    // (brush class COLOR_BTNFACE terang + DWM belum punya gambar).
    // Sekarang frame lengkap terakhir di-blit DULU seketika (1:1,
    // SourceCopy+NearestNeighbor = salin piksel mentah, sangat cepat),
    // baru detail digambar ulang dan di-blit lagi di akhir. Jendela
    // langsung tampil utuh, tidak ada putih di antaranya.
    // v7: paint penuh (restore/aktivasi/taskbar) + isi tidak berubah
    // = blit frame cache saja lalu selesai. Dulu sesudah pre-blit tetap
    // redraw SEMUA tile+cover GDI+ dan child strip ikut redraw antre
    // di UI thread -> kedip terlihat (putih di v5, gelap di v6).
    // v12 bukti log DIAG: paint restore rect=0,0,1087,641 frameDirty=0
    // tapi TIDAK menutup 100% client, jadi jalur cache v7 lolos dan
    // redraw penuh makan 437ms. Sekarang paint BESAR (>50% client)
    // tanpa perubahan isi = blit rect itu dari frame cache saja.
    // v13 bukti log v12 Ade: PAINT rect=0,0,1087,641 durasi 63-578ms
    // cache=0 terus. Syarat yang gagal = g_frameDirty: WM_SIZE restore
    // memanggil invalidate_full TANPA syarat (ukuran sama pun kotor),
    // hover mouse juga. Log lama frameDirty=0 menyesatkan karena dicetak
    // SESUDAH g_frameDirty=false di akhir paint. Sekarang dirty ditangkap
    // di awal + alasan miss dicatat.
    bool dirtyAtStart = g_frameDirty;
    const char* missWhy = "ukuran";
    {
        long long updArea0 = (long long)(upd.right - upd.left) * (upd.bottom - upd.top);
        long long rcArea0 = (long long)rc.right * rc.bottom;
        if (!s_bufValid) missWhy = "buf";
        else if (g_frameDirty) missWhy = "dirty";
        else if (rcArea0 > 0 && updArea0 * 2 > rcArea0) missWhy = "-";
        if (s_bufValid && !g_frameDirty && rcArea0 > 0 && updArea0 * 2 > rcArea0) {
            Graphics scr(hdc);
            scr.SetCompositingMode(CompositingModeSourceCopy);
            scr.SetInterpolationMode(InterpolationModeNearestNeighbor);
            scr.SetPixelOffsetMode(PixelOffsetModeHalf);
            scr.DrawImage(&buf, (REAL)upd.left, (REAL)upd.top,
                          (REAL)upd.left, (REAL)upd.top,
                          (REAL)(upd.right - upd.left), (REAL)(upd.bottom - upd.top),
                          UnitPixel);
            scr.Flush(FlushIntentionSync);
            EndPaint(hwnd, &ps);
            paint_strip_children_now(hwnd, rc); // v9: strip sinkron
            DWORD dur = GetTickCount() - paintT0;
            if (dur > 50) {
                char pb[160];
                snprintf(pb, sizeof(pb), "rect=%ld,%ld,%ld,%ld durasi=%lums frameDirty=0 cache=1",
                         upd.left, upd.top, upd.right, upd.bottom, (unsigned long)dur);
                log_launch("PAINT", pb, 0);
            }
            return;
        }
    }
    {
        long long updArea = (long long)(upd.right - upd.left) * (upd.bottom - upd.top);
        long long rcArea = (long long)rc.right * rc.bottom;
        if (s_bufValid && rcArea > 0 && updArea * 2 > rcArea) {
            Graphics scr0(hdc);
            scr0.SetCompositingMode(CompositingModeSourceCopy);
            scr0.SetInterpolationMode(InterpolationModeNearestNeighbor);
            scr0.SetPixelOffsetMode(PixelOffsetModeHalf);
            scr0.DrawImage(&buf, (REAL)upd.left, (REAL)upd.top,
                          (REAL)upd.left, (REAL)upd.top,
                          (REAL)(upd.right - upd.left), (REAL)(upd.bottom - upd.top),
                          UnitPixel);
            scr0.Flush(FlushIntentionSync);
        }
    }
    Graphics g(&buf);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintAntiAlias);
    g.SetClip(Rect(upd.left, upd.top, upd.right - upd.left, upd.bottom - upd.top));
    SolidBrush bg(g_bgCustom
        ? Color(GetRValue(g_bgColor), GetGValue(g_bgColor), GetBValue(g_bgColor))
        : P.bg);
    if (g_bgImage && g_bgBmp) {
        // gambar digambar sebesar latar_lebar% x latar_tinggi% dari layar,
        // di tengah (di bawah 100% sisanya keliatan warna background)
        g.FillRectangle(&bg, (INT)upd.left, (INT)upd.top, (INT)(upd.right - upd.left), (INT)(upd.bottom - upd.top));
        int bw = rc.right * g_bgW / 100;
        int bh = rc.bottom * g_bgH / 100;
        static Bitmap* s_bgScaled = nullptr; static Bitmap* s_bgSrc = nullptr;
        static int s_bgW2 = 0, s_bgH2 = 0;
        Bitmap* bs = scaled_bitmap(g_bgBmp, bw, bh, s_bgScaled, s_bgSrc, s_bgW2, s_bgH2);
        if (bs) g.DrawImage(bs, (INT)((rc.right - bw) / 2), (INT)((rc.bottom - bh) / 2));
        else draw_cover(g, g_bgBmp, (rc.right - bw) / 2, (rc.bottom - bh) / 2, bw, bh);
    } else
        g.FillRectangle(&bg, (INT)upd.left, (INT)upd.top, (INT)(upd.right - upd.left), (INT)(upd.bottom - upd.top));
    SolidBrush tb(P.topbar);
    g.FillRectangle(&tb, 0, 0, rc.right, TOP_H);
    SolidBrush sb(P.status);
    g.FillRectangle(&sb, 0, rc.bottom - STATUS_H, rc.right, STATUS_H);
    SolidBrush bb(P.topbar);
    g.FillRectangle(&bb, 0, rc.bottom - STATUS_H - BOTTOM_H, rc.right, BOTTOM_H);
    Pen div(P.border, 1);
    g.DrawLine(&div, 0, rc.bottom - STATUS_H - BOTTOM_H, rc.right, rc.bottom - STATUS_H - BOTTOM_H);
    // v33: strip teks berjalan (ticker) pengumuman — TAMPIL kalau g_tickerOn.
    // Posisi: di atas bar bawah, di bawah area grid. v33.14: isi ticker
    // hanya pengumuman (bacaan antrean dihapus); pengumuman kosong = strip kosong.
    // v33.16: checkbox "Tampilkan teks berjalan" dikembalikan — strip bisa
    // dimatikan lagi via tampil_ticker=.
    // v33.7: gambar ticker hanya kalau strip-nya masuk rect update.
    if (g_tickerOn && ticker_h() > 0) {
        int th = ticker_h();
        int ty = rc.bottom - STATUS_H - BOTTOM_H - th;
        RECT tkRc = {0, ty, rc.right, ty + th};
        if (intersects(tkRc)) {
        SolidBrush tkbg(P.status);
        g.FillRectangle(&tkbg, 0, ty, rc.right, th);
        Pen tkdiv(P.border, 1);
        g.DrawLine(&tkdiv, 0, ty, rc.right, ty);
        if (!g_tickerText.empty()) {
            Font tkf(L"Arial", 11, FontStyleRegular, UnitPixel);
            SolidBrush tktx(P.headTx);
            StringFormat sfTk; sfTk.SetAlignment(StringAlignmentNear); sfTk.SetLineAlignment(StringAlignmentCenter);
            RectF measureRc(0, 0, 10000, th);
            RectF bound;
            g.MeasureString(W(g_tickerText).c_str(), -1, &tkf, measureRc, &sfTk, &bound);
            g_tickerW = (int)bound.Width + 4;
            int period = g_tickerW + 60;
            // gambar berulang (tile) supaya strip penuh + scroll mulus
            for (int x = -g_tickerOff; x < rc.right; x += period) {
                RectF rTk((REAL)x, (REAL)ty, (REAL)g_tickerW, (REAL)th);
                g.DrawString(W(g_tickerText).c_str(), -1, &tkf, rTk, &sfTk, &tktx);
            }
        }
        } // v33.7: akhir intersects(tkRc)
    }
    int gridTop = TOP_H + 8;
    int areaH = grid_bottom(rc) - gridTop;
    Font nameFont(L"Arial", 11, FontStyleRegular, UnitPixel);
    int bigSz = tile_w() * 48 / 150;
    if (bigSz < 20) bigSz = 20;
    Font bigFont(L"Arial", (REAL)bigSz, FontStyleBold, UnitPixel);
    StringFormat sfCenter;
    sfCenter.SetAlignment(StringAlignmentCenter);
    sfCenter.SetLineAlignment(StringAlignmentCenter);
    // potong gambar poster pas di batas area grid: tile yang setengah
    // keliatan tidak boleh masuk area bar bawah (dulu kegambar utuh,
    // jadi pas scroll poster ketutupan slider/tombol Pengaturan)
    if (areaH > 0) g.IntersectClip(Rect(grid_x0(), gridTop, rc.right - grid_x0(), areaH));
    for (int vi = 0; vi < (int)g_view.size(); vi++) {
        int col = vi % g_cols, row = vi / g_cols;
        int x = grid_x0() + MARGIN + col * (tile_w() + GAP);
        int y = gridTop + row * (tile_h() + GAP) - g_scroll;
        if (y + tile_h() < gridTop || y > gridTop + areaH) continue;
        // v33.7: lewati tile yang tidak masuk rect update (hemat CPU — ini
        // penghemat terbesar: repaint ticker tidak lagi menggambar ulang semua tile).
        RECT trc = {x, y, x + tile_w(), y + tile_h()};
        if (!intersects(trc)) continue;
        Game& gm = g_games[g_view[vi]];
        SolidBrush tbg(P.tile);
        g.FillRectangle(&tbg, x, y, tile_w(), tile_h());
        if (gm.bmp) {
            Bitmap* cs = cover_scaled(gm, tile_w(), tile_img()); // v12 blit cache 1:1
            if (cs) g.DrawImage(cs, x, y);
            else draw_cover(g, gm.bmp, x, y, tile_w(), tile_img());
        } else {
            SolidBrush pb(P.border);
            g.FillRectangle(&pb, x, y, tile_w(), tile_img());
            std::string letter = gm.name.empty() ? "?" : gm.name.substr(0, 1);
            SolidBrush tx(P.placeTx);
            RectF rf((REAL)x, (REAL)y, (REAL)tile_w(), (REAL)tile_img());
            g.DrawString(W(letter).c_str(), -1, &bigFont, rf, &sfCenter, &tx);
        }
        SolidBrush nb(P.nameBg);
        g.FillRectangle(&nb, x, y + tile_img(), tile_w(), TILE_NAME);
        SolidBrush tx(P.nameTx);
        RectF rf((REAL)x, (REAL)(y + tile_img()), (REAL)tile_w(), (REAL)TILE_NAME);
        std::string disp = gm.favorite ? std::string("★ ") + gm.name : gm.name;
        g.DrawString(W(disp).c_str(), -1, &nameFont, rf, &sfCenter, &tx);
        Pen border(P.border, 1);
        g.DrawRectangle(&border, x, y, tile_w(), tile_h());
        if (vi == g_hover) {
            Pen pn(P.accent, 2);
            g.DrawRectangle(&pn, x, y, tile_w(), tile_h());
        }
    }
    g.ResetClip();
    g.SetClip(Rect(upd.left, upd.top, upd.right - upd.left, upd.bottom - upd.top));
    // panel kiri + tombol buka/tutup (digambar terakhir biar selalu di atas tile)
    // v33.7: panel hanya digambar kalau areanya masuk rect update.
    if (g_sidebarOpen) {
        RECT sbRc = {0, TOP_H, SIDEBAR_W, grid_bottom(rc)};
        if (intersects(sbRc)) draw_sidebar(g, rc, P);
    }
    draw_sidebar_toggle(g, rc, P);
    SYSTEMTIME st; GetLocalTime(&st);
    char left[256], right[128];
    snprintf(left, sizeof(left), "%s", g_msg.c_str());
    snprintf(right, sizeof(right), "Tanggal : %02d/%02d/%04d  Jam : %02d:%02d:%02d",
             st.wDay, st.wMonth, st.wYear, st.wHour, st.wMinute, st.wSecond);
    Font sf(L"Arial", 11, FontStyleRegular, UnitPixel);
    SolidBrush stx(P.headTx);
    StringFormat sfL; sfL.SetAlignment(StringAlignmentNear); sfL.SetLineAlignment(StringAlignmentCenter);
    StringFormat sfR; sfR.SetAlignment(StringAlignmentFar); sfR.SetLineAlignment(StringAlignmentCenter);
    RectF rL((REAL)12, (REAL)(rc.bottom - STATUS_H), (REAL)(rc.right - 24), (REAL)STATUS_H);
    RectF rR((REAL)12, (REAL)(rc.bottom - STATUS_H), (REAL)(rc.right - 24), (REAL)STATUS_H);
#if GM_IS_CLIENT
    // v33.4: indikator OFFLINE persisten — digambar terpisah dari g_msg (g_msg
    // sering ditimpa pesan lain: launch game, "Pengaturan disimpan", ...),
    // jadi Ade selalu tahu client lagi tampil dari cache. Hilang otomatis
    // begitu refresh dari server sukses (g_cacheMode=false). Status bar
    // di-invalidate tiap 1 detik (timer 1), jadi tampil/hilang max 1 detik
    // sesudah mode berubah.
    if (g_cacheMode) {
        const wchar_t* offTxt = L"OFFLINE - menu dari cache (server mati)";
        Font offF(L"Arial", 11, FontStyleBold, UnitPixel);
        SolidBrush offBr(Color(255, 159, 28)); // oranye peringatan
        RectF measureRc(0, 0, 10000, STATUS_H);
        RectF bound;
        StringFormat sfM; sfM.SetAlignment(StringAlignmentNear); sfM.SetLineAlignment(StringAlignmentCenter);
        g.MeasureString(offTxt, -1, &offF, measureRc, &sfM, &bound);
        REAL offW = bound.Width + 10;
        RectF rOff((REAL)12, (REAL)(rc.bottom - STATUS_H), offW, (REAL)STATUS_H);
        g.DrawString(offTxt, -1, &offF, rOff, &sfL, &offBr);
        rL.X += offW;
        rL.Width -= offW;
    }
#endif
    g.DrawString(W(left).c_str(), -1, &sf, rL, &sfL, &stx);
    g.DrawString(W(right).c_str(), -1, &sf, rR, &sfR, &stx);
    Graphics scr(hdc);
    // v33.7: blit hanya rect update (bukan seluruh jendela) — hemat CPU.
    // v5: blit 1:1 pakai SourceCopy+NearestNeighbor (salin mentah,
    // tanpa interpolasi GDI+ yang lambat di PC warnet lemah).
    scr.SetCompositingMode(CompositingModeSourceCopy);
    scr.SetInterpolationMode(InterpolationModeNearestNeighbor);
    scr.SetPixelOffsetMode(PixelOffsetModeHalf);
    if (upd.right > upd.left && upd.bottom > upd.top) {
        scr.DrawImage(&buf, (REAL)upd.left, (REAL)upd.top,
                      (REAL)upd.left, (REAL)upd.top,
                      (REAL)(upd.right - upd.left), (REAL)(upd.bottom - upd.top),
                      UnitPixel);
    }
    // v5: frame di buffer lengkap kalau paint ini menutup seluruh
    // client; paint sebagian (ticker/status) memperbarui frame yang
    // sudah lengkap, jadi tetap valid buat pre-blit restore berikut.
    bool fullPaint = (upd.left <= 0 && upd.top <= 0 &&
                      upd.right >= rc.right && upd.bottom >= rc.bottom);
    if (fullPaint) {
        s_bufValid = true;
        g_frameDirty = false;
    }
    // v21: paint yang menutup seluruh area grid (sesudah scroll) juga
    // membuat buffer frame mutakhir lagi, jadi jalur cache restore
    // tetap kepakai dan tidak redraw penuh terus-terusan.
    if (upd.left <= 0 && upd.top <= TOP_H && upd.right >= rc.right &&
        upd.bottom >= grid_bottom(rc)) {
        s_bufValid = true;
        g_frameDirty = false;
    }
    EndPaint(hwnd, &ps);
    if (fullPaint) paint_strip_children_now(hwnd, rc); // v9
    DWORD paintDur = GetTickCount() - paintT0; // v12 bukti sesudahnya
    if (paintDur > 50) {
        char pb[160];
        snprintf(pb, sizeof(pb), "rect=%ld,%ld,%ld,%ld durasi=%lums frameDirty=%d cache=0 miss=%s",
                 upd.left, upd.top, upd.right, upd.bottom,
                 (unsigned long)paintDur, dirtyAtStart ? 1 : 0, missWhy);
        log_launch("PAINT", pb, 0);
    }
}

// ---------------- skin ----------------
static void load_skin() {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", data_path_read("skin.txt").c_str());
    FILE* f = cfg_fopen_baca(path);
    if (!f) return;
    char buf[64];
    if (fgets(buf, sizeof(buf), f)) {
        trim(buf);
        if (strcmp(buf, "Terang") == 0) g_skin = 1; else g_skin = 0;
    }
    fclose(f);
}
static void save_skin() {
    bool wl=cfg_is_locked(); if(wl) cfg_lock_apply(false,false); // v44
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", data_path_write("skin.txt").c_str());
    FILE* f = fopen(path, "w");
    if (f) {
        fprintf(f, "%s\n", g_skin ? "Terang" : "Gelap");
        fclose(f);
    }
    if(wl) cfg_lock_apply(true,false);
}

// ---------------- wndproc ----------------

// ---------------- dialog Antrean PC (v33) ----------------
struct QueueDlg {
    bool done = false;
    HWND hwnd = nullptr;
    HWND hName = nullptr, hPc = nullptr, hMine = nullptr, hList = nullptr;
};
static QueueDlg* g_qdlg = nullptr;

// Isi ListView antrean dari g_queue (dipakai dialog client + server).
static void queue_fill_list(HWND hList) {
    ListView_DeleteAllItems(hList);
    QueueLock _lock;
    for (int i = 0; i < (int)g_queue.size(); i++) {
        QueueEntry& e = g_queue[i];
        LVITEMA it = {0};
        it.mask = LVIF_TEXT;
        it.iItem = i;
        it.pszText = (LPSTR)e.nomor.c_str();
        ListView_InsertItem(hList, &it);
        ListView_SetItemText(hList, i, 1, (LPSTR)e.nama.c_str());
        ListView_SetItemText(hList, i, 2, (LPSTR)e.pc.c_str());
        ListView_SetItemText(hList, i, 3, (LPSTR)e.waktu.c_str());
        ListView_SetItemText(hList, i, 4, (LPSTR)e.status.c_str());
    }
}
#if GM_IS_CLIENT
// Client: gabung antrean (QUEUE_JOIN), isi outNo/outPos kalau sukses.
static bool net_queue_join(const std::string& nama, const std::string& pc, std::string& outNo, int& outPos) {
    SOCKET s = net_connect_timeout(g_serverHost.c_str(), g_serverPort, 3000);
    if (s == INVALID_SOCKET) return false;
    bool ok = false;
    do {
        LineReader rd; rd.s = s;
        if (!net_send_line(s, "HELLO")) break;
        std::string line;
        if (!rd.getline(line, 3000)) break;
        if (line.rfind("HELLO GameMenuServer", 0) != 0) break;
        apply_hello_tokens(line);
        std::string cmd = "QUEUE_JOIN " + proto_sanitize(nama) + "\t" + proto_sanitize(pc);
        if (!net_send_line(s, cmd)) break;
        if (!rd.getline(line, 5000)) break;
        if (line.rfind("QUEUE_OK ", 0) != 0) break;
        std::string rest = line.substr(9);
        size_t sp = rest.find(' ');
        if (sp == std::string::npos) break;
        outNo = rest.substr(0, sp);
        outPos = atoi(rest.substr(sp + 1).c_str());
        ok = true;
    } while (false);
    closesocket(s);
    return ok;
}
// Client: batalkan antrean saya (QUEUE_LEAVE).
static bool net_queue_leave(const std::string& nomor) {
    SOCKET s = net_connect_timeout(g_serverHost.c_str(), g_serverPort, 3000);
    if (s == INVALID_SOCKET) return false;
    bool ok = false;
    do {
        LineReader rd; rd.s = s;
        if (!net_send_line(s, "HELLO")) break;
        std::string line;
        if (!rd.getline(line, 3000)) break;
        if (line.rfind("HELLO GameMenuServer", 0) != 0) break;
        apply_hello_tokens(line);
        if (!net_send_line(s, "QUEUE_LEAVE " + nomor)) break;
        if (!rd.getline(line, 5000)) break;
        ok = (line == "OK");
    } while (false);
    closesocket(s);
    return ok;
}
#endif
static LRESULT CALLBACK QueueDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    QueueDlg* d = g_qdlg;
    switch (msg) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (!d) break;
#if GM_IS_CLIENT
        if (id == QU_JOIN) {
            char nama[64] = "", pc[32] = "";
            GetWindowTextA(d->hName, nama, sizeof(nama));
            int sel = (int)SendMessageA(d->hPc, CB_GETCURSEL, 0, 0);
            if (sel >= 0) SendMessageA(d->hPc, CB_GETLBTEXT, sel, (LPARAM)pc);
            else GetWindowTextA(d->hPc, pc, sizeof(pc));
            std::string nm = nama; trim_str(nm);
            if (nm.empty()) {
                MessageBoxA(hwnd, "Isi dulu nama kamu.", "Antrean PC", MB_OK | MB_ICONWARNING);
                SetFocus(d->hName);
                break;
            }
            std::string no; int pos = 0;
            if (net_queue_join(nm, pc, no, pos)) {
                strncpy(g_myQueueNo, no.c_str(), sizeof(g_myQueueNo) - 1);
                g_myQueueNo[sizeof(g_myQueueNo) - 1] = 0;
                g_myQueuePos = pos;
                char mb[128];
                snprintf(mb, sizeof(mb), "Nomor kamu: %s — posisi ke-%d. Tunggu dipanggil ya.", no.c_str(), pos);
                SetWindowTextA(d->hMine, mb);
                SetWindowTextA(d->hName, "");
                client_refresh_queue();
                queue_fill_list(d->hList);
            } else {
                MessageBoxA(hwnd, "Gagal gabung antrean (server tidak terjangkau?).", "Antrean PC", MB_OK | MB_ICONWARNING);
            }
        } else if (id == QU_LEAVE) {
            if (!g_myQueueNo[0]) {
                MessageBoxA(hwnd, "Kamu belum gabung antrean.", "Antrean PC", MB_OK | MB_ICONINFORMATION);
                break;
            }
            if (net_queue_leave(g_myQueueNo)) {
                g_myQueueNo[0] = 0; g_myQueuePos = 0;
                SetWindowTextA(d->hMine, "Nomor kamu: —");
                client_refresh_queue();
                queue_fill_list(d->hList);
            } else {
                MessageBoxA(hwnd, "Gagal batalkan antrean (server tidak terjangkau?).", "Antrean PC", MB_OK | MB_ICONWARNING);
            }
        } else if (id == QU_RELOAD) {
            client_refresh_queue();
            queue_fill_list(d->hList);
        } else if (id == QU_CLOSE || id == IDCANCEL) {
            d->done = true;
        }
#else // server
        if (id == QU_JOIN) {
            // v33.19: tambah antrean dari server (operator) — meniru form
            // gabung client, tapi langsung lokal via queue_add (TANPA TCP).
            char nama[64] = "", pc[32] = "";
            GetWindowTextA(d->hName, nama, sizeof(nama));
            int sel = (int)SendMessageA(d->hPc, CB_GETCURSEL, 0, 0);
            if (sel >= 0) SendMessageA(d->hPc, CB_GETLBTEXT, sel, (LPARAM)pc);
            else GetWindowTextA(d->hPc, pc, sizeof(pc));
            std::string nm = nama; trim_str(nm);
            if (nm.empty()) {
                MessageBoxA(hwnd, "Isi dulu nama pelanggan.", "Antrean PC", MB_OK | MB_ICONWARNING);
                SetFocus(d->hName);
                break;
            }
            std::string no; int pos = 0;
            if (queue_add(nm, pc, no, pos)) {
                char mb[160];
                snprintf(mb, sizeof(mb), "Ditambahkan: %s — %s (%s), posisi ke-%d.", no.c_str(), nm.c_str(), pc, pos);
                SetWindowTextA(d->hMine, mb);
                SetWindowTextA(d->hName, "");
                queue_fill_list(d->hList);
                server_refresh_ticker();
            } else {
                MessageBoxA(hwnd, "Gagal tambah antrean.", "Antrean PC", MB_OK | MB_ICONWARNING);
            }
        } else if (id == QU_CALL) {
            if (queue_call_next()) {
                queue_fill_list(d->hList);
                server_refresh_ticker();
            } else {
                MessageBoxA(hwnd, "Tidak ada yang menunggu.", "Antrean PC", MB_OK | MB_ICONINFORMATION);
            }
        } else if (id == QU_DEL) {
            int sel = ListView_GetNextItem(d->hList, -1, LVNI_SELECTED);
            if (sel < 0) { MessageBoxA(hwnd, "Pilih dulu antrean yang mau dihapus.", "Antrean PC", MB_OK | MB_ICONWARNING); break; }
            if (!pw_prompt(hwnd)) break;
            char nb[16] = "";
            ListView_GetItemText(d->hList, sel, 0, nb, sizeof(nb));
            if (queue_leave(nb)) {
                queue_fill_list(d->hList);
                server_refresh_ticker();
            }
        } else if (id == QU_CLEAR) {
            if (!pw_prompt(hwnd)) break;
            if (MessageBoxA(hwnd, "Bersihkan SEMUA antrean?", "Antrean PC", MB_YESNO | MB_ICONQUESTION) != IDYES) break;
            queue_clear();
            queue_fill_list(d->hList);
            server_refresh_ticker();
        } else if (id == QU_RELOAD) {
            queue_load();
            queue_fill_list(d->hList);
            server_refresh_ticker();
        } else if (id == QU_CLOSE || id == IDCANCEL) {
            d->done = true;
        }
#endif
        break;
    }
    case WM_CLOSE:
        if (d) d->done = true;
        return 0;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}
static void queue_dialog(HWND parent) {
    static bool registered = false;
    if (!registered) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = QueueDlgProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = "GameMenuQueueDlg";
        RegisterClassA(&wc);
        registered = true;
    }
    RECT pr; GetWindowRect(parent, &pr);
    int w, h;
#if GM_IS_SERVER
    dlg_rect(460, 400, &w, &h);
#else
    dlg_rect(460, 420, &w, &h);
#endif
    int x = pr.left + ((pr.right - pr.left) - w) / 2;
    int y = pr.top + ((pr.bottom - pr.top) - h) / 2;
    QueueDlg dlg;
    g_qdlg = &dlg;
    HWND hwnd = CreateWindowA("GameMenuQueueDlg", "Antrean PC",
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        x, y, w, h, parent, NULL, GetModuleHandleA(NULL), NULL);
    if (!hwnd) { g_qdlg = nullptr; return; }
    dlg.hwnd = hwnd;
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
#if GM_IS_CLIENT
    client_refresh_queue(); // refresh dulu biar daftar terbaru
    HWND hLn = CreateWindowA("STATIC", "Nama:",
        WS_VISIBLE | WS_CHILD, 12, 16, 50, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLn, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hName = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        70, 12, 200, 24, hwnd, (HMENU)QU_NAME, NULL, NULL);
    SendMessageA(dlg.hName, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLp = CreateWindowA("STATIC", "PC yang diinginkan:",
        WS_VISIBLE | WS_CHILD, 12, 48, 120, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLp, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hPc = CreateWindowA("COMBOBOX", "",
        WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
        140, 44, 130, 200, hwnd, (HMENU)QU_PC, NULL, NULL);
    SendMessageA(dlg.hPc, WM_SETFONT, (WPARAM)f, TRUE);
    SendMessageA(dlg.hPc, CB_ADDSTRING, 0, (LPARAM)"Bebas");
    for (int i = 1; i <= 20; i++) {
        char pb[16]; snprintf(pb, sizeof(pb), "PC %02d", i);
        SendMessageA(dlg.hPc, CB_ADDSTRING, 0, (LPARAM)pb);
    }
    SendMessageA(dlg.hPc, CB_SETCURSEL, 0, 0);
    HWND hJoin = CreateWindowA("BUTTON", "Gabung Antrean",
        WS_VISIBLE | WS_CHILD, 290, 42, 150, 26, hwnd, (HMENU)QU_JOIN, NULL, NULL);
    SendMessageA(hJoin, WM_SETFONT, (WPARAM)f, TRUE);
    char mb[128];
    if (g_myQueueNo[0]) snprintf(mb, sizeof(mb), "Nomor kamu: %s — posisi ke-%d. Tunggu dipanggil ya.", g_myQueueNo, g_myQueuePos);
    else snprintf(mb, sizeof(mb), "Nomor kamu: —");
    dlg.hMine = CreateWindowA("STATIC", mb,
        WS_VISIBLE | WS_CHILD, 12, 80, 436, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(dlg.hMine, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLl = CreateWindowA("STATIC", "Antrean saat ini:",
        WS_VISIBLE | WS_CHILD, 12, 108, 200, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLl, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hList = CreateWindowA(WC_LISTVIEWA, "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | LVS_REPORT | LVS_SINGLESEL,
        12, 130, 436, 180, hwnd, (HMENU)QU_LIST, NULL, NULL);
    SendMessageA(dlg.hList, WM_SETFONT, (WPARAM)f, TRUE);
    ListView_SetExtendedListViewStyle(dlg.hList, LVS_EX_FULLROWSELECT);
    {
        const char* cols[5] = {"No", "Nama", "PC", "Jam", "Status"};
        int widths[5] = {60, 160, 80, 60, 76};
        for (int i = 0; i < 5; i++) {
            LVCOLUMNA c = {0}; c.mask = LVCF_TEXT | LVCF_WIDTH; c.pszText = (LPSTR)cols[i]; c.cx = widths[i];
            ListView_InsertColumn(dlg.hList, i, &c);
        }
    }
    queue_fill_list(dlg.hList);
    HWND hRel = CreateWindowA("BUTTON", "Muat Ulang",
        WS_VISIBLE | WS_CHILD, 12, 324, 100, 26, hwnd, (HMENU)QU_RELOAD, NULL, NULL);
    SendMessageA(hRel, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLeave = CreateWindowA("BUTTON", "Batalkan Antrean Saya",
        WS_VISIBLE | WS_CHILD, 122, 324, 170, 26, hwnd, (HMENU)QU_LEAVE, NULL, NULL);
    SendMessageA(hLeave, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hClose = CreateWindowA("BUTTON", "Tutup",
        WS_VISIBLE | WS_CHILD, 348, 324, 100, 26, hwnd, (HMENU)QU_CLOSE, NULL, NULL);
    SendMessageA(hClose, WM_SETFONT, (WPARAM)f, TRUE);
#else // server
    queue_load();
    // v33.19: form tambah antrean di atas (meniru client) — operator bisa
    // nulis antrean sendiri. Seksi "Pengaturan global — server" DIHAPUS
    // (1-game + kunci drive cuma ada di Pengaturan -> tab Proteksi).
    HWND hLn = CreateWindowA("STATIC", "Nama:",
        WS_VISIBLE | WS_CHILD, 12, 16, 50, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLn, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hName = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        70, 12, 200, 24, hwnd, (HMENU)QU_NAME, NULL, NULL);
    SendMessageA(dlg.hName, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLp = CreateWindowA("STATIC", "PC yang diinginkan:",
        WS_VISIBLE | WS_CHILD, 12, 48, 120, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLp, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hPc = CreateWindowA("COMBOBOX", "",
        WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
        140, 44, 130, 200, hwnd, (HMENU)QU_PC, NULL, NULL);
    SendMessageA(dlg.hPc, WM_SETFONT, (WPARAM)f, TRUE);
    SendMessageA(dlg.hPc, CB_ADDSTRING, 0, (LPARAM)"Bebas");
    for (int i = 1; i <= 20; i++) {
        char pb[16]; snprintf(pb, sizeof(pb), "PC %02d", i);
        SendMessageA(dlg.hPc, CB_ADDSTRING, 0, (LPARAM)pb);
    }
    SendMessageA(dlg.hPc, CB_SETCURSEL, 0, 0);
    HWND hJoin = CreateWindowA("BUTTON", "Tambah Antrean",
        WS_VISIBLE | WS_CHILD, 290, 42, 150, 26, hwnd, (HMENU)QU_JOIN, NULL, NULL);
    SendMessageA(hJoin, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hMine = CreateWindowA("STATIC", "Terakhir ditambah: —",
        WS_VISIBLE | WS_CHILD, 12, 80, 436, 18, hwnd, (HMENU)QU_MINE, NULL, NULL);
    SendMessageA(dlg.hMine, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLt = CreateWindowA("STATIC", "Antrean PC (operator):",
        WS_VISIBLE | WS_CHILD, 12, 108, 300, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLt, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hList = CreateWindowA(WC_LISTVIEWA, "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | LVS_REPORT | LVS_SINGLESEL,
        12, 130, 436, 180, hwnd, (HMENU)QU_LIST, NULL, NULL);
    SendMessageA(dlg.hList, WM_SETFONT, (WPARAM)f, TRUE);
    ListView_SetExtendedListViewStyle(dlg.hList, LVS_EX_FULLROWSELECT);
    {
        const char* cols[5] = {"No", "Nama", "PC", "Jam", "Status"};
        int widths[5] = {60, 160, 80, 60, 76};
        for (int i = 0; i < 5; i++) {
            LVCOLUMNA c = {0}; c.mask = LVCF_TEXT | LVCF_WIDTH; c.pszText = (LPSTR)cols[i]; c.cx = widths[i];
            ListView_InsertColumn(dlg.hList, i, &c);
        }
    }
    queue_fill_list(dlg.hList);
    HWND hCall = CreateWindowA("BUTTON", "Panggil Berikutnya",
        WS_VISIBLE | WS_CHILD, 12, 324, 150, 26, hwnd, (HMENU)QU_CALL, NULL, NULL);
    SendMessageA(hCall, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hDel = CreateWindowA("BUTTON", "Hapus",
        WS_VISIBLE | WS_CHILD, 172, 324, 80, 26, hwnd, (HMENU)QU_DEL, NULL, NULL);
    SendMessageA(hDel, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hClr = CreateWindowA("BUTTON", "Bersihkan",
        WS_VISIBLE | WS_CHILD, 262, 324, 90, 26, hwnd, (HMENU)QU_CLEAR, NULL, NULL);
    SendMessageA(hClr, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hRel2 = CreateWindowA("BUTTON", "Muat Ulang",
        WS_VISIBLE | WS_CHILD, 362, 324, 86, 26, hwnd, (HMENU)QU_RELOAD, NULL, NULL);
    SendMessageA(hRel2, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hClose2 = CreateWindowA("BUTTON", "Tutup",
        WS_VISIBLE | WS_CHILD, 348, 360, 100, 26, hwnd, (HMENU)QU_CLOSE, NULL, NULL);
    SendMessageA(hClose2, WM_SETFONT, (WPARAM)f, TRUE);
#endif
    EnableWindow(parent, FALSE);
    ShowWindow(hwnd, SW_SHOW);
    MSG m;
    while (!dlg.done && GetMessageA(&m, NULL, 0, 0)) {
        if (m.message == WM_KEYDOWN && m.wParam == VK_ESCAPE) { dlg.done = true; continue; }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    DestroyWindow(hwnd);
    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    g_qdlg = nullptr;
}

// ---------------- dialog Buku Utang (v33) ----------------

// ---------------- dialog Buku Utang (v33) ----------------
// Format angka jadi "Rp 1.000" (pemisah ribuan titik).
static std::string format_rp(int v) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%d", v);
    std::string s = buf;
    std::string out;
    int n = (int)s.size();
    for (int i = 0; i < n; i++) {
        out += s[i];
        int rem = n - i - 1;
        if (rem > 0 && rem % 3 == 0) out += '.';
    }
    return "Rp " + out;
}
#if GM_IS_CLIENT
// ---- helper TCP client (buku utang) ----
// Kirim satu perintah + baca satu baris balasan (dipakai UTANG_ADD / UTANG_LOGIN).
static bool net_utang_cmd(const std::string& cmd, std::string& reply) {
    SOCKET s = net_connect_timeout(g_serverHost.c_str(), g_serverPort, 3000);
    if (s == INVALID_SOCKET) return false;
    bool ok = false;
    do {
        LineReader rd; rd.s = s;
        if (!net_send_line(s, "HELLO")) break;
        std::string line;
        if (!rd.getline(line, 3000)) break;
        if (line.rfind("HELLO GameMenuServer", 0) != 0) break;
        apply_hello_tokens(line);
        if (!net_send_line(s, cmd)) break;
        if (!rd.getline(reply, 5000)) break;
        ok = true;
    } while (false);
    closesocket(s);
    return ok;
}
// ---- v33.47: antrean utang offline (client) ----
// Kalau server mati pas user nulis utang, entrinya disimpan di
// Data\utang_antre.txt (nama, barang, harga, jumlah, jam asli) dan dikirim
// otomatis begitu server nyala lagi. Antrean tidak punya batas waktu — isinya
// nempel sampai terkirim — TAPI hilang kalau PC client di-restart sebelum
// server nyala (client diskless, Data\ ke-reset tiap reboot).
static std::string utang_outbox_path() { return data_path_write("utang_antre.txt"); }
static std::string utang_now_jam() {
    SYSTEMTIME st; GetLocalTime(&st);
    char jam[16]; snprintf(jam, sizeof(jam), "%02d/%02d %02d:%02d", st.wDay, st.wMonth, st.wHour, st.wMinute);
    return jam;
}
static bool utang_outbox_add(const std::string& nama, const std::string& barang, int harga, int jumlah) {
    std::string nm = proto_sanitize(nama), br = proto_sanitize(barang);
    trim_str(nm); trim_str(br);
    if (nm.empty() || br.empty()) return false;
    FILE* f = fopen(utang_outbox_path().c_str(), "a");
    if (!f) return false;
    fprintf(f, "%s\t%s\t%d\t%d\t%s\n", nm.c_str(), br.c_str(), harga, jumlah, utang_now_jam().c_str());
    fclose(f);
    return true;
}
static bool utang_outbox_empty() {
    FILE* f = fopen(data_path_read("utang_antre.txt").c_str(), "r");
    if (!f) return true;
    char line[512];
    bool any = false;
    while (fgets(line, sizeof(line), f)) {
        std::string s = line;
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
        if (!s.empty()) { any = true; break; }
    }
    fclose(f);
    return !any;
}
// Kirim antrean ke server, satu-satu; yang sudah OK dihapus dari antrean.
// Berhenti di entri pertama yang gagal (server mati lagi) — sisanya dicoba
// di kesempatan berikutnya. Maks 20 entri per panggilan (biar tidak menahan
// UI lama). Return jumlah yang berhasil terkirim.
static int utang_outbox_flush() {
    FILE* f = fopen(data_path_read("utang_antre.txt").c_str(), "r");
    if (!f) return 0;
    std::vector<std::string> lines;
    char buf[512];
    while (fgets(buf, sizeof(buf), f)) {
        std::string s = buf;
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
        if (!s.empty()) lines.push_back(s);
    }
    fclose(f);
    int sent = 0;
    size_t idx = 0;
    for (; idx < lines.size() && sent < 20; idx++) {
        std::vector<std::string> fld;
        size_t start = 0;
        while (true) {
            size_t tab = lines[idx].find('\t', start);
            if (tab == std::string::npos) { fld.push_back(lines[idx].substr(start)); break; }
            fld.push_back(lines[idx].substr(start, tab - start));
            start = tab + 1;
        }
        if (fld.size() != 5) continue; // baris rusak — lewati (ikut terbuang)
        std::string cmd = "UTANG_ADD " + fld[0] + "\t" + fld[1] + "\t" + fld[2] + "\t" + fld[3] + "\t" + fld[4];
        std::string reply;
        if (!net_utang_cmd(cmd, reply) || reply != "OK") break;
        sent++;
    }
    // Tulis ulang antrean dengan sisa yang belum terkirim.
    std::vector<std::string> rest_lines;
    for (size_t k = idx; k < lines.size(); k++) rest_lines.push_back(lines[k]);
    if (rest_lines.empty()) {
        remove(utang_outbox_path().c_str());
    } else {
        FILE* w = fopen(utang_outbox_path().c_str(), "w");
        if (w) { for (auto& s : rest_lines) fprintf(w, "%s\n", s.c_str()); fclose(w); }
    }
    return sent;
}
// ---- v33.47: cache login utang offline (client) ----
// Sesudah login online sukses, client menyimpan (nama, hash FNV-1a password)
// di Data\utang_login_cache.txt — hash yang SAMA dengan yang server simpan di
// akun.txt, jadi tidak ada rahasia baru. Kalau server mati, dialog login
// mencocokkan password yang diketik dengan hash cache ini (per nama).
// Cache cuma dipakai saat server tidak terjangkau; login online berikutnya
// memperbaruinya. File ini ikut ke-reset tiap reboot (Data\ client diskless).
static std::string utang_logincache_path() { return data_path_write("utang_login_cache.txt"); }
static bool utang_logincache_check(const std::string& nama, const std::string& pw) {
    FILE* f = fopen(data_path_read("utang_login_cache.txt").c_str(), "r");
    if (!f) return false;
    char hex[32]; snprintf(hex, sizeof(hex), "%016llx", pw_hash(pw.c_str()));
    bool ok = false;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        std::string s = line;
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
        size_t tab = s.find('\t');
        if (tab == std::string::npos) continue;
        if (s.substr(0, tab) == nama && s.substr(tab + 1) == hex) { ok = true; break; }
    }
    fclose(f);
    return ok;
}
static void utang_logincache_save(const std::string& nama, const std::string& pw) {
    std::vector<std::string> lines;
    FILE* f = fopen(data_path_read("utang_login_cache.txt").c_str(), "r");
    if (f) {
        char line[256];
        while (fgets(line, sizeof(line), f)) {
            std::string s = line;
            while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
            if (s.empty()) continue;
            size_t tab = s.find('\t');
            if (tab != std::string::npos && s.substr(0, tab) == nama) continue; // ganti baris lama
            lines.push_back(s);
        }
        fclose(f);
    }
    char hex[32]; snprintf(hex, sizeof(hex), "%016llx", pw_hash(pw.c_str()));
    lines.push_back(nama + "\t" + hex);
    if (lines.size() > 20) lines.erase(lines.begin(), lines.begin() + (lines.size() - 20));
    FILE* w = fopen(utang_logincache_path().c_str(), "w");
    if (!w) return;
    for (auto& s : lines) fprintf(w, "%s\n", s.c_str());
    fclose(w);
}
// v33.22: verifikasi password Pengaturan ke server (PW_CHECK <password>).
// Return 1 = benar (OK), 0 = salah (ERR), -1 = server tidak terjangkau.
// Password TIDAK disimpan/log di client.
static int net_pw_check(const char* pw) {
    std::string cmd = std::string("PW_CHECK ") + (pw ? pw : "");
    std::string reply;
    if (!net_utang_cmd(cmd, reply)) return -1;
    return (reply == "OK") ? 1 : 0;
}
// Ambil daftar barang dari server (BARANG_LIST -> BITEM ... + END).
static bool net_barang_list(std::vector<std::string>& out) {
    out.clear();
    // v35 timeout jelas + pendek (LAN): dulu connect 3 dtk +
    // HELLO 3 dtk + baris 5 dtk di UI thread = Muat Ulang delay.
    SOCKET s = net_connect_timeout(g_serverHost.c_str(), g_serverPort, 1200);
    if (s == INVALID_SOCKET) return false;
    bool ok = false;
    do {
        LineReader rd; rd.s = s;
        if (!net_send_line(s, "HELLO")) break;
        std::string line;
        if (!rd.getline(line, 1200)) break;
        if (line.rfind("HELLO GameMenuServer", 0) != 0) break;
        apply_hello_tokens(line);
        if (!net_send_line(s, "BARANG_LIST")) break;
        while (rd.getline(line, 2000)) {
            if (line == "END") { ok = true; break; }
            if (line.rfind("BITEM ", 0) == 0) out.push_back(line.substr(6));
        }
    } while (false);
    closesocket(s);
    return ok;
}
// v33 (Plus): isi ulang dropdown Barang client dari server
// (BARANG_LIST segar), pilihan sekarang dipertahankan kalau masih
// ada. Dipakai pas dialog dibuka, tombol Muat Ulang, dan tiap
// dropdown dibuka (CBN_DROPDOWN) — barang baru dari daftar
// lambang server (mis. Kopi) muncul tanpa tutup dialog/restart.
static bool client_barang_refresh(HWND hBarang) {
    if (!hBarang) return false;
    char cur[64] = "";
    int sel = (int)SendMessageA(hBarang, CB_GETCURSEL, 0, 0);
    if (sel >= 0) SendMessageA(hBarang, CB_GETLBTEXT, sel, (LPARAM)cur);
    std::vector<std::string> barang;
    if (!net_barang_list(barang)) return false;
#if GM_IS_CLIENT
    // v35: cache lokal client dibersihkan. Daftar barang client
    // HANYA dari server; barang.txt lokal client (sisa lama)
    // tidak boleh menghidupkan lagi barang yang dihapus server.
    remove(data_path_write("barang.txt").c_str());
    remove((std::string(g_exeDir) + "\\barang.txt").c_str());
#endif
    SendMessageA(hBarang, CB_RESETCONTENT, 0, 0);
    SendMessageA(hBarang, CB_ADDSTRING, 0, (LPARAM)"Billing");
    int nBarang = 0;
    for (auto& b : barang) if (b != "Billing") { SendMessageA(hBarang, CB_ADDSTRING, 0, (LPARAM)b.c_str()); nBarang++; }
    int idx = cur[0] ? (int)SendMessageA(hBarang, CB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)cur) : CB_ERR;
    SendMessageA(hBarang, CB_SETCURSEL, idx != CB_ERR ? idx : (nBarang > 0 ? 1 : 0), 0);
    return true;
}
// v33.18: terapkan daftar pengecualian 1-game dari server (ganti daftar lokal
// + simpan ke server-cache.txt biar tetap berlaku saat server mati).
static void except1_apply_from_server(const std::vector<std::string>& list) {
    { Except1Lock _lock; g_except1 = list; g_except1Loaded = true; }
    client_save_server_cache();
}
// v33.57: terapkan daftar proses game dari server (ganti daftar lokal
// + simpan ke server-cache.txt biar tetap berlaku saat server mati).
static void gameexe_apply_from_server(const std::vector<std::string>& list) {
    { GameexeLock _lock; g_gameexe = list; g_gameexeLoaded = true; }
    client_save_server_cache();
}
// Ambil utang satu nama dari server (UTANG_LIST <nama> -> UENTRY ... + END).
static bool net_utang_list(const std::string& nama, std::vector<UtangEntry>& out) {
    out.clear();
    SOCKET s = net_connect_timeout(g_serverHost.c_str(), g_serverPort, 3000);
    if (s == INVALID_SOCKET) return false;
    bool ok = false;
    do {
        LineReader rd; rd.s = s;
        if (!net_send_line(s, "HELLO")) break;
        std::string line;
        if (!rd.getline(line, 3000)) break;
        if (line.rfind("HELLO GameMenuServer", 0) != 0) break;
        apply_hello_tokens(line);
        if (!net_send_line(s, "UTANG_LIST " + nama)) break;
        while (rd.getline(line, 5000)) {
            if (line == "END") { ok = true; break; }
            if (line.rfind("UENTRY ", 0) != 0) continue;
            std::string rest = line.substr(7);
            std::vector<std::string> fld;
            size_t start = 0;
            while (true) {
                size_t tab = rest.find('\t', start);
                if (tab == std::string::npos) { fld.push_back(rest.substr(start)); break; }
                fld.push_back(rest.substr(start, tab - start));
                start = tab + 1;
            }
            if (fld.size() != 8) continue;
            UtangEntry e;
            e.nama = fld[0]; e.barang = fld[1];
            e.harga = atoi(fld[2].c_str()); e.jumlah = atoi(fld[3].c_str());
            e.billing = atoi(fld[4].c_str());
            e.pc = fld[5]; e.jam = fld[6]; e.status = fld[7];
            out.push_back(e);
        }
    } while (false);
    closesocket(s);
    return ok;
}
#endif
#if GM_IS_CLIENT
// ---- dialog login utang (client) ----
// return: 1 = login sukses (g_utangLogin terisi), 0 = batal.
// v33.17: login WAJIB — tidak ada lagi "lanjut tanpa login".
struct UtangLoginDlg {
    bool done = false; int result = 0;
    HWND hwnd = nullptr, hName = nullptr, hPw = nullptr;
};
static UtangLoginDlg* g_utlogin = nullptr;
static int utang_register_dialog(HWND parent); // v33.30: dialog Daftar Akun (client)
static LRESULT CALLBACK UtangLoginDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    UtangLoginDlg* d = g_utlogin;
    switch (msg) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (!d) break;
        if (id == UT_LOGIN_OK) {
            char nama[64] = "", pw[64] = "";
            GetWindowTextA(d->hName, nama, sizeof(nama));
            GetWindowTextA(d->hPw, pw, sizeof(pw));
            std::string nm = nama; trim_str(nm);
            nm = utang_upper(nm); // v33.48: nama akun selalu huruf besar (login + cache offline + g_utangLogin)
            if (nm.empty() || !pw[0]) {
                MessageBoxA(hwnd, "Isi nama + password akun kamu.", "Tagihan", MB_OK | MB_ICONWARNING);
                break;
            }
            std::string reply;
            if (!net_utang_cmd("UTANG_LOGIN " + nm + "\t" + pw, reply)) {
                // v33.47: server mati — coba login offline dari cache (nama +
                // hash password dari login online terakhir di PC ini).
                if (utang_logincache_check(nm, pw)) {
                    g_utangLogin = nm;
                    d->result = 1; d->done = true;
                    MessageBoxA(hwnd, "Server mati — login offline. Utang yang ditulis masuk antrean dan terkirim otomatis begitu server nyala.", "Tagihan", MB_OK | MB_ICONINFORMATION);
                } else {
                    MessageBoxA(hwnd, "Server tidak terjangkau, dan akun ini belum pernah login di PC ini saat server nyala.", "Tagihan", MB_OK | MB_ICONWARNING);
                }
                break;
            }
            if (reply == "OK") {
                utang_logincache_save(nm, pw); // v33.47: simpan hash buat login offline nanti
                g_utangLogin = nm;
                d->result = 1; d->done = true;
            } else if (reply == "PENDING") {
                // v33.30: akun sudah didaftarkan tapi belum disetujui operator.
                MessageBoxA(hwnd, "Akun kamu masih menunggu persetujuan operator.", "Tagihan", MB_OK | MB_ICONWARNING);
            } else {
                MessageBoxA(hwnd, "Nama / password salah, atau akun tidak aktif.", "Tagihan", MB_OK | MB_ICONWARNING);
            }
        } else if (id == UT_LOGIN_REG) {
            // v33.30: buka dialog Daftar Akun (modal di atas dialog login).
            utang_register_dialog(hwnd);
        } else if (id == UT_LOGIN_CANCEL) {
            d->result = 0; d->done = true;
        }
        break;
    }
    case WM_CLOSE:
        if (d) { d->result = 0; d->done = true; }
        return 0;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}
// Dialog login kecil (320x230). v33.17: login WAJIB — tidak ada lagi pilihan
// "Lanjut tanpa login" di pemanggil; di sini cuma Login / Batal.
static int utang_login_dialog(HWND parent) {
    static bool registered = false;
    if (!registered) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = UtangLoginDlgProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = "GameMenuUtangLoginDlg";
        RegisterClassA(&wc);
        registered = true;
    }
    RECT pr; GetWindowRect(parent, &pr);
    int w, h; dlg_rect(320, 230, &w, &h);
    int x = pr.left + ((pr.right - pr.left) - w) / 2;
    int y = pr.top + ((pr.bottom - pr.top) - h) / 2;
    UtangLoginDlg dlg;
    g_utlogin = &dlg;
    HWND hwnd = CreateWindowA("GameMenuUtangLoginDlg", "Login Buku Utang",
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        x, y, w, h, parent, NULL, GetModuleHandleA(NULL), NULL);
    if (!hwnd) { g_utlogin = nullptr; return 0; }
    dlg.hwnd = hwnd;
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HWND hT = CreateWindowA("STATIC", "Login dulu sebelum tulis utang.\n(Belum punya akun? Klik Daftar, tunggu operator menyetujui.)",
        WS_VISIBLE | WS_CHILD, 12, 12, 296, 36, hwnd, NULL, NULL, NULL);
    SendMessageA(hT, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLn = CreateWindowA("STATIC", "Nama:",
        WS_VISIBLE | WS_CHILD, 12, 56, 60, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLn, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hName = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        80, 52, 220, 24, hwnd, (HMENU)UT_LOGIN_NAME, NULL, NULL);
    SendMessageA(dlg.hName, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLp = CreateWindowA("STATIC", "Password:",
        WS_VISIBLE | WS_CHILD, 12, 88, 60, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLp, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hPw = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | ES_PASSWORD,
        80, 84, 220, 24, hwnd, (HMENU)UT_LOGIN_PW, NULL, NULL);
    SendMessageA(dlg.hPw, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hOk = CreateWindowA("BUTTON", "Login",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 80, 124, 100, 26, hwnd, (HMENU)UT_LOGIN_OK, NULL, NULL);
    SendMessageA(hOk, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hCancel = CreateWindowA("BUTTON", "Batal",
        WS_VISIBLE | WS_CHILD, 200, 124, 100, 26, hwnd, (HMENU)UT_LOGIN_CANCEL, NULL, NULL);
    SendMessageA(hCancel, WM_SETFONT, (WPARAM)f, TRUE);
    // v33.30: daftar akun baru dari client (harus disetujui operator dulu).
    HWND hReg = CreateWindowA("BUTTON", "Daftar Akun Baru",
        WS_VISIBLE | WS_CHILD, 80, 160, 220, 26, hwnd, (HMENU)UT_LOGIN_REG, NULL, NULL);
    SendMessageA(hReg, WM_SETFONT, (WPARAM)f, TRUE);
    EnableWindow(parent, FALSE);
    ShowWindow(hwnd, SW_SHOW);
    SetFocus(dlg.hName);
    MSG m;
    while (!dlg.done && GetMessageA(&m, NULL, 0, 0)) {
        if (m.message == WM_KEYDOWN && m.wParam == VK_ESCAPE) { dlg.result = 0; dlg.done = true; continue; }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    DestroyWindow(hwnd);
    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    g_utlogin = nullptr;
    return dlg.result;
}
// ---- v33.30: dialog Daftar Akun (client) ----
// return: 1 = permintaan pendaftaran terkirim (menunggu persetujuan
// operator), 0 = batal / gagal. Password TIDAK disimpan/log di client.
struct UtangRegDlg {
    bool done = false; int result = 0;
    HWND hwnd = nullptr, hName = nullptr, hPw = nullptr, hPw2 = nullptr;
};
static UtangRegDlg* g_utreg = nullptr;
static LRESULT CALLBACK UtangRegDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    UtangRegDlg* d = g_utreg;
    switch (msg) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (!d) break;
        if (id == RG_OK) {
            char nama[64] = "", pw[64] = "", pw2[64] = "";
            GetWindowTextA(d->hName, nama, sizeof(nama));
            GetWindowTextA(d->hPw, pw, sizeof(pw));
            GetWindowTextA(d->hPw2, pw2, sizeof(pw2));
            std::string nm = nama; trim_str(nm);
            nm = utang_upper(nm); // v33.48: nama akun selalu huruf besar
            if (nm.empty() || !pw[0]) {
                MessageBoxA(hwnd, "Isi nama + password.", "Daftar Akun", MB_OK | MB_ICONWARNING);
                break;
            }
            if (strcmp(pw, pw2) != 0) {
                MessageBoxA(hwnd, "Password dan ulangannya tidak sama.", "Daftar Akun", MB_OK | MB_ICONWARNING);
                break;
            }
            std::string reply;
            if (!net_utang_cmd("UTANG_REGISTER " + nm + "\t" + pw, reply)) {
                MessageBoxA(hwnd, "Server tidak terjangkau.", "Daftar Akun", MB_OK | MB_ICONWARNING);
                break;
            }
            if (reply == "OK") {
                MessageBoxA(hwnd, "Permintaan pendaftaran terkirim.\nTunggu operator menyetujui akun kamu.", "Daftar Akun", MB_OK | MB_ICONINFORMATION);
                d->result = 1; d->done = true;
            } else if (reply == "ERR_DUP") {
                MessageBoxA(hwnd, "Nama sudah dipakai (akun aktif / sudah menunggu).\nPilih nama lain.", "Daftar Akun", MB_OK | MB_ICONWARNING);
            } else {
                MessageBoxA(hwnd, "Gagal daftar, coba lagi.", "Daftar Akun", MB_OK | MB_ICONWARNING);
            }
        } else if (id == RG_CANCEL) {
            d->result = 0; d->done = true;
        }
        break;
    }
    case WM_CLOSE:
        if (d) { d->result = 0; d->done = true; }
        return 0;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}
// Dialog daftar kecil (320x270): Username, Password, Ulangi Password.
static int utang_register_dialog(HWND parent) {
    static bool registered = false;
    if (!registered) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = UtangRegDlgProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = "GameMenuUtangDaftarDlg";
        RegisterClassA(&wc);
        registered = true;
    }
    RECT pr; GetWindowRect(parent, &pr);
    int w, h; dlg_rect(320, 270, &w, &h);
    int x = pr.left + ((pr.right - pr.left) - w) / 2;
    int y = pr.top + ((pr.bottom - pr.top) - h) / 2;
    UtangRegDlg dlg;
    g_utreg = &dlg;
    HWND hwnd = CreateWindowA("GameMenuUtangDaftarDlg", "Daftar Akun",
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        x, y, w, h, parent, NULL, GetModuleHandleA(NULL), NULL);
    if (!hwnd) { g_utreg = nullptr; return 0; }
    dlg.hwnd = hwnd;
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HWND hT = CreateWindowA("STATIC", "Daftar akun baru.\n(Akun baru harus disetujui operator dulu sebelum bisa login.)",
        WS_VISIBLE | WS_CHILD, 12, 12, 296, 36, hwnd, NULL, NULL, NULL);
    SendMessageA(hT, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLn = CreateWindowA("STATIC", "Nama:",
        WS_VISIBLE | WS_CHILD, 12, 56, 60, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLn, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hName = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        80, 52, 220, 24, hwnd, (HMENU)RG_NAME, NULL, NULL);
    SendMessageA(dlg.hName, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLp = CreateWindowA("STATIC", "Password:",
        WS_VISIBLE | WS_CHILD, 12, 88, 60, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLp, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hPw = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | ES_PASSWORD,
        80, 84, 220, 24, hwnd, (HMENU)RG_PW, NULL, NULL);
    SendMessageA(dlg.hPw, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLp2 = CreateWindowA("STATIC", "Ulangi:",
        WS_VISIBLE | WS_CHILD, 12, 120, 60, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLp2, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hPw2 = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | ES_PASSWORD,
        80, 116, 220, 24, hwnd, (HMENU)RG_PW2, NULL, NULL);
    SendMessageA(dlg.hPw2, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hOk = CreateWindowA("BUTTON", "Daftar",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 80, 156, 100, 26, hwnd, (HMENU)RG_OK, NULL, NULL);
    SendMessageA(hOk, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hCancel = CreateWindowA("BUTTON", "Batal",
        WS_VISIBLE | WS_CHILD, 200, 156, 100, 26, hwnd, (HMENU)RG_CANCEL, NULL, NULL);
    SendMessageA(hCancel, WM_SETFONT, (WPARAM)f, TRUE);
    EnableWindow(parent, FALSE);
    ShowWindow(hwnd, SW_SHOW);
    SetFocus(dlg.hName);
    MSG m;
    while (!dlg.done && GetMessageA(&m, NULL, 0, 0)) {
        if (m.message == WM_KEYDOWN && m.wParam == VK_ESCAPE) { dlg.result = 0; dlg.done = true; continue; }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    DestroyWindow(hwnd);
    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    g_utreg = nullptr;
    return dlg.result;
}
#endif // GM_IS_CLIENT (dialog login utang)
// ---- dialog Buku Utang ----
// v33.23: pengelompokan tabel Buku Utang server per NAMA (satu baris per orang).
// Kunci kelompok = NAMA saja (trim + huruf kecil); kapan nulisnya / PC mana /
// IP mana TIDAK memengaruhi pengelompokan (perintah Ade 26 Nov 16:11 WIB:
// "nulis kpn aja di pc mana aja di ip mana aja tetap 1 kelompok").
struct UtangGroup {
    std::string key;         // kunci normalisasi (nama saja)
    std::string displayNama; // nama dari entri pertama kelompok (casing asli)
    std::vector<int> idx;    // indeks ke d->rows
};
static std::string utang_nama_key(const std::string& nama) {
    std::string k = nama;
    trim_str(k);
    for (char& c : k) c = (char)tolower((unsigned char)c);
    return k;
}
#if GM_IS_SERVER
// Kelompokkan baris utang per nama, urutan = kemunculan pertama nama itu.
static std::vector<UtangGroup> utang_group_rows(const std::vector<UtangEntry>& rows) {
    std::vector<UtangGroup> groups;
    for (int i = 0; i < (int)rows.size(); i++) {
        std::string k = utang_nama_key(rows[i].nama);
        int gi = -1;
        for (int j = 0; j < (int)groups.size(); j++) if (groups[j].key == k) { gi = j; break; }
        if (gi < 0) {
            UtangGroup g;
            g.key = k;
            g.displayNama = rows[i].nama;
            g.idx.push_back(i);
            groups.push_back(g);
        } else {
            groups[gi].idx.push_back(i);
        }
    }
    return groups;
}
// Tandai LUNAS semua entri g_utang milik satu kelompok (kunci nama saja).
static bool utang_set_status_nama(const std::string& key, const char* status) {
    UtangLock _lock;
    bool any = false;
    for (auto& e : g_utang) {
        if (utang_nama_key(e.nama) == key) { e.status = status; any = true; }
    }
    if (any) utang_save_locked();
    return any;
}
// Hapus semua entri g_utang milik satu kelompok (kunci nama saja).
static bool utang_del_nama(const std::string& key) {
    UtangLock _lock;
    size_t before = g_utang.size();
    g_utang.erase(std::remove_if(g_utang.begin(), g_utang.end(),
        [&](const UtangEntry& e) { return utang_nama_key(e.nama) == key; }),
        g_utang.end());
    bool any = g_utang.size() < before;
    if (any) utang_save_locked();
    return any;
}
// v33.24: bayar sebagian utang satu kelompok (kunci nama saja), entri
// TERLAMA dulu (FIFO — urutan g_utang = urutan tulis di file). Entri
// yang lunas penuh jadi LUNAS; entri yang baru terbayar sebagian
// dibayar-nya bertambah. bayar >= total sisa kelompok = semua entri
// BELUM jadi LUNAS (kelebihan diabaikan, tidak ada kembalian/negatif).
// Simpan sekali kalau ada yang berubah.
static bool utang_bayar_nama(const std::string& key, int bayar) {
    UtangLock _lock;
    if (bayar <= 0) return false;
    bool any = false;
    for (auto& e : g_utang) {
        if (bayar <= 0) break;
        if (utang_nama_key(e.nama) != key) continue;
        if (e.status != "BELUM") continue;
        int sisa = utang_sisa(e);
        if (sisa <= 0) { e.status = "LUNAS"; any = true; continue; }
        if (bayar >= sisa) {
            e.dibayar = e.harga * e.jumlah;
            e.status = "LUNAS";
            bayar -= sisa;
        } else {
            e.dibayar += bayar;
            bayar = 0;
        }
        any = true;
    }
    if (any) utang_save_locked();
    return any;
}
// v33.28: bayar sebagian SATU entri (per-item). bayar >= sisa -> lunas
// penuh; bayar < sisa -> dibayar bertambah (sisa berkurang, tetap BELUM).
// Kelebihan diabaikan, tidak diteruskan ke item lain.
static bool utang_bayar_item(int idx, int bayar) {
    UtangLock _lock;
    if (idx < 0 || idx >= (int)g_utang.size()) return false;
    if (bayar <= 0) return false;
    UtangEntry& e = g_utang[idx];
    if (e.status != "BELUM") return false;
    int sisa = utang_sisa(e);
    if (sisa <= 0) { e.status = "LUNAS"; utang_save_locked(); return true; }
    if (bayar >= sisa) {
        e.dibayar = e.harga * e.jumlah;
        e.status = "LUNAS";
    } else {
        e.dibayar += bayar;
    }
    utang_save_locked();
    return true;
}
#endif
struct UtangDlg {
    bool done = false;
    HWND hwnd = nullptr;
    HWND hName = nullptr, hBarang = nullptr, hHarga = nullptr, hJumlah = nullptr, hTotal = nullptr;
    HWND hList = nullptr, hSummary = nullptr;
    std::vector<UtangEntry> rows; // utang saya (client) / semua (server)
    std::vector<UtangGroup> groups; // v33.23: kelompok per nama (server saja; client kosong)
    // v33.28 (server saja): filter User + pemetaan baris tampil -> indeks rows.
    HWND hFilter = nullptr;
    std::string filterKey; // "" = Semua User; kalau tidak, kunci nama (huruf kecil)
    std::vector<int> dispIdx; // baris tampil -> indeks d->rows
};
static UtangDlg* g_utdlg = nullptr;
#if GM_IS_SERVER
static HFONT g_utangBoldFont = nullptr; // v33.48: font tebal baris subtotal (dibuat sekali di utang_dialog)
#endif
// Isi ListView utang dari d->rows (client: kolom Barang..Status; server: Nama..Status).
static void utang_fill_list(UtangDlg* d) {
    ListView_DeleteAllItems(d->hList);
#if GM_IS_CLIENT
    for (int i = 0; i < (int)d->rows.size(); i++) {
        UtangEntry& e = d->rows[i];
        LVITEMA it = {0};
        it.mask = LVIF_TEXT; it.iItem = i;
        it.pszText = (LPSTR)e.barang.c_str();
        ListView_InsertItem(d->hList, &it);
        char hb[32], jb[16], tb[32];
        snprintf(hb, sizeof(hb), "%d", e.harga);
        snprintf(jb, sizeof(jb), "%d", e.jumlah);
        snprintf(tb, sizeof(tb), "%d", e.harga * e.jumlah);
        ListView_SetItemText(d->hList, i, 1, hb);
        ListView_SetItemText(d->hList, i, 2, jb);
        ListView_SetItemText(d->hList, i, 3, tb);
        ListView_SetItemText(d->hList, i, 4, (LPSTR)e.pc.c_str());
        ListView_SetItemText(d->hList, i, 5, (LPSTR)e.jam.c_str());
        ListView_SetItemText(d->hList, i, 6, (LPSTR)e.status.c_str());
    }
#else
    // v33.48: KELOMPOK per nama (urutan kemunculan pertama). Tiap kelompok
    // diawali BARIS SUBTOTAL (dispIdx = -1): kolom Nama = nama kelompok,
    // kolom Jumlah = jumlah tagihan BELUM kelompok itu, kolom Total = total
    // BELUM kelompok itu; sel lain kosong. Baris item di bawahnya: kolom
    // Nama = nomor urut dalam kelompok. Baris subtotal ditebalkan + pita
    // biru lewat NM_CUSTOMDRAW minimal di UtangDlgProc (cek dispIdx < 0).
    // PC tampil sebagai nama PC (pc_nama) kalau terpetakan di pc-nama.txt.
    d->dispIdx.clear();
    std::vector<UtangGroup> groups = utang_group_rows(d->rows);
    for (auto& g : groups) {
        if (!d->filterKey.empty() && g.key != d->filterKey) continue;
        int totBelum = 0, cntBelum = 0;
        for (int idx : g.idx) {
            const UtangEntry& e = d->rows[idx];
            if (e.status != "BELUM") continue;
            int sisa = utang_sisa(e);
            if (sisa <= 0) continue;
            totBelum += sisa; cntBelum++;
        }
        int r = (int)d->dispIdx.size();
        d->dispIdx.push_back(-1); // baris subtotal
        LVITEMA it = {0};
        it.mask = LVIF_TEXT; it.iItem = r;
        it.pszText = (LPSTR)g.displayNama.c_str();
        ListView_InsertItem(d->hList, &it);
        char cb[16];
        snprintf(cb, sizeof(cb), "%d", cntBelum);
        std::string tb = format_rp(totBelum);
        ListView_SetItemText(d->hList, r, 3, cb);
        ListView_SetItemText(d->hList, r, 4, (LPSTR)tb.c_str());
        int n = 0;
        for (int idx : g.idx) {
            UtangEntry& e = d->rows[idx];
            n++;
            int ri = (int)d->dispIdx.size();
            d->dispIdx.push_back(idx);
            LVITEMA it2 = {0};
            it2.mask = LVIF_TEXT; it2.iItem = ri;
            char nb[16];
            snprintf(nb, sizeof(nb), "%d", n);
            it2.pszText = nb;
            ListView_InsertItem(d->hList, &it2);
            char jb[16];
            snprintf(jb, sizeof(jb), "%d", e.jumlah);
            // v33.33: Harga + Total tampil "Rp X.XXX" (format_rp); data di
            // g_utang tetap int, tidak ada kode yang membaca-balik string sel ini
            // (GetItemText hanya dipakai kolom 0 Nama + 1 Barang).
            std::string hb = format_rp(e.harga);
            std::string t2 = format_rp(utang_sisa(e));
            std::string pc = pc_nama(e.pc);
            ListView_SetItemText(d->hList, ri, 1, (LPSTR)e.barang.c_str());
            ListView_SetItemText(d->hList, ri, 2, (LPSTR)hb.c_str());
            ListView_SetItemText(d->hList, ri, 3, jb);
            ListView_SetItemText(d->hList, ri, 4, (LPSTR)t2.c_str());
            ListView_SetItemText(d->hList, ri, 5, (LPSTR)pc.c_str());
            ListView_SetItemText(d->hList, ri, 6, (LPSTR)e.jam.c_str());
            ListView_SetItemText(d->hList, ri, 7, (LPSTR)e.status.c_str());
        }
    }
#endif
}
#if GM_IS_SERVER
// Ringkasan server: total utang BELUM + jumlah orang (v33.28: "Total billing"
// DIHAPUS; kalau filterKey diisi, hanya entri orang itu yang dihitung).
static std::string utang_summary_text(const std::string& filterKey = "") {
    UtangLock _lock;
    int totBelum = 0;
    std::map<std::string,int> perOrang;
    for (auto& e : g_utang) {
        if (!filterKey.empty() && utang_nama_key(e.nama) != filterKey) continue;
        if (e.status == "BELUM") {
            totBelum += utang_sisa(e); // v33.24: ringkasan memakai sisa (total - dibayar)
            perOrang[e.nama] += utang_sisa(e);
        }
    }
    char buf[256];
    snprintf(buf, sizeof(buf), "Total utang BELUM: %s (%d orang)",
             format_rp(totBelum).c_str(), (int)perOrang.size());
    return buf;
}
#endif
#if GM_IS_SERVER
// ---- v33.24: dialog kecil "Bayar Sebagian" (server saja) ----
// Tampilkan nama + sisa utang BELUM, minta jumlah bayar. Return jumlah
// bayar (> 0) atau 0 kalau batal / tidak valid. Input dibersihkan dari
// karakter non-digit dulu (jadi "2.000" / "Rp 2.000" terbaca 2000, bukan 2).
struct BayarDlg {
    bool done = false; bool ok = false; int bayar = 0;
    HWND hwnd = nullptr, hEdit = nullptr;
};
static BayarDlg* g_bayardlg = nullptr;
static LRESULT CALLBACK BayarDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    BayarDlg* d = g_bayardlg;
    switch (msg) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (!d) break;
        if (id == IDOK) {
            char buf[64];
            GetWindowTextA(d->hEdit, buf, sizeof(buf));
            std::string dig;
            for (char* p = buf; *p; p++) if (*p >= '0' && *p <= '9') dig += *p;
            if (dig.size() > 9) dig = dig.substr(0, 9); // cegah overflow int
            long v = dig.empty() ? 0 : strtol(dig.c_str(), nullptr, 10);
            if (v <= 0) {
                MessageBoxA(hwnd, "Masukkan jumlah bayar (lebih dari 0).", "Tagihan", MB_OK | MB_ICONWARNING);
                SetWindowTextA(d->hEdit, "");
                SetFocus(d->hEdit);
                break;
            }
            d->bayar = (int)v;
            d->ok = true; d->done = true;
        } else if (id == IDCANCEL) {
            d->done = true;
        }
        break;
    }
    case WM_CLOSE:
        if (d) d->done = true;
        return 0;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}
static int bayar_prompt(HWND parent, const std::string& nama, int sisa) {
    static bool registered = false;
    if (!registered) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = BayarDlgProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = "GameMenuBayarDlg";
        RegisterClassA(&wc);
        registered = true;
    }
    RECT pr; GetWindowRect(parent, &pr);
    int w, h;
    dlg_rect(360, 168, &w, &h);
    int x = pr.left + ((pr.right - pr.left) - w) / 2;
    int y = pr.top + ((pr.bottom - pr.top) - h) / 2;
    BayarDlg dlg;
    g_bayardlg = &dlg;
    HWND hwnd = CreateWindowA("GameMenuBayarDlg", "Bayar Sebagian",
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        x, y, w, h, parent, NULL, GetModuleHandleA(NULL), NULL);
    if (!hwnd) { g_bayardlg = nullptr; return 0; }
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    char t1[128];
    snprintf(t1, sizeof(t1), "Bayar utang: %s", nama.c_str());
    HWND hL1 = CreateWindowA("STATIC", t1,
        WS_VISIBLE | WS_CHILD, 12, 12, 320, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL1, WM_SETFONT, (WPARAM)f, TRUE);
    char t2[128];
    snprintf(t2, sizeof(t2), "Sisa utang BELUM: %s", format_rp(sisa).c_str());
    HWND hL2 = CreateWindowA("STATIC", t2,
        WS_VISIBLE | WS_CHILD, 12, 34, 320, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL2, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hL3 = CreateWindowA("STATIC", "Bayar (Rp):",
        WS_VISIBLE | WS_CHILD, 12, 62, 90, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hL3, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hEdit = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        110, 58, 220, 24, hwnd, NULL, NULL, NULL);
    SendMessageA(dlg.hEdit, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hOk = CreateWindowA("BUTTON", "OK",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 132, 108, 90, 30, hwnd, (HMENU)IDOK, NULL, NULL);
    SendMessageA(hOk, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hCancel = CreateWindowA("BUTTON", "Batal",
        WS_VISIBLE | WS_CHILD, 232, 108, 90, 30, hwnd, (HMENU)IDCANCEL, NULL, NULL);
    SendMessageA(hCancel, WM_SETFONT, (WPARAM)f, TRUE);
    EnableWindow(parent, FALSE);
    ShowWindow(hwnd, SW_SHOW);
    SetFocus(dlg.hEdit);
    MSG m;
    while (!dlg.done && GetMessageA(&m, NULL, 0, 0)) {
        if (m.message == WM_KEYDOWN && m.wParam == VK_ESCAPE) { dlg.done = true; continue; }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    DestroyWindow(hwnd);
    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    g_bayardlg = nullptr;
    return dlg.ok ? dlg.bayar : 0;
}
#endif
#if GM_IS_SERVER
// v33.28: isi dropdown filter User ("Semua User" + nama unik urutan
// kemunculan pertama, via utang_group_rows). Pilihan yang sedang aktif
// dipertahankan kalau orangnya masih ada; kalau sudah tidak ada, kembali
// ke "Semua User".
static void utang_fill_filter(UtangDlg* d) {
    if (!d->hFilter) return;
    std::string keep = d->filterKey;
    SendMessageA(d->hFilter, CB_RESETCONTENT, 0, 0);
    SendMessageA(d->hFilter, CB_ADDSTRING, 0, (LPARAM)"Semua User");
    std::vector<UtangGroup> groups = utang_group_rows(d->rows);
    int sel = 0;
    for (int i = 0; i < (int)groups.size(); i++) {
        SendMessageA(d->hFilter, CB_ADDSTRING, 0, (LPARAM)groups[i].displayNama.c_str());
        if (!keep.empty() && groups[i].key == keep) sel = i + 1;
    }
    if (!keep.empty() && sel == 0) d->filterKey.clear();
    SendMessageA(d->hFilter, CB_SETCURSEL, sel, 0);
}
// ---- v33.28: dialog "Tambah Utang" (server saja) ----
// v33.29: parameter namaAwal ("" = kosong) diisi ke EDIT Nama saat dialog
// dibuka; nama tetap bisa diedit manual sesudahnya.
// Operator nambahin utang buat user mana aja: Nama bebas diisi, Barang
// dropdown ("Billing" + daftar barang server), Harga, Jumlah, Total
// otomatis. PC = "Operator" (tambah dari server; tambah dari client tetap
// nama PC / IP client), jam otomatis (tanggal+jam), status BELUM.
// Return true kalau ada entri yang ditambahkan.
struct TambahDlg {
    bool done = false; bool ok = false;
    HWND hwnd = nullptr;
    HWND hName = nullptr, hBarang = nullptr, hHarga = nullptr, hJumlah = nullptr, hTotal = nullptr;
};
static TambahDlg* g_tambahdlg = nullptr;
static LRESULT CALLBACK TambahDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    TambahDlg* d = g_tambahdlg;
    switch (msg) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        int code = HIWORD(wParam);
        if (!d) break;
        if (id == TU_BARANG && code == CBN_DROPDOWN) {
            // v33 (Plus): dropdown dibuka = baca ulang barang.txt +
            // daftar lambang tagihan.txt (barang_load gabungan),
            // barang baru (mis. Kopi) langsung tampil tanpa
            // tutup dialog/restart. Pilihan sekarang dipertahankan.
            char cur[64] = "";
            int csel = (int)SendMessageA(d->hBarang, CB_GETCURSEL, 0, 0);
            if (csel >= 0) SendMessageA(d->hBarang, CB_GETLBTEXT, csel, (LPARAM)cur);
            barang_load();
            SendMessageA(d->hBarang, CB_RESETCONTENT, 0, 0);
            SendMessageA(d->hBarang, CB_ADDSTRING, 0, (LPARAM)"Billing");
            {
                BarangLock _lock;
                for (auto& b : g_barang) if (b != "Billing") SendMessageA(d->hBarang, CB_ADDSTRING, 0, (LPARAM)b.c_str());
            }
            int idx = cur[0] ? (int)SendMessageA(d->hBarang, CB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)cur) : CB_ERR;
            SendMessageA(d->hBarang, CB_SETCURSEL, idx != CB_ERR ? idx : 0, 0);
        } else if ((id == TU_HARGA || id == TU_JUMLAH) && code == EN_CHANGE) {
            char hb[32] = "", jb[16] = "";
            GetWindowTextA(d->hHarga, hb, sizeof(hb));
            GetWindowTextA(d->hJumlah, jb, sizeof(jb));
            int h = atoi(hb), j = atoi(jb);
            if (j < 1) j = 1;
            if (d->hTotal) SetWindowTextA(d->hTotal, format_rp(h * j).c_str());
        } else if (id == IDOK) {
            char nama[64] = "", barang[64] = "", hb[32] = "", jb[16] = "";
            GetWindowTextA(d->hName, nama, sizeof(nama));
            int sel = (int)SendMessageA(d->hBarang, CB_GETCURSEL, 0, 0);
            if (sel >= 0) SendMessageA(d->hBarang, CB_GETLBTEXT, sel, (LPARAM)barang);
            else GetWindowTextA(d->hBarang, barang, sizeof(barang));
            GetWindowTextA(d->hHarga, hb, sizeof(hb));
            GetWindowTextA(d->hJumlah, jb, sizeof(jb));
            std::string nm = nama; trim_str(nm);
            nm = utang_upper(nm); // v33.48: nama utang selalu huruf besar
            std::string br = barang; trim_str(br);
            int h = atoi(hb), j = atoi(jb);
            if (nm.empty() || br.empty() || h <= 0) {
                MessageBoxA(hwnd, "Isi nama, barang, dan harga (lebih dari 0).", "Tagihan", MB_OK | MB_ICONWARNING);
                break;
            }
            if (j < 1) j = 1;
            // v33.29 (tambahan, perintah Ade 27 Nov ~13:56 WIB): utang yang
            // ditambah dari dialog server ini tercatat dengan PC "Operator",
            // bukan nama PC server. Jalur client (UTANG_ADD) TIDAK berubah.
            if (!utang_add(nm, br, h, j, "Operator")) {
                MessageBoxA(hwnd, "Gagal menambah utang.", "Tagihan", MB_OK | MB_ICONWARNING);
                break;
            }
            d->ok = true; d->done = true;
        } else if (id == IDCANCEL) {
            d->done = true;
        }
        break;
    }
    case WM_CLOSE:
        if (d) d->done = true;
        return 0;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}
static bool tambah_utang_dialog(HWND parent, const std::string& namaAwal = "") {
    static bool registered = false;
    if (!registered) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = TambahDlgProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = "GameMenuTambahDlg";
        RegisterClassA(&wc);
        registered = true;
    }
    RECT pr; GetWindowRect(parent, &pr);
    int w, h;
    dlg_rect(440, 240, &w, &h);
    int x = pr.left + ((pr.right - pr.left) - w) / 2;
    int y = pr.top + ((pr.bottom - pr.top) - h) / 2;
    TambahDlg dlg;
    g_tambahdlg = &dlg;
    HWND hwnd = CreateWindowA("GameMenuTambahDlg", "Tambah Utang",
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        x, y, w, h, parent, NULL, GetModuleHandleA(NULL), NULL);
    if (!hwnd) { g_tambahdlg = nullptr; return false; }
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HWND hLn = CreateWindowA("STATIC", "Nama:",
        WS_VISIBLE | WS_CHILD, 12, 12, 50, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLn, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hName = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        90, 8, 220, 24, hwnd, (HMENU)TU_NAME, NULL, NULL);
    SendMessageA(dlg.hName, WM_SETFONT, (WPARAM)f, TRUE);
    // v33.29: auto-fill Nama dari baris yang dipilih (nilai awal saja,
    // tetap EDIT bebas — bisa dihapus/diubah manual).
    if (!namaAwal.empty()) SetWindowTextA(dlg.hName, namaAwal.c_str());
    HWND hLb = CreateWindowA("STATIC", "Barang:",
        WS_VISIBLE | WS_CHILD, 12, 44, 50, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLb, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hBarang = CreateWindowA("COMBOBOX", "",
        WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
        90, 40, 220, 200, hwnd, (HMENU)TU_BARANG, NULL, NULL);
    SendMessageA(dlg.hBarang, WM_SETFONT, (WPARAM)f, TRUE);
    SendMessageA(dlg.hBarang, CB_ADDSTRING, 0, (LPARAM)"Billing");
    barang_load();
    {
        BarangLock _lock;
        for (auto& b : g_barang) if (b != "Billing") SendMessageA(dlg.hBarang, CB_ADDSTRING, 0, (LPARAM)b.c_str());
    }
    SendMessageA(dlg.hBarang, CB_SETCURSEL, 0, 0);
    HWND hLh = CreateWindowA("STATIC", "Harga (Rp):",
        WS_VISIBLE | WS_CHILD, 12, 76, 70, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLh, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hHarga = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | ES_NUMBER,
        110, 72, 100, 24, hwnd, (HMENU)TU_HARGA, NULL, NULL);
    SendMessageA(dlg.hHarga, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLj = CreateWindowA("STATIC", "Jumlah:",
        WS_VISIBLE | WS_CHILD, 220, 76, 50, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLj, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hJumlah = CreateWindowA("EDIT", "1",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | ES_NUMBER,
        280, 72, 50, 24, hwnd, (HMENU)TU_JUMLAH, NULL, NULL);
    SendMessageA(dlg.hJumlah, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLt = CreateWindowA("STATIC", "Total:",
        WS_VISIBLE | WS_CHILD, 12, 108, 40, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLt, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hTotal = CreateWindowA("STATIC", "Rp 0",
        WS_VISIBLE | WS_CHILD, 70, 108, 150, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(dlg.hTotal, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hOk = CreateWindowA("BUTTON", "Simpan",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 110, 148, 100, 28, hwnd, (HMENU)IDOK, NULL, NULL);
    SendMessageA(hOk, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hCancel = CreateWindowA("BUTTON", "Batal",
        WS_VISIBLE | WS_CHILD, 220, 148, 100, 28, hwnd, (HMENU)IDCANCEL, NULL, NULL);
    SendMessageA(hCancel, WM_SETFONT, (WPARAM)f, TRUE);
    EnableWindow(parent, FALSE);
    ShowWindow(hwnd, SW_SHOW);
    SetFocus(dlg.hName);
    MSG m;
    while (!dlg.done && GetMessageA(&m, NULL, 0, 0)) {
        if (m.message == WM_KEYDOWN && m.wParam == VK_ESCAPE) { dlg.done = true; continue; }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    DestroyWindow(hwnd);
    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    g_tambahdlg = nullptr;
    return dlg.ok;
}
#endif
static LRESULT CALLBACK UtangDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    UtangDlg* d = g_utdlg;
    switch (msg) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);
#if GM_IS_CLIENT
        int code = HIWORD(wParam); // dipakai cabang client (EN_CHANGE Harga/Jumlah)
#endif
        if (!d) break;
#if GM_IS_CLIENT
        // Total otomatis saat Harga / Jumlah berubah
        if ((id == UT_HARGA || id == UT_JUMLAH) && code == EN_CHANGE) {
            char hb[32] = "", jb[16] = "";
            GetWindowTextA(d->hHarga, hb, sizeof(hb));
            GetWindowTextA(d->hJumlah, jb, sizeof(jb));
            int h = atoi(hb), j = atoi(jb);
            if (j < 1) j = 1;
            SetWindowTextA(d->hTotal, format_rp(h * j).c_str());
        } else if (id == UT_KIRIM) {
            char nama[64] = "", barang[64] = "", hb[32] = "", jb[16] = "";
            GetWindowTextA(d->hName, nama, sizeof(nama));
            int sel = (int)SendMessageA(d->hBarang, CB_GETCURSEL, 0, 0);
            if (sel >= 0) SendMessageA(d->hBarang, CB_GETLBTEXT, sel, (LPARAM)barang);
            else GetWindowTextA(d->hBarang, barang, sizeof(barang));
            GetWindowTextA(d->hHarga, hb, sizeof(hb));
            GetWindowTextA(d->hJumlah, jb, sizeof(jb));
            std::string nm = nama; trim_str(nm);
            nm = utang_upper(nm); // v33.48: nama utang selalu huruf besar
            std::string br = barang; trim_str(br);
            int h = atoi(hb), j = atoi(jb);
            if (nm.empty() || br.empty() || h <= 0) {
                MessageBoxA(hwnd, "Isi nama, barang, dan harga (lebih dari 0).", "Tagihan", MB_OK | MB_ICONWARNING);
                break;
            }
            if (j < 1) j = 1;
            char cmd[256];
            snprintf(cmd, sizeof(cmd), "UTANG_ADD %s\t%s\t%d\t%d", nm.c_str(), br.c_str(), h, j);
            std::string reply;
            if (!net_utang_cmd(cmd, reply) || reply != "OK") {
                // v33.47: server mati — simpan ke antrean offline, terkirim
                // otomatis begitu server nyala (jangan tulis ulang).
                if (utang_outbox_add(nm, br, h, j)) {
                    MessageBoxA(hwnd, "Server mati — utang disimpan dulu ke antrean, otomatis terkirim begitu server nyala.\nJangan tulis ulang (biar tidak dobel).", "Tagihan", MB_OK | MB_ICONINFORMATION);
                } else {
                    MessageBoxA(hwnd, "Gagal kirim utang dan gagal menyimpan antrean (server tidak terjangkau?).", "Tagihan", MB_OK | MB_ICONWARNING);
                }
                break;
            }
            // v33.47: server nyala — kirim juga antrean lama yang masih menunggu.
            utang_outbox_flush();
            MessageBoxA(hwnd, "Utang tercatat. Ingat: begitu ditulis tidak bisa dihapus sendiri — cuma operator yang bisa hapus.", "Tagihan", MB_OK | MB_ICONINFORMATION);
            SetWindowTextA(d->hHarga, "");
            SetWindowTextA(d->hJumlah, "1");
            SetWindowTextA(d->hTotal, format_rp(0).c_str());
            // muat ulang daftar utang saya
            std::vector<UtangEntry> rows;
            if (net_utang_list(nm, rows)) { d->rows = rows; utang_fill_list(d); }
        } else if (id == UT_BARANG && code == CBN_DROPDOWN) {
            // v33 (Plus): dropdown dibuka = ambil daftar barang
            // terbaru dari server dulu (Kopi baru langsung tampil).
            client_barang_refresh(d->hBarang);
        } else if (id == UT_RELOAD) {
            char nama[64] = "";
            GetWindowTextA(d->hName, nama, sizeof(nama));
            client_barang_refresh(d->hBarang); // v33 (Plus)
            std::vector<UtangEntry> rows;
            if (net_utang_list(nama, rows)) { d->rows = rows; utang_fill_list(d); }
            else MessageBoxA(hwnd, "Server tidak terjangkau.", "Tagihan", MB_OK | MB_ICONWARNING);
        } else if (id == UT_LOGOUT) {
            g_utangLogin.clear();
            d->done = true; // tutup; buka lagi = login ulang
        } else if (id == UT_CLOSE || id == IDCANCEL) {
            // v33.27: tutup dialog = logout (Ade 26 Nov 21:20 WIB) —
            // buka lagi wajib masukkan password.
            g_utangLogin.clear();
            d->done = true;
        }
#else // server
        int code = HIWORD(wParam); // v33.28: notifikasi combobox filter User
        if (id == UT_SRV_FILTER && code == CBN_SELCHANGE) {
            // v33.28: filter User — "Semua User" (indeks 0) = tanpa filter.
            int sel = (int)SendMessageA(d->hFilter, CB_GETCURSEL, 0, 0);
            if (sel <= 0) { d->filterKey.clear(); }
            else {
                char buf[64] = "";
                SendMessageA(d->hFilter, CB_GETLBTEXT, sel, (LPARAM)buf);
                d->filterKey = utang_nama_key(buf);
            }
            utang_fill_list(d);
            SetWindowTextA(d->hSummary, utang_summary_text(d->filterKey).c_str());
        } else if (id == UT_SRV_RELOAD) {
            utang_load();
            {
                UtangLock _lock;
                d->rows = g_utang;
            }
            utang_fill_list(d);
            utang_fill_filter(d);
            SetWindowTextA(d->hSummary, utang_summary_text(d->filterKey).c_str());
        } else if (id == UT_SRV_LUNAS || id == UT_SRV_DEL || id == UT_SRV_DELALL) {
            // v33.28: baris yang dipilih = SATU ITEM; dispIdx memetakan
            // baris tampil -> indeks d->rows (filter bisa menyembunyikan baris).
            int sel = ListView_GetNextItem(d->hList, -1, LVNI_SELECTED);
            if (sel < 0 || sel >= (int)d->dispIdx.size()) { MessageBoxA(hwnd, "Pilih dulu utang yang mau diubah.", "Tagihan", MB_OK | MB_ICONWARNING); break; }
            if (d->dispIdx[sel] < 0) { MessageBoxA(hwnd, "Pilih dulu utang yang mau diubah.", "Tagihan", MB_OK | MB_ICONWARNING); break; } // v33.48: baris subtotal bukan item
            if (!pw_prompt(hwnd)) break;
            UtangEntry e = d->rows[d->dispIdx[sel]];
            int ridx = d->dispIdx[sel];
            bool ok = false;
            if (id == UT_SRV_LUNAS) {
                ok = utang_set_status(ridx, "LUNAS");
            } else if (id == UT_SRV_DEL) {
                char cb[192];
                snprintf(cb, sizeof(cb), "Hapus utang %s — %s Rp %d? (tidak bisa dibatalkan)",
                         e.nama.c_str(), e.barang.c_str(), e.harga);
                if (MessageBoxA(hwnd, cb, "Tagihan", MB_YESNO | MB_ICONQUESTION) != IDYES) break;
                ok = utang_del(ridx);
            } else { // UT_SRV_DELALL: hapus SEMUA utang orang dari baris ini
                std::string gkey = utang_nama_key(e.nama);
                int gcount = 0;
                for (auto& x : d->rows) if (utang_nama_key(x.nama) == gkey) gcount++;
                char cb[192];
                snprintf(cb, sizeof(cb), "Hapus SEMUA utang %s (%d tagihan)? (tidak bisa dibatalkan)",
                         e.nama.c_str(), gcount);
                if (MessageBoxA(hwnd, cb, "Tagihan", MB_YESNO | MB_ICONQUESTION) != IDYES) break;
                ok = utang_del_nama(gkey);
            }
            if (ok) {
                utang_load();
                { UtangLock _lock; d->rows = g_utang; }
                utang_fill_list(d);
                utang_fill_filter(d);
                SetWindowTextA(d->hSummary, utang_summary_text(d->filterKey).c_str());
            }
        } else if (id == UT_SRV_BAYAR) {
            // v33.28: bayar sebagian PER-ITEM — hanya ke entri yang dipilih.
            // Sama seperti Lunas/Hapus, aksi ini di belakang password (pw_prompt).
            int sel = ListView_GetNextItem(d->hList, -1, LVNI_SELECTED);
            if (sel < 0 || sel >= (int)d->dispIdx.size()) { MessageBoxA(hwnd, "Pilih dulu utang yang mau dibayar.", "Tagihan", MB_OK | MB_ICONWARNING); break; }
            if (d->dispIdx[sel] < 0) { MessageBoxA(hwnd, "Pilih dulu utang yang mau dibayar.", "Tagihan", MB_OK | MB_ICONWARNING); break; } // v33.48: baris subtotal bukan item
            if (!pw_prompt(hwnd)) break;
            UtangEntry e = d->rows[d->dispIdx[sel]];
            int ridx = d->dispIdx[sel];
            int sisa = utang_sisa(e);
            if (e.status != "BELUM" || sisa <= 0) { MessageBoxA(hwnd, "Utang ini sudah lunas.", "Tagihan", MB_OK | MB_ICONINFORMATION); break; }
            char nm[128];
            snprintf(nm, sizeof(nm), "%s — %s", e.nama.c_str(), e.barang.c_str());
            int bayar = bayar_prompt(hwnd, nm, sisa);
            if (bayar <= 0) break; // batal / tidak valid
            bool ok = utang_bayar_item(ridx, bayar);
            if (ok) {
                utang_load();
                { UtangLock _lock; d->rows = g_utang; }
                utang_fill_list(d);
                utang_fill_filter(d);
                SetWindowTextA(d->hSummary, utang_summary_text(d->filterKey).c_str());
            }
        } else if (id == UT_SRV_ADD) {
            // v33.28: tambah utang dari server (tanpa pw_prompt — operator
            // sudah di server). Kalau ada yang ditambahkan, refresh.
            // v33.29: kalau ada baris yang dipilih, Nama di dialog Tambah
            // Utang terisi otomatis dari nama baris itu (via dispIdx supaya
            // benar walau filter User aktif); kalau tidak ada yang dipilih,
            // Nama mulai kosong seperti v33.28.
            std::string namaAwal;
            {
                int sel = ListView_GetNextItem(d->hList, -1, LVNI_SELECTED);
                if (sel >= 0 && sel < (int)d->dispIdx.size() && d->dispIdx[sel] >= 0) // v33.48: baris subtotal -> nama kosong
                    namaAwal = d->rows[d->dispIdx[sel]].nama;
            }
            if (tambah_utang_dialog(hwnd, namaAwal)) {
                utang_load();
                { UtangLock _lock; d->rows = g_utang; }
                utang_fill_list(d);
                utang_fill_filter(d);
                SetWindowTextA(d->hSummary, utang_summary_text(d->filterKey).c_str());
            }
        } else if (id == UT_SRV_AKUN) {
            kelola_akun_dialog(hwnd);
            // (akun tidak tampil di dialog ini, tidak perlu refresh)
        } else if (id == UT_SRV_BARANG) {
            daftar_barang_dialog(hwnd);
            // (barang tidak tampil di dialog ini, tidak perlu refresh)
        } else if (id == UT_SRV_CLOSE || id == IDCANCEL) {
            d->done = true;
        }
#endif
        break;
    }
    case WM_CLOSE:
#if GM_IS_CLIENT
        // v33.27: tutup dialog (X) = logout (Ade 26 Nov 21:20 WIB) —
        // buka lagi wajib masukkan password.
        g_utangLogin.clear();
#endif
        if (d) d->done = true;
        return 0;
    case WM_NOTIFY: {
#if GM_IS_SERVER
        // v33.48: gambar MINIMAL baris subtotal Buku Utang — pita biru +
        // tebal. HANYA baris subtotal (dispIdx < 0) yang disentuh; baris
        // lain digambar standar (DODEFAULT). Sengaja minimal: custom draw
        // penuh pernah mengosongkan tabel (v33.34).
        if (d) {
            LPNMHDR nmh = (LPNMHDR)lParam;
            if (nmh->hwndFrom == d->hList && nmh->code == NM_CUSTOMDRAW) {
                LPNMLVCUSTOMDRAW cd = (LPNMLVCUSTOMDRAW)lParam;
                if (cd->nmcd.dwDrawStage == CDDS_PREPAINT) return CDRF_NOTIFYITEMDRAW;
                if (cd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
                    int row = (int)cd->nmcd.dwItemSpec;
                    if (row >= 0 && row < (int)d->dispIdx.size() && d->dispIdx[row] < 0) {
                        cd->clrTextBk = RGB(220, 230, 241); // pita biru
                        if (g_utangBoldFont) SelectObject(cd->nmcd.hdc, g_utangBoldFont);
                        return CDRF_NEWFONT;
                    }
                    return CDRF_DODEFAULT;
                }
            }
        }
#endif
        break;
    }
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}
// v33.32: ratakan teks header kolom ListView ke tengah, terpisah dari format
// isi kolom (LVCFMT_CENTER di kolom ikut menengahkan isi; header kolom 0
// kadang tetap kiri kalau cuma mengandalkan format kolom). Dipakai tabel
// utama + list per-user: SEMUA header tengah, format isi per kolom diatur
// sendiri (v33.33: isi-kiri pakai LVCFMT_LEFT + helper ini).
static void listview_center_header(HWND hList, int col) {
    HWND hHdr = ListView_GetHeader(hList);
    if (!hHdr) return;
    HDITEMA hi = {0};
    hi.mask = HDI_FORMAT;
    if (!Header_GetItem(hHdr, col, &hi)) return;
    hi.fmt = (hi.fmt & ~HDF_JUSTIFYMASK) | HDF_CENTER;
    hi.mask = HDI_FORMAT;
    Header_SetItem(hHdr, col, &hi);
}
static void utang_dialog(HWND parent) {
#if GM_IS_CLIENT
    // v33.17: login WAJIB — tidak ada lagi "lanjut tanpa login" (Ade: user bisa
    // iseng pakai nama lain). Batal = jangan buka dialog.
    if (g_utangLogin.empty()) {
        if (utang_login_dialog(parent) != 1) return;
    }
#endif
    static bool registered = false;
    if (!registered) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = UtangDlgProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = "GameMenuUtangDlg";
        RegisterClassA(&wc);
        registered = true;
    }
    RECT pr; GetWindowRect(parent, &pr);
    int w, h;
#if GM_IS_SERVER
    dlg_rect(804, 444, &w, &h); // v33.48: seksi per-user dihapus, dialog memendek
#else
    dlg_rect(460, 480, &w, &h);
#endif
    int x = pr.left + ((pr.right - pr.left) - w) / 2;
    int y = pr.top + ((pr.bottom - pr.top) - h) / 2;
    UtangDlg dlg;
    g_utdlg = &dlg;
    HWND hwnd = CreateWindowA("GameMenuUtangDlg", "Tagihan",
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        x, y, w, h, parent, NULL, GetModuleHandleA(NULL), NULL);
    if (!hwnd) { g_utdlg = nullptr; return; }
    dlg.hwnd = hwnd;
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
#if GM_IS_SERVER
    // v33.48: font tebal turunan font dialog, dipakai custom draw baris subtotal.
    if (!g_utangBoldFont) {
        LOGFONTA lf = {0};
        if (GetObjectA(f, sizeof(lf), &lf)) {
            lf.lfWeight = FW_BOLD;
            g_utangBoldFont = CreateFontIndirectA(&lf);
        }
        if (!g_utangBoldFont) g_utangBoldFont = f;
    }
#endif
#if GM_IS_CLIENT
    // ambil daftar barang + utang saya
    std::vector<std::string> barang;
    net_barang_list(barang);
    HWND hLn = CreateWindowA("STATIC", "Nama:",
        WS_VISIBLE | WS_CHILD, 12, 16, 50, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLn, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hName = CreateWindowA("EDIT", g_utangLogin.c_str(),
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | (g_utangLogin.empty() ? 0 : ES_READONLY),
        70, 12, 200, 24, hwnd, (HMENU)UT_NAME, NULL, NULL);
    SendMessageA(dlg.hName, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLb = CreateWindowA("STATIC", "Barang:",
        WS_VISIBLE | WS_CHILD, 12, 48, 50, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLb, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hBarang = CreateWindowA("COMBOBOX", "",
        WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
        70, 44, 200, 200, hwnd, (HMENU)UT_BARANG, NULL, NULL);
    SendMessageA(dlg.hBarang, WM_SETFONT, (WPARAM)f, TRUE);
    // v33.1: "Billing" selalu ada di dropdown (paling atas), walau tidak ada
    // di barang.txt — client pilih ini buat catat sewa PC sebagai utang biasa
    // (barang="Billing", isi Harga seperti item lain).
    // v33 (Plus): isi dari daftar yang baru diambil; kalau server
    // tidak terjangkau minimal Billing tetap ada.
    SendMessageA(dlg.hBarang, CB_ADDSTRING, 0, (LPARAM)"Billing");
    int nBarang = 0;
    for (auto& b : barang) if (b != "Billing") { SendMessageA(dlg.hBarang, CB_ADDSTRING, 0, (LPARAM)b.c_str()); nBarang++; }
    // default: barang pertama (perilaku lama); kalau tidak ada barang, "Billing".
    SendMessageA(dlg.hBarang, CB_SETCURSEL, nBarang > 0 ? 1 : 0, 0);
    HWND hLh = CreateWindowA("STATIC", "Harga (Rp):",
        WS_VISIBLE | WS_CHILD, 12, 80, 70, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLh, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hHarga = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | ES_NUMBER,
        90, 76, 100, 24, hwnd, (HMENU)UT_HARGA, NULL, NULL);
    SendMessageA(dlg.hHarga, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLj = CreateWindowA("STATIC", "Jumlah:",
        WS_VISIBLE | WS_CHILD, 200, 80, 50, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLj, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hJumlah = CreateWindowA("EDIT", "1",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | ES_NUMBER,
        255, 76, 50, 24, hwnd, (HMENU)UT_JUMLAH, NULL, NULL);
    SendMessageA(dlg.hJumlah, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLt = CreateWindowA("STATIC", "Total:",
        WS_VISIBLE | WS_CHILD, 315, 80, 40, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLt, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hTotal = CreateWindowA("STATIC", "Rp 0",
        WS_VISIBLE | WS_CHILD, 360, 80, 88, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(dlg.hTotal, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hSend = CreateWindowA("BUTTON", "Kirim",
        WS_VISIBLE | WS_CHILD, 348, 108, 100, 26, hwnd, (HMENU)UT_KIRIM, NULL, NULL);
    SendMessageA(hSend, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLm = CreateWindowA("STATIC", "Utang kamu (tidak bisa dihapus sendiri):",
        WS_VISIBLE | WS_CHILD, 12, 142, 300, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLm, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hList = CreateWindowA(WC_LISTVIEWA, "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | LVS_REPORT | LVS_SINGLESEL,
        12, 164, 436, 200, hwnd, (HMENU)UT_LIST, NULL, NULL);
    SendMessageA(dlg.hList, WM_SETFONT, (WPARAM)f, TRUE);
    ListView_SetExtendedListViewStyle(dlg.hList, LVS_EX_FULLROWSELECT);
    {
        const char* cols[7] = {"Barang", "Harga", "Jumlah", "Total", "PC", "Jam", "Status"};
        int widths[7] = {100, 70, 55, 70, 60, 45, 36};
        for (int i = 0; i < 7; i++) {
            LVCOLUMNA c = {0}; c.mask = LVCF_TEXT | LVCF_WIDTH; c.pszText = (LPSTR)cols[i]; c.cx = widths[i];
            ListView_InsertColumn(dlg.hList, i, &c);
        }
    }
    {
        char nama[64] = "";
        GetWindowTextA(dlg.hName, nama, sizeof(nama));
        std::vector<UtangEntry> rows;
        if (nama[0] && net_utang_list(nama, rows)) dlg.rows = rows;
        utang_fill_list(&dlg);
    }
    HWND hRel = CreateWindowA("BUTTON", "Muat Ulang",
        WS_VISIBLE | WS_CHILD, 12, 378, 100, 26, hwnd, (HMENU)UT_RELOAD, NULL, NULL);
    SendMessageA(hRel, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hOut = CreateWindowA("BUTTON", "Keluar (ganti akun)",
        WS_VISIBLE | WS_CHILD, 122, 378, 150, 26, hwnd, (HMENU)UT_LOGOUT, NULL, NULL);
    SendMessageA(hOut, WM_SETFONT, (WPARAM)f, TRUE);
    // v33.27: tombol "Tutup" DIHAPUS (Ade 26 Nov 21:20 WIB) — yang tersisa
    // hanya "Keluar (ganti akun)"; tiap tutup dialog = logout.
#else // server
    utang_load();
    {
        UtangLock _lock;
        dlg.rows = g_utang;
    }
    HWND hLt = CreateWindowA("STATIC", "Buku Utang (operator):",
        WS_VISIBLE | WS_CHILD, 12, 12, 300, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLt, WM_SETFONT, (WPARAM)f, TRUE);
    // v33.28: dropdown filter User (kanan atas, sebaris judul; ujung kanan
    // sejajar tabel). "Semua User" = tanpa filter.
    HWND hFl = CreateWindowA("STATIC", "User:",
        WS_VISIBLE | WS_CHILD, 520, 14, 45, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hFl, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hFilter = CreateWindowA("COMBOBOX", "",
        WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
        565, 10, 227, 200, hwnd, (HMENU)UT_SRV_FILTER, NULL, NULL);
    SendMessageA(dlg.hFilter, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hList = CreateWindowA(WC_LISTVIEWA, "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | LVS_REPORT | LVS_SINGLESEL,
        12, 36, 780, 300, hwnd, (HMENU)UT_SRV_LIST, NULL, NULL); // v33.48: tabel 220 -> 300
    SendMessageA(dlg.hList, WM_SETFONT, (WPARAM)f, TRUE);
    ListView_SetExtendedListViewStyle(dlg.hList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES); // v33.48: garis tabel
    {
        // v33.33 (preview v18, disetujui Ade 27 Nov 16:10 WIB): Harga 65 -> 80
        // biar "Rp 10.000" muat, Status 120 -> 105 (kompensasi); total tetap 780.
        // v33.35: header mengikuti format kolom (tanpa listview_center_header —
        // HDF_CENTER ternyata ikut menengahkan isi di Windows Ade; custom draw
        // v33.34 malah mengosongkan tabel). Isi: Barang/Jumlah/Status tengah,
        // Nama/Harga/Total/PC/Waktu kiri.
        const char* cols[8] = {"Nama", "Barang", "Harga", "Jumlah", "Total", "PC", "Waktu", "Status"};
        int widths[8] = {90, 120, 80, 55, 80, 140, 110, 105};
        int fmts[8] = {LVCFMT_LEFT, LVCFMT_CENTER, LVCFMT_LEFT, LVCFMT_CENTER,
                       LVCFMT_LEFT, LVCFMT_LEFT, LVCFMT_LEFT, LVCFMT_CENTER};
        for (int i = 0; i < 8; i++) {
            LVCOLUMNA c = {0};
            c.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_FMT; c.fmt = fmts[i];
            c.pszText = (LPSTR)cols[i]; c.cx = widths[i];
            ListView_InsertColumn(dlg.hList, i, &c);
        }
    }
    utang_fill_list(&dlg);
    utang_fill_filter(&dlg);
    dlg.hSummary = CreateWindowA("STATIC", utang_summary_text().c_str(),
        WS_VISIBLE | WS_CHILD, 12, 344, 780, 18, hwnd, NULL, NULL, NULL); // v33.48: ikut naik (tabel 300)
    SendMessageA(dlg.hSummary, WM_SETFONT, (WPARAM)f, TRUE);
    // v33.1: input "Billing (Rp)" + tombol "Isi Billing" DIHAPUS (perintah Ade:
    // Billing pindah jadi pilihan di dropdown Barang form client).
    // v33.28: kolom Billing di tabel DIHAPUS (tidak ditampilkan); field billing
    // tetap ada di data utang.txt (data lama tidak berubah; entri baru billing-nya 0).
    HWND hLunas = CreateWindowA("BUTTON", "Tandai Lunas",
        WS_VISIBLE | WS_CHILD, 12, 366, 110, 26, hwnd, (HMENU)UT_SRV_LUNAS, NULL, NULL);
    SendMessageA(hLunas, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hDel = CreateWindowA("BUTTON", "Hapus",
        WS_VISIBLE | WS_CHILD, 132, 366, 80, 26, hwnd, (HMENU)UT_SRV_DEL, NULL, NULL);
    SendMessageA(hDel, WM_SETFONT, (WPARAM)f, TRUE);
    // v33.28: tombol "Hapus Semua" (hapus SEMUA utang orang yang dipilih, per nama).
    HWND hDelAll = CreateWindowA("BUTTON", "Hapus Semua",
        WS_VISIBLE | WS_CHILD, 222, 366, 110, 26, hwnd, (HMENU)UT_SRV_DELALL, NULL, NULL);
    SendMessageA(hDelAll, WM_SETFONT, (WPARAM)f, TRUE);
    // v33.24: tombol "Bayar Sebagian" (bayar sebagian utang, sisa berkurang).
    // v33.28: per-item; posisi digeser (342) karena tombol "Hapus Semua".
    HWND hBayar = CreateWindowA("BUTTON", "Bayar Sebagian",
        WS_VISIBLE | WS_CHILD, 342, 366, 120, 26, hwnd, (HMENU)UT_SRV_BAYAR, NULL, NULL);
    SendMessageA(hBayar, WM_SETFONT, (WPARAM)f, TRUE);
    // v33.28: tombol "Tambah Utang" (operator nambahin utang dari server).
    HWND hAdd = CreateWindowA("BUTTON", "Tambah Utang",
        WS_VISIBLE | WS_CHILD, 472, 366, 120, 26, hwnd, (HMENU)UT_SRV_ADD, NULL, NULL);
    SendMessageA(hAdd, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hAkun = CreateWindowA("BUTTON", "Kelola Akun",
        WS_VISIBLE | WS_CHILD, 12, 406, 110, 26, hwnd, (HMENU)UT_SRV_AKUN, NULL, NULL);
    SendMessageA(hAkun, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hBrg = CreateWindowA("BUTTON", "Daftar Barang",
        WS_VISIBLE | WS_CHILD, 132, 406, 110, 26, hwnd, (HMENU)UT_SRV_BARANG, NULL, NULL);
    SendMessageA(hBrg, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hRel2 = CreateWindowA("BUTTON", "Muat Ulang",
        WS_VISIBLE | WS_CHILD, 252, 406, 100, 26, hwnd, (HMENU)UT_SRV_RELOAD, NULL, NULL);
    SendMessageA(hRel2, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hClose2 = CreateWindowA("BUTTON", "Tutup",
        WS_VISIBLE | WS_CHILD, 692, 406, 100, 26, hwnd, (HMENU)UT_SRV_CLOSE, NULL, NULL);
    SendMessageA(hClose2, WM_SETFONT, (WPARAM)f, TRUE);
#endif
    EnableWindow(parent, FALSE);
    ShowWindow(hwnd, SW_SHOW);
    MSG m;
    while (!dlg.done && GetMessageA(&m, NULL, 0, 0)) {
        if (m.message == WM_KEYDOWN && m.wParam == VK_ESCAPE) { dlg.done = true; continue; }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    DestroyWindow(hwnd);
    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    g_utdlg = nullptr;
}


// ---------------- dialog Kelola Akun + Daftar Barang (v33, server) ----------------
#if GM_IS_SERVER
// Ubah nama barang (dipakai tombol "Ubah" di daftar barang).
static bool barang_rename(const std::string& oldName, const std::string& newName) {
    BarangLock _lock;
    std::string nm = proto_sanitize(newName);
    trim_str(nm);
    if (nm.empty()) return false;
    for (auto& b : g_barang) if (b == nm) return false; // nama baru sudah ada
    for (auto& b : g_barang) {
        if (b == oldName) { b = nm; barang_save_locked();
            tagihan_lambang_ubah(oldName, nm); return true; }
    }
    return false;
}
// ---- Kelola Akun ----
struct AkunDlg {
    bool done = false;
    HWND hwnd = nullptr, hList = nullptr, hName = nullptr, hPw = nullptr;
};
static AkunDlg* g_akdlg = nullptr;
static void akun_fill_list(AkunDlg* d) {
    ListView_DeleteAllItems(d->hList);
    AkunLock _lock;
    for (int i = 0; i < (int)g_akun.size(); i++) {
        Akun& a = g_akun[i];
        LVITEMA it = {0};
        it.mask = LVIF_TEXT; it.iItem = i;
        it.pszText = (LPSTR)a.nama.c_str();
        ListView_InsertItem(d->hList, &it);
        ListView_SetItemText(d->hList, i, 1, (LPSTR)(a.aktif ? "Aktif" : "Nonaktif"));
    }
    // v33.30: permintaan daftar yang masih menunggu (status "Menunggu"),
    // sesudah akun aktif. Nama unik di kedua daftar, jadi aksi per baris
    // (baca nama dari kolom 0) tetap aman.
    for (int i = 0; i < (int)g_akunPending.size(); i++) {
        int row = ListView_GetItemCount(d->hList);
        LVITEMA it = {0};
        it.mask = LVIF_TEXT; it.iItem = row;
        it.pszText = (LPSTR)g_akunPending[i].nama.c_str();
        ListView_InsertItem(d->hList, &it);
        ListView_SetItemText(d->hList, row, 1, (LPSTR)"Menunggu");
    }
}
static LRESULT CALLBACK AkunDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    AkunDlg* d = g_akdlg;
    switch (msg) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (!d) break;
        if (id == AK_ADD) {
            char nama[64] = "", pw[64] = "";
            GetWindowTextA(d->hName, nama, sizeof(nama));
            GetWindowTextA(d->hPw, pw, sizeof(pw));
            if (akun_add(nama, pw)) {
                SetWindowTextA(d->hName, "");
                SetWindowTextA(d->hPw, "");
                akun_fill_list(d);
            } else {
                MessageBoxA(hwnd, "Gagal tambah akun (nama sudah ada / nama+password kosong).", "Kelola Akun", MB_OK | MB_ICONWARNING);
            }
        } else if (id == AK_RESET) {
            int sel = ListView_GetNextItem(d->hList, -1, LVNI_SELECTED);
            if (sel < 0) { MessageBoxA(hwnd, "Pilih dulu akun yang mau di-reset password-nya.", "Kelola Akun", MB_OK | MB_ICONWARNING); break; }
            char pw[64] = "";
            GetWindowTextA(d->hPw, pw, sizeof(pw));
            if (!pw[0]) { MessageBoxA(hwnd, "Isi password baru di kolom Password.", "Kelola Akun", MB_OK | MB_ICONWARNING); break; }
            char nb[64] = "";
            ListView_GetItemText(d->hList, sel, 0, nb, sizeof(nb));
            char st[16] = "";
            ListView_GetItemText(d->hList, sel, 1, st, sizeof(st));
            // v33.30: akun yang masih menunggu tidak bisa di-reset
            // password-nya — pakai Setujui / Tolak.
            if (strcmp(st, "Menunggu") == 0) { MessageBoxA(hwnd, "Akun ini masih menunggu persetujuan.\nPakai tombol Setujui / Tolak.", "Kelola Akun", MB_OK | MB_ICONWARNING); break; }
            if (akun_reset_pass(nb, pw)) {
                SetWindowTextA(d->hPw, "");
                MessageBoxA(hwnd, "Password akun sudah di-reset.", "Kelola Akun", MB_OK | MB_ICONINFORMATION);
            }
        } else if (id == AK_TOGGLE) {
            int sel = ListView_GetNextItem(d->hList, -1, LVNI_SELECTED);
            if (sel < 0) { MessageBoxA(hwnd, "Pilih dulu akun yang mau diaktifkan/dinonaktifkan.", "Kelola Akun", MB_OK | MB_ICONWARNING); break; }
            char nb[64] = "";
            ListView_GetItemText(d->hList, sel, 0, nb, sizeof(nb));
            char st[16] = "";
            ListView_GetItemText(d->hList, sel, 1, st, sizeof(st));
            // v33.30: akun yang masih menunggu tidak bisa diaktifkan /
            // dinonaktifkan — pakai Setujui / Tolak.
            if (strcmp(st, "Menunggu") == 0) { MessageBoxA(hwnd, "Akun ini masih menunggu persetujuan.\nPakai tombol Setujui / Tolak.", "Kelola Akun", MB_OK | MB_ICONWARNING); break; }
            int aktif = (strcmp(st, "Aktif") == 0) ? 0 : 1;
            if (akun_set_aktif(nb, aktif)) akun_fill_list(d);
        } else if (id == AK_DEL) {
            int sel = ListView_GetNextItem(d->hList, -1, LVNI_SELECTED);
            if (sel < 0) { MessageBoxA(hwnd, "Pilih dulu akun yang mau dihapus.", "Kelola Akun", MB_OK | MB_ICONWARNING); break; }
            char nb[64] = "";
            ListView_GetItemText(d->hList, sel, 0, nb, sizeof(nb));
            char st[16] = "";
            ListView_GetItemText(d->hList, sel, 1, st, sizeof(st));
            if (strcmp(st, "Menunggu") == 0) {
                // v33.30: hapus permintaan pendaftaran yang masih menunggu.
                if (MessageBoxA(hwnd, "Hapus permintaan pendaftaran akun ini?", "Kelola Akun", MB_YESNO | MB_ICONQUESTION) != IDYES) break;
                if (akun_pending_del(nb)) akun_fill_list(d);
            } else {
                if (MessageBoxA(hwnd, "Hapus akun ini? (Utang atas nama akun ini TIDAK ikut terhapus.)", "Kelola Akun", MB_YESNO | MB_ICONQUESTION) != IDYES) break;
                if (akun_del(nb)) akun_fill_list(d);
            }
        } else if (id == AK_SETUJU) {
            // v33.30: setujui permintaan pendaftaran yang dipilih —
            // akun jadi AKTIF dan bisa login.
            int sel = ListView_GetNextItem(d->hList, -1, LVNI_SELECTED);
            if (sel < 0) { MessageBoxA(hwnd, "Pilih dulu permintaan yang mau disetujui.", "Kelola Akun", MB_OK | MB_ICONWARNING); break; }
            char nb[64] = "";
            ListView_GetItemText(d->hList, sel, 0, nb, sizeof(nb));
            char st[16] = "";
            ListView_GetItemText(d->hList, sel, 1, st, sizeof(st));
            if (strcmp(st, "Menunggu") != 0) { MessageBoxA(hwnd, "Yang bisa disetujui hanya permintaan yang masih menunggu (status Menunggu).", "Kelola Akun", MB_OK | MB_ICONWARNING); break; }
            if (akun_pending_approve(nb)) {
                akun_fill_list(d);
                MessageBoxA(hwnd, "Akun sudah disetujui dan aktif.", "Kelola Akun", MB_OK | MB_ICONINFORMATION);
            }
        } else if (id == AK_TOLAK) {
            // v33.30: tolak permintaan pendaftaran yang dipilih —
            // permintaan dihapus, akun tidak dibuat.
            int sel = ListView_GetNextItem(d->hList, -1, LVNI_SELECTED);
            if (sel < 0) { MessageBoxA(hwnd, "Pilih dulu permintaan yang mau ditolak.", "Kelola Akun", MB_OK | MB_ICONWARNING); break; }
            char nb[64] = "";
            ListView_GetItemText(d->hList, sel, 0, nb, sizeof(nb));
            char st[16] = "";
            ListView_GetItemText(d->hList, sel, 1, st, sizeof(st));
            if (strcmp(st, "Menunggu") != 0) { MessageBoxA(hwnd, "Yang bisa ditolak hanya permintaan yang masih menunggu (status Menunggu).", "Kelola Akun", MB_OK | MB_ICONWARNING); break; }
            if (MessageBoxA(hwnd, "Tolak permintaan pendaftaran akun ini?", "Kelola Akun", MB_YESNO | MB_ICONQUESTION) != IDYES) break;
            if (akun_pending_del(nb)) akun_fill_list(d);
        } else if (id == AK_CLOSE || id == IDCANCEL) {
            d->done = true;
        }
        break;
    }
    case WM_CLOSE:
        if (d) d->done = true;
        return 0;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}
static void kelola_akun_dialog(HWND parent) {
    if (!pw_prompt(parent)) return; // kelola akun di belakang password Proteksi
    static bool registered = false;
    if (!registered) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = AkunDlgProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = "GameMenuAkunDlg";
        RegisterClassA(&wc);
        registered = true;
    }
    RECT pr; GetWindowRect(parent, &pr);
    int w, h; dlg_rect(420, 400, &w, &h);
    int x = pr.left + ((pr.right - pr.left) - w) / 2;
    int y = pr.top + ((pr.bottom - pr.top) - h) / 2;
    AkunDlg dlg;
    g_akdlg = &dlg;
    HWND hwnd = CreateWindowA("GameMenuAkunDlg", "Kelola Akun Pelanggan",
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        x, y, w, h, parent, NULL, GetModuleHandleA(NULL), NULL);
    if (!hwnd) { g_akdlg = nullptr; return; }
    dlg.hwnd = hwnd;
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    akun_load();
    akun_pending_load(); // v33.30: daftar pending ikut dimuat segar
    dlg.hList = CreateWindowA(WC_LISTVIEWA, "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | LVS_REPORT | LVS_SINGLESEL,
        12, 12, 396, 180, hwnd, (HMENU)AK_LIST, NULL, NULL);
    SendMessageA(dlg.hList, WM_SETFONT, (WPARAM)f, TRUE);
    ListView_SetExtendedListViewStyle(dlg.hList, LVS_EX_FULLROWSELECT);
    {
        const char* cols[2] = {"Nama", "Status"};
        int widths[2] = {250, 146};
        for (int i = 0; i < 2; i++) {
            LVCOLUMNA c = {0}; c.mask = LVCF_TEXT | LVCF_WIDTH; c.pszText = (LPSTR)cols[i]; c.cx = widths[i];
            ListView_InsertColumn(dlg.hList, i, &c);
        }
    }
    akun_fill_list(&dlg);
    HWND hLn = CreateWindowA("STATIC", "Nama:",
        WS_VISIBLE | WS_CHILD, 12, 204, 60, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLn, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hName = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        80, 200, 180, 24, hwnd, (HMENU)AK_NAME, NULL, NULL);
    SendMessageA(dlg.hName, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hLp = CreateWindowA("STATIC", "Password:",
        WS_VISIBLE | WS_CHILD, 12, 236, 60, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLp, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hPw = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | ES_PASSWORD,
        80, 232, 180, 24, hwnd, (HMENU)AK_PW, NULL, NULL);
    SendMessageA(dlg.hPw, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hAdd = CreateWindowA("BUTTON", "Tambah",
        WS_VISIBLE | WS_CHILD, 280, 200, 128, 26, hwnd, (HMENU)AK_ADD, NULL, NULL);
    SendMessageA(hAdd, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hReset = CreateWindowA("BUTTON", "Reset Password",
        WS_VISIBLE | WS_CHILD, 280, 232, 128, 26, hwnd, (HMENU)AK_RESET, NULL, NULL);
    SendMessageA(hReset, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hToggle = CreateWindowA("BUTTON", "Aktif / Nonaktif",
        WS_VISIBLE | WS_CHILD, 12, 272, 128, 26, hwnd, (HMENU)AK_TOGGLE, NULL, NULL);
    SendMessageA(hToggle, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hDel = CreateWindowA("BUTTON", "Hapus",
        WS_VISIBLE | WS_CHILD, 150, 272, 100, 26, hwnd, (HMENU)AK_DEL, NULL, NULL);
    SendMessageA(hDel, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hClose = CreateWindowA("BUTTON", "Tutup",
        WS_VISIBLE | WS_CHILD, 308, 272, 100, 26, hwnd, (HMENU)AK_CLOSE, NULL, NULL);
    SendMessageA(hClose, WM_SETFONT, (WPARAM)f, TRUE);
    // v33.30: Setujui / Tolak permintaan pendaftaran (baris "Menunggu").
    HWND hSetuju = CreateWindowA("BUTTON", "Setujui",
        WS_VISIBLE | WS_CHILD, 12, 312, 128, 26, hwnd, (HMENU)AK_SETUJU, NULL, NULL);
    SendMessageA(hSetuju, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hTolak = CreateWindowA("BUTTON", "Tolak",
        WS_VISIBLE | WS_CHILD, 150, 312, 100, 26, hwnd, (HMENU)AK_TOLAK, NULL, NULL);
    SendMessageA(hTolak, WM_SETFONT, (WPARAM)f, TRUE);
    EnableWindow(parent, FALSE);
    ShowWindow(hwnd, SW_SHOW);
    MSG m;
    while (!dlg.done && GetMessageA(&m, NULL, 0, 0)) {
        if (m.message == WM_KEYDOWN && m.wParam == VK_ESCAPE) { dlg.done = true; continue; }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    DestroyWindow(hwnd);
    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    g_akdlg = nullptr;
}
// ---- Daftar Barang ----
struct BarangDlg {
    bool done = false;
    HWND hwnd = nullptr, hList = nullptr, hName = nullptr;
};
static BarangDlg* g_brdlg = nullptr;
static void barang_fill_list(BarangDlg* d) {
    ListView_DeleteAllItems(d->hList);
    BarangLock _lock;
    for (int i = 0; i < (int)g_barang.size(); i++) {
        LVITEMA it = {0};
        it.mask = LVIF_TEXT; it.iItem = i;
        it.pszText = (LPSTR)g_barang[i].c_str();
        ListView_InsertItem(d->hList, &it);
    }
}
static LRESULT CALLBACK BarangDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    BarangDlg* d = g_brdlg;
    switch (msg) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (!d) break;
        if (id == BR_ADD) {
            char nama[64] = "";
            GetWindowTextA(d->hName, nama, sizeof(nama));
            if (barang_add(nama)) {
                SetWindowTextA(d->hName, "");
                barang_fill_list(d);
            } else {
                MessageBoxA(hwnd, "Gagal tambah barang (nama sudah ada / kosong).", "Daftar Barang", MB_OK | MB_ICONWARNING);
            }
        } else if (id == BR_RENAME) {
            int sel = ListView_GetNextItem(d->hList, -1, LVNI_SELECTED);
            if (sel < 0) { MessageBoxA(hwnd, "Pilih dulu barang yang mau diubah namanya.", "Daftar Barang", MB_OK | MB_ICONWARNING); break; }
            char nama[64] = "";
            GetWindowTextA(d->hName, nama, sizeof(nama));
            char old[64] = "";
            ListView_GetItemText(d->hList, sel, 0, old, sizeof(old));
            if (barang_rename(old, nama)) {
                SetWindowTextA(d->hName, "");
                barang_fill_list(d);
            } else {
                MessageBoxA(hwnd, "Gagal ubah nama (nama baru sudah ada / kosong).", "Daftar Barang", MB_OK | MB_ICONWARNING);
            }
        } else if (id == BR_DEL) {
            int sel = ListView_GetNextItem(d->hList, -1, LVNI_SELECTED);
            if (sel < 0) { MessageBoxA(hwnd, "Pilih dulu barang yang mau dihapus.", "Daftar Barang", MB_OK | MB_ICONWARNING); break; }
            char nb[64] = "";
            ListView_GetItemText(d->hList, sel, 0, nb, sizeof(nb));
            if (barang_del(nb)) barang_fill_list(d);
        } else if (id == BR_CLOSE || id == IDCANCEL) {
            d->done = true;
        }
        break;
    }
    case WM_CLOSE:
        if (d) d->done = true;
        return 0;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}
static void daftar_barang_dialog(HWND parent) {
    if (!pw_prompt(parent)) return; // daftar barang di belakang password Proteksi
    static bool registered = false;
    if (!registered) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = BarangDlgProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = "GameMenuBarangDlg";
        RegisterClassA(&wc);
        registered = true;
    }
    RECT pr; GetWindowRect(parent, &pr);
    int w, h; dlg_rect(360, 400, &w, &h);
    int x = pr.left + ((pr.right - pr.left) - w) / 2;
    int y = pr.top + ((pr.bottom - pr.top) - h) / 2;
    BarangDlg dlg;
    g_brdlg = &dlg;
    HWND hwnd = CreateWindowA("GameMenuBarangDlg", "Daftar Barang",
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        x, y, w, h, parent, NULL, GetModuleHandleA(NULL), NULL);
    if (!hwnd) { g_brdlg = nullptr; return; }
    dlg.hwnd = hwnd;
    HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    barang_load();
    dlg.hList = CreateWindowA(WC_LISTVIEWA, "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | LVS_REPORT | LVS_SINGLESEL,
        12, 12, 336, 200, hwnd, (HMENU)BR_LIST, NULL, NULL);
    SendMessageA(dlg.hList, WM_SETFONT, (WPARAM)f, TRUE);
    ListView_SetExtendedListViewStyle(dlg.hList, LVS_EX_FULLROWSELECT);
    {
        LVCOLUMNA c = {0}; c.mask = LVCF_TEXT | LVCF_WIDTH; c.pszText = (LPSTR)"Nama barang"; c.cx = 336;
        ListView_InsertColumn(dlg.hList, 0, &c);
    }
    barang_fill_list(&dlg);
    HWND hLn = CreateWindowA("STATIC", "Nama barang:",
        WS_VISIBLE | WS_CHILD, 12, 224, 90, 18, hwnd, NULL, NULL, NULL);
    SendMessageA(hLn, WM_SETFONT, (WPARAM)f, TRUE);
    dlg.hName = CreateWindowA("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        110, 220, 238, 24, hwnd, (HMENU)BR_NAME, NULL, NULL);
    SendMessageA(dlg.hName, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hAdd = CreateWindowA("BUTTON", "Tambah",
        WS_VISIBLE | WS_CHILD, 12, 256, 100, 26, hwnd, (HMENU)BR_ADD, NULL, NULL);
    SendMessageA(hAdd, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hRen = CreateWindowA("BUTTON", "Ubah",
        WS_VISIBLE | WS_CHILD, 122, 256, 100, 26, hwnd, (HMENU)BR_RENAME, NULL, NULL);
    SendMessageA(hRen, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hDel = CreateWindowA("BUTTON", "Hapus",
        WS_VISIBLE | WS_CHILD, 232, 256, 100, 26, hwnd, (HMENU)BR_DEL, NULL, NULL);
    SendMessageA(hDel, WM_SETFONT, (WPARAM)f, TRUE);
    HWND hClose = CreateWindowA("BUTTON", "Tutup",
        WS_VISIBLE | WS_CHILD, 248, 296, 100, 26, hwnd, (HMENU)BR_CLOSE, NULL, NULL);
    SendMessageA(hClose, WM_SETFONT, (WPARAM)f, TRUE);
    EnableWindow(parent, FALSE);
    ShowWindow(hwnd, SW_SHOW);
    MSG m;
    while (!dlg.done && GetMessageA(&m, NULL, 0, 0)) {
        if (m.message == WM_KEYDOWN && m.wParam == VK_ESCAPE) { dlg.done = true; continue; }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    DestroyWindow(hwnd);
    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    g_brdlg = nullptr;
}
#endif // GM_IS_SERVER

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        g_hwnd = hwnd;
        HFONT f = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
        HWND h;
        h = CreateWindowA("STATIC", "Kategori:", WS_VISIBLE | WS_CHILD,
            12, 15, 55, 18, hwnd, NULL, NULL, NULL);
        SendMessageA(h, WM_SETFONT, (WPARAM)f, TRUE);
        noerase_ctl(h); // v6: kontrol atas tanpa erase putih
        hCat = CreateWindowA("COMBOBOX", NULL,
            WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS | WS_VSCROLL,
            72, 11, 170, 200, hwnd, (HMENU)ID_CAT, NULL, NULL);
        SendMessageA(hCat, WM_SETFONT, (WPARAM)f, TRUE);
        noerase_ctl(hCat); // v6: kontrol atas tanpa erase putih
        // v33.5: owner-draw -> tinggi field + item daftar di-set eksplisit.
        SendMessageA(hCat, CB_SETITEMHEIGHT, (WPARAM)-1, (LPARAM)20);
        SendMessageA(hCat, CB_SETITEMHEIGHT, (WPARAM)0, (LPARAM)20);
        h = CreateWindowA("STATIC", "Cari Game:", WS_VISIBLE | WS_CHILD,
            252, 15, 65, 18, hwnd, NULL, NULL, NULL);
        SendMessageA(h, WM_SETFONT, (WPARAM)f, TRUE);
        noerase_ctl(h); // v6: kontrol atas tanpa erase putih
        // v33.6: Cari Game = RichEdit20A single-line (tanpa dropdown — Ade:
        // daftar kosong "ga kepake"). BUKAN EDIT biasa: WM_CTLCOLOREDIT
        // terbukti tidak mewarnai EDIT (field putih), EM_SETBKGNDCOLOR hanya
        // ada di RichEdit. Latar + teks diatur langsung via EM_SETBKGNDCOLOR
        // + EM_SETCHARFORMAT (di refresh_topbar_colors). EN_CHANGE perlu
        // EM_SETEVENTMASK ENM_CHANGE (RichEdit tidak kirim by default).
        // Tanpa panah dropdown, tanpa daftar. Ketik -> EN_CHANGE -> refilter.
        hSearch = CreateWindowA("RichEdit20A", NULL,
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
            322, 11, 200, 24, hwnd, (HMENU)ID_SEARCH, NULL, NULL);
        SendMessageA(hSearch, WM_SETFONT, (WPARAM)f, TRUE);
        noerase_ctl(hSearch); // v6: kontrol atas tanpa erase putih
        SendMessageA(hSearch, EM_SETEVENTMASK, 0, (LPARAM)ENM_CHANGE);
        h = CreateWindowA("STATIC", "Skin:", WS_VISIBLE | WS_CHILD,
            532, 15, 40, 18, hwnd, NULL, NULL, NULL);
        SendMessageA(h, WM_SETFONT, (WPARAM)f, TRUE);
        noerase_ctl(h); // v6: kontrol atas tanpa erase putih
        hSkin = CreateWindowA("COMBOBOX", NULL,
            WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS | WS_VSCROLL,
            577, 11, 110, 200, hwnd, (HMENU)ID_SKIN, NULL, NULL);
        SendMessageA(hSkin, WM_SETFONT, (WPARAM)f, TRUE);
        noerase_ctl(hSkin); // v6: kontrol atas tanpa erase putih
        // v33.5: owner-draw -> tinggi field + item daftar di-set eksplisit.
        SendMessageA(hSkin, CB_SETITEMHEIGHT, (WPARAM)-1, (LPARAM)20);
        SendMessageA(hSkin, CB_SETITEMHEIGHT, (WPARAM)0, (LPARAM)20);
        SendMessageA(hSkin, CB_ADDSTRING, 0, (LPARAM)"Gelap");
        SendMessageA(hSkin, CB_ADDSTRING, 0, (LPARAM)"Terang");
        SendMessageA(hSkin, CB_SETCURSEL, g_skin, 0);
        hLock = CreateWindowA("BUTTON", "Lock Screen",
            WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 697, 10, 100, 26, hwnd, (HMENU)ID_LOCK, NULL, NULL);
        SendMessageA(hLock, WM_SETFONT, (WPARAM)f, TRUE);
        noerase_ctl(hLock); // v6: tombol tanpa erase putih
        hReload = CreateWindowA("BUTTON", "Muat Ulang",
            WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 807, 10, 100, 26, hwnd, (HMENU)ID_RELOAD, NULL, NULL);
        SendMessageA(hReload, WM_SETFONT, (WPARAM)f, TRUE);
        noerase_ctl(hReload); // v6: tombol tanpa erase putih
        load_skin();
        SendMessageA(hSkin, CB_SETCURSEL, g_skin, 0);
        // v33.5: segarkan warna field/input sesudah skin dimuat (owner-draw).
        refresh_topbar_colors();
        DragAcceptFiles(hwnd, TRUE);
        // bar bawah: slider Perbesaran + tombol Pengaturan
        // (label "Perbesaran" + % dihapus per permintaan Ade 13:59)
        {
            HFONT bf = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
            hZoom = CreateWindowA(TRACKBAR_CLASSA, "",
                WS_VISIBLE | WS_CHILD | TBS_HORZ | TBS_AUTOTICKS,
                12, 600, 220, 20, hwnd, (HMENU)ID_ZOOM, NULL, NULL);
            SendMessageA(hZoom, TBM_SETRANGE, TRUE, MAKELPARAM(50, 200));
            noerase_ctl(hZoom); // v6: slider tanpa erase putih
            SendMessageA(hZoom, TBM_SETPOS, TRUE, g_zoom);
            SendMessageA(hZoom, TBM_SETPAGESIZE, 0, 10);
            SendMessageA(hZoom, TBM_SETLINESIZE, 0, 5);
            // tombol Pengaturan (buka dialog pengaturan terpisah)
            // v43: balik di client juga (isi terbatas 2 tab).
            hSet = CreateWindowA("BUTTON", "Pengaturan",
                WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 1000, 600, 100, 20, hwnd, (HMENU)ID_SET, NULL, NULL);
            SendMessageA(hSet, WM_SETFONT, (WPARAM)bf, TRUE);
        noerase_ctl(hSet); // v6: tombol tanpa erase putih
            // tombol Statistik (list game paling sering dimainin, cuma Ade)
            hStat = CreateWindowA("BUTTON", "Statistik",
                WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 1000, 600, 100, 20, hwnd, (HMENU)ID_STAT, NULL, NULL);
            SendMessageA(hStat, WM_SETFONT, (WPARAM)bf, TRUE);
        noerase_ctl(hStat); // v6: tombol tanpa erase putih
            // v33: tombol Antrean PC + Buku Utang (bar bawah)
            hQueue = CreateWindowA("BUTTON", "Antrean PC",
                WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 1000, 600, 100, 20, hwnd, (HMENU)ID_QUEUE, NULL, NULL);
            SendMessageA(hQueue, WM_SETFONT, (WPARAM)bf, TRUE);
        noerase_ctl(hQueue); // v6: tombol tanpa erase putih
            hUtang = CreateWindowA("BUTTON", "Tagihan",
                WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 1000, 600, 100, 20, hwnd, (HMENU)ID_UTANG, NULL, NULL);
            SendMessageA(hUtang, WM_SETFONT, (WPARAM)bf, TRUE);
        noerase_ctl(hUtang); // v6: tombol tanpa erase putih
            layout_bottom_bar();
        }
        prot_ensure_defaults();
        prot_load_config();
        prot_load_keywords();
#if GM_IS_CLIENT
        // v30 client: coba server dulu; kalau tidak terjangkau, fallback
        // ke database lokal seperti v29 (menu tetap jalan).
        if (!client_refresh_from_server()) {
            // v33: server mati -> tampilkan daftar terakhir dari cache;
            // cuma kalau tidak ada cache, jatuh ke DB lokal (kosong di client).
            if (!client_load_cache()) {
                g_cacheMode = false;
                // v33.4: cuma muat DB lokal kalau belum ada yang tampil sama
                // sekali — jangan timpa menu yang sedang tampil.
                if (g_games.empty()) {
                    db_open();
                    if (!g_db) {
                        MessageBoxA(hwnd, "Server tidak terjangkau dan games.db lokal tidak bisa dibuat.",
                                    "GameMenu+", MB_OK | MB_ICONWARNING);
                    }
                    db_load();
                }
            }
            g_remote = false;
            // v33: server tidak terjangkau — pakai setting terakhir dari cache
            client_load_server_cache();
            set_ready_msg();
        }
        // v33: terapkan setting server (atau cache) + kunci drive + antrean
        apply_drive_lock();
        // v33.14: ticker hanya pengumuman — kalau server tidak terjangkau,
        // ticker dibiarkan kosong (indikator OFFLINE ada di status bar).
        client_refresh_queue();
#else
        db_open();
        if (!g_db) {
            MessageBoxA(hwnd, "games.db tidak bisa dibuat di sebelah exe.",
                        "GameMenu+", MB_OK | MB_ICONWARNING);
        }
        db_load();
        queue_load(); // v33: baca antrian.txt ke memori
        utang_load(); // v33: baca utang.txt ke memori
        barang_load(); // v33: baca barang.txt ke memori
        akun_load(); // v33: baca akun.txt ke memori
        akun_pending_load(); // v33.30: baca akun_pending.txt ke memori
        server_refresh_ticker(); // v33: teks ticker awal (pengumuman)
        // listener TCP nyala sesudah DB kebuka (butuh g_db + g_dbDir)
        bool listenerOk = false;
        if (g_db) listenerOk = server_start_listener();
        set_ready_msg();
        if (g_db && !listenerOk)
            g_msg += " | Server TIDAK aktif (port dipakai?) — menu lokal tetap jalan.";
#endif
        fill_categories();
        refilter();
        SetTimer(hwnd, 1, 1000, NULL);
        SetTimer(hwnd, IDT_MONITOR, 3000, NULL); // v33: monitor 1-game + refresh antrean (3 dtk)
        SetTimer(hwnd, IDT_TICKER, 200, NULL); // v53: ticker 200 ms langkah 8px, kecepatan sama, paint separuh
        apply_close_lock();
        load_bg_image();
        load_sidebar(); // panel kiri (qris.png / harga.txt / pengumuman.txt)
        break;
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        int code = HIWORD(wParam);
        if (id == ID_CAT && code == CBN_DROPDOWN) {
            // v33 (Plus): dropdown dibuka = daftar kategori segar.
            // Server baca kategori.txt lagi; client ambil dari
            // server (bukan file lokal kosong). Tanpa restart.
#if GM_IS_CLIENT
            net_kategori_fetch();
#endif
            fill_categories();
        } else if (id == ID_CAT && code == CBN_SELCHANGE) {
            char buf[128];
            int sel = (int)SendMessageA(hCat, CB_GETCURSEL, 0, 0);
            SendMessageA(hCat, CB_GETLBTEXT, sel, (LPARAM)buf);
            g_cat = buf;
            refilter();
            invalidate_full(hwnd);
        } else if (id == ID_SEARCH && code == EN_CHANGE) {
            // v33.6: hSearch EDIT biasa -> ketikan memicu EN_CHANGE.
            // GetWindowTextA mengembalikan ketikan; refilter -> game ketemu.
            char buf[256];
            GetWindowTextA(hSearch, buf, sizeof(buf));
            g_search = buf;
            refilter();
            invalidate_full(hwnd);
        } else if (id == ID_SKIN && code == CBN_SELCHANGE) {
            g_skin = (int)SendMessageA(hSkin, CB_GETCURSEL, 0, 0);
            save_skin();
            apply_skin_to_window(hwnd); // v33.3: brush kontrol + title bar gelap ikut skin
        } else if (id == ID_LOCK) {
            if (MessageBoxA(hwnd, "Kunci PC sekarang?\nPC terkunci sampai ada yang login lagi.",
                            "Lock Screen", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                LockWorkStation();
            }
        } else if (id == ID_RELOAD) {
#if GM_IS_CLIENT
            // v30 client: coba server dulu (server yang tadinya mati bisa
            // saja sudah nyala); kalau tidak terjangkau, pakai DB lokal.
            if (!client_refresh_from_server()) {
                // v33: jangan timpa daftar yang sedang tampil dengan DB lokal
                // kosong — pakai cache daftar terakhir dari server dulu.
                if (!client_load_cache()) {
                    g_cacheMode = false;
                    // v33.4: jangan timpa menu yang sedang tampil dengan DB
                    // lokal (kosong di client) — cuma muat DB kalau belum ada
                    // yang tampil sama sekali.
                    if (g_games.empty()) {
                        if (!g_db) db_open();
                        db_load();
                    }
                }
                g_remote = false;
                load_sidebar();
                set_ready_msg();
                fill_categories();
                refilter();
                invalidate_full(hwnd);
            }
#else
            db_load();
            load_sidebar();
            set_ready_msg();
            fill_categories();
            refilter();
            invalidate_full(hwnd);
#endif
        } else if (id == ID_SET) {
#if GM_IS_CLIENT
            // v43: Pengaturan client terbatas, dikunci password
            // server kalau server memasang password.
            if (pw_prompt_client(hwnd) && settings_dialog(hwnd)) {
#else
            // tombol Pengaturan: kalau password sudah diatur, minta dulu
            if (pw_prompt(hwnd) && settings_dialog(hwnd)) {
#endif
                fill_categories(); refilter(); // v33 (Plus) kategori/barang baru langsung tampil
                // sinkronkan slider di bar bawah + skin
                SendMessageA(hZoom, TBM_SETPOS, TRUE, g_zoom);
                SendMessageA(hSkin, CB_SETCURSEL, g_skin, 0);
                apply_tile_size();
                apply_skin_to_window(hwnd); // v33.3: brush kontrol + title bar gelap ikut skin
                g_msg = "Pengaturan disimpan.";
                RECT rc; GetClientRect(hwnd, &rc);
                RECT sr = {0, rc.bottom - STATUS_H, rc.right, rc.bottom};
                InvalidateRect(hwnd, &sr, FALSE);
            }
        } else if (id == ID_STAT) {
            // lihat statistik bebas (tanpa password); yang pakai password cuma Reset di dalam dialog
            stats_dialog(hwnd);
        } else if (id == ID_QUEUE) {
            // v33: Antrean PC — client: gabung/lihat antrean; server: operator
            // (aksi sensitif di dalam dialog di-gate password masing-masing)
            queue_dialog(hwnd);
        } else if (id == ID_UTANG) {
            // v33: Buku Utang — client: login + form utang; server: tabel operator
            // (aksi sensitif di dalam dialog di-gate password masing-masing)
            utang_dialog(hwnd);
        }
        break;
    }
    case WM_DRAWITEM: { // v33.3: tombol owner-draw gelap (bar atas + bar bawah)
        LPDRAWITEMSTRUCT d = (LPDRAWITEMSTRUCT)lParam;
        if (d->CtlType == ODT_BUTTON &&
            (d->hwndItem == hLock || d->hwndItem == hReload || d->hwndItem == hSet ||
             d->hwndItem == hStat || d->hwndItem == hQueue || d->hwndItem == hUtang)) {
            draw_dark_button(d);
            return TRUE;
        }
        // v33.5: combobox owner-draw (field + daftar gelap, panah tetap sistem).
        // v33.6: hSearch bukan combo lagi (EDIT biasa) -> tidak di sini.
        if (d->CtlType == ODT_COMBOBOX &&
            (d->hwndItem == hCat || d->hwndItem == hSkin)) {
            draw_dark_combo_item(d);
            return TRUE;
        }
        break;
    }
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX: { // v33.3: edit + dropdown list gelap (Cari Game, Kategori, Skin)
        HDC hdc = (HDC)wParam;
        Pal P = g_skin ? palLight() : palDark();
        SetTextColor(hdc, RGB(P.nameTx.GetR(), P.nameTx.GetG(), P.nameTx.GetB()));
        SetBkColor(hdc, RGB(P.tile.GetR(), P.tile.GetG(), P.tile.GetB()));
        if (!g_hCtlBrush) update_ctl_brushes();
        return (LRESULT)g_hCtlBrush;
    }
    case WM_CTLCOLORSTATIC: { // v33.7: label pakai brush topbar OPAQUE (bukan HOLLOW_BRUSH —
        // transparan terbukti tidak jalan: label tampil PUTIH di screenshot Ade
        // 12:53 WIB). Latar label = warna topbar (nyatu dengan bar atas), teks headTx terang.
        HDC hdc = (HDC)wParam;
        HWND ctl = (HWND)lParam;
        Pal P = g_skin ? palLight() : palDark();
        if (ctl == hZoom) {
            SetBkColor(hdc, RGB(P.tile.GetR(), P.tile.GetG(), P.tile.GetB()));
            if (!g_hCtlBrush) update_ctl_brushes();
            return (LRESULT)g_hCtlBrush;
        }
        SetBkMode(hdc, OPAQUE);
        SetBkColor(hdc, RGB(P.topbar.GetR(), P.topbar.GetG(), P.topbar.GetB()));
        SetTextColor(hdc, RGB(P.headTx.GetR(), P.headTx.GetG(), P.headTx.GetB()));
        if (!g_hTopBrush) update_ctl_brushes();
        return (LRESULT)g_hTopBrush;
    }
    case WM_DROPFILES:
        on_drop((HDROP)wParam);
        break;
    case WM_ERASEBKGND:
        // jangan hapus background: buffer di on_paint sudah gambar semuanya.
        // Kalau dihapus dulu, bar atas/bawah kedip tiap scroll/repaint.
        // v12: ERASEBKGND berulang (4x di log DIAG sebelum paint 437ms)
        // tetap ditahan di jendela utama; frame cache yang tampil.
        return 1;
    case WM_PAINT:
        on_paint(hwnd);
        break;
    case WM_SIZE: {
        // v3 diagnosis kedip: catat minimize/restore/maximize ke
        // GameMenu.log (sekali per kejadian, bukan per paint).
        if (wParam == SIZE_MINIMIZED) {
            bool eksternal = !g_minTrigger[0];
            log_window_event("minimize");
            if (eksternal) {
                DWORD now = GetTickCount();
                g_extMinTicks[g_extMinIdx++ & 3] = now;
                int recent = 0;
                for (int i = 0; i < 4; i++)
                    if (g_extMinTicks[i] && now - g_extMinTicks[i] < 10000) recent++;
                if (recent >= 2) {
                    // minimize eksternal berulang = kedip; tampilkan lagi
                    snprintf(g_minTrigger, sizeof(g_minTrigger), "anti-kedip");
                    SetTimer(hwnd, IDT_ANTIFLAP, 300, NULL);
                }
            }
        }
        else if (wParam == SIZE_RESTORED) log_window_event("restore");
        else if (wParam == SIZE_MAXIMIZED) log_window_event("maximize");
        RECT rc; GetClientRect(hwnd, &rc);
        g_cols = grid_cols(rc.right);
        update_scroll();
        layout_bottom_bar();
        // v13: restore/minimize ukuran SAMA tidak mengotori frame —
        // paint berikutnya cukup blit frame cache (cache=1). Dulu
        // invalidate_full tanpa syarat bikin cache selalu miss dan
        // redraw penuh 63-578ms tiap aktivasi (log v12 Ade).
        static int s_prevClientW = 0, s_prevClientH = 0;
        if (wParam == SIZE_MINIMIZED) {
            // ukuran 0 saat minimize: jangan kotori, jangan simpan.
        } else if (rc.right == s_prevClientW && rc.bottom == s_prevClientH) {
            InvalidateRect(hwnd, NULL, FALSE);
        } else {
            s_prevClientW = rc.right; s_prevClientH = rc.bottom;
            invalidate_full(hwnd);
        }
        break;
    }
    case WM_HSCROLL: {
        if ((HWND)lParam == hZoom) {
            int pos = (int)SendMessageA(hZoom, TBM_GETPOS, 0, 0);
            if (pos < 50) pos = 50; if (pos > 200) pos = 200;
            if (pos != g_zoom) {
                g_zoom = pos;
                save_tampilan();
                apply_tile_size();
            }
        }
        break;
    }
    case WM_VSCROLL: {
        int pos = g_scroll;
        RECT rc; GetClientRect(hwnd, &rc);
        int areaH = grid_bottom(rc) - (TOP_H + 8);
        switch (LOWORD(wParam)) {
        case SB_LINEUP: pos -= 40; break;
        case SB_LINEDOWN: pos += 40; break;
        case SB_PAGEUP: pos -= areaH; break;
        case SB_PAGEDOWN: pos += areaH; break;
        case SB_THUMBTRACK: {
            SCROLLINFO si; si.cbSize = sizeof(si); si.fMask = SIF_TRACKPOS;
            GetScrollInfo(hwnd, SB_VERT, &si);
            pos = si.nTrackPos; break;
        }
        }
        int maxPos = grid_h() - areaH;
        if (maxPos < 0) maxPos = 0;
        if (pos < 0) pos = 0;
        if (pos > maxPos) pos = maxPos;
        if (pos != g_scroll) {
            g_scroll = pos; SetScrollPos(hwnd, SB_VERT, pos, TRUE);
            // v21: isi grid berubah posisi -> frame cache lama TIDAK valid.
            // Tanpa ini on_paint jalur cache (>50% client, frameDirty=0)
            // mem-blit frame lama dan return: di-scroll diam saja, tile
            // dobel/berbayang (video Ade 14 Des 00:16).
            g_frameDirty = true;
            // cuma area grid yang digambar ulang: bar atas/bawah diam, tidak kedip
            RECT gr = {0, TOP_H, rc.right, grid_bottom(rc)};
            InvalidateRect(hwnd, &gr, FALSE);
        }
        break;
    }
    case WM_MOUSEWHEEL: {
        int delta = (short)HIWORD(wParam);
        // v21: akumulasi delta kecil (wheel resolusi tinggi/touchpad
        // mengirim delta <120; delta/120 lama = 0 terus, tidak scroll).
        static int s_wheelAcc = 0;
        s_wheelAcc += delta;
        int steps = s_wheelAcc / 120;
        s_wheelAcc -= steps * 120;
        int pos = g_scroll - steps * 40;
        RECT rc; GetClientRect(hwnd, &rc);
        int areaH = grid_bottom(rc) - (TOP_H + 8);
        int maxPos = grid_h() - areaH;
        if (maxPos < 0) maxPos = 0;
        if (pos < 0) pos = 0;
        if (pos > maxPos) pos = maxPos;
        if (pos != g_scroll) {
            g_scroll = pos; SetScrollPos(hwnd, SB_VERT, pos, TRUE);
            g_frameDirty = true; // v21: frame cache lama tidak valid (lihat WM_VSCROLL)
            // cuma area grid yang digambar ulang: bar atas/bawah diam, tidak kedip
            RECT gr = {0, TOP_H, rc.right, grid_bottom(rc)};
            InvalidateRect(hwnd, &gr, FALSE);
        }
        break;
    }
    case WM_KEYDOWN: {
        // v21: PageUp/PageDown/Home/End/panah buat scroll grid.
        RECT rc; GetClientRect(hwnd, &rc);
        int areaH = grid_bottom(rc) - (TOP_H + 8);
        int pos = g_scroll;
        switch (wParam) {
        case VK_PRIOR: pos -= areaH; break;
        case VK_NEXT:  pos += areaH; break;
        case VK_HOME:  pos = 0; break;
        case VK_END:   pos = grid_h(); break;
        case VK_UP:    pos -= 40; break;
        case VK_DOWN:  pos += 40; break;
        default: return DefWindowProcA(hwnd, msg, wParam, lParam);
        }
        int maxPos = grid_h() - areaH;
        if (maxPos < 0) maxPos = 0;
        if (pos < 0) pos = 0;
        if (pos > maxPos) pos = maxPos;
        if (pos != g_scroll) {
            g_scroll = pos; SetScrollPos(hwnd, SB_VERT, pos, TRUE);
            g_frameDirty = true;
            RECT gr = {0, TOP_H, rc.right, grid_bottom(rc)};
            InvalidateRect(hwnd, &gr, FALSE);
        }
        break;
    }
    case WM_MOUSEMOVE: {
        int vi = hit_tile(LOWORD(lParam), HIWORD(lParam));
        if (vi != g_hover) {
            // v13: hover cuma invalidate tile lama+baru; paint sebagian
            // memperbarui buffer frame, jadi cache tetap benar. Dulu
            // invalidate_full bikin frame kotor tiap mouse lewat.
            RECT tr;
            if (tile_rect(g_hover, &tr)) InvalidateRect(hwnd, &tr, FALSE);
            g_hover = vi;
            if (tile_rect(g_hover, &tr)) InvalidateRect(hwnd, &tr, FALSE);
        }
        break;
    }
    case WM_LBUTTONDOWN: {
        {
            RECT tr = sidebar_toggle_rect();
            int mx = LOWORD(lParam), my = HIWORD(lParam);
            if (mx >= tr.left && mx < tr.right && my >= tr.top && my < tr.bottom) {
                g_sidebarOpen = !g_sidebarOpen;
#if GM_IS_CLIENT
                if (g_sidebarOpen) client_refresh_queue(); // v33.20: panel dari server, ambil terbaru
#else
                if (g_sidebarOpen) load_sidebar(); // baca ulang file (Ade habis edit)
#endif
                apply_tile_size(); // hitung ulang kolom + scroll + repaint
                break;
            }
        }
        int vi = hit_tile(LOWORD(lParam), HIWORD(lParam));
        if (vi >= 0 && vi < (int)g_view.size()) launch_game(&g_games[g_view[vi]]);
        break;
    }
    case WM_RBUTTONDOWN: {
#if GM_IS_CLIENT
        // v30 client: edit/hapus/ubah nama/kategori hanya bisa di server
        if (hit_tile(LOWORD(lParam), HIWORD(lParam)) >= 0) {
            g_msg = "Edit game hanya bisa di server.";
            RECT rc; GetClientRect(hwnd, &rc);
            RECT sr = {0, rc.bottom - STATUS_H, rc.right, rc.bottom};
            InvalidateRect(hwnd, &sr, FALSE);
        }
        break;
#else
        int vi = hit_tile(LOWORD(lParam), HIWORD(lParam));
        if (vi >= 0 && vi < (int)g_view.size()) {
            Game& gm = g_games[g_view[vi]];
            HMENU menu = CreatePopupMenu();
            AppendMenuA(menu, MF_STRING, IDM_EDIT, "Edit Game...");
            AppendMenuA(menu, MF_SEPARATOR, 0, NULL);
            AppendMenuA(menu, MF_STRING, IDM_RENAME, "Ubah Nama");
            AppendMenuA(menu, MF_STRING, IDM_CAT, "Ubah Kategori");
            AppendMenuA(menu, MF_SEPARATOR, 0, NULL);
            AppendMenuA(menu, MF_STRING, IDM_DELETE, "Hapus Game");
            POINT pt = {LOWORD(lParam), HIWORD(lParam)};
            ClientToScreen(hwnd, &pt);
            int cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_TOPALIGN,
                                     pt.x, pt.y, 0, hwnd, NULL);
            DestroyMenu(menu);
            if (cmd == IDM_DELETE) {
                char q[300];
                snprintf(q, sizeof(q), "Hapus \"%s\" dari menu?", gm.name.c_str());
                if (MessageBoxA(hwnd, q, "Hapus Game", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                    if (db_delete(gm.id)) {
                        db_load(); set_ready_msg(); fill_categories(); refilter();
                        g_msg = "Game dihapus.";
                        invalidate_full(hwnd);
                    }
                }
            } else if (cmd == IDM_EDIT) {
                Game edited = gm;
                if (edit_dialog(hwnd, edited)) {
                    if (db_update_full(edited)) {
                        db_load(); fill_categories(); refilter();
                        g_msg = "Game disimpan.";
                        invalidate_full(hwnd);
                    } else {
                        MessageBoxA(hwnd, "Gagal menyimpan ke database.", "Edit Game", MB_OK | MB_ICONWARNING);
                    }
                }
            } else if (cmd == IDM_RENAME) {
                std::string out;
                if (input_dialog(hwnd, "Ubah Nama", "Nama baru:", gm.name, out) && !out.empty()) {
                    if (db_update_field(gm.id, "name", out.c_str())) {
                        db_load(); fill_categories(); refilter();
                        g_msg = "Nama diubah.";
                        invalidate_full(hwnd);
                    }
                }
            } else if (cmd == IDM_CAT) {
                std::string out;
                if (input_dialog(hwnd, "Ubah Kategori", "Kategori baru:", gm.cat, out) && !out.empty()) {
                    if (db_update_field(gm.id, "category", out.c_str())) {
                        db_load(); fill_categories(); refilter();
                        g_msg = "Kategori diubah.";
                        invalidate_full(hwnd);
                    }
                }
            }
        }
        break;
#endif // GM_IS_CLIENT (klik kanan edit hanya server)
    }
    case WM_APP + 41:
        snprintf(g_minTrigger, sizeof(g_minTrigger), "instance-kedua");
        if (!IsIconic(hwnd)) log_window_event("restore");
        break;
    case WM_APP + 44: // v40/v42 MAKSIMAL= dari server/cache, di UI thread
        if (g_maksimal && !IsZoomed(hwnd)) force_maximize(hwnd, "dari-server");
        else if (!g_maksimal) force_restore_normal(hwnd, "dari-server");
        break;
#if GM_IS_CLIENT
    case WM_APP + 42: // v8: hasil refresh latar siap, apply di UI thread
        client_refresh_apply((RefreshResult*)lParam);
        if (g_qdlg && g_qdlg->hList) queue_fill_list(g_qdlg->hList);
        break;
    case WM_APP + 43: { // v8: hasil laporan PLAYED latar
        PlayedResult* pr = (PlayedResult*)lParam;
        if (pr) {
            if (pr->plays >= 0) {
                for (auto& gm : g_games) if (gm.id == pr->id) gm.plays = pr->plays;
            } else {
                char mb[640];
                snprintf(mb, sizeof(mb),
                    "Menjalankan: %s — statistik tidak terkirim (server tidak terjangkau).",
                    pr->name.c_str());
                g_msg = mb;
                RECT rc; GetClientRect(hwnd, &rc);
                RECT sr = {0, rc.bottom - STATUS_H, rc.right, rc.bottom};
                InvalidateRect(hwnd, &sr, FALSE);
            }
            delete pr;
        }
        break;
    }
#endif
    case WM_SYSCOMMAND:
        if ((wParam & 0xFFF0) == SC_MINIMIZE)
            snprintf(g_minTrigger, sizeof(g_minTrigger), "user-minimize");
        else if ((wParam & 0xFFF0) == SC_RESTORE)
            snprintf(g_minTrigger, sizeof(g_minTrigger), "user-restore");
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    case WM_TIMER:
        if (wParam == IDT_MAXIMIZE) {
            KillTimer(hwnd, IDT_MAXIMIZE);
            // v38: jaring pengaman startup (shell/shortcut nShow atau
            // program lain bisa me-restore sesaat sesudah buka).
            if (g_maksimal && !IsZoomed(hwnd)) force_maximize(hwnd, "startup-timer");
        } else if (wParam == IDT_ANTIFLAP) {
            KillTimer(hwnd, IDT_ANTIFLAP);
            if (IsIconic(hwnd)) ShowWindow(hwnd, SW_RESTORE);
        } else if (wParam == 1) {
            prot_scan_once();
            RECT rc; GetClientRect(hwnd, &rc);
            RECT sr = {0, rc.bottom - STATUS_H, rc.right, rc.bottom};
            InvalidateRect(hwnd, &sr, FALSE);
        } else if (wParam == IDT_MONITOR) {
            // v33: monitor 1-game (bersihkan state kalau game sudah tutup)
            // + pasang ulang kunci drive (Deep Freeze / program lain bisa hapus)
            // + refresh antrean berkala (client: tiap ~30 dtk = tiap 10x tick)
            scan_running_game();
#if GM_IS_CLIENT
            guard_one_game(); // v33.55: penjaga 1-game (bukan cuma lewat GameMenu)
#endif
            apply_drive_lock(); // murah: cuma tulis kalau nilai berubah
#if GM_IS_CLIENT
            static int monTick = 0;
            if (++monTick >= 10) {
                monTick = 0;
                // v8: refresh jalan di thread latar (termasuk kirim
                // antrean utang offline); hasil apply via WM_APP+42.
                client_refresh_queue();
            }
#else
            server_refresh_ticker(); // server: teks ticker dari pengumuman
#endif
        } else if (wParam == IDT_TICKER) {
            // v33: geser ticker (marquee kanan-ke-kiri, periodik biar mulus:
            // offset dibungkus per (lebar teks + celah), jadi tidak ada lompatan)
            if (g_tickerOn && !g_tickerText.empty() && g_tickerW > 0) {
                g_tickerOff += 8; // v53: 8px/200ms = kecepatan sama
                int period = g_tickerW + 60;
                if (g_tickerOff >= period) g_tickerOff -= period;
                RECT rc; GetClientRect(hwnd, &rc);
                RECT tr = {0, rc.bottom - STATUS_H - BOTTOM_H - ticker_h(), rc.right, rc.bottom - STATUS_H - BOTTOM_H};
                InvalidateRect(hwnd, &tr, FALSE);
            }
        }
        break;
    // v33.8: handler title bar custom DICABUT (NCCALCSIZE / NCPAINT / NCHITTEST /
    // NCMOUSEMOVE / NCMOUSELEAVE / NCLBUTTONDOWN / UP / NCACTIVATE / SETTEXT /
    // SETICON custom) - semuanya kembali ke DefWindowProc (title bar standar
    // DWM, gelap). Lihat CreateWindow (WS_CAPTION) + apply_window_dark_mode.
    case WM_GETMINMAXINFO: {
        MINMAXINFO* m = (MINMAXINFO*)lParam;
        m->ptMinTrackSize.x = 900;
        m->ptMinTrackSize.y = 500;
        break;
    }
    case WM_CLOSE:
        // kalau dikunci (tutup=0), tombol X / Alt+F4 / tutup dari taskbar ditolak;
        // v31: tutup programatik (g_forceClose, auto-close sesudah game dibuka)
        // melewati kunci — kunci hanya memblokir user, bukan program.
        if (!can_close_effective() && !g_forceClose) {
            MessageBoxA(hwnd, "GameMenu dikunci, tidak bisa ditutup.\nBuka Pengaturan (butuh password) buat izinkan penutupan.",
                "GameMenu", MB_OK | MB_ICONINFORMATION);
            return 0;
        }
        DestroyWindow(hwnd);
        break;
    case WM_DESTROY:
        KillTimer(hwnd, 1);
        KillTimer(hwnd, IDT_MONITOR);
        KillTimer(hwnd, IDT_TICKER);
#if GM_IS_SERVER
        // v30: matikan listener dulu, lalu kunci DB sebelum ditutup —
        // thread koneksi yang kebetulan sedang UPDATE plays selesai dulu
        // (kuncinya cuma dipegang sepersekian detik), baru sqlite3_close.
        // Thread koneksi yang masih hidup sesudahnya aman: db_bump_plays
        // cek g_db==nullptr dan balas ERR (tidak menyentuh handle tertutup).
        server_stop_listener();
#endif
        free_bitmaps();
        {
            DbLock _lock;
            if (g_db) { sqlite3_close(g_db); g_db = nullptr; }
        }
        GdiplusShutdown(g_gdiToken);
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}

/* GABUNGAN GameMenu + Chat (13 Des 2026): modul chat (ChatGabung.c,
 * salinan ChatClient v14.13) jalan sebagai thread di proses yang sama.
 * Semua perilaku/topologi/tampilan GameMenu + chat mengikuti yang lama
 * persis; gabungan hanya menyatukan dua program jadi satu exe. */
extern "C" void ChatGabungStart(HINSTANCE hInst, int isServer);

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmd, int nShow) {
    (void)hPrev; (void)lpCmd;
    GetModuleFileNameA(NULL, g_exeDir, sizeof(g_exeDir));
    char* slash = strrchr(g_exeDir, '\\');
    if (slash) *slash = 0;
    // v53 audit v52: TIDAK ada unlock startup (dulu jalan sebelum
    // cek single-instance: instance kedua membuka semua kunci +
    // dekripsi telegram lalu keluar tanpa relock). Semua bacaan
    // file terkunci lewat cfg_fopen_baca / ReadTextFileW chat.
    data_migrate_files(); // v33.45: pindahkan config/data lama ke Data\ sebelum dibaca (server + client)
    cfg_pulih_terbaik(); // v50: sekali saja (marker), kunci hilang saja
    load_tampilan();
    // v54 B5: maksimal_sinkron_disk TIDAK di sini lagi (dulu
    // sebelum mutex single-instance: instance kedua bisa
    // memicu unlock/relock maksimal lalu keluar). Dipindah
    // ke sesudah cek mutex di bawah.
    update_display_title(); // v33.45: judul tampil + versi (FindWindow + CreateWindow pakai ini)
    // v33.44: single-instance — satu Server / satu Client saja. Instance kedua
    // membawa jendela yang sudah jalan ke depan lalu keluar; Server + Client
    // tetap bisa jalan bareng (mutex beda). Gagal buat mutex = fail-open.
    {
        const char* mutexName =
#if GM_IS_SERVER
            "GameMenuJinkNet3_Server";
#else
            "GameMenuJinkNet3_Client";
#endif
        // v3 anti-kedip: DUA mutex — lokal (nama sama GameMenu lama, biar
        // lama+baru tidak jalan bareng di sesi yang sama) + Global\
        // (lintas sesi: instance di sesi user lain / admin tidak membuka
        // jendela kedua yang rebutan layar). Klik kedua cukup membawa
        // jendela yang sudah jalan ke depan lalu keluar.
        char globalName[96];
        snprintf(globalName, sizeof(globalName), "Global\\%s", mutexName);
        HANDLE hMutex = CreateMutexA(NULL, FALSE, mutexName);
        bool already = (hMutex && GetLastError() == ERROR_ALREADY_EXISTS);
        HANDLE hMutexG = CreateMutexA(NULL, FALSE, globalName);
        if (hMutexG && GetLastError() == ERROR_ALREADY_EXISTS) already = true;
        if (already) {
            HWND hOld = FindWindowA("GameMenuJinkNet3", g_displayTitle.c_str());
            if (!hOld) hOld = FindWindowA("GameMenuJinkNet3", NULL);
            if (hOld) {
                PostMessageA(hOld, WM_APP + 41, 0, 0); // v4: log pemicu=instance-kedua di proses lama
                if (IsIconic(hOld)) ShowWindow(hOld, SW_RESTORE);
                if (g_maksimal && !IsZoomed(hOld)) force_maximize(hOld, "instance-kedua"); // v38
                SetForegroundWindow(hOld);
            }
            if (hMutex) CloseHandle(hMutex);
            if (hMutexG) CloseHandle(hMutexG);
            return 0;
        }
        // Mutex NULL (gagal buat, mis. Global tanpa hak) = fail-open.
        // Handle sengaja tidak di-close (dipegang selama proses hidup).
    }
    maksimal_sinkron_disk("startup"); // v54 B5: sesudah mutex, instance kedua sudah keluar di atas
    // v30: kunci DB (dipakai semua thread) + WinSock (dipakai server dan client).
    // Kalau WSAStartup gagal, jaringan tidak jalan tapi menu tetap jalan:
    // socket() di server_start_listener / net_connect_timeout langsung gagal,
    // jadi server jadi menu lokal biasa dan client langsung fallback ke DB lokal.
    InitializeCriticalSection(&g_dbCs);
    InitializeCriticalSection(&g_queueCs); // v33: antrean (thread koneksi + UI)
    InitializeCriticalSection(&g_utangCs); // v33: buku utang (thread koneksi + UI)
    InitializeCriticalSection(&g_barangCs); // v33: daftar barang
    InitializeCriticalSection(&g_akunCs); // v33: akun pelanggan
    InitializeCriticalSection(&g_except1Cs); // v33.18: pengecualian 1-game
    InitializeCriticalSection(&g_gameexeCs); // v33.57: daftar proses game
#if GM_IS_SERVER
    except1_ensure_default(); // v33.18: buat kecuali-1game.txt (Discord, Discord.exe) kalau belum ada
    except1_load(); // v33.18: muat daftar pengecualian 1-game server
    gameexe_ensure_default(); // v33.57: buat daftar-game.txt (46 nama) kalau belum ada
    gameexe_load(); // v33.57: muat daftar proses game server
#endif
    WSADATA wsa;
    bool wsaOk = (WSAStartup(MAKEWORD(2, 2), &wsa) == 0);
    INITCOMMONCONTROLSEX icc = {sizeof(icc), ICC_BAR_CLASSES | ICC_LISTVIEW_CLASSES | ICC_TAB_CLASSES}; // ListView (utang/akun/barang/statistik) + tab control dialog Pengaturan
    InitCommonControlsEx(&icc);
    // v33.6: daftarkan kelas RichEdit20A (buat Cari Game) — Riched20.dll bawaan Windows.
    LoadLibraryA("Riched20.dll");
    GdiplusStartupInput gsi;
    GdiplusStartup(&g_gdiToken, &gsi, NULL);
    // v33.5: logo.ico di sebelah exe (kalau ada) menggantikan icon embedded.
    // Ade cukup timpa logo.ico + restart. Kalau tidak ada / rusak -> fallback
    // ke resource embedded (icon 1, jn-logo-baru.ico).
    HICON hLogoBig = NULL, hLogoSmall = NULL;
    {
        char logoPath[MAX_PATH];
        snprintf(logoPath, sizeof(logoPath), "%s\\logo.ico", g_exeDir);
        hLogoBig = (HICON)LoadImageA(NULL, logoPath, IMAGE_ICON, 32, 32, LR_LOADFROMFILE);
        hLogoSmall = (HICON)LoadImageA(NULL, logoPath, IMAGE_ICON, 16, 16, LR_LOADFROMFILE);
        // kalau cuma satu ukuran yang ke-load, pakai yang ada buat keduanya.
        if (hLogoBig && !hLogoSmall) hLogoSmall = hLogoBig;
        if (hLogoSmall && !hLogoBig) hLogoBig = hLogoSmall;
    }
    HICON hEmbIcon = LoadIcon(hInst, MAKEINTRESOURCE(1));
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    // v33.3: icon jendela (BUG LAMA: tidak pernah di-set -> icon tidak muncul di title bar)
    // WNDCLASSA tidak punya hIconSm; hIcon dipakai buat besar + kecil.
    // v33.5: logo.ico (kalau ada) menggantikan icon embedded.
    wc.hIcon = hLogoBig ? hLogoBig : hEmbIcon;
    // v5 anti-putih: brush class dulu COLOR_BTNFACE (terang) — pas
    // restore, sebelum WM_PAINT sempat jalan, Windows/DWM mengisi
    // jendela pakai brush ini = layar putih. Sekarang brush gelap
    // sama warna bg skin gelap (26,30,38); WM_ERASEBKGND tetap
    // return 1, jadi brush ini hanya jaring pengaman tampilan awal.
    wc.hbrBackground = CreateSolidBrush(RGB(26, 30, 38));
    wc.lpszClassName = "GameMenuJinkNet3";
    RegisterClassA(&wc);
    // v33.8: KEMBALI ke title bar standar Windows (WS_CAPTION). Custom title bar
    // v33.5 terbukti tidak tampil di mesin Ade: DWM Win10/11 menimpa gambar
    // WM_NCPAINT, strip atas tetap PUTIH (255,255,255) - screenshot 26 Nov
    // 13:22 WIB. Title bar standar digelapkan DWM (apply_window_dark_mode:
    // IMMERSIVE_DARK_MODE + CAPTION_COLOR 18,22,30 - cara v33.3 yang sudah
    // terbukti jalan di mesin Ade). Patch tile di belakang logo+judul HILANG
    // (korban fallback - yang penting title bar GELAP, bukan putih). Icon
    // (wc.hIcon + WM_SETICON, perbaikan v33.3) + judul (g_judul) tetap tampil
    // di title bar standar. Drag + tombol min/max/close + resize kembali
    // ditangani Windows (DefWindowProc) - tidak ada lagi handler custom.
    // Judul dari g_displayTitle (g_judul + " [v33.47]").
    // v8: WS_EX_COMPOSITED v7 DICABUT — di PC client Ade bikin jendela
    // Not Responding (18:32 WIB). Balik ke basis v6 untuk jalur ini;
    // kedip gelap lebih baik daripada hang. Blocking UI thread yang
    // bikin paint lambat diperbaiki terpisah (refresh jaringan +
    // laporan PLAYED pindah ke thread latar).
    HWND hwnd = CreateWindowExA(0, "GameMenuJinkNet3", g_displayTitle.c_str(),
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_VSCROLL | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | (g_maksimal ? WS_MAXIMIZE : 0),
        CW_USEDEFAULT, CW_USEDEFAULT, 1120, 680, NULL, NULL, hInst, NULL);
    // v33.3: pasang icon besar + kecil eksplisit (title bar + taskbar/Alt-Tab)
    // v33.5: logo.ico (kalau ada) menggantikan icon embedded.
    SendMessageA(hwnd, WM_SETICON, ICON_BIG, (LPARAM)(hLogoBig ? hLogoBig : hEmbIcon));
    SendMessageA(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)(hLogoSmall ? hLogoSmall : hEmbIcon));
    update_ctl_brushes(); // v33.3: brush kontrol ikut skin
    apply_window_dark_mode(hwnd); // v33.3: title bar + scrollbar gelap ikut skin
    ShowWindow(hwnd, g_maksimal ? SW_SHOWMAXIMIZED : nShow); // v37 WS_MAXIMIZE + SHOWMAXIMIZED
    if (g_maksimal) force_maximize(hwnd, "startup"); // v38 paksa+verifikasi+log
    UpdateWindow(hwnd);
    if (g_maksimal) SetTimer(hwnd, IDT_MAXIMIZE, 600, NULL); // v38 cek ulang 600ms
    { char buf[256];
      snprintf(buf, sizeof(buf), "versi=%s maksimal=%d zoomed=%d judul=%s",
               GM_VERSION, g_maksimal, IsZoomed(hwnd) ? 1 : 0, g_displayTitle.c_str());
      log_launch("START", buf, 0); }
    /* GABUNGAN: nyalakan modul chat (server: poll Telegram + HTTP inbox
     * 18900 + /utang; client: tombol chat + jendela chat + Panggil
     * Operator + pop-up /semua), persis program chat lama. */
#if GM_IS_CLIENT
    // v44: config client (Data\ + sebelah exe: tampilan, proteksi,
    // kata-blokir, skin, server/nama-pc, chat-onoff, dll) dikunci
    // otomatis tiap client start seperti Kunci File server
    // (hidden+system+readonly+NTFS deny; cache hidden saja).
    // Program tetap baca normal; simpan sendiri unlock/relock.
    // Backup config sekali saat pertama kali terkunci.
    cfg_lock_apply(true, !cfg_is_locked());
#endif
    ChatGabungStart(hInst, GM_IS_SERVER ? 1 : 0);
    MSG m;
    while (GetMessageA(&m, NULL, 0, 0)) {
        // v21: WM_MOUSEWHEEL dikirim Windows ke jendela FOKUS, bukan
        // yang di bawah kursor. Kalau fokus lagi di kotak Cari Game /
        // combobox kategori / tombol bawah, wheel tidak pernah sampai
        // WndProc -> grid diam saja pas di-scroll. Teruskan ke jendela
        // utama, kecuali kontrol yang scroll sendiri.
        if (m.message == WM_MOUSEWHEEL && m.hwnd && m.hwnd != hwnd && IsChild(hwnd, m.hwnd)) {
            char cls[64] = ""; GetClassNameA(m.hwnd, cls, sizeof(cls));
            bool own = (_stricmp(cls, "ListBox") == 0);
            if (!own && _stricmp(cls, "Edit") == 0)
                own = (GetWindowLongA(m.hwnd, GWL_STYLE) & ES_MULTILINE) != 0;
            if (!own) { SendMessageA(hwnd, WM_MOUSEWHEEL, m.wParam, m.lParam); continue; }
        }
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    if (wsaOk) WSACleanup();
    DeleteCriticalSection(&g_dbCs);
    DeleteCriticalSection(&g_queueCs);
    DeleteCriticalSection(&g_utangCs);
    DeleteCriticalSection(&g_barangCs);
    DeleteCriticalSection(&g_akunCs);
    DeleteCriticalSection(&g_except1Cs); // v33.18
    DeleteCriticalSection(&g_gameexeCs); // v33.57
    return (int)m.wParam;
}
