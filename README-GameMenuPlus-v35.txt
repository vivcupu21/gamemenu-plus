GameMenu+ v35
================================================================

BARU v35:
- Hapus barang/lambang di server sekarang BENERAN hilang di
  client. Kemarin Ade hapus Jus di server, Simpan, Muat Ulang
  di client, Jus masih ada di dropdown Barang. Sekarang hapus
  di daftar lambang tab Tagihan (atau dialog Daftar Barang),
  Simpan, Muat Ulang di client: Jus hilang. Tidak usah restart.
- Daftar lambang baca gabungan lengkap: nama yang masih ada
  di barang.txt ikut tampil lagi (Billing/Jajanan tidak hilang
  lagi dari kotak). Yang tidak lo hapus tidak hilang; yang
  lo hapus sengaja saja yang hilang, server + client.
- Muat Ulang client lebih cepat: timeout jaringan LAN pendek
  dan jelas, cover lama dipakai ulang (tidak decode ulang
  semua poster tiap Muat Ulang).
TES: server Pengaturan > Tagihan hapus baris Jus, Simpan.
Client form Tagihan > Muat Ulang, cek Jus hilang dari dropdown
Barang. Buka Pengaturan > Tagihan lagi cek Billing/Jajanan/
Es/Kopi lengkap. Tambah Jus lagi, Simpan, Muat Ulang client,
cek Jus muncul lagi.

BARU v34:
- Tambah baris baru di daftar lambang tab Tagihan sekarang
  BENERAN tersimpan. Kemarin Ade nambah Jus, Simpan, buka
  lagi Jus hilang. Sekarang tambah Jus (pakai = atau tanpa
  =, mis. Jus=emoji), Simpan, buka lagi tetap ada.
- Billing lama tidak hilang lagi, selalu ada di daftar
  lambang + pilihan Barang.
- Nama lambang lama+baru digabung, yang dobel dibuang satu.
TES: Pengaturan > Tagihan > tambah baris Jus=emoji di daftar
lambang, Simpan, buka Pengaturan lagi cek Jus + Billing ada.
Buka form Tagihan cek Jus ada di dropdown Barang, kirim
/utang cek lambang Jus kepakai.

BARU v33:
- Barang baru dari daftar lambang tab Tagihan (mis. Kopi=emoji)
  sekarang BENERAN masuk dropdown Barang form Tagihan server
  DAN client sesudah Simpan, tanpa restart. Dulu gabungan cuma
  sekali pas Simpan menulis barang.txt; kalau kelewat, Kopi
  tidak muncul. Sekarang nama lambang selalu ikut tiap daftar
  barang dibaca, dropdown client ambil terbaru dari server
  tiap dibuka + tombol Muat Ulang.
- Kategori pilihan dari Pengaturan server sekarang terkirim ke
  client. Dulu client cuma baca kategori.txt lokal yang kosong,
  jadi dropdown kategori client cuma All/Online/Offline +
  kategori game. Sekarang client ambil kategori dari server
  pas nyala, refresh berkala, Muat Ulang, dan tiap dropdown
  kategori dibuka. Sesudah Simpan di server, client ikut
  tanpa restart.
TES: server Pengaturan > Tagihan tambah Kopi=emoji, Simpan.
Buka form Tagihan server + client, cek Kopi ada di dropdown
Barang. Tambah kategori pilihan di tab Database, Simpan,
cek dropdown kategori menu utama server + client ada
kategori barunya.

BARU v32:
- Label petunjuk "Akun: tombol Kelola Akun di Tagihan."
  di Pengaturan tab Database DIHAPUS (tidak usah).
  Info Daftar game dilebarkan penuh, layout tab Database
  rapi, tidak ada ruang kosong bekas label.
TES: Pengaturan > Database, cek label petunjuk akun sudah
tidak ada, info Daftar game + Folder covers + Kategori
rapi tidak bertumpuk.


BARU v30:
- Kata blokir sekarang SATU daftar di Pengaturan tab
  Proteksi. Dulu ada dua kotak (Kata blokir + Kata blokir
  tambahan), sekarang digabung jadi satu kotak. Isi dua
  file lama otomatis digabung, yang dobel dibuang satu.
  Mau nambah kata tinggal tambah baris di kotak itu,
  terus Simpan. Sesudah Simpan file-nya tinggal satu
  (kata-blokir.txt), file tambahan lama dihapus sendiri.
- Impor txt / Ekspor txt kata blokir tetap ada, satu
  pasang tombol di bawah kotaknya.
