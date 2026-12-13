# GameMenu+ — README FIX (semua perbaikan tersimpan)

Dokumen permanen semua perbaikan GameMenu+ v1–v13, termasuk yang gagal.
Disusun 13 Desember 2026 atas perintah Ade: "semua yg fix disimpan sekalian
readme nya". Versi terakhir yang aman dipakai: **v13** — Ade konfirmasi
13 Des 2026 19:54 WIB "untuk saat ini aman" soal kedip client PC-01.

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
  administrator → terpasang di **`C:\GameMenuPlus`**, menyalin config chat
  lama (`C:\Chat-JinkNet`) dan folder Data (`D:\Game Menu Server\Data`)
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
- Update versi: cukup ganti exe-nya saja (server ke `C:\GameMenuPlus`,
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
- Hasil live PC-01: **Not Responding** ("Menjalankan PrimeVideo").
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
- Bukti: PC-01 scaling Windows **125% custom, 1366×768**; exe lama ikut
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
di PC-01. Log `Data\GameMenu.log`:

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

1. Ganti dua exe saja (server `C:\GameMenuPlus`, client folder client),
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
