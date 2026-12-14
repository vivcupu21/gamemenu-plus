# GameMenu+ — README FIX (semua perbaikan tersimpan)

Dokumen permanen semua perbaikan GameMenu+ v1–v13, termasuk yang gagal.
Disusun 13 Desember 2026 atas perintah Ade: "semua yg fix disimpan sekalian
readme nya". Versi terakhir yang aman dipakai: **v13** — Ade konfirmasi
13 Des 2026 19:54 WIB "untuk saat ini aman" soal kedip client PC-09.

Basis: GameMenu v33.57 + Chat-JinkNet v14.13 digabung satu exe per peran
(`GameMenuPlusServer.exe`, `GameMenuPlusClient.exe`). Topologi, tampilan,
dan perilaku persis yang lama; folder lama tidak diubah, hanya disalin.

## Topologi (jangan diubah)

- GameMenu TCP client–server port **18899**.
- Chat inbox HTTP langsung server→client port **18900**, tanpa share/mapped
  drive, jangan sentuh drive Z:.
- Hanya server yang poll Telegram `getUpdates` (bot JinknetChat
  @JinkNetChat_bot, token di `telegram.txt`, jangan taruh token di zip/chat).
- Routing reply `[PC-xx]`, pop-up `/semua` hanya live, `/clear`, `/utang`,
  miscall Panggil Operator (pesan tiap 5 detik maks 12, dihapus sekaligus
  sesudah dijawab/batal/timeout), `deleteWebhook` saat server start.
- Program gabungan dan program lama tidak boleh jalan bareng pada peran
  yang sama (mutex chat lama dipertahankan mencegah poll Telegram dobel).

## Saklar chat ON/OFF (v2)

- Pengaturan tab Umum: **"Chat aktif (ON/OFF chat)"**, default ON, tersimpan
  di `chat-onoff.txt`, berlaku langsung tanpa restart.
- Client OFF: tombol/jendela chat disembunyikan, poll berhenti.
- Server OFF: poll Telegram + inbox HTTP berhenti. GameMenu tetap jalan.

## Cara pasang

- Server: extract di mana saja, `Pasang-GameMenuPlus-Server.bat` Run as
  administrator → terpasang di **`F:\GameMenuPlus`**, menyalin config chat
  lama (`F:\Aoo\Chat-JinkNet`) dan folder Data (`D:\Game Menu Server\Data`)
  hanya bila tujuan belum ada, tidak menimpa, tidak menghapus yang lama.
  `utang-path.txt` salinan yang masih menunjuk D: ditulis ulang jadi
  `Data\utang.txt`.
- Client: extract di folder client, matikan yang lama
  (`Matikan-GameMenuPlus.bat`), `Pasang-GameMenuPlus-Client.bat`, lalu
  `GameMenuPlusClient.exe`; atau klik `PasangDanBuka-Client.exe` (pasang
  tersembunyi tanpa CMD nongol, lalu membuka client).
- Folder client berisi exe client, bat matikan, `Data`, `nama-pc.txt`,
  `server.txt`, `nama-operator.txt`, `chat-onoff.txt`, dan `telegram.txt`
  yang disalin langsung dari folder server (bukan lewat chat).
- Update versi: cukup ganti exe-nya saja (server ke `F:\GameMenuPlus`,
  client timpa di folder client). Data/config jangan dihapus.
- Folder lama baru boleh dihapus sesudah gabungan terbukti jalan.

## Perintah utang bot Telegram

- `/utang` daftar belum lunas · `/utang semua` termasuk lunas ·
  `/utang <nama>` satu orang
- `/utang tambah <nama> | <barang> | <harga> | <jumlah>`
- `/utang bayar <nomor> <jumlah>` · `/utang lunas <nomor>` ·
  `/utang belum <nomor>` · `/utang hapus <nomor>` (satu entri)
- **`/utang hapus nama <nama>` (v10)** — hapus SEMUA entri satu orang
  termasuk yang lunas. Nama dinormalisasi (trim, spasi beruntun jadi satu,
  huruf besar) dan harus cocok persis; spasi boleh. Bot membalas jumlah
  entri + total rupiah (sisa belum lunas disebut kalau beda). Nama tidak
  ketemu = tidak ada yang dihapus. Backup dulu ke
  `utang.txt.bak-hapus-nama` (tertimpa tiap hapus-nama berhasil; backup
  gagal = penghapusan dibatalkan). Sesudah hapus, GameMenu reload via
  TCP `127.0.0.1:18899` `UTANG_LIST`. Nomor/id bergeser sesudah hapus.
- `/utang bantuan` daftar perintah.
- Buku utang = `Data\utang.txt` TSV 9 kolom
  nama/barang/harga/jumlah/billing/pc/jam/status/dibayar;
  sisa = harga×jumlah−dibayar; nama huruf besar; jam `DD/MM HH:MM`.

## Riwayat perbaikan

### v1–v2 gabungan + lokasi F:
- v1: gabungan satu exe per peran, nama GameMenu+ pilihan Ade, judul
  default `GameMenu+ [v33.57]` (baris `judul=` di `Data\tampilan.txt`
  tetap menang).
- v2: mandiri satu folder + saklar chat (di atas); lokasi server diubah
  ke **F:** atas perintah Ade, bukan D:.