TES: Pengaturan > Proteksi, cek kotak kata blokir cuma
satu dan isinya gabungan daftar lama + tambahan. Tambah
satu kata tes, Simpan, buka lagi cek kata tes tetap ada.
Hapus kata tes, Simpan lagi.


BARU v29:
- Form Akun pelanggan + Persetujuan akun baru di Pengaturan
  tab Database DIHAPUS. Itu dobel dengan dialog Kelola Akun
  Pelanggan. Akun pelanggan sekarang cukup satu tempat:
  tombol Kelola Akun di jendela Tagihan (server). Di situ
  tambah akun, reset password, aktif/nonaktif, hapus, dan
  setujui/tolak akun baru tetap bisa semua.
- Tab Database dirapikan sesudahnya: Folder covers naik ke
  atas, kotak Kategori game lebih tinggi jadi lebih banyak
  baris kelihatan, pilihan kategori baku tetap di kanan.
TES: Pengaturan > Database, cek form akun + persetujuan
sudah tidak ada, folder covers + kategori rapi. Buka jendela
Tagihan > Kelola Akun, cek daftar akun tampil, tambah akun
tes, reset password, hapus lagi. Akun baru dari client
tetap disetujui/ditolak dari Kelola Akun.


BARU v28:
- Tab Proteksi kemarin tumpang tindih: baris Redirect menimpa
  checkbox Kunci drive + kotak Huruf. Sekarang dirapikan:
  Keamanan Game (Cuma 1 game, Kunci drive, Huruf) di atas,
  Redirect di bawahnya, lalu Matikan browser, lalu Proteksi
  file config. Tidak ada yang bertumpuk lagi.
- Semua tab Pengaturan diaudit koordinatnya satu-satu, yang
  ketemu kurang dibenerin sekalian: label "(kosong = tetap)"
  tab Database tidak menimpa checkbox Aktif lagi, label
  Kategori + Token Telegram + catatan kunci file dipendekkan
  biar tidak kepotong, tepi kanan tab Jaringan/Tagihan tidak
  kepotong scrollbar lagi.
- Tab Umum: daftar game 1-game + pengecualian naik mengisi
  celah kosong, kotaknya lebih tinggi jadi lebih banyak baris
  kelihatan.
TES: Pengaturan > Proteksi, cek Keamanan Game, Redirect,
Matikan browser, Proteksi file rapi tidak bertumpuk. Buka
semua tab satu-satu, cek tidak ada tulisan kepotong/bertumpuk
di scaling 125%. Ubah Huruf drive + Redirect, Simpan, buka
lagi cek kesimpen.


BARU v27:
- Daftar game 1-game + pengecualian di tab Umum kemarin tampil
  nyatu satu baris susah dibaca, sekarang diperbaiki: satu exe
  tampil satu baris, font monospace (Consolas) lebih terbaca,
  bisa scroll ke bawah dan ke samping.
- Kotak daftar lain yang semacam sekalian diperbaiki sama:
  kata blokir + tambahan (tab Proteksi), kategori game (tab
  Database), mapping nama PC (tab Jaringan), isi HARGA /
  PENGUMUMAN (tab Panel Kiri), daftar lambang (tab Tagihan).
TES: Pengaturan > Umum, cek daftar game 1-game tampil satu
exe satu baris, scroll ke bawah. Buka tab Proteksi, Database,
Jaringan, Panel Kiri, Tagihan, cek daftarnya rapi satu baris
per isi. Ubah satu baris, Simpan, buka Pengaturan lagi, cek
tetap rapi dan kesimpen.


BARU v26:
- Kotak Barang Tagihan di tab Database DIHAPUS. Daftar barang/
  lambang cukup di tab Tagihan saja. Tab Database sekarang
  Akun pelanggan di kiri, Persetujuan akun baru di kanan,
  lebih lebar dan rapi.
- Nama barang baru yang lo tulis di daftar lambang tab Tagihan
  (mis. Kopi=emoji) langsung ikut masuk daftar barang pas
  Simpan, jadi muncul di pilihan barang form Tagihan. Daftar
  barang lama tidak hilang.
- Kata blokir sekarang bisa upload file Notepad: di tab
  Proteksi ada tombol Impor txt + Ekspor txt di bawah kotak
  Kata blokir dan Kata blokir tambahan. Formatnya satu kata
  per baris. Impor menggabung ke daftar yang sudah ada, kata
  dobel dilewati. Sesudah impor klik Simpan Pengaturan.
- Tombol Impor txt + Ekspor txt yang sama juga ada buat:
  daftar game 1-game + pengecualian (tab Umum), kategori game
  (tab Database), mapping nama PC (tab Jaringan), lambang
  barang (tab Tagihan). Satu isi per baris.
