GameMenu+ v54
================================================================

BARU v54 (audit v53 B1-B5, cuma ini, yang lain sama persis v53):
- Kunci file tidak bolong lagi sesudah maximize berubah/
  Pengaturan dibuka-disimpan-dibatalkan (B1 relock).
- Config terkunci tetap kebaca user biasa walau tmpfile
  bawaan Windows ditolak (B2 fallback folder TEMP).
- Klik exe kedua tidak menyentuh kunci/maximize (B5).
- /utang tetap baca utang-path, nama PC, format tagihan
  walau file terkunci; Batal Pengaturan tidak menghapus
  QRIS asli (B3).
- Tambah/hapus barang dan akun saat file terkunci tetap
  tersimpan (B4).
PASANG: ganti dua exe, server dulu baru client,
Data/config JANGAN dihapus. Cek judul [v54], kirim
/utang harus dibalas, panel kiri client tampil, CPU
idle rendah, file config terkunci tetap tidak bisa
dibuka user biasa.
================================================================

GameMenu+ v53
================================================================

BARU v53 (audit v49, cuma ini, yang lain sama persis v49):
- Pemulihan config (cfg_pulih) TIDAK jalan tiap start lagi.
  Dulu v49 jalan tiap boot tanpa penanda: unlock+relock+
  decrypt telegram tiap restart, dan nilai yang sengaja
  dikosongkan bisa hidup lagi dari backup basi. Sekarang
  SEKALI saja, penanda Data\cfg-pulih-v53.txt; sesudah itu
  program tidak menyentuh config sama sekali pas start.
- tampilan.txt yang ada TIDAK ditimpa utuh lagi: cuma kunci
  yang HILANG yang ditambah, isi sekarang dipertahankan
  persis (termasuk kunci yang sengaja dikosongkan).
  Tampilan hilang/kosong total baru dipulihkan utuh.
- Sumber pemulihan dipilih yang TERBARU (waktu file), bukan
  skor/ukuran: backup basi tidak menang. File teks lain
  (harga/pengumuman/kategori/dll) hanya dipulihkan kalau
  sekarang kosong/hilang, dari sumber terbaru yang ada isi.
- Kunci file hanya dibuka kalau ada yang benar-benar
  ditulis; tidak ada tulisan = tidak unlock/relock.
- Client tidak lagi membaca folder server (F:\GameMenuPlus,
  D:\Game Menu Server) buat config/poster; poster client
  dari covers_cache lokal + kiriman server.
- Poster: nama persis menang dulu di semua folder, baru
  variasi nama; awalan dipilih yang TERDEKAT (dulu
  terpanjang bisa salah pasang, mis. PointBlank kena
  poster PointBlank Zapeto).
- Judul jendela [v53]. Belum dites live di warnet.
TES: matikan lama, ganti dua exe (server dulu, Data/config
jangan dihapus), cek judul [v53], poster + pengaturan tetap
seperti sekarang, /utang dibalas. Restart sekali lagi:
pengaturan tidak berubah sendiri, log tidak ada CFG-PULIH
baru. Kosongkan satu nilai sengaja + Simpan + restart:
tetap kosong.

================================================================

================================================================

BARU v49 (cuma ini, yang lain sama persis v48; perilaku balik
seperti v43 yang enak + perbaikan v44-v48 dipertahankan:
token Telegram di server saja, backup-config ikut dikunci,
password sudah diatur tidak minta atur lagi, database lama
dipulihkan):
- Poster tampil semua. Gejala v47/v48: 27 game balik tapi
  poster sebagian ilang (Euro Truck, Free Fire, Kill-Game,
  Left 4 Dead, LostSaga, Mobile Legend, NFS, Perbaiki Waktu,
  Point Blank BTG/Redemption, YTDownloader). Akar: server
  cuma cari poster di SATU folder covers dengan nama persis
  dari database. Sekarang cari di semua folder covers dikenal
  (folder covers pilihan, folder database, sebelah exe,
  covers_cache, F:\GameMenuPlus\covers,
  F:\GameMenuClient\covers_cache + covers,
  D:\Game Menu Server\covers + Database\covers + Data\covers,
  F:\GameMenu-v29-lengkap) dan variasi nama: ekstensi
  png/jpg/jpeg/bmp/webp, nama game, nama dinormalkan
  (spasi/tanda hubung diabaikan), awalan terpanjang
  (PointBlank BTG -> PointBlank.png, Mobile Legend ->
  MobileLegends). Kirim cover ke client pakai pencarian sama.