### v3 anti-kedip — TEBAKAN, kedip tetap ada
- Buffer paint dipakai ulang + clip ke rect update, hash QRIS agar panel
  repaint hanya saat berubah, ticker kosong tidak invalidate, penjaga
  1-game melewati PID/nama exe sendiri, single-instance lokal + `Global\`,
  log minimize/restore/maximize ke `Data\GameMenu.log`.
- Hasil live: masih kedip. Perbaikan boros-paint ini tetap dipertahankan
  (memang benar secara kode), tapi bukan akar kedipnya.

### v4 minimize/restore berulang — TEBAKAN, kedip tetap ada
- Log v3 menunjukkan minimize/restore tiap 1–3 detik; audit membuktikan
  tidak ada jalur minimize internal berulang (satu-satunya `SW_MINIMIZE`
  sesudah buka game). Ternyata minimize/restore itu klik Ade sendiri.
- Yang tetap berguna: log `JENDELA` sertakan pemicu
  (buka-game/user-minimize/user-restore/instance-kedua/anti-kedip/
  eksternal) + foreground class:title; anti-kedip minimize eksternal
  ≥2×/10 dtk di-restore sendiri; FAB + pop-up chat `WS_EX_NOACTIVATE` +
  `SW_SHOWNOACTIVATE`, pop-up tanpa `SetForegroundWindow` (chat tidak
  merebut fokus GameMenu).

### v5 anti-putih restore — TEBAKAN, kedip tetap ada
- Pre-blit frame cache pada paint besar, brush class gelap
  `RGB(26,30,38)` mengganti `COLOR_BTNFACE`, `WS_CLIPSIBLINGS`.
  Putih hilang, kedip berubah gelap (kata Ade v6: "cuma beda warna").

### v6 kedip strip atas+bawah — TEBAKAN, kedip tetap ada
- `noerase_subclass` menahan `WM_ERASEBKGND` di semua child strip atas
  (Kategori/Cari Game/Skin/Lock Screen/Muat Ulang) dan bawah (slider,
  Buku Utang/Antrean/Statistik/Pengaturan).

### v7 WS_EX_COMPOSITED — GAGAL, JANGAN DIPAKAI
- Jendela utama `WS_EX_COMPOSITED` + `g_frameDirty`/`invalidate_full`.
- Hasil live PC-09: **Not Responding** ("Menjalankan PrimeVideo").
  `WS_EX_COMPOSITED` **dicabut di v8 dan dilarang dipakai lagi** di
  program ini. `g_frameDirty`/`invalidate_full` dipertahankan.

### v8 cabut composited + UI thread tidak blocking — TERBUKTI dari kode
- Blocking UI thread terbukti: refresh client sinkron dari timer
  (connect 3 dtk + belasan getline 3–5 dtk + outbox flush), laporan
  PLAYED sinkron saat buka game, `Sleep` proteksi 400–500 ms, broadcast
  drive-lock 2 dtk, guard 1-game parse path per proses×per game.
- Perbaikan: refresh di thread latar → `WM_APP+42` apply di UI (decode
  QRIS tetap di UI dari byte mentah), PLAYED thread latar → `WM_APP+43`
  (close-after tetap sinkron agar statistik tidak hilang), redirect
  proteksi + broadcast drive-lock thread latar, guard precompute daftar
  exe sekali per scan.
- Hasil live: tidak hang lagi; kedip strip masih ada.

### v9 strip digambar sinkron — TEBAKAN, kedip tetap ada
- `paint_strip_children_now`: child strip atas/bawah `RedrawWindow`
  UPDATENOW di akhir paint parent. Diff membuktikan sisi GameMenu
  gabungan persis sama dengan v33.57 (97 baris diff: judul, checkbox
  saklar chat, satu panggilan `ChatGabungStart()`).

### v10 `/utang hapus nama` — fitur, lihat perintah utang di atas

### v11 manifest DPI — bukti scaling, kedip tetap ada
- Bukti: PC-09 scaling Windows **125% custom, 1366×768**; exe lama ikut
  kedip, chat OFF tetap kedip, `tampilan.txt` bersih (zoom 50, lebar 198,
  tinggi 250, `latar_gambar=` kosong, ticker 0, maksimal 0).
- Ditambah manifest DPI `PerMonitorV2,System` + `dpiAware true/pm`
  (`src/GameMenuPlus.manifest`, `src/gamemenu.rc`, ikon
  `src/icons/jn-logo.ico`; sengaja tanpa Common Controls v6 agar tampilan
  kontrol persis). Kode program tidak berubah dari v10.
- Jendela fisik 1120×680 muat di 1366×768, tampil sedikit lebih kecil
  relatif layar; font bisa ±25% lebih besar relatif kotak tetap (label
  sempit bisa mepet). Manifest dipertahankan sampai v13.
- Hasil live: masih kedip — scaling bukan akar utamanya.

## Akar kedip TERBUKTI log DIAG (13 Des 2026 19:31 WIB)

Build diagnostik `GameMenuPlus-DIAG.zip` (pencatatan saja) dijalankan Ade
di PC-09. Log `Data\GameMenu.log`:

```
PAINT rect=0,0,1087,641 durasi=437ms frameDirty=0
ERASEBKGND 4x sebelum paint; paint lain durasi 0ms
```

Gambar ulang jendela penuh makan **437 ms** (hampir setengah detik);
selama itu strip atas/bawah kosong = kedipnya. Rect restore tidak
menutup 100% client sehingga jalur frame-cache lama lolos, lalu redraw
grid+cover GDI+ dari bitmap asli. Bukan chat (OFF tetap kedip), bukan
gabungan (exe lama ikut kedip), bukan config (tampilan.txt bersih).

### v12 cache cover — dari bukti log, belum tuntas
- Cover tile di-cache hasil scale persis ukuran tile
  (`Game::bmpScaled/scaledSrc/scaledW/H`, `scaled_bitmap`/`cover_scaled`);
  QRIS dan background cache scale yang sama. Invalid otomatis kalau
  sumber/ukuran berubah (daftar game/zoom/lebar/tinggi/skin).
- Paint besar >50% client + frame tidak kotor = blit rect dari frame
  cache saja, target <30 ms.
- Log permanen ringkas: paint >50 ms dicatat
  `PAINT rect=... durasi=...ms frameDirty=... cache=0/1`.
- Hasil live Ade: masih kedip. Log v12:
  `PAINT rect=0,0,1087,641 durasi=63–578ms cache=0` berulang —
  **frame cache tidak pernah kepakai**.

### v13 frame cache kepakai — TERBUKTI, Ade: "untuk saat ini aman"
- Syarat cache yang gagal terbukti dari kode: `g_frameDirty` selalu true
  pas paint aktivasi. `WM_SIZE` memanggil `invalidate_full` **tanpa
  syarat** tiap minimize/restore (ukuran sama pun frame ditandai kotor),
  hover `WM_MOUSEMOVE` juga `invalidate_full` tiap mouse lewat tile.
  Log v12 `frameDirty=0` menyesatkan (dicetak sesudah di-reset di akhir
  paint).
- Perbaikan: `WM_SIZE` minimize/restore ukuran sama tidak mengotori
  frame (cuma `InvalidateRect`, paint berikutnya blit frame cache);
  ukuran benar-benar berubah tetap `invalidate_full`. Hover invalidate
  tile lama+baru saja (helper `tile_rect`). Isi berubah
  (kategori/cari/skin/daftar/panel) tetap redraw — tidak ada isi basi.
- Log PAINT >50 ms sekarang jujur: dirty ditangkap di awal paint +
  `miss=dirty|buf|ukuran`.
- Ade konfirmasi 13 Des 2026 19:54 WIB: **"untuk saat ini aman"**.

## Cara tes + baca log PAINT

1. Ganti dua exe saja (server `F:\GameMenuPlus`, client folder client),
   Data/config jangan dihapus. Scaling biarkan apa adanya.
2. Klik bolak-balik taskbar GameMenu ↔ folder lain + minimize/buka lagi
   beberapa kali, **langsung di monitor client** (video lewat remote
   DamnBox alpha-blending ikut berkedip dari remote-nya, bukan bukti).
3. Cek gambar tampil, tombol chat ada, chat kirim-balas + Panggil
   Operator jalan, ganti kategori/skin berubah normal, tidak hang.
4. Buka `Data\GameMenu.log`, lihat baris `PAINT` paling bawah:
   - Tidak ada baris PAINT baru pas aktivasi = paint cepat (<50 ms,
     tidak dicatat) = beres.
   - `cache=1` durasi kecil = frame cache kepakai.
   - `cache=0` durasi ratusan ms + `miss=...` = cache gagal, alasannya
     di `miss=` (dirty/buf/ukuran) — kirim baris itu sebelum bikin versi
     baru. **Jangan nebak: satu tes log dulu, baru perbaiki.**

## Pelajaran (jangan diulang)

- v3–v11 kedip diperbaiki dengan tebakan berurutan, semua gagal; v7
  malah hang. Yang menyelesaikan: build DIAG pencatat → log durasi paint
  → perbaiki berdasarkan angka. Kedip berikutnya: log dulu.
- `WS_EX_COMPOSITED` dilarang di jendela utama program ini (hang live).
- Jangan pakai `wsprintfW` untuk string panjang (batas 1024 karakter
  memotong URL Telegram; akar daftar `/utang` terpotong dulu).
- Jam PC server ngaco = TLS Telegram ditolak; cek jam server lebih awal
  kalau polling/reply Telegram gagal.

## File dan md5 versi aman (v13)

- `GameMenuPlusClient.exe` 1.528.832 byte,
  md5 `4406ac156e29d6083b6ee4d2bdc5aba8`
- `GameMenuPlusServer.exe` 1.583.104 byte,
  md5 `73acd89fb350daa1f882574295f06f9f`
- `PasangDanBuka-Client.exe` md5 `a7a1024b62c78c332fa1b612b0313281`
- Source: `src/GameMenuChat.cpp` + `src/ChatGabung.c` +
  `src/GameMenuPlus.manifest` + `src/gamemenu.rc`; source sebelum tiap
  versi tersimpan `src-plus-v1` … `src-plus-v12`; paket tiap versi
  `paket-plus-v2` … `paket-plus-v13`. Cara build: `BUILD.md`.

## v14 — /utang ringkas opsi 1 (13 Des 2026 20:03 WIB)
Ade pilih opsi 1 preview: `/utang` ringkas per orang satu baris
(`>> NAMA  Rp... · N entri`), urut sisa terbesar, `Total semua`
di bawah, petunjuk `Detail: /utang <nama>`. `/utang semua` dan
`/utang <nama>` tetap detail. ChatGabung.c UtangDoList mode 0 saja.

## v15 (13 Des 2026 20:36 WIB, Ade "ok coba buat")
- Dialog Pengaturan LENGKAP 8 tab (Tampilan, Panel Kiri, Umum,
  Proteksi, Database, Jaringan, Chat, Tagihan) sesuai
  DAFTAR-PENGATURAN-SEMUA.md + 5 tambahan audit (Chat ID Telegram,
  port inbox, persetujuan akun baru, folder covers, kategori game).
  Semua pengaturan dari dialog, simpan ke file config yang sama.
  Token/Chat ID tampil tersamar, kosong = tetap.
- Tagihan opsi 3 final: 👤 nama tebal sisa, lambang barang
  (Billing 🕐 Jajanan 🍿 Es 🧊 lain 📦, daftar di tab Tagihan),
  Rp rata kanan sejajar (<code> padding), baris kecil
  🗓️ tanggal · 🖥️ PC. Format Ringkas/Detail + checkbox lambang
  di tab Tagihan (tagihan.txt). Nama tampil Tagihan, perintah
  Telegram tetap /utang, /utang hapus nama tetap.
- Port inbox chat bisa diatur (inbox-port.txt, default 18900,
  restart, server+client sama). Topologi tetap 18899/18900 default.
- Proteksi file config: Kunci/Buka Kunci di tab Proteksi pakai
  password Pengaturan. Terkunci = hidden+system+readonly +
  icacls deny Everyone write/delete + token/chat-id teracak
  ENC1 (XOR, bukan enkripsi kuat; ChatGabung decode). Backup
  Data\backup-config\<timestamp> sebelum kunci. Simpan dialog
  saat terkunci: buka sementara lalu kunci lagi. Admin PC tetap
  bisa bobol. Data (utang/db/log) tidak dikunci.
- Satu folder server+client: simpan dua exe satu folder bisa,
  tapi di PC server jalankan SERVER saja. Jalan bareng berisiko:
  mutex chat sama (chat kedua mati, kalau client duluan chat
  server/Telegram mati), config bersama bentrok, games.db/utang/
  log dibuka dua program. Lihat paket CARA-SATU-FOLDER.txt.
- Anti-kedip v13 + manifest DPI dipertahankan. Belum dites live.

## v16 audit teliti (13 Des 2026 21:38 WIB)
- Bantuan bot lengkap semua perintah; kunci akun; label restart;
  covers/kategori jujur; Rp sejajar; ringkas Tagihan + orang.
- Zip GameMenuPlus-v16.zip, paket paket-plus-v16/.

## v17 — form edit akun + kategori baru + /utang nama (13 Des 2026 21:48 WIB)
- Tab Database Pengaturan: form akun rapi ganti teks mentah
  (listbox pilih, nama, password baru kosong=tetap, Aktif,
  Tambah/Simpan/Hapus konfirmasi). Hash FNV-1a pw_hash sama persis,
  backup akun.txt.bak-akun sebelum perubahan, hormati Kunci File
  (buka sementara lalu kunci lagi).
- Kategori baru dari Pengaturan: baris ekstra tersimpan
  kategori.txt, fill_categories membacanya (ikut CFG_LOCK_FILES).
- ChatGabung: /utang nama <nama> buat nama sama kata perintah,
  masuk /utang bantuan.
- Source sebelum edit src-plus-v16/, paket paket-plus-v17/.

## v18 — pilihan kategori baku bisa ditambah/dihapus (13 Des 2026 21:50 WIB)
- Ade: "bisa dibuat ada pilihan dan pilihan itu bisa gw apus bisa gw
  tambah". Tab Database Pengaturan sekarang ada combobox "Pilihan
  kategori baku" + tombol Tambah Pilihan / Hapus Pilihan di kanan
  daftar kategori. Ketik nama baru di kotak pilihan lalu Tambah
  Pilihan; pilih dari daftar lalu Hapus Pilihan (ada konfirmasi).
  Langsung tersimpan ke Data\kategori.txt, tidak nunggu Simpan.
- Pilihan awal: Action, Sport, Racing, RPG, FPS, MOBA, Simulator,
  Horror, Adventure, Puzzle, Strategy, Casual. Digabung SEKALI oleh
  server (penanda #pilihan-baku di kategori.txt; file lama v17 ikut
  digabung sekali, isi lama dipertahankan); sesudah itu isi file
  yang menang, jadi pilihan yang dihapus tidak balik sendiri.
  Client hanya membaca.
- Hapus pilihan TIDAK menghapus/mengubah game: game yang memakai
  kategori itu tetap ada, kategorinya tetap, namanya tetap tampil di
  dropdown selama masih ada game yang memakainya. Baris di daftar
  kategori kiri ikut hilang hanya kalau tidak ada game yang memakai.
- Pilihan tampil di dropdown Kategori jendela utama (fill_categories)
  dan di combobox Category dialog Edit Game (tetap bisa ketik manual).
- Ganti nama kategori di daftar kiri + Simpan ikut mengganti nama di
  kategori.txt; baris ekstra jadi pilihan baru tanpa dobel.
  Online Game / Offline Game / All Game bawaan program, tidak bisa
  ditambah/dihapus dari pilihan. Tambah/hapus hormati Kunci File
  (buka sementara lalu kunci lagi, kategori.txt sudah di
  CFG_LOCK_FILES sejak v17). Di client combobox tampil terkunci.
- Source sebelum edit src-plus-v17/, paket paket-plus-v18/.

## v19 — semua ikon Tagihan bisa diganti + daftar lambang tidak rusak (14 Des 2026 00:10 WIB)
- Ade tegur ikon komputer/kalender Tagihan tidak sekalian bisa
  diganti. Audit semua emoji hardcode Tagihan/chat: orang (ringkas +
  detail), kalender, komputer, paket fallback barang lain. Chat
  lain (miscall, /semua, reply) tidak ada emoji. Billing/Jajanan/Es
  sudah bisa diganti lewat daftar lambang sejak v15.
- Sekarang SEMUA bisa diganti Ade sendiri di Pengaturan tab Tagihan
  (kotak Ikon orang / Ikon kalender / Ikon komputer / Ikon barang
  lain, kanan daftar lambang) atau tagihan.txt: emoji_orang=,
  emoji_tanggal=, emoji_pc=, emoji_barang_lain=. Default sama
  seperti sebelumnya (orang, kalender, komputer, paket). Nilai
  kosong = ikon itu tidak ditampilkan. Checkbox lambang_tanggal/
  lambang_pc tetap jadi saklar nyala/mati di atasnya. tagihan.txt
  dibaca segar tiap /utang, tanpa restart.
- Screenshot Ade tab Tagihan v18: daftar lambang tampil rusak
  mojibake satu baris. Akar: kotak edit ANSI (byte UTF-8 emoji
  dibaca codepage ANSI) + newline \n tanpa \r tidak jadi baris baru
  di EDIT multiline Windows. Fix: semua kotak emoji + daftar
  lambang sekarang EDIT wide (UTF-16) dengan konversi UTF-8<->UTF-16
  (utf8_to_w/dlg_text_utf8, \n<->\r\n di perbatasan). Tampil emoji
  benar, satu baris per barang, Simpan menulis UTF-8 utuh ke
  tagihan.txt tidak merusak emoji.
- Source sebelum edit src-plus-v18/, paket paket-plus-v19/.
  Belum dites live di warnet (v15-v19 semua belum dipasang Ade,
  cukup pasang v19 terakhir).

## v20 — tombol Cari di ujung semua kotak path Pengaturan (14 Des 2026 00:12 WIB)
- Ade minta path bisa browse/cari di ujung. Audit semua tab:
  kotak path/file/folder = Path file Tagihan (tab Tagihan, belum
  ada tombol), folder database (tab Database, sudah ada tombol
  di ujung, diganti nama Cari Folder...), Folder covers (tab
  Database, dulu read-only + tombol Buka), gambar latar (tab
  Tampilan, dulu tombol saja tanpa kotak), gambar QRIS (tab
  Panel Kiri, dulu tombol saja tanpa kotak). Redirect tab
  Proteksi isinya alamat web, bukan file, tidak dikasih Cari.
  Edit Game Game Path sudah ada Browse... sejak lama.
- Baru: ST_UTANG_BROWSE 814 (GetOpenFileNameA filter .txt, tanpa
  FILEMUSTEXIST karena file Tagihan boleh belum ada, hasil masuk
  kotak), ST_COVERS_BROWSE 815 (SHBrowseForFolderA, hasil masuk
  kotak), kotak Gambar latar ST_BGIMG_PATH 816 + Cari... (handler
  ST_BGIMG sama, nama file bisa diketik manual, set_apply
  membacanya), kotak Gambar QRIS ST_QRIS_PATH 817 + Cari...
  (handler ST_QRISFILE sama, sesudah copy path tujuan masuk kotak).
- Folder covers sekarang beneran bisa diganti, bukan cuma tampil:
  covers_dir()/cover_abs() membaca Data\covers-path.txt (server
  saja; client tetap covers_cache dari server), kosong/sama
  bawaan = folder covers di folder database (perilaku lama).
  Semua jalur cover lewat helper itu: load_covers, server kirim
  cover ke client, drag&drop icon, preview Edit Game, ganti
  poster, ganti icon, extract_exe_icon. Simpan Pengaturan menulis
  covers-path.txt (ikut CFG_LOCK_FILES), bikin foldernya, reload
  cover. Di client kotak + Cari covers terkunci.
- Source sebelum edit src-plus-v19/, paket paket-plus-v20/.
  Belum dites live di warnet.

## v21 — scroll grid diam + dialog Pengaturan scaling 125% (14 Des 2026 00:16 WIB)
- Video Ade: jendela utama grid game di-scroll diam saja, tile
  PointBlank Zapeto dobel/berbayang, baris bawah kepotong bar
  bawah. Akar: WM_MOUSEWHEEL/WM_VSCROLL mengubah g_scroll lalu
  invalidate area grid (>50% client), tapi g_frameDirty tetap
  false, jadi on_paint jalur cache anti-kedip v12/v13 mem-blit
  frame LAMA dan return — isi tidak pernah digambar ulang di
  posisi scroll baru. Hover tile sesudahnya menggambar satu tile
  di posisi baru di atas frame lama = tile dobel.
- Fix: scroll (wheel/scrollbar/PageUp/PageDown/Home/End/panah)
  menandai g_frameDirty=true; paint yang menutup seluruh area
  grid membersihkan dirty lagi supaya cache restore tetap jalan.
  Wheel delta kecil diakumulasi (delta<120 dulu = 0 terus).
  WM_MOUSEWHEEL diteruskan dari kontrol anak berfokus (Cari Game,
  combobox, tombol bawah) ke jendela utama di message loop —
  Windows mengirim wheel ke jendela fokus, bukan bawah kursor.
- Dialog Pengaturan: diskala ikut DPI monitor (GetDpiForWindow,
  fallback LOGPIXELSX). Di scaling 125% font membesar tapi
  koordinat kontrol px fisik (manifest PerMonitorV2) sehingga
  teks kepotong; sekarang semua kontrol + font diskala 1,25x,
  dialog 800x650 muat 1366x768, dibatasi area kerja monitor.
  WS_VSCROLL + wheel + scrollbar jalan semua tab kalau isi lebih
  tinggi dari area dialog (setdlg_apply_scroll, kontrol keluar
  area isi disembunyikan biar tidak menimpa tab/tombol bawah).
  Wheel dari kontrol anak diteruskan ke dialog kecuali edit
  multiline/listbox/combobox yang scroll sendiri.
- Source sebelum edit src-plus-v20/, paket paket-plus-v21/.
  Belum dites live di warnet.

## v22 — pemilih emoji bawaan + paste emoji jalan (14 Des 2026 00:26 WIB)
- Screenshot Ade tab Tagihan: copy-paste emoji tidak kesimpen,
  baris Kopi= kosong, ikon tampil kotak. Akar: loop pesan dialog
  Pengaturan masih ANSI (GetMessageA/DispatchMessageA) sehingga
  emoji dari panel emoji Windows/paste hilang sebelum masuk kotak
  EDIT wide v19, dan font DEFAULT_GUI_FONT tidak punya glyph
  emoji (tampil kotak).
- Fix GameMenuChat.cpp: loop dialog Pengaturan jadi wide
  (GetMessageW/DispatchMessageW); kotak emoji (daftar lambang +
  4 kotak ikon) di-subclass emoji_edit_proc: WM_PASTE membaca
  CF_UNICODETEXT sendiri (fallback CF_TEXT coba UTF-8 lalu ANSI),
  newline dibuang di kotak satu-baris, WM_UNICHAR disisipkan;
  font Segoe UI Emoji (fallback Segoe UI Symbol) diskala DPI buat
  kotak emoji + tombol pemilih (GDI monokrom, Telegram berwarna).
- Pemilih emoji bawaan: grid 36 tombol (ST_EMOJI_PICK0 820..855,
  EMOJI_PICK: kopi/es/jajanan/billing/orang/kalender/komputer/
  paket/minuman/makanan/game/uang/dll) di bawah tab Tagihan.
  EN_SETFOCUS mencatat kotak emoji terakhir fokus (kotak ikon
  satu-baris diseleksi semua biar pilihan mengganti lama); klik
  emoji = EM_REPLACESEL ke kotak itu (daftar lambang di posisi
  kursor, mis. sesudah "Kopi="), fokus balik ke kotak. Kapasitas
  tabCtl/tabBase naik 90 -> 140.
- Simpan tetap dlg_text_utf8 -> tagihan.txt UTF-8 utuh.
- Source sebelum edit src-plus-v21/, paket paket-plus-v22/.
  Belum dites live di warnet.

## v23 — klik emoji tidak masuk + audit semua kontrol Pengaturan (14 Des 2026 00:39-01:00 WIB)
- Laporan Ade: grid emoji v22 ada tapi klik emoji tidak nambah di
  kotak ikon Tagihan. Akar dari kode v22: target hanya dicatat
  EN_SETFOCUS, klik tombol grid merebut fokus + seleksi semua
  kotak ikon hilang, kotak tujuan bisa tersembunyi sesudah dialog
  di-scroll ke grid, sisipan EM_REPLACESEL tidak kelihatan/tidak
  masuk kotak dimaksud.
- Fix emoji: subclass edit mencatat target+seleksi di
  WM_SETFOCUS/KILLFOCUS/klik/keyup; tombol grid MA_NOACTIVATE +
  tangani WM_LBUTTONDOWN langsung (fokus/seleksi tidak direbut);
  kotak ikon satu-baris SetWindowTextW ganti isi lama; daftar
  lambang sisip di kursor tersimpan; belum ada target = Ikon
  orang; sesudah masuk scroll dialog balik ke kotak + fokus +
  seleksi ulang + EM_SCROLLCARET; WM_UNICHAR NOCHAR=TRUE;
  paste clipboard gagal fallback proc lama; ikon EM_LIMITTEXT 16.
- Audit 8 tab (3 audit read-only paralel + audit sendiri), yang
  diperbaiki: simpan terkunci unlock membungkus semua penulis +
  gagal tulis dilaporkan + dialog tidak tutup; Batal/ESC/X satu
  jalur set_cancel snapshot penuh + backup browse latar/QRIS;
  CANCLOSE ikut HELLO+cache client; client kontrol milik server
  dikunci (HARGA/PENGUMUMAN/QRIS/daftar/kecuali/barang/pc-nama/
  tab Tagihan/tombol akun-pending-kategori/password); Terapkan
  judul+HARGA/PENGUMUMAN+clamp ditulis balik; path latar/QRIS
  manual + browse dicek + ekstensi lama dibuang; kata blokir
  tambahan dimuat; mode tampilan peran read-only; kategori
  rename validasi+dua fase nama sementara+DbLock+cek DB;
  password hapus konfirmasi+pw_set bool+salinan exe ikut hapus;
  backup kunci tanpa telegram plaintext + relock tanpa backup
  baru; subdialog proteksi refresh tab+unlock+skala DPI;
  akun save bool+truncate sebelum cek duplikat+listbox scroll;
  pending tolak konfirmasi+refresh; covers satu lokasi Data +
  path absolut + cek folder; folder DB konfirmasi tanpa games.db
  + trim; barang sanitize/dedup+load; drive huruf tidak sah
  pesan; pc-nama salin folder file Tagihan; utang_path GameMenu
  ikut utang-path.txt sama bot; tab Chat/Tagihan baca sebelah
  exe; token hapus/validasi/ENC1 dipertahankan/seleksi bintang;
  operator+path Tagihan wide UTF-8; interval tegas 3-30;
  tagihan parse case-insensitive+bool lengkap+lambang kosong
  tetap kosong; chat ON/OFF klik langsung; keyboard
  IsDialogMessageW+WS_TABSTOP; scroll tampil sebagian+posisi
  per tab+wheel accumulator per dialog; browse Tagihan wide+
  initial dir+NOCHANGEDIR; HARGA/PENGUMUMAN wide UTF-8;
  redirect wajib http(s); kata >63/>600 diperingatkan.
- Source sebelum edit src-plus-v22/, paket paket-plus-v23/.
  Compile MinGW bersih server+client, strip. Belum dites live
  di warnet.

## v24 — tombol Pilih per kotak ikon + emoji 111 scroll (14 Des 2026 01:02-01:04 WIB)
- Laporan Ade: klik emoji grid tetap tidak nambah di kotak Ikon
  orang/kalender/komputer/barang lain, padahal daftar lambang
  susu berhasil. Akar jalur v22/v23: grid bawah bergantung kotak
  terakhir diklik/fokus, jadi emoji masuk ke kotak terakhir itu
  (daftar lambang), bukan kotak ikon yang dimaksud; kotak ikon
  juga harus di-scroll pergi buat mencapai grid.
- Fix jalur paling sederhana dan pasti: tiap kotak ikon ada
  tombol Pilih di sebelahnya (ST_TAG_EMOJI_PICK_ORANG 857 ..
  LAIN 860, kotak ikon dipersempit 90->52, Pilih 562..625).
  Klik Pilih membuka popup GameMenuEmojiPop dengan target
  eksplisit kotak itu; klik emoji langsung SetWindowTextW ke
  kotak tersebut (isi lama diganti), popup tutup, fokus balik
  ke kotak + seleksi semua. Ada Kosongkan (= tanpa ikon) dan
  Batal/Esc. Popup modal di atas dialog Pengaturan, posisi di
  dekat tombol Pilih, diklamp area kerja monitor.
- Ade 01:04: emoji makin banyak muat tidak, buat bisa scroll ke
  bawah. EMOJI_PICK_N 36 -> 111 (36 awal + 75 makanan/minuman,
  hex UTF-8 digenerate script dari codepoint). Popup: area
  tombol scroll wheel (termasuk wheel di atas tombol emoji,
  diteruskan di loop popup) + scrollbar WS_VSCROLL +
  PageUp/PageDown/Home/End; tinggi popup dibatasi 85% area
  kerja monitor, footer Kosongkan/Batal tetap nempel bawah,
  jadi tidak kepotong di 1366x768 scaling 125%. Grid bawah tab
  Tagihan juga 111 tombol (18 kolom, 7 baris), scroll dialog
  Pengaturan ke bawah; grid bawah sekarang KHUSUS daftar
  lambang (sisip di kursor lambang tersimpan / akhir daftar),
  labelnya ditulis begitu. Kapasitas tabCtl/tabBase 140 -> 180.
- Di client tab Tagihan terkunci penuh termasuk tombol Pilih
  (diatur server), sama seperti v23.
- Build pakai build/gamemenu-v11.res (manifest PerMonitorV2);
  build/gamemenu.res lama TIDAK ada manifest, jangan dipakai.
- Source sebelum edit src-plus-v23/, paket paket-plus-v24/.
  Compile MinGW bersih server+client (warning lama
  PlainMayShow/HasServerArg), strip, manifest + string
  Pilih Ikon/Kosongkan terverifikasi di exe. Belum dites live
  di warnet.

## v25 — tab Tagihan rusak berbayang sesudah scroll (14 Des 2026 01:15 WIB)
- Screenshot Ade: tab Tagihan v24 kontrol tumpang tindih/
  berbayang sesudah scroll dialog, teks dobel, tombol Pilih
  kanan kepotong, grid emoji bawah tampil tapi layout kacau.
- Akar 1 (berbayang): setdlg_apply_scroll menggeser kontrol
  satu-satu tanpa SWP_NOCOPYBITS, parent cuma
  InvalidateRect(FALSE) tanpa erase, dan WS_CLIPCHILDREN
  menahan cat parent di bawah anak -- gambar kontrol di posisi
  lama tidak pernah dihapus. Kontrol tampil sebagian juga
  menimpa tab control / tombol bawah.
- Akar 2 (kepotong kanan): dlg_rect tidak menghitung
  WS_VSCROLL, scrollbar makan lebar client, kontrol kanan
  (Pilih 562+63=625 dari 640) kepotong selebar scrollbar.
- Akar 3 (wajib scroll): grid 111 tombol emoji di bawah tab
  bikin isi tab Tagihan 624px, area isi cuma 472px. Tab lain
  semua muat (maks Database 458).
- Fix: grid di tab dihapus, diganti satu tombol "Pilih emoji
  lambang..." (ST_TAG_LAMBANG_PICK 861) yang membuka popup
  emoji 111 yang sama (scroll di popup) mode sisip di kursor
  daftar lambang tersimpan; Kosongkan disembunyikan di mode
  sisip. Isi tab Tagihan berakhir y=390, muat tanpa scroll
  di 1366x768 scaling 125%.
- Fix scroll dialog + popup emoji: sembunyikan yang keluar
  area dulu, geser batch DeferWindowPos + SWP_NOCOPYBITS,
  clip region (SetWindowRgn) kontrol kepotong area isi,
  RedrawWindow RDW_ERASE|RDW_ALLCHILDREN|RDW_UPDATENOW,
  semua anak dialog WS_CLIPSIBLINGS. Lebar jendela dialog
  ditambah GetSystemMetrics(SM_CXVSCROLL).
- Source sebelum edit src-plus-v24/, paket paket-plus-v25/.
  Compile MinGW bersih server+client (warning lama
  PlainMayShow/HasServerArg), strip, manifest PerMonitorV2 +
  string "Pilih emoji lambang" terverifikasi di kedua exe.
  Belum dites live di warnet.

## v26 — hapus kotak Barang tab Database + impor/ekspor txt (14 Des 2026 01:24-01:26 WIB)
- Screenshot Ade tab Database: kotak "Barang Tagihan (satu per
  baris)" isi Jajanan/Es. Ade: tidak usah ada di sini, sudah ada
  di Tagihan, ngapain lagi di situ. Kotak itu DIHAPUS dari tab
  Database. Layout dirapikan dua kolom sejajar kolom kategori:
  Akun pelanggan kiri dilebarkan, Persetujuan akun baru kanan
  dilebarkan, info Daftar game di kanan.
- Daftar barang/lambang sekarang cukup di tab Tagihan saja.
  Simpan Pengaturan dari tab Database tidak menimpa barang.txt
  (blok tulis lama dihapus). Nama baru di daftar lambang tab
  Tagihan (sebelum =) digabung ke barang.txt server pas Simpan,
  jadi langsung muncul di dropdown barang form Tagihan; isi
  barang.txt lama tidak hilang, mengosongkan daftar lambang
  tidak mengosongkan daftar barang. Hapus/ubah nama barang
  tetap lewat dialog Daftar Barang di jendela Tagihan server.
- Ade: kata blokir tidak bisa upload notepad? Sekarang bisa:
  tombol Impor txt + Ekspor txt di tab Proteksi (kata blokir
  dan kata blokir tambahan), sekalian audit kotak daftar lain
  yang semacam: daftar game 1-game + pengecualian (tab Umum),
  kategori game (tab Database), mapping nama PC (tab
  Jaringan), lambang barang (tab Tagihan). Akun sengaja tidak
  (isinya password), HARGA/PENGUMUMAN teks bebas tidak.
- Format file txt: satu isi per baris, bisa dibuat di Notepad.
  Impor menggabung ke daftar yang sudah ada di kotak, baris
  dobel dilewati (lambang/mapping: nama/IP sama dilewati),
  hasilnya dilaporkan berapa nambah/dobel/dilewati, permanen
  sesudah klik Simpan Pengaturan. Ekspor menulis isi kotak ke
  file txt pilihan. Di client tombol daftar milik server ikut
  terkunci.
- Source sebelum edit src-plus-v25/, paket paket-plus-v26/.
  Compile MinGW bersih server+client (warning lama
  PlainMayShow/HasServerArg), strip, manifest PerMonitorV2 +
  string Impor/Ekspor txt terverifikasi, string kotak Barang
  Tagihan sudah tidak ada di exe. Belum dites live di warnet.

## v27 — kotak daftar nyatu satu baris (14 Des 2026 01:28 WIB)
- Screenshot Ade tab Umum: daftar game 1-game + pengecualian
  tampil nyatu satu baris susah dibaca (exe nempel semua).
- Akar: EDIT multiline Windows cuma memutus baris di CRLF,
  sedangkan isi file config di disk LF saja (cfg_write_any).
  Kotak daftar ANSI mkEdit menerima isi file mentah LF, jadi
  semua baris nyatu. Kotak wide mkEditU (HARGA/PENGUMUMAN/
  lambang) tidak kena karena utf8_to_w sudah menyisipkan CR.
- Fix terpusat: helper to_crlf() normalisasi LF/CR/CRLF jadi
  CRLF; mkEdit multiline memakainya buat nilai awal; refresh
  SetWindowTextA kotak kata blokir (sesudah dialog Proteksi)
  dan kategori (tambah/hapus pilihan) juga lewat to_crlf.
  dlg_text membuang CR lagi pas Simpan, file di disk tetap LF
  persis seperti sebelumnya. Impor txt v26 sudah CRLF.
- Audit semua kotak daftar satu-per-baris semua tab: daftar
  game 1-game + kecuali (Umum), kata blokir + tambahan
  (Proteksi), kategori (Database), mapping nama PC
  (Jaringan), HARGA/PENGUMUMAN (Panel Kiri), lambang barang
  (Tagihan) — semua sekarang satu isi satu baris. Dialog
  Proteksi terpisah pakai LISTBOX, tidak kena.
- Font terbaca: kotak daftar + HARGA/PENGUMUMAN pakai Consolas
  15px diskala DPI (fallback Courier New), kotak lambang
  tetap Segoe UI Emoji. Semua kotak multiline dapat scrollbar
  horizontal juga (WS_HSCROLL) selain vertikal yang sudah ada,
  mkEditU multiline dapat EM_LIMITTEXT 60000 sama mkEdit.
- Source sebelum edit src-plus-v26/, paket paket-plus-v27/.
  Compile MinGW bersih server+client (warning lama
  PlainMayShow/HasServerArg), strip, manifest PerMonitorV2 +
  string Consolas terverifikasi di exe. Belum dites live.

## v28 — layout Pengaturan tumpang tindih (14 Des 2026 01:29 WIB)
- Screenshot Ade tab Proteksi bagian Keamanan Game: baris
  Redirect menimpa checkbox Kunci drive + Huruf.
- Akar: kontrol v15 (Redirect y308, Matikan browser y340,
  Proteksi file y368) ditaruh tanpa menghitung blok Keamanan
  Game lama (label y258, Cuma 1 game y282, Kunci drive y306,
  Huruf y306-310). Redirect persis di atas Kunci drive.
- Fix tab Proteksi: Keamanan Game naik (label 254, 1-game 276,
  kunci drive/Huruf 300), Redirect turun y330, Matikan browser
  y362, Proteksi file label y390 tombol y410, catatan y442
  dipendekkan biar muat satu baris. Isi tab berakhir y460,
  muat area isi 472 tanpa scroll di 1366x768 scaling 125%.
- Audit koordinat semua kontrol 8 tab (parser rect per tab,
  overlap + tepi kanan >628 + bawah >472 + lebar teks label):
  * Database: label "(kosong = tetap)" x60 menimpa checkbox
    Aktif (12..72) -> pindah x80. Label Kategori dipendekkan.
  * Jaringan: label "(mapping diatur dari server)" right=640
    kepotong -> lebar 200 (right 620).
  * Chat: label Token Telegram kepanjangan buat kotaknya ->
    dipendekkan "(bintang = tetap)".
  * Tagihan: Lambang PC right 630 -> 625, kotak path + tombol
    Cari right 630 -> 625, label "(diatur dari server)" dan
    catatan Pilih right 628 -> 625.
  * Umum: celah kosong y168-240 (chat pindah tab Chat v15)
    diisi daftar/kecuali 1-game naik label y186 kotak y206
    tinggi 192 tombol y406, lebih banyak baris kelihatan.
  * Tampilan (bawah 303) + Panel Kiri (bawah 360): bersih,
    tidak diubah. Overlap sisa di parser cuma cabang
    #if server/client kontrol yang sama, bukan tumpang tindih.
- Source sebelum edit src-plus-v27/, paket paket-plus-v28/.
  Compile MinGW bersih server+client (warning lama
  PlainMayShow/HasServerArg), strip, manifest PerMonitorV2
  terverifikasi di kedua exe. Belum dites live.

## v29 — form akun tab Database dobel Kelola Akun (14 Des 2026 01:39-01:40 WIB)
- Screenshot Ade: dialog Kelola Akun Pelanggan (AZRIL/KAFA/IPAN/
  ADMIN/LOLO/DEA/KIKI) sama persis form akun di Pengaturan tab
  Database, "ini bukannya sama". Koreksi Ade: "yang di
  Pengaturan yang dihapus" — akun tetap di dialog Kelola Akun
  saja, dialog itu JANGAN dihapus.
- Dihapus dari tab Database: form Akun pelanggan (listbox, Nama,
  Password, checkbox Aktif, Tambah/Simpan/Hapus) + Persetujuan
  akun baru (listbox, Setujui/Tolak), handler ST_AKUN_LIST/
  ST_AKUN_TAMBAH/SIMPAN/HAPUS + ST_PENDING_OK/NO, define
  ST_AKUN/ST_PENDING/ST_AKUN_* 764-767+790-796, field SetDlg
  hAkun*/hPending, helper akun_backup/akun_update_form (cuma
  dipakai form Pengaturan). akun_add/akun_del/akun_set_aktif/
  akun_reset_pass/akun_pending_* tetap (dipakai Kelola Akun).
- Dialog Kelola Akun Pelanggan tidak disentuh: tombol Kelola
  Akun di jendela Tagihan server, tambah/reset password/aktif-
  nonaktif/hapus/setujui/tolak tetap semua di situ. String
  "Kelola Akun Pelanggan" terverifikasi di exe server,
  "Persetujuan akun baru" sudah tidak ada.
- Layout Database sesudah dihapus: folder covers naik
  (label y122, kotak y118, Cari/Buka y117), info Daftar game
  + petunjuk "Akun: tombol Kelola Akun di Tagihan." y150,
  kategori label y182, kotak kategori y202 tinggi 190 (dulu
  78, lebih banyak baris kelihatan), combobox pilihan y200,
  Tambah/Hapus Pilihan y232, catatan y268/286, impor/ekspor
  kategori y398. Isi tab berakhir y424 < area 472, tanpa
  scroll, tidak ada kontrol bertumpuk. Client: kategori/
  pilihan/impor-ekspor tetap terkunci, covers terkunci.
- Source sebelum edit src-plus-v28/, paket paket-plus-v29/.
  Compile MinGW bersih server+client (warning lama
  PlainMayShow/HasServerArg), strip, manifest PerMonitorV2
  terverifikasi. Belum dites live di warnet.

## v30 — kata blokir digabung satu daftar (14 Des 2026 01:47 WIB)
- Ade: "gabungin aja ngapain ada 2 kl gw mau nambahin ya
  tinggal nambahin". Kotak "Kata blokir" + "Kata blokir
  tambahan" di tab Proteksi jadi SATU kotak tinggi
  (460,60,165,186, label "Kata blokir (satu per baris):"),
  satu pasang tombol Impor txt/Ekspor txt di bawahnya.
- kata_blokir_gabung(): file lama kata-blokir.txt +
  kata-blokir-tambahan.txt dua-duanya dibaca, komentar #/
  baris kosong dilewati, dedup case-insensitive, urutan
  kemunculan pertama dipertahankan. Isi kotak = gabungan itu.
- Simpan Pengaturan menulis SATU file kata-blokir.txt lalu
  kata_blokir_tambahan_hapus() menghapus file tambahan lama
  (Data + sebelah exe) biar kata yang dihapus tidak hidup
  lagi. Dialog Pengaturan Proteksi terpisah sama: daftarnya
  memang sudah gabungan (prot_load_keywords), Simpan di situ
  juga menghapus file tambahan lama.
- prot_load_keywords tetap membaca dua file lama digabung
  dedup, jadi sebelum Simpan pertama pun kata tambahan tetap
  aktif. Migrasi file lama + daftar Kunci File tetap memuat
  nama file tambahan (kalau masih ada, ikut terkunci).
- Impor/ekspor txt daftar lain ID digeser -2 (6 daftar,
  ST_IMPEXP0+0..11): kata blokir, daftar/kecuali 1-game,
  kategori, mapping nama PC, lambang barang.
- Catatan: baris komentar # di file lama tidak ditampilkan
  lagi di kotak gabungan, jadi sesudah Simpan komentar itu
  hilang dari kata-blokir.txt (kata-katanya tetap semua).
- Source sebelum edit src-plus-v29/, paket paket-plus-v30/.
  Compile MinGW bersih server+client (warning lama
  PlainMayShow/HasServerArg), strip, build wajib
  build/gamemenu-v11.res. Belum dites live di warnet.

## v31 — hapus label petunjuk akun tab Database (14 Des 2026 01:51 WIB)
- Ade: label "Akun: tombol Kelola Akun di Tagihan." di
  Pengaturan tab Database "ga usah itu". Label mkLab(4,...)
  325,150 dihapus, info Daftar game dilebarkan 300 -> 610
  biar tidak ada ruang kosong bekas label. Layout lain tab
  Database tidak berubah (covers y118, kategori y182/202,
  pilihan baku kanan, impor/ekspor y398).
- Dialog Kelola Akun Pelanggan tidak disentuh.
- Source sebelum edit src-plus-v30/, paket paket-plus-v31/.
  Compile MinGW bersih server+client (warning lama
  PlainMayShow/HasServerArg), strip, build wajib
  build/gamemenu-v11.res, string label terverifikasi tidak
  ada di exe server, manifest PerMonitorV2 ada. Belum dites
  live di warnet.

## v32 — kotak isi teks berjalan (14 Des 2026 01:56 WIB)
- Ade: checkbox "Tampilkan teks berjalan" — "nulisnya di
  mana ini". Cek kode: isi ticker dari pengumuman.txt,
  kotaknya "Isi PENGUMUMAN" di tab Panel Kiri, jauh dari
  checkbox tab Umum dan hubungannya tidak kelihatan.
- Kotak baru "Isi teks berjalan:" di tab Umum persis di
  sebelah checkbox (wide UTF-8, maks 500 huruf). Simpan =
  Data\teks-berjalan.txt di server, Terapkan langsung
  tampil di strip, Batal pulihkan. Client kotak terkunci
  menampilkan teks efektif dari server (jawaban PENGUMUMAN
  yang sama, tanpa protokol baru).
- Kosongkan kotak = teks berjalan ikut isi PENGUMUMAN
  lagi seperti dulu. File ikut Kunci File + migrasi Data.
- Source sebelum edit src-plus-v31/, paket paket-plus-v32/.
  Compile MinGW bersih server+client (warning lama
  PlainMayShow/HasServerArg), strip, build wajib
  build/gamemenu-v11.res, manifest PerMonitorV2 ada.
  Belum dites live di warnet.

## v33 — barang lambang + kategori sinkron server ke client (14 Des 2026 02:05-02:06 WIB)
- Screenshot Ade: daftar lambang ada Kopi=☕ tapi dropdown
  Barang form Tagihan cuma Billing/Jajanan/Es. Akar: gabungan
  nama lambang ke barang.txt cuma terjadi sekali pas Simpan
  Pengaturan (v26); dropdown client diisi sekali pas dialog
  dibuka dan tombol Muat Ulang tidak refresh Barang.
- Fix barang: barang_load() sekarang selalu menggabung nama
  dari daftar lambang tagihan.txt (sebelah exe + Data\) tiap
  dipanggil — form Tambah server, BARANG_LIST ke client, dan
  dialog Daftar Barang membaca gabungan segar. Simpan juga
  menyamakan salinan barang.txt sebelah exe (tidak ada salinan
  basi). Dropdown Barang server refresh tiap dibuka
  (CBN_DROPDOWN, pilihan dipertahankan); client
  client_barang_refresh() dari BARANG_LIST tiap dropdown
  dibuka + tombol Muat Ulang + dialog dibuka.
- Screenshot Ade: server kategori banyak tampil, client cuma
  Offline/All/Online/Aplikasi. Akar: kategori pilihan memang
  belum ada protokol server->client; client cuma baca
  kategori.txt lokal kosong (batasan v18).
- Fix kategori: protokol baru KATEGORI_LIST (KITEM ... + END),
  server baca kategori.txt segar tiap request. Client cache
  g_kategoriServer diisi pas refresh dari server (nyala/Muat
  Ulang), refresh berkala latar, dan tiap dropdown kategori
  dibuka; fill_categories client = kategori server + lokal.
  Sesudah Pengaturan disimpan fill_categories+refilter jalan.
  Server lama tanpa KATEGORI_LIST: cache lama tetap dipakai.
- Catatan: hapus barang di dialog Daftar Barang tidak
  menghapus nama yang masih ada di daftar lambang (lambang
  yang menang, sesuai aturan nama lambang wajib masuk).
- Source sebelum edit src-plus-v32/, paket paket-plus-v33/.
  Compile MinGW bersih server+client (warning lama
  PlainMayShow/HasServerArg), strip, build wajib
  build/gamemenu-v11.res, manifest PerMonitorV2 ada, string
  KATEGORI_LIST ada di kedua exe. Belum dites live di warnet.

## v34 — simpan daftar lambang persisten, Jus tidak hilang (14 Des 2026 02:15-02:17 WIB)
- Laporan Ade: nambahin Jus di daftar lambang tab Tagihan,
  Simpan, dialog ketutup, buka lagi Jus tidak ada (screenshot
  kotak cuma Jajanan/Es/Kopi, Billing juga tidak tampil).
- Akar utama: baris lambang tanpa "=" (mis. "Jus<emoji>",
  pola yang sama terlihat di screenshot "susu<emoji>" 01:01)
  ditulis apa adanya pas Simpan lama, tapi baca ulang dialog
  membuang baris tanpa "=" -> baris baru hilang sesudah
  Simpan+buka lagi. Akar pendamping: default
  Billing/Jajanan/Es cuma diisi kalau tagihan.txt kosong
  TOTAL dan Simpan menulis isi kotak saja, jadi sekali
  Billing kelewat dari kotak/file hilang permanen; dan
  cfg_write_any membandingkan salinan Data\ padahal menulis
  sebelah exe, jadi tulisan bisa dilewati kalau salinan
  Data\ kebetulan sama (salinan exe yang dibaca dialog+bot
  tetap basi).
- Fix: lambang_parse_into() menerima baris tanpa "=" (nama =
  bagian awal, sisa = emoji) dan menyimpannya normal sebagai
  Nama=emoji; baca dialog menggabung semua nama lama dari
  DUA salinan tagihan.txt (sebelah exe + Data\) dedup;
  Simpan menggabung isi kotak + nama lama dedup (nilai kotak
  menang, hapus sengaja dihormati kecuali Billing), Billing
  default SELALU ada, dua salinan tagihan.txt disamakan,
  lalu diverifikasi baca ulang (nama gabungan wajib ada,
  kalau tidak gagal simpan dilaporkan, dialog tetap terbuka).
  barang_load() + barang.txt selalu memuat Billing; nama
  gabungan lambang ikut barang.txt. Bot (ChatGabung) juga
  membaca baris tanpa "=" dan fallback Data\tagihan.txt.
- Source sebelum edit src-plus-v33/, paket paket-plus-v34/.
  Compile MinGW bersih server+client (warning lama
  PlainMayShow/HasServerArg), strip, build wajib
  build/gamemenu-v11.res, manifest PerMonitorV2 ada.
  Belum dites live di warnet.

## v35 — hapus barang/lambang hilang server+client, daftar lengkap, Muat Ulang cepat (14 Des 2026 02:28-02:29 WIB)
- Laporan Ade: Jus sudah dihapus di server + Simpan, Muat
  Ulang di client, dropdown Barang client masih ada Jus
  (screenshot 02:28). Screenshot lain: daftar lambang cuma
  Es/Kopi, Billing/Jajanan hilang lagi. Muat Ulang juga delay.
- Akar Jus tidak hilang: Simpan Pengaturan menggabung
  barang.txt lama UTUH tanpa kecuali (v26/v34 "isi lama tidak
  hilang"), jadi nama yang dihapus sengaja dari daftar
  lambang tetap tinggal di barang.txt server, barang_load()
  membacanya, BARANG_LIST tetap mengirim Jus ke client.
  Client refresh sebenarnya sudah mengganti isi dropdown,
  tapi server masih mengirim Jus. Pendamping: barang_del
  (dialog Daftar Barang) tidak menghapus baris lambang di
  tagihan.txt, jadi barang_load() menghidupkannya lagi;
  barang_save_locked cuma menulis salinan Data\, salinan
  sebelah exe basi bisa menang lagi.
- Akar Billing/Jajanan hilang dari kotak: nama yang cuma
  tersisa di barang.txt tidak pernah ditampilkan lagi di
  daftar lambang (gabungan v34 cuma dua salinan tagihan.txt).
- Fix: Simpan mencatat nama yang dihapus sengaja (ada di
  kotak awal, tidak ada di kotak akhir, kecuali Billing) dan
  membuangnya juga dari barang.txt; barang_del/barang_rename
  ikut menghapus/mengganti baris lambang di dua salinan
  tagihan.txt (tagihan_lambang_ubah); barang_save_locked
  menulis dua salinan barang.txt disamakan;
  lambang_disk_gabung ikut menggabung nama dari dua salinan
  barang.txt (emoji default per nama dikenal, lain paket)
  jadi yang tidak dihapus Ade tidak hilang, dan hapus
  sengaja dibersihkan dari dua file sekaligus jadi tidak
  hidup lagi. Client: sesudah BARANG_LIST sukses, cache
  barang.txt lokal client (Data\ + sebelah exe) dihapus,
  daftar client hanya dari server.
- Muat Ulang cepat: timeout LAN pendek+jelas di jalur Muat
  Ulang (connect/HELLO 1200 ms, baris 2000 ms; dulu 3/3/5
  dtk sinkron UI thread) buat LIST, KATEGORI_LIST,
  BARANG_LIST; bitmap cover lama dipakai ulang per nama file
  cover di net_fetch_list dan client_load_covers melewati
  game yang bitmapnya sudah ada (dulu decode ulang semua
  cover dari cache tiap Muat Ulang).
- Source sebelum edit src-plus-v34/, paket paket-plus-v35/.
  Compile MinGW bersih server+client (warning lama
  PlainMayShow/HasServerArg), strip, build wajib
  build/gamemenu-v11.res, manifest PerMonitorV2 ada di
  kedua exe. Belum dites live di warnet.

## v36 (14 Des 2026 02:36 WIB) hapus barang permanen
Jus sudah dihapus+Simpan+Muat Ulang v35 masih ada di client.
Akar: gabungan semua salinan lama menghidupkan nama basi.
Fix: kotak lambang otoritatif, tombstone barang-hapus.txt
ditolak semua jalur baca, tulis paksa+verifikasi dua salinan
tagihan/barang, client refresh retry+peringatan gagal,
HELLO VER=36. Paket paket-plus-v36.

## v37 maximize tab Tampilan + langsung berlaku (14 Des 2026 02:46 WIB)
- Ade cari menu PC nyala langsung maximize di tab Tampilan tidak
  ada (checkbox lama di tab Panel Kiri), lalu maximize kok tidak
  fungsi. Basis v35 yang terkonfirmasi bisa, v36 tidak dipakai
  (source v36 disimpan src-plus-v36/).
- Checkbox "Buka maximize (PC nyala langsung maximize)" pindah
  Panel Kiri -> tab Tampilan y312. set_apply: berubah = langsung
  ShowWindow SW_MAXIMIZE/SW_RESTORE pas Terapkan/Simpan, Batal
  balikin. Startup CreateWindow WS_MAXIMIZE + SW_SHOWMAXIMIZED +
  cek IsZoomed, instance kedua ikut maximize. maksimal= di
  Data\tampilan.txt tetap sama.
- Paket paket-plus-v37/ -> GameMenuPlus-v37.zip.

## v38 maximize paksa + judul versi exe (14 Des 2026 03:02 WIB)
- Ade pasang v37 maximize masih tidak bisa, judul keluar
  [v33.57]. Akar judul: suffix hardcoded [v33.57] di exe semua
  versi Plus, bukan config; exe lama/baru tidak terbedakan
  (screenshot checkbox Panel Kiri "butuh restart" membuktikan
  saat itu exe lama yang jalan). v38 GM_VERSION=v38, suffix
  versi lama di judul= config dibuang, judul tampil [v38].
- Akar maximize v37: set_apply hanya ShowWindow kalau nilai
  checkbox berubah (mk != g_maksimal); maksimal= sudah 1 +
  jendela normal = centang+Simpan diam. ShowWindow sekali
  tanpa verifikasi, owner disable selama dialog modal, dan
  save_tampilan cuma menulis Data\ (salinan exeDir basi
  maksimal=0 bisa menang kalau Data\ hilang).
- Fix: force_maximize() dari keadaan jendela asli IsZoomed,
  berurutan ShowWindow SW_MAXIMIZE -> SC_MAXIMIZE ->
  SetWindowPos sebesar rcWork monitor (fisik, scaling 125%
  client 1366x768), log JENDELA maximize why/zoomed/rect/work.
  Dipakai set_apply, set_cancel, sesudah dialog Pengaturan
  tutup (owner enable lagi), startup WinMain + timer 600ms
  IDT_MAXIMIZE, instance kedua. Log START versi/maksimal/
  zoomed/judul. save_tampilan CopyFile samakan salinan
  sebelah exe.
- Source sebelum edit src-plus-v37/, paket paket-plus-v38/
  -> GameMenuPlus-v38.zip. Compile MinGW bersih server+client
  (warning lama PlainMayShow/HasServerArg), strip, build
  wajib build/gamemenu-v11.res, manifest PerMonitorV2 ada di
  kedua exe, string [v38] terverifikasi, [v33.57] nol.
  Belum dites live di warnet.

## v39 Simpan tampilan wajib tertulis + terverifikasi (14 Des 2026 03:11 WIB)
- Ade centang Buka maximize sudah kesimpen dari tadi
  (screenshot v38 tab Tampilan), tapi log START
  maksimal=0 zoomed=0. Akar: save_tampilan lama
  fopen("w") gagal = return diam-diam, CopyFile salinan
  sebelah exe gagal = diam, g_saveFail tidak pernah diisi
  jalur ini, jadi dialog Pengaturan tutup seolah
  tersimpan padahal maksimal= di disk tetap 0 (file
  readonly / sisa Kunci File icacls deny / salinan basi).
- Fix: save_tampilan() bool, isi dibangun sekali,
  ditulis paksa ke DUA salinan tampilan.txt (Data\ +
  sebelah exe) sendiri-sendiri, atribut readonly
  dibersihkan dulu, sesudah tulis dibaca ulang
  dua-duanya (tampilan_maksimal_di_file) dan maksimal=
  wajib sama dengan checkbox. Gagal salah satu =
  g_saveFail diisi tampilan.txt, ST_SAVE tampil pesan
  "Gagal menulis file: tampilan.txt" + dialog tetap
  terbuka. Hasil dicatat GameMenu.log baris SIMPAN
  (dua salinan ok / salinan=.. GAGAL path=..).
  GM_VERSION v39, judul [v39].
- Catatan tes: maximize per PC, centang+Simpan harus di
  client yang mau maximize (simpan di server tidak
  mengubah client).
- Source sebelum edit src-plus-v38/, paket
  paket-plus-v39/ -> GameMenuPlus-v39.zip. Compile MinGW
  bersih server+client (warning lama PlainMayShow/
  HasServerArg), strip, build wajib
  build/gamemenu-v11.res, manifest PerMonitorV2 ada di
  kedua exe, string [v39]/dua salinan ok terverifikasi,
  v38 nol. Belum dites live di warnet.

## v40 maximize ikut server + checkbox disk-truth (14 Des 2026 03:20-03:21 WIB)
- Bukti Ade: di server kebuka langsung maximize, client
  tidak; checkbox "sudah kecentang dari tadi" tapi log
  client START maksimal=0 tanpa baris SIMPAN. Akar:
  (1) maksimal= config PER-PC (tampilan.txt folder exe
  masing-masing), centang+Simpan di server cuma menulis
  disk server; setting global lain (CLOSEAFTER/MINIMIZE/
  CANCLOSE) dikirim token HELLO, maksimal tidak.
  (2) Checkbox tampil dari memori g_maksimal (default 1);
  Terapkan mengubah memori tanpa menulis file, jadi
  kecentang padahal disk 0, restart balik normal.
  (3) Dua salinan bisa beda, load_tampilan cuma baca
  Data\ dulu, salinan basi maksimal=0 menang.
- Fix: server HELLO tambah token MAKSIMAL=%d; client
  terima MAKSIMAL=1 -> g_maksimal=1, maksimal_tulis_disk
  (1,"dari-server") ke dua salinan client, PostMessage
  WM_APP+44 force_maximize di UI thread. MAKSIMAL=0
  server tidak memaksa client 0 (centang lokal per-PC
  tetap). server-cache.txt ikut maksimal=, server mati
  cache 1 tetap maximize + tulis disk.
- maksimal_tulis_disk(): tulis hanya baris maksimal= ke
  dua salinan (isi lain utuh, salinan belum ada meniru
  satunya), verifikasi baca ulang dua-duanya, log SIMPAN
  maksimal=.. why dua salinan ok/GAGAL, gagal g_saveFail,
  file Kunci File dibuka sementara lalu dikunci lagi.
  Dipakai set_apply (Terapkan+Simpan langsung maximize +
  tertulis), set_cancel (snapshot ditulis balik).
- maksimal_baca_disk() OR dua salinan, load_tampilan
  merge OR; maksimal_sinkron_disk() di startup WinMain
  (sebelum jendela dibuat) + buka Pengaturan (sebelum
  snapshot/checkbox): memori dari disk, dua salinan
  disamakan tertulis. Kecentang wajib maksimal=1 disk.
  GM_VERSION v40.
- Source sebelum edit src-plus-v39/, paket
  paket-plus-v40/ -> GameMenuPlus-v40.zip. Compile MinGW
  bersih server+client (warning lama PlainMayShow/
  HasServerArg di ChatGabung.c), strip, build wajib
  build/gamemenu-v11.res, manifest PerMonitorV2 ada di
  kedua exe, string MAKSIMAL=/[v40] terverifikasi, [v39]
  nol. Belum dites live di warnet.

## v41 Pengaturan client dihapus, maximize tetap ikut server (14 Des 2026 03:31-03:32 WIB)
- Perintah Ade: "ya apus buat kaya kemarin aja" (Pengaturan
  di client tidak ada gunanya, isinya punya server) +
  "maximize jangan dihilangin lagi. Pengaturan client
  dihapus tapi maximize client ngikut server wajib tetap
  jalan."
- Client: tombol Pengaturan bar bawah tidak dibuat lagi
  (hSet khusus GM_IS_SERVER), layout_bottom_bar client
  Tagihan/Antrean PC/Statistik geser kanan tanpa celah,
  settings_dialog client langsung return false, handler
  ID_SET client tidak membuka apa-apa, pw_prompt_client
  dimatikan (#if 0). Server Pengaturan tetap lengkap.
- Maximize TIDAK disentuh: token MAKSIMAL= HELLO v40,
  client MAKSIMAL=1 -> force_maximize + maksimal=1 dua
  salinan disk client, startup langsung maximize.
  GM_VERSION v41.
- Source sebelum edit src-plus-v40/, paket
  paket-plus-v41/ -> GameMenuPlus-v41.zip. Compile MinGW
  bersih server+client (warning lama PlainMayShow/
  HasServerArg di ChatGabung.c), strip, build wajib
  build/gamemenu-v11.res, manifest PerMonitorV2 ada di
  kedua exe, string MAKSIMAL=/[v41] terverifikasi, [v40]
  nol. Belum dites live di warnet.

## v42 MAKSIMAL dua arah: lepas centang server membalikkan client (14 Des 2026)
- Lubang v40/v41: client hanya bereaksi MAKSIMAL=1 dari
  server (maximize + maksimal=1 dua salinan disk client);
  MAKSIMAL=0 diabaikan karena dulu matiin maximize per-PC
  lewat Pengaturan client. Pengaturan client dihapus v41,
  jadi client yang sudah maximize tidak bisa dibalikin
  normal dari mana pun kecuali edit tampilan.txt manual --
  melanggar "maximize diatur dari server saja".
- Fix client saja (server perilaku sama, cuma GM_VERSION
  v42): maksimal_dari_server(mk, why) simetris buat HELLO
  ("dari-server") + server-cache ("cache-server"). Nilai
  berubah (transisi g_maksimal) -> g_maksimal=mk,
  maksimal_tulis_disk(mk) dua salinan terverifikasi (log
  SIMPAN maksimal=mk why dua salinan ok/GAGAL),
  PostMessage WM_APP+44. Nilai sama tapi disk beda/belum
  lengkap -> tulis disk saja. Nilai sama + disk sama ->
  diam total: HELLO/refresh berkala tidak kedip, tidak
  melawan maximize/restore manual user. Token MAKSIMAL
  tidak ada (server lama) -> nilai disk lokal tetap.
- Handler WM_APP+44 simetris: g_maksimal=1 -> force_maximize
  (persis v41), g_maksimal=0 -> force_restore_normal baru:
  zoomed SW_RESTORE ke ukuran normal; minimize-dari-maximize
  tidak pop-up (cabut WPF_RESTORETOMAXIMIZED, tetap minimize,
  restore manual berikutnya mendarat normal); rect sebesar
  area kerja tanpa status zoomed (sisa fallback SetWindowPos
  v38) dikecilkan 1120x680 tengah. Sudah normal = diam,
  tanpa log. Aksi tercatat log JENDELA restore-normal
  why zoomed/iconic/rect/work.
- Startup client sebelum server nyambung tetap nilai disk
  (maksimal_sinkron_disk), sesudah HELLO ikut server; timer
  startup 600ms cek g_maksimal terkini jadi tidak maximize
  ulang sesudah MAKSIMAL=0. Server mati: cache maksimal=
  dua arah (cache 0 juga membalikkan). Pengaturan client
  tetap tidak ada. GM_VERSION v42, judul [v42] dua exe.
- Source sebelum edit src-plus-v41/, paket
  paket-plus-v42/ -> GameMenuPlus-v42.zip. Compile MinGW
  bersih server+client (warning lama PlainMayShow/
  HasServerArg di ChatGabung.c), strip, build wajib
  build/gamemenu-v11.res, manifest PerMonitorV2 ada di
  kedua exe, string [v42]/MAKSIMAL/restore-normal
  terverifikasi, [v41] nol, string persis "Pengaturan"
  nol di exe client. Belum dites live di warnet.

## v43 Pengaturan client balik TERBATAS kayak kemarin (14 Des 2026)
- Koreksi Ade 14 Des 03:55 WIB: "kemren pengaturan di client
  ada tapi terbatas", "sekarang lu ilngin total?" -- v41/v42
  SALAH menghapus Pengaturan client total. Maksud Ade sejak
  03:31 ("ya apus buat kaya kemarin aja", "cuma ada beberapa"):
  hapus pengaturan SERVER dari client, balikin Pengaturan
  client terbatas kayak v13/v33.22.
- Client: tombol Pengaturan bar bawah balik (layout v40:
  Tagihan/Antrean PC/Statistik/Pengaturan), dibuka lewat
  pw_prompt_client (password server kalau ada). Dialog client
  HANYA 2 tab: Tampilan + Umum. Tab Panel Kiri/Proteksi/
  Database/Jaringan/Chat/Tagihan tidak ada di tab control
  client, tidak bisa diakses. Server tetap 8 tab persis v42.
- Tab Tampilan client: kontrol lokal PC itu (zoom/lebar/
  tinggi/skin/background/judul/gambar latar). Checkbox "Buka
  maximize" TETAP KELIHATAN tapi disabled, label "Buka
  maximize (diatur dari server)"; maximize client diatur
  server saja, MAKSIMAL= dua arah v42 tidak disentuh.
- Tab Umum client: HANYA "Tampilkan teks berjalan" + "Chat
  aktif (ON/OFF chat)" + catatan chat, rapi di atas. Kontrol
  global/server (bisa ditutup X, tutup sesudah main,
  minimize, daftar/kecuali 1-game, isi teks berjalan)
  dikeluarkan dari tab Umum client + disembunyikan. Chat
  aktif satu kontrol: client di Umum, server tetap tab Chat.
- Audit ikut simpan client (guard GM_IS_SERVER/client):
  set_apply client tidak membaca proteksi/umum global/panel
  kiri/maximal dari kontrol tersembunyi; set_save_extra
  client berhenti sesudah judul (tidak menulis harga/
  pengumuman/teks-berjalan, daftar/kecuali, kata-blokir/
  proteksi, kategori, server.txt/port/inbox/nama-pc/
  pc-nama, telegram token+Chat ID, operator, call-interval,
  tagihan/lambang, barang, utang-path, covers-path, dan
  tidak remove nama-pc.txt); set_validate client skip
  (token/redirect/port server); ST_SAVE client tidak
  prot_save_active; handler tombol tab server dimatikan di
  client; set_cancel client tidak menulis maksimal=/tidak
  force-restore jendela, tidak db_reopen/prot_load, tidak
  menimpa jaringan/database/isi panel+ticker dari server,
  g_maksimal dipertahankan melewati load_tampilan; buka
  dialog client tidak maksimal_sinkron_disk; tutup dialog
  client tidak force_maximize. Simpan client hanya config
  lokal yang ditampilkan: tampilan.txt lokal (maksimal=
  nilai server yang tidak diubah dialog), skin, ticker,
  chat-onoff.txt.
- GM_VERSION v43, judul [v43] dua exe, [v42] nol, string
  "Pengaturan" ada lagi di exe client, label maximize
  "(diatur dari server)" ada di client. Source sebelum edit
  src-plus-v42/, paket paket-plus-v43/ ->
  GameMenuPlus-v43.zip. Compile MinGW bersih server+client
  (warning lama PlainMayShow/HasServerArg), strip, build
  wajib build/gamemenu-v11.res, manifest PerMonitorV2 ada.
  Belum dites live di warnet.

## v43 miscall ring tidak kehapus (14 Des 2026 04:04 WIB)
- Screenshot Ade: 8x [PC-10] MINTA PANGGILAN menumpuk tidak
  kehapus sesudah panggilan selesai.
- Akar: id ring cuma di memori g_ringMsgIds; program ditutup /
  exe diganti / restart di tengah panggilan = id hilang, CALLEND
  tidak pernah jalan, ring nyangkut selamanya. Hapus gagal juga
  dibuang diam-diam (g_ringMsgCount=0), token kosong membuang id.
- Fix ChatGabung.c: id ring ditulis ke ring-ids.txt sebelah exe
  tiap ring terkirim (RingIdsSave); worker start menghapus sisa
  ring yatim sesi lalu (RingCleanupLeftover); CALLEND retry hapus
  3x per id (RingDeleteAll), yang tetap gagal disimpan lagi ke
  file untuk dicoba start berikutnya; token kosong tidak lagi
  membuang id. Log: PANGGILAN akhir (callend/start) + ring yatim.
- Digabung ke v43 yang sama (Pengaturan client balik terbatas),
  build ulang server+client bersih, strip, gamemenu-v11.res,
  manifest PerMonitorV2, string ring-ids.txt + [v43] terverifikasi.
  Belum dites live di warnet.

## v44 — token Telegram hanya di server + kunci config client (14 Des 2026)
- Client tidak perlu/tidak membaca telegram.txt; chat + Panggil Operator client lewat server (GET /kirim port 18900), server kirim/hapus ring pakai tokennya. Hapus telegram.txt sisa di folder client manual; jangan hapus di server. Pasang exe server dulu baru client.
- Config client (Data + sebelah exe) dikunci otomatis tiap client start seperti Kunci File server (hidden+system+readonly+NTFS deny); games_cache/server-cache hidden+system saja. Program baca/tulis normal (simpan unlock/relock). Backup sekali Data\backup-config.
- Selain dua hal itu sama persis v43. Belum dites live di warnet.

## v45 — backup-config ikut dikunci (14 Des 2026)
- Ade: backup di Data\backup-config bisa diedit lalu ditimpa ke file asli, gimana nguncinya. Dulu cfg_lock_apply mengunci file config saja, folder backup tidak disentuh.
- Fix GameMenuChat.cpp saja (ChatGabung.c tidak berubah): cfg_backup_lock_apply() rekursif seluruh isi backup-config hidden+system+readonly + icacls deny (W,D) /T /C; Buka Kunci remove:d /T + atribut normal. Dipanggil di akhir cfg_lock_apply(lock) jadi Kunci File server + kunci otomatis client + relock sesudah Simpan semua ikut. Sebelum bikin backup baru kunci backup dibuka sebentar lalu dikunci lagi, jadi backup baru tetap kebuat walau backup lama terkunci. Reparse point dilewati.
- Server sudah terkunci dari v44: klik Kunci File sekali lagi sesudah ganti exe biar backup lama ikut terkunci. Client otomatis pas start.
- Selain itu sama persis v44. GM_VERSION v45. Build MinGW bersih server+client, strip, gamemenu-v11.res. Belum dites live di warnet.

## v46 — password sudah diatur tidak minta atur lagi (14 Des 2026)
- Gejala Ade: status "Password: sudah diatur", File config
  TERKUNCI, klik Kunci File muncul "Atur password Pengaturan
  dulu sebelum kunci file".
- Akar: pw_has/pw_check hanya membaca satu salinan
  password.txt (Data\ dulu); salinan kosong/tidak terbaca
  menutupi hash di sebelah exe, dan handler Kunci/Buka
  sama-sama menolak saat !pw_has() sehingga Buka Kunci ikut
  terblokir.
- Fix: baca dua salinan (Data\ + sebelah exe), baris hash
  pertama tidak kosong; file ada ukuran>0 tapi tidak terbaca
  tetap dianggap sudah diatur; pesan atur password hanya
  untuk Kunci File. Yang lain sama persis v45.
- Pasang ganti dua exe server dulu baru client, Data/config
  jangan dihapus. Belum dites live di warnet.

## v47 — /utang server mati sesudah kunci/buka/simpan (14 Des 2026 21:38 WIB)
- Gejala Ade: /utang 21:38 tidak dibalas sesudah server diganti
  v44-v46 + Kunci/Buka Kunci; client belum diganti, akar di server.
- Akar: cfg_lock_apply(false) menulis decrypt telegram.txt SEBELUM
  deny/readonly dicabut (gagal diam-diam, file nyangkut ENC1);
  relock saat readonly+deny juga gagal tulis ENC1 diam-diam;
  Simpan Pengaturan menimpa telegram.txt dengan nilai dialog walau
  kosong/invalid (origToken kosong kalau file tidak terbaca saat
  dialog dibuka; kotak hToken malah ke-comment sejak v28, tidak
  pernah dibuat) -> token server kosong/invalid -> poll mati.
- Fix minimal: unlock cabut deny/atribut dulu baru decrypt;
  lock cabut deny/atribut telegram dulu, tulis ENC1, verifikasi
  readback decode sama, gagal = telegram tidak dikunci + plain
  ditulis balik; guard Simpan tidak menimpa token/chatid valid
  di disk dengan kosong/invalid (hapus hanya checkbox Hapus);
  hToken mkEdit dibetulkan; ReadConfig server fallback
  Data\telegram.txt kalau sebelah exe kosong/invalid + log.
- Edit poster/unlock dari tugas v47 yang dibatalkan Ade dibuang,
  baseline v46. GM_VERSION v47. Build MinGW bersih server+client
  (warning lama PlainMayShow/SaveSharedLastPc/HasServerArg),
  strip, gamemenu-v11.res, string [v47]/kirim/fallback ada,
  [v46] nol. Belum dites live di warnet.
- Pasang: matikan server lama, ganti exe server dulu, jalanin,
  /utang. Kalau token server sudah terlanjur kosong: copy
  telegram.txt folder client (belum dihapus) ke F:\GameMenuPlus,
  restart server.

## v48 — daftar game tinggal 9 Roblox, database lama dipulihkan (14 Des 2026 21:47 WIB)
- Gejala Ade: /utang bener di v47 tapi daftar game server tinggal
  9 Roblox, 27 game lama + cover ilang.
- Akar: db_path= tampilan.txt ketimpa kosong dari salinan basi
  (Data\ vs exe) sesudah siklus Kunci/Simpan v44-v47; load_tampilan
  cuma baca satu salinan, database baru di sebelah exe ke-seed
  9 Roblox persis screenshot.
- Fix minimal GameMenuChat.cpp saja: db_path= kosong tidak
  menutupi salinan satunya; db_open server kalau DB kosong/cuma
  seed Roblox <=9 mencari games.db lama terbanyak >9 dari
  db_path= backup-config + folder Database/Data/exe +
  D:\Game Menu Server\Database/Data + F:\GameMenu-v29-lengkap\
  Database + F:\GameMenuPlus, membuka itu, save_tampilan
  menyimpan db_path= balik, log DB-PULIH. covers_dir baca dua
  salinan covers-path.txt. DB sah >9 tidak disentuh.
- GM_VERSION v48, yang lain sama persis v47. Paket
  paket-plus-v48/ -> GameMenuPlus-v48.zip. Build gamemenu-v11.res,
  string [v48]/DB-PULIH ada, [v47] nol. Belum dites live.
- Pasang: ganti exe server dulu, Data/config jangan dihapus,
  cek judul [v48], game balik 27, /utang tetap dibalas.

## v49 — poster sebagian ilang + pengaturan berubah semua (14 Des 2026 21:52 WIB)
- Gejala Ade v48: 27 game balik, poster Euro Truck/Free Fire/
  Kill-Game/Left 4 Dead/LostSaga/Mobile Legend/NFS/Perbaiki
  Waktu/Point Blank BTG+Redemption/YTDownloader ilang, yang
  lain tampil; pengaturan berubah semua. Target Ade: balik
  perilaku v43 yang enak + hanya perbaikan token server saja
  (v44), kunci backup (v45), password (v46), /utang (v47),
  database pulih (v48).
- Akar poster: load_covers/server_send_cover cuma cari satu
  folder covers_dir() nama persis database. File ada di folder
  lain (F:\GameMenuPlus\covers, F:\GameMenuClient\covers_cache,
  D:\Game Menu Server\covers/Database\covers) atau nama beda
  dikit = dianggap hilang.
- Akar pengaturan: config dibaca salinan Data\ dulu saja
  (data_path_read cek ada, bukan isi), salinan basi/kosong
  menutupi salinan bagus, Simpan menimpa dua salinan.
- Fix GameMenuChat.cpp saja, ChatGabung.c tidak berubah:
  cover_dirs/scan/find semua folder dikenal + variasi
  ekstensi/nama/normalisasi/awalan terpanjang;
  cfg_pulih_terbaik() sebelum load_tampilan gabung tampilan
  per kunci dari salinan skor tertinggi (backup-config semua
  tanggal/Data/exe/F:\GameMenuPlus/D:\Game Menu Server),
  file teks lain pulih hanya kalau sekarang kosong, config
  bagus tidak ditimpa, log CFG-PULIH, kunci buka-kunci lagi.
- GM_VERSION v49. Paket paket-plus-v49/ -> GameMenuPlus-v49.zip.
  Build gamemenu-v11.res. Belum dites live.
- Pasang: ganti exe server dulu, Data/config jangan dihapus,
  cek [v49], poster semua, pengaturan lama balik, /utang.

## v50 — audit cfg_pulih v49 (14 Des 2026)
- Audit v49: cfg_pulih jalan tiap start tanpa marker, skor
  salinan tanpa recency bisa menimpa config bagus dengan
  backup basi + menghidupkan nilai sengaja dikosongkan tiap
  restart, unlock/relock+decrypt telegram tiap boot, client
  ikut baca folder server, poster awalan-terpanjang bisa
  salah pasang.
- Fix GameMenuChat.cpp saja, ChatGabung.c tidak berubah:
  cfg_pulih sekali saja marker Data\cfg-pulih-v50.txt
  (sudah ada = balik tanpa sentuh apa-apa); tampilan ada =
  gabung kunci HILANG saja ditambah di akhir, isi sekarang
  persis termasuk kunci kosong sengaja, tampilan hilang
  total baru pulih utuh; sumber urut mtime terbaru (tampilan
  per kunci + file teks), file teks hanya kalau sekarang
  kosong; unlock hanya kalau ada tulisan; client lewati
  folder server di cfg_sumber + cover_dirs; cover_find nama
  persis semua folder dulu, awalan terdekat (selisih panjang
  terkecil).
- GM_VERSION v50. Source sebelum edit src-plus-v49/. Paket
  paket-plus-v50/ -> GameMenuPlus-v50.zip. Build
  gamemenu-v11.res, strip. Verifikasi: string [v50] +
  cfg-pulih-v50 di dua exe, [v49] nol, exe client tidak
  mengandung folder server. Belum dites live.
- Pasang: ganti dua exe server dulu, Data/config jangan
  dihapus, cek [v50], restart dua kali pengaturan tidak
  berubah sendiri, /utang tetap dibalas.

## v51 password Pengaturan cocok salinan mana pun (14 Des 2026)
- Gejala Ade: password pertama bener, sekarang "Password
  salah", tidak pernah diganti.
- Akar: pw_read_hash mengambil hash pertama tidak kosong
  (Data\ dulu); salinan Data basi/beda dari siklus
  kunci/backup/pulih menutupi hash asli di sebelah exe.
- Fix GameMenuChat.cpp saja, ChatGabung.c tidak berubah:
  pw_hashes membaca Data + sebelah exe, dua-duanya diterima;
  backup-config semua tanggal + folder lama server hanya
  dipakai kalau Data+exe dua-duanya tidak terbaca, supaya
  password yang sengaja diganti/dihapus tidak hidup lagi
  dari backup. pw_set menulis dua salinan + verifikasi
  baca-ulang (hash bagus tidak ditimpa kosong); hapus
  password eksplisit menghapus juga salinan backup.
- GM_VERSION v51. Source sebelum edit src-plus-v50/. Paket
  paket-plus-v51/ -> GameMenuPlus-v51.zip. Build
  gamemenu-v11.res, strip.
- Pasang: ganti dua exe server dulu, Data/config jangan
  dihapus, cek [v51], buka Pengaturan pakai password lama
  yang sama, /utang tetap dibalas. Belum dites live.

## v53 CPU turun + audit v52 (14 Des 2026)
- Gejala Ade: CPU naik sampai 4% di v52.
- Akar: file terkunci deny-read; tiap baca config spawn
  cmd+icacls 2x. Poll chat 2 dtk + proteksi 1 dtk +
  ticker 3 dtk = belasan spawn proses/detik.
- Fix: cache isi file per path (mtime+ukuran) di
  cfg_fopen_baca + ReadTextFileW; proteksi baca config
  hanya saat browser di depan; ticker 200 ms/8px.
  Perilaku sama, ganti config tetap langsung berlaku
  (mtime berubah = baca ulang).
- Audit v52 sekalian: unlock startup dihapus (instance
  kedua tidak lagi membuka kunci), semua bacaan runtime
  file terkunci lewat cfg_fopen_baca, ReadTextFileW
  hanya utak-atik deny kalau marker config-lock.txt ada
  + basename di daftar kunci.
- GM_VERSION v53. Source sebelum edit src-plus-v52/.
  Paket paket-plus-v53/ -> GameMenuPlus-v53.zip.
- Pasang: ganti dua exe server dulu baru client,
  Data/config jangan dihapus, cek [v53], CPU idle
  harus turun jauh di bawah 4%, panel client tampil,
  /utang dibalas, klik exe kedua tidak membuka kunci.
  Belum dites live di warnet.

## v54 audit v53 B1-B5 (14 Des 2026 22:48 WIB)
- Audit independen v53: jangan anggap final. B1
  maksimal_tulis_disk unlock-all lalu cek relock
  cfg_is_locked() yang marker-nya sudah dihapus unlock,
  jadi tidak pernah relock (kunci bolong permanen +
  telegram plaintext; pemicu maksimal beda/hilang,
  buka/simpan/batal Pengaturan, HELLO client beda).
  Fix: tangkap wl sebelum unlock, relock hanya kalau
  sempat unlock.
- B2 cache cfg_fopen_baca bergantung tmpfile() msvcrt
  (root drive CWD, ditolak user biasa) tanpa fallback:
  config kebaca kosong, password benar ditolak,
  ensure-default bisa menimpa daftar-game/proteksi/
  kategori. Fix: fallback %TEMP% FILE_FLAG_DELETE_ON_CLOSE
  (GameMenu + chat CfgFopenBacaW).
- B5 maksimal_sinkron_disk jalan sebelum mutex
  single-instance, instance kedua bisa memicu B1 lalu
  keluar. Fix: dipindah sesudah cek mutex.
- B3 sisa fopen polos file terkunci: ChatGabung
  utang-path.txt/pc-nama.txt/tagihan.txt sekarang lewat
  CfgFopenBacaW (ReadTextFileW); backup QRIS buat Batal
  dibaca cfg_fopen_baca sebelum unlock (dulu gagal saat
  terkunci, Batal bisa menghapus QRIS asli).
- B4 tulis barang.txt/akun.txt/akun_pending.txt (+
  tagihan.txt lambang) tanpa unlock gagal diam-diam
  saat terkunci. Fix: cfg_fopen_tulis/cfg_fclose_tulis
  unlock/relock per file, cache baca digugurkan.
- GM_VERSION v54, yang lain sama persis v53. Source
  sebelum edit src-plus-v53/. Paket paket-plus-v54/
  -> GameMenuPlus-v54.zip. Build gamemenu-v11.res, strip.
- Pasang: ganti dua exe server dulu baru client,
  Data/config jangan dihapus, cek [v54], /utang
  dibalas, panel client tampil, CPU idle rendah,
  file terkunci tetap ditolak dibuka user biasa,
  tambah barang/akun saat terkunci tetap tersimpan
  sesudah restart. Belum dites live di warnet.