TES: Pengaturan > Database cek kotak Barang sudah tidak ada,
akun kiri persetujuan kanan rapi. Proteksi > Impor txt pilih
file notepad isi kata blokir, cek nambah + dobel dilewati,
Simpan. Tagihan > tambah Kopi=emoji di daftar lambang,
Simpan, cek Kopi muncul di pilihan barang form Tagihan.


BARU v25:
- Tab Tagihan yang kemarin rusak berbayang / tumpang tindih
  sesudah di-scroll sekarang diperbaiki. Grid emoji 111 tombol
  di bawah tab dihapus, diganti satu tombol
  "Pilih emoji lambang..." yang membuka popup emoji 111
  (bisa scroll di popup). Tab Tagihan sekarang muat sekali
  tampil, tidak perlu scroll dialog lagi.
- Cara pakai lambang barang: klik di daftar lambang (mis. di
  belakang Kopi=), klik "Pilih emoji lambang...", klik emoji
  di popup, emoji langsung masuk di situ, lalu Simpan.
- Ikon orang/kalender/komputer/barang lain tetap pakai tombol
  Pilih di sebelah kotaknya, sekarang tidak kepotong kanan.
- Scroll dialog Pengaturan + popup emoji repaint-nya
  dibersihkan, tidak berbayang lagi.
TES: Pengaturan > Tagihan, cek semua kontrol tampil rapi
sekali lihat, tombol Pilih kanan utuh. Klik belakang Kopi=,
klik Pilih emoji lambang, pilih emoji, cek masuk, Simpan,
kirim /utang. Scroll popup emoji ke bawah, cek tidak
berbayang. Buka tab lain satu-satu, cek rapi.

BARU v24:

BARU v24:
- Tiap kotak Ikon orang / Ikon kalender / Ikon komputer /
  Ikon barang lain sekarang ada tombol Pilih di sebelahnya.
  Klik Pilih -> popup emoji -> klik emoji -> isi kotak itu
  langsung diganti emoji pilihan, popup tutup sendiri.
  Tidak perlu klik kotak dulu, tidak perlu scroll ke grid bawah.
  Di popup ada Kosongkan (ikon hilang) dan Batal.
- Emoji sekarang 111 (ditambah makanan/minuman). Popup Pilih
  bisa di-scroll ke bawah pakai roda mouse / scrollbar kanan,
  tingginya dibatasi layar jadi tidak kepotong di 1366x768
  scaling 125%. Grid emoji di bawah tab Tagihan juga 111,
  scroll dialog Pengaturan ke bawah buat lihat semuanya;
  grid bawah itu khusus daftar lambang barang.
CARA PAKAI: Pengaturan > Tagihan > klik Pilih di sebelah
Ikon orang (atau kalender/komputer/barang lain) > scroll popup
kalau perlu > klik emoji > cek kotak berubah > Simpan > /utang.
Buat lambang barang: klik di daftar lambang (mis. belakang
susu=), scroll dialog ke bawah, klik emoji di grid.


BARU v23:
- Klik emoji di pemilih bawah tab Tagihan sekarang BENERAN masuk:
  klik kotak Ikon orang/kalender/komputer/barang lain dulu lalu
  klik emoji = isi kotak diganti emoji itu. Klik di belakang
  "Kopi=" di daftar lambang lalu klik emoji kopi = masuk di situ.
  Dulu klik tombol emoji merebut fokus jadi emoji tidak nambah.
- Audit SEMUA kontrol Pengaturan 8 tab, yang ketemu kurang
  diperbaiki sekalian, antara lain:
  * Simpan saat file terkunci sekarang beneran tersimpan semua
    (dulu sebagian gagal diam-diam), gagal tulis dilaporkan.
  * Batal / tombol X / Esc sama: perubahan Terapkan dibatalkan
    beneran (dulu X/Esc perubahan tetap hidup).
  * Kata blokir tambahan sekarang beneran memblokir (dulu mati).
  * Ganti nama kategori aman (tukar baris tidak menggabung game).
  * Password kosong + Atur Password sekarang tanya konfirmasi
    dulu sebelum menghapus.
  * Tab Tagihan di client terkunci (diatur dari server).
  * Chat ON/OFF klik centang langsung berlaku.
  * Token/Chat ID bisa dihapus (centang Hapus di tab Chat),
    token salah format ditolak dengan pesan.
  * Mode di tab Jaringan tampil peran exe (server/client).
  * Keyboard Tab/Enter jalan di dialog Pengaturan.