- Pengaturan lama dipulihkan dari salinan terbaik. Akar
  pengaturan berubah semua: config cuma dibaca salinan Data\
  dulu, salinan basi/kosong menutupi salinan bagus di sebelah
  exe/backup-config/folder lama, lalu Simpan menimpa dua-duanya.
  Sekarang sebelum dibaca: tampilan.txt digabung per kunci
  dari salinan skor tertinggi (backup-config semua tanggal,
  Data\, sebelah exe, F:\GameMenuPlus, D:\Game Menu Server;
  kunci kosong diisi salinan lain: zoom, lebar/tinggi poster,
  panel, judul, db_path/database, server/port, maximize,
  ticker, dll). Harga, pengumuman, teks berjalan, kategori,
  covers-path, skin, proteksi, kata blokir, daftar/kecuali
  1-game, barang, tagihan, pc-nama dipulihkan hanya kalau
  yang sekarang kosong/hilang. Config bagus yang sekarang
  TIDAK ditimpa kosong/basi. Hasil dicatat log CFG-PULIH di
  Data\GameMenu.log. Kunci File dibuka sebentar lalu
  dikunci lagi otomatis.
- Judul jendela [v49]. Belum dites live di warnet.
TES: matikan server lama, ganti exe SERVER dulu (client
belum perlu), Data/config jangan dihapus, jalanin lagi,
cek judul [v49], poster 27 game tampil semua, pengaturan
balik seperti lama (zoom/panel/harga/pengumuman/kategori),
kirim /utang tetap dibalas.

================================================================

BARU v48 (cuma ini, yang lain sama persis v47):
- Daftar game server balik lagi otomatis. Gejala v47:
  /utang bener tapi game tinggal 9 Roblox, 27 game lama
  + cover seolah ilang. Akar: db_path= di tampilan.txt
  ketimpa kosong dari salinan basi sesudah Kunci/Simpan,
  database baru ke-seed 9 Roblox di sebelah exe.
- Sekarang: db_path= kosong di satu salinan tampilan.txt
  tidak menutupi salinan satunya; kalau database yang
  kebuka kosong / cuma seed Roblox 9, program mencari
  games.db lama terbanyak (db_path= di backup-config,
  folder Database/Data/exe, D:\Game Menu Server\Database,
  F:\GameMenu-v29-lengkap\Database), membuka itu, dan
  menyimpan db_path= balik. Ade tidak edit manual.
  Folder covers juga baca dua salinan covers-path.txt.
- Judul jendela [v48]. Belum dites live di warnet.
TES: matikan server lama, ganti exe SERVER dulu (client
belum perlu), Data/config jangan dihapus, jalanin lagi,
cek judul [v48] dan daftar game balik 27 + cover tampil.
Kirim /utang: tetap dibalas.

================================================================

BARU v47 (cuma ini, yang lain sama persis v46):
- /utang + chat Telegram server tidak mati lagi gara-gara
  siklus Kunci File / Buka Kunci / Simpan Pengaturan.
  Akar: Buka Kunci menulis decrypt telegram.txt SEBELUM
  deny/readonly dicabut (gagal diam-diam), dan Simpan
  Pengaturan bisa menimpa telegram.txt server dengan
  kosong/invalid kalau token tidak terbaca saat dialog
  dibuka -> poll server mati, /utang tidak dibalas.
  Sekarang: deny/atribut dicabut dulu baru telegram
  ditulis, hasil kunci diverifikasi baca-ulang (gagal =
  telegram tidak dikunci, token tetap terbaca), Simpan
  tidak pernah menimpa token valid di disk dengan
  kosong/invalid (hapus token hanya lewat checkbox
  Hapus token), kotak Token Telegram di tab Chat
  beneran tampil lagi (dulu ke-comment sejak v28), dan
  server fallback ke Data\telegram.txt kalau salinan
  sebelah exe kosong/invalid.
- Judul jendela [v47]. Belum dites live di warnet.
TES: matikan server lama, ganti exe SERVER dulu (client
belum perlu), Data/config jangan dihapus, jalanin lagi,
cek judul [v47]. Kirim /utang ke bot: harus dibalas.
Pengaturan > Chat: kotak Token tampil bintang.
Kunci File lalu Buka Kunci, kirim /utang lagi: tetap
dibalas. Kalau /utang tetap diam: token di server sudah
terlanjur kosong -- copy telegram.txt dari folder client
(yang belum dihapus) ke folder server F:\GameMenuPlus,
restart server, /utang lagi.

BARU v46 (cuma ini, yang lain sama persis v45):
- Password sudah diatur tidak lagi diminta atur lagi pas Kunci
  File. Dulu pembaca password cuma cek satu salinan
  password.txt (Data\ dulu): salinan Data kosong/tidak terbaca
  menutupi hash asli di sebelah exe, jadi status "Password:
  sudah diatur" tapi Kunci File muncul "Atur password
  Pengaturan dulu sebelum kunci file" dan Buka Kunci ikut
  terblokir. Sekarang dua salinan (Data\ + sebelah exe)
  dibaca, baris hash pertama yang tidak kosong dipakai, file
  ada tapi tidak terbaca (terkunci) tetap dianggap sudah
  diatur. Buka Kunci tidak lagi minta atur password (tetap
  minta password yang benar).
- Judul jendela [v46]. Belum dites live di warnet.
TES: ganti dua exe (server dulu, matikan lama, Data/config
jangan dihapus), cek judul [v46]. Pengaturan > Proteksi:
status Password sudah diatur, klik Kunci File harus langsung
minta password (bukan atur password dulu), klik Buka Kunci
juga minta password dan berhasil membuka.

BARU v44 (cuma dua hal ini, yang lain sama persis v43):
- TOKEN TELEGRAM HANYA DI SERVER. Client tidak perlu
  telegram.txt sama sekali dan tidak membacanya. Chat client
  + Panggil Operator (ring miscall + hapus ring) sekarang
  dikirim lewat server GameMenu+ (HTTP port inbox 18900),
  server yang kirim ke Telegram pakai tokennya. Balasan
  operator tetap masuk client seperti biasa.
  File telegram.txt sisa di folder CLIENT boleh dihapus
  manual. JANGAN hapus telegram.txt di folder SERVER.
- CONFIG CLIENT DIKUNCI OTOMATIS tiap client start, seperti
  Kunci File di server: file config di Data\ + sebelah exe
  client (tampilan, proteksi, kata-blokir, skin, server,
  nama-pc, chat-onoff, dll) jadi hidden+system+readonly+
  NTFS deny tulis/hapus. games_cache.txt + server-cache.txt
  cuma disembunyikan (hidden+system, tanpa deny) karena
  ditulis program tiap refresh. Program tetap baca normal;
  simpan Pengaturan/zoom/skin/chat on-off membuka kunci
  sebentar lalu mengunci lagi sendiri. Backup config sekali
  di Data\backup-config saat pertama terkunci.
- PENTING urutan pasang: ganti exe SERVER dulu, baru client.
  Client v44 + server lama = chat/ring gagal terkirim
  (server lama tidak kenal jalur kirim baru).
- Judul jendela [v44]. Belum dites live di warnet.
TES: ganti dua exe (server dulu, matikan lama, Data/config
jangan dihapus), cek judul [v44]. Hapus telegram.txt di
folder client, buka client: chat kirim pesan tes + Panggil
Operator, cek masuk Telegram Ade sebagai [PC-xx], jawab
dari Telegram cek masuk client, batalkan panggilan cek ring
kehapus. Cek folder Data client: config tidak kelihatan
(hidden), menu/zoom/skin/chat tetap jalan normal.


BARU v43:
- KOREKSI: Pengaturan di CLIENT BALIK lagi, tapi TERBATAS
  kayak kemarin. v41/v42 kemarin salah menghapus total --
  maksudnya pengaturan server yang dihapus dari client,
  bukan Pengaturan client-nya yang hilang semua.
- Bar bawah client sekarang: Tagihan, Antrean PC,
  Statistik, Pengaturan. Klik Pengaturan di client: kalau
  server pasang password, diminta password server dulu.
- Isi Pengaturan client cuma 2 tab:
  * Tampilan: ukuran poster, skin, background, judul,
    gambar latar -- buat PC itu sendiri.
  * Umum: cuma "Tampilkan teks berjalan" + "Chat aktif
    (ON/OFF chat)".
  Tab Panel Kiri, Proteksi, Database, Jaringan, Chat,
  Tagihan TIDAK ada di client. Itu semua tetap dari
  SERVER saja (Pengaturan server tetap lengkap 8 tab).
- Buka maximize di client TETAP KELIHATAN di tab Tampilan
  tapi mati / tidak bisa dicentang, tulisannya "Buka
  maximize (diatur dari server)". Maximize tetap diatur
  dari server saja dua arah seperti v42: centang di
  server client maximize, lepas centang client balik
  normal. Simpan di client tidak mengubah maximize.
- Simpan/Terapkan/Batal di client hanya menyimpan
  pengaturan lokal yang tampil. Tidak menimpa pengaturan
  server (proteksi, kata blokir, kategori, jaringan,
  token Telegram, tagihan, panel kiri, dll).