TES: Pengaturan > Tagihan > klik kotak Ikon orang > klik emoji
di bawah, cek masuk > klik belakang Kopi= > klik emoji kopi >
Simpan > /utang. Lalu tiap tab ubah satu nilai, Simpan, buka
lagi cek kesimpen. Terapkan lalu Batal/X/Esc cek balik.

BARU v21:
- Scroll daftar game jalan lagi (wheel mouse, scrollbar kanan,
  PageUp/PageDown). Dulu di-scroll diam saja + tile dobel.
- Dialog Pengaturan muat di scaling Windows 125% (1366x768):
  kontrol + tulisan diskala, tidak kepotong; isi tab bisa
  di-scroll pakai wheel/scrollbar kalau lebih tinggi dari dialog.

BARU:
1. Dialog Pengaturan 8 tab: Tampilan, Panel Kiri, Umum, Proteksi,
   Database, Jaringan, Chat, Tagihan. SEMUA pengaturan dari dialog,
   tidak perlu buka file folder: judul, isi HARGA/PENGUMUMAN, gambar
   QRIS, daftar/kecuali 1-game, kata blokir + tambahan, redirect,
   kill browser, barang, akun, persetujuan akun baru, folder covers,
   kategori game, mode server/client, IP server, port GameMenu,
   port inbox chat (default 18900, berlaku sesudah restart), nama PC,
   mapping IP=nama PC, saklar chat, token + Chat ID Telegram
   (tampil tersamar, kosongkan = tetap), nama operator, interval
   panggilan, format Tagihan, lambang, path file Tagihan.
   Pengaturan global server di client tampil terkunci.
2. Tagihan opsi 3: nama tebal sisa, entri satu baris lambang barang
   (Billing jam, Jajanan popcorn, Es es batu, lain paket; daftar
   lambang bisa diedit di tab Tagihan), Rp rata kanan sejajar,
   baris kecil kalender tanggal + komputer PC. Pilihan Ringkas/Detail
   + checkbox lambang di tab Tagihan. Perintah Telegram tetap /utang.
3. Kunci File / Buka Kunci di tab Proteksi pakai password
   Pengaturan (atur password dulu). Terkunci: file config
   disembunyikan + tidak bisa diedit/dihapus user biasa + token
   Telegram teracak. Program tetap baca normal. Buka kunci pakai
   password: file kembali bisa diedit kayak biasa dari folder.
   Backup config otomatis ke Data\backup-config\<tanggal> sebelum
   kunci. JUJUR: admin PC tetap bisa membobol kunci ini.
   Simpan dari Pengaturan saat terkunci: program buka kunci
   sementara lalu kunci lagi sendiri.

GANTI DUA EXE SAJA:
1. Server: matikan lama, copy GameMenuPlusServer.exe ke
   C:\GameMenuPlus timpa lama, jalanin lagi. Data/config jangan dihapus.
2. Client: Matikan-GameMenuPlus.bat, copy GameMenuPlusClient.exe
   timpa lama di folder client, jalanin sekali.

TES BERTAHAP:
1. Server dulu: /utang, /utang semua, /utang <nama>, /utang bantuan.
2. Satu client: gambar, chat, Panggil Operator, tidak kedip/hang.
3. Pengaturan: buka tiap tab, ubah satu nilai, Simpan, cek berlaku.
   Token/Chat ID kosongkan kalau tidak mau ganti.
4. Tagihan: ganti Ringkas/Detail + lambang, Simpan, kirim /utang lagi.
5. Kunci file: atur password dulu, Kunci File, cek file config
   hilang/tidak bisa diedit dari folder, program tetap jalan,
   lalu Buka Kunci dan cek bisa diedit lagi kayak biasa.

Anti-kedip v13, manifest DPI, /utang hapus nama tetap.
Belum dites live di warnet - server + 1 client dulu, folder lama
jangan dihapus sebelum v33 terbukti jalan.

SATU FOLDER: bisa simpan dua exe + Data dalam satu folder, tapi
di PC server jalankan SERVER saja (sudah menu + chat operator).
Jangan jalanin server + client bersamaan dari folder sama:
chat kedua mati sendiri (mutex chat sama), config dan Data
bentrok. Detail: CARA-SATU-FOLDER.txt.

BARU v17 (audit teliti 13 Des 2026 21:38 WIB):
- /utang bantuan sekarang memuat SEMUA perintah: utang lengkap
  termasuk hapus nama + bantuan itu sendiri, /semua, reply
  [PC-xx], pesan biasa ke PC terakhir.
- Kunci File ikut mengunci akun.txt + akun_pending.txt.
- Label Mode/IP server/Port GameMenu: berlaku sesudah restart.
- Folder covers tampil saja (ikut folder database).
- Format Tagihan: kolom Rp sejajar antar entri, format Ringkas
  judul Tagihan + lambang orang (bukan panah).