- Judul jendela [v43].
- Belum dites live di warnet.
TES: ganti dua exe (matikan lama dulu, Data/config jangan
dihapus), cek judul [v43] server + client. Client: cek
tombol Pengaturan ada lagi di bar bawah, klik, cek cuma
2 tab Tampilan + Umum, Umum cuma teks berjalan + Chat
aktif, tab Tampilan checkbox Buka maximize mati
tulisannya (diatur dari server). Ubah zoom/skin di
client, Simpan, cek berlaku + maximize tidak berubah.
Server: Pengaturan tetap 8 tab, centang/lepas Buka
maximize + Simpan, client Muat Ulang cek maximize dua
arah tetap jalan seperti v42.

BARU v42:
- Lepas centang Buka maximize di SERVER sekarang
  MEMBALIKKAN client yang sudah maximize ke ukuran
  normal. Dulu v40/v41 maximize dari server cuma satu
  arah (nyala saja): matiin per PC lewat Pengaturan
  client, tapi Pengaturan client sudah dihapus di v41,
  jadi client yang terlanjur maximize tidak bisa
  dibalikin kecuali edit tampilan.txt manual. Sekarang
  dua arah, diatur dari server saja, tidak usah buka
  folder client.
- Caranya sama kayak nyalain: server Pengaturan >
  Tampilan lepas centang Buka maximize, Simpan, client
  Muat Ulang / tunggu refresh: client langsung balik
  ukuran normal (restore, bukan minimize) dan
  maksimal=0 ditulis ke dua salinan tampilan.txt
  client. Matikan client, buka lagi: tetap ukuran
  normal, walau server mati. Centang lagi di server +
  Simpan + client Muat Ulang: maximize lagi seperti
  v40/v41.
- Refresh berkala dengan nilai yang sama tidak
  ngapa-ngapain: jendela tidak kedip maximize-restore
  bolak-balik dan tidak melawan kalau lo maximize /
  restore manual. Client baru nyala sebelum server
  nyambung ikut nilai disk terakhir, sesudah nyambung
  ikut server. Server mati: nilai terakhir dari cache
  tetap berlaku dua arah.
- Pengaturan client tetap TIDAK ada (seperti v41).
  (SUDAH DIGANTI v43: Pengaturan client balik terbatas.)
- Judul jendela [v42].
- Belum dites live di warnet.
TES: ganti dua exe (matikan lama dulu, Data/config jangan
dihapus), cek judul [v42] server + client, client cek
tombol Pengaturan tetap tidak ada. Server Pengaturan >
Tampilan centang Buka maximize, Simpan. Client Muat
Ulang, cek langsung maximize. Server lepas centang Buka
maximize, Simpan. Client Muat Ulang, cek balik ukuran
normal. Matikan client, buka lagi, cek tetap ukuran
normal. Log client Data\GameMenu.log harus ada baris
SIMPAN maksimal=0 dari-server dua salinan ok dan
JENDELA restore-normal dari-server zoomed=0.

BARU v41:
- Pengaturan di CLIENT DIHAPUS, kayak kemarin. Tombol
  Pengaturan di bar bawah client sudah tidak ada, dialognya
  juga tidak bisa dibuka dari client. Bar bawah client
  sekarang cuma Tagihan, Antrean PC, Statistik.
- Semua pengaturan cukup dari SERVER (Pengaturan server
  tetap lengkap 8 tab, tidak berubah).
- Maximize client TIDAK ikut hilang: tetap ngikut server
  seperti v40. Centang Buka maximize di server, Simpan,
  client Muat Ulang / refresh langsung maximize sendiri
  dan PC client nyala berikutnya langsung maximize.
- Judul jendela [v41].
TES: ganti dua exe (matikan lama dulu, Data/config jangan
dihapus), cek judul [v41] server + client. Client: cek
tombol Pengaturan sudah tidak ada di bar bawah. Server
Pengaturan > Tampilan Buka maximize kecentang, Simpan.
Client Muat Ulang, cek langsung maximize. Matikan client,
buka lagi, cek langsung maximize.

BARU v40:
- Buka maximize sekarang IKUT SERVER ke client. Kemarin di
  server kebuka langsung maximize, client tidak: centang
  di server cuma tersimpan di tampilan.txt server, client
  tetap maksimal=0 (config per PC, tidak pernah dikirim).
  Sekarang server mengirim MAKSIMAL= ke client: client
  langsung maximize sendiri + maksimal=1 ditulis ke disk
  client, jadi PC client nyala berikutnya langsung
  maximize walau server mati. (Kalimat lama v40 "lepas
  centang di server tidak mematikan client, matikan per
  PC di Pengaturan client" SUDAH TIDAK BERLAKU:
  Pengaturan client dihapus v41 dan sejak v42 lepas
  centang di server membalikkan client ke normal,
  lihat BARU v42 di atas.)