BARU v17 (perbaiki edit akun 13 Des 2026 21:48 WIB):
- Tab Database: edit akun form rapi (pilih akun, nama, password
  baru kosong = tetap, checkbox Aktif, Tambah/Simpan/Hapus dengan
  konfirmasi). Hash password cara sama (FNV-1a), akun lama tidak
  rusak, backup akun.txt.bak-akun sebelum tiap perubahan.
- Kategori game: baris baru di tab Database = kategori baru,
  tersimpan kategori.txt, langsung muncul di dropdown Kategori
  walau belum ada gamenya.
- Nama pelanggan sama kata perintah bisa dicari:
  /utang nama Lunas (juga Semua/Hapus/Bantuan/dll).
TES: Pengaturan > Database > pilih akun, ganti password, Simpan,
login pakai password baru; Tambah akun tes lalu Hapus; tambah
kategori baris baru Simpan cek dropdown; /utang nama Lunas.

BARU v18 (13 Des 2026 21:50 WIB):
- Tab Database Pengaturan: ada PILIHAN kategori baku, tidak harus
  ketik manual terus. Kotak pilihan di kanan daftar kategori,
  tombol Tambah Pilihan dan Hapus Pilihan.
- Pilihan awal: Action, Sport, Racing, RPG, FPS, MOBA, Simulator,
  Horror, Adventure, Puzzle, Strategy, Casual.
- Tambah: ketik nama baru di kotak pilihan, klik Tambah Pilihan.
  Hapus: pilih dari daftar, klik Hapus Pilihan, konfirmasi.
  Langsung tersimpan (Data\kategori.txt), tidak perlu klik Simpan.
  Pilihan yang sudah dihapus tidak muncul lagi sendiri.
- Hapus pilihan TIDAK menghapus game. Game yang memakai kategori
  itu tetap ada dan kategorinya tidak berubah.
- Pilihan tampil di dropdown Kategori menu utama dan di pilihan
  Category pas Edit Game (tetap bisa ketik manual nama lain).
TES: Pengaturan > Database > lihat kotak pilihan kategori baku,
tambah pilihan tes, cek dropdown Kategori; hapus pilihan tes itu,
cek hilang dari pilihan dan game tetap ada.

BARU v19 (14 Des 2026 00:10 WIB):
- SEMUA ikon Tagihan bisa lo ganti sendiri di Pengaturan tab
  Tagihan, kotak kanan: Ikon orang, Ikon kalender, Ikon komputer,
  Ikon barang lain. Kosongkan kotaknya = ikon itu hilang.
  Lambang barang (Billing/Jajanan/Es/dll) tetap di daftar kiri,
  satu baris per barang Nama=emoji.
- Daftar lambang yang kemarin tampil rusak (emoji aneh satu baris)
  sudah diperbaiki: emoji tampil benar, satu baris per barang,
  Simpan tidak merusak emoji.
TES: Pengaturan > Tagihan > ganti satu ikon, Simpan, kirim /utang
ke bot, cek ikonnya berubah. Kosongkan satu ikon, Simpan, /utang
lagi, cek ikon itu hilang.

BARU v20 (14 Des 2026 00:12 WIB):
- Semua kotak path/file/folder di Pengaturan ada tombol Cari...
  di ujungnya, klik langsung buka dialog pilih file/folder
  Windows, hasilnya masuk kotak (tidak perlu ketik manual):
  * Tab Tagihan: Path file Tagihan -> Cari... (pilih file .txt,
    file boleh belum ada).
  * Tab Database: folder database -> Cari Folder... di ujung
    kotak; Folder covers -> Cari... pilih folder + Buka buat
    buka foldernya. Folder covers sekarang beneran bisa diganti
    (tersimpan Data\covers-path.txt); samakan dengan bawaan pas
    Simpan = ikut folder database lagi. Di client terkunci
    (client ambil cover dari server).
  * Tab Tampilan: kotak Gambar latar + Cari... di ujungnya
    (nama file juga bisa diketik manual).
  * Tab Panel Kiri: kotak Gambar QRIS + Cari... di ujungnya,
    gambar terpilih disalin ke folder Data seperti sebelumnya.
- Redirect sesudah diblokir (tab Proteksi) tidak pakai Cari:
  isinya alamat web, bukan file/folder.
TES: Pengaturan > Tagihan > Cari... di ujung Path file Tagihan,
pilih file, cek path masuk kotak, Simpan, kirim /utang.
Database > Cari folder covers lain, Simpan, cek poster tetap
tampil; balikin ke folder covers bawaan, Simpan lagi.