- Checkbox tidak bohong lagi: Terapkan sekarang ikut
  menulis maksimal= ke disk (dulu cuma di memori: checkbox
  kecentang tapi disk 0, restart balik normal). Buka
  Pengaturan + startup, checkbox dibaca dari disk dua
  salinan tampilan.txt (Data\ + sebelah exe) dan dua
  salinan disamakan tertulis+terverifikasi. Kecentang =
  maksimal=1 di disk. Gagal tulis = pesan, tidak diam.
- Judul jendela [v40].
TES: ganti dua exe (matikan lama dulu, Data/config jangan
dihapus), cek judul [v40] server + client. Server
Pengaturan > Tampilan Buka maximize kecentang, Simpan.
Client: Muat Ulang / tunggu refresh, cek langsung
maximize sendiri tanpa centang di client. Matikan client,
buka lagi, cek langsung maximize + log Data\GameMenu.log
START maksimal=1 zoomed=1 dan SIMPAN maksimal=1
dari-server dua salinan ok.

BARU v39:
- Simpan Pengaturan sekarang WAJIB tertulis + terverifikasi.
  Kemarin centang Buka maximize sudah kesimpen tapi log
  START maksimal=0: tulisan file gagal diam-diam, dialog
  tutup seolah tersimpan. Sekarang Simpan menulis paksa
  DUA salinan tampilan.txt (Data\ + sebelah exe), lalu
  DIBACA ULANG: maksimal= di dua salinan wajib sama
  dengan checkbox. Gagal = pesan "Gagal menulis file:
  tampilan.txt", dialog tetap terbuka, tidak pura-pura
  tersimpan. Hasil dicatat di Data\GameMenu.log baris
  SIMPAN tampilan maksimal=.. dua salinan ok / GAGAL.
- Judul jendela [v39].
TES: ganti dua exe (matikan lama dulu, Data/config jangan
dihapus), cek judul [v39]. Di CLIENT (maximize itu per PC,
simpan di server tidak mengubah client): Pengaturan >
Tampilan centang Buka maximize, Simpan, cek langsung
maximize + tidak ada pesan gagal. Matikan, buka lagi,
cek langsung maximize + log START maksimal=1 zoomed=1.

BARU v38:
- Judul jendela sekarang nunjukin versi exe SEBENARNYA:
  "Menu Game - Jink.Net [v38]". Dulu semua versi tertulis
  [v33.57] (hardcoded di exe, bukan dari config), jadi exe
  lama/baru tidak bisa dibedakan dari judul.
- Buka maximize DIPAKSA + diverifikasi: centang di
  Pengaturan > Tampilan, Simpan, jendela langsung maximize
  walau maksimal= sudah 1 dari sebelumnya (v37 diam saja
  kalau nilai tidak berubah tapi jendela lagi normal).
  Lepas centang + Simpan balik ukuran normal.
- Program dibuka / PC nyala: langsung maximize, dicek ulang
  600ms sesudah buka, hasil dicatat di Data\GameMenu.log
  (baris START versi=v38 maksimal=.. zoomed=.. dan
  JENDELA maximize .. zoomed=.. rect=.. work=..).
- Simpan tampilan menyamakan salinan Data\ + sebelah exe,
  salinan basi maksimal=0 tidak bisa menang lagi.
TES: ganti dua exe (server F:\GameMenuPlus, client folder
client, Data/config jangan dihapus; matikan program lama
dulu biar copy tidak ketahan file terkunci). Cek judul
[v38]. Pengaturan > Tampilan centang Buka maximize, Simpan,
cek langsung maximize. Matikan, buka lagi, cek langsung
maximize. Kalau masih tidak maximize, kirim baris START +
JENDELA maximize terakhir dari Data\GameMenu.log.

BARU v37:
- Checkbox "Buka maximize (PC nyala langsung maximize)" di
  Pengaturan tab Tampilan, Terapkan/Simpan langsung berlaku.
  (Di v38 diperkuat, lihat atas.)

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
   F:\GameMenuPlus timpa lama, jalanin lagi. Data/config jangan dihapus.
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

TAMBAHAN v43 miscall:
- Pesan MINTA PANGGILAN sekarang pasti kehapus semua
  sesudah panggilan dijawab/timeout/batal. Kalau program
  ditutup/diganti di tengah panggilan, ring sisa dihapus
  otomatis saat program dibuka lagi.
