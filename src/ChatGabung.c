/* ============================================================================
 * GameMenu+ (rename 13 Des 2026 05:21 WIB, pilihan Ade; sebelumnya
 * GameMenu + Chat gabungan v2, hanya nama yang berubah).
 * GABUNGAN GameMenu + Chat (13 Des 2026, perintah Ade: gabungin GameMenu
 * sama chat, file baru, jangan rubah yang ini, topologi + tampilan +
 * semua perilaku ikutin yang lama persis).
 * File ini salinan ChatClient-v14.13.c yang diubah MINIMAL supaya bisa
 * jalan sebagai modul thread di dalam exe GameMenu:
 *  - wWinMain -> ChatGabungMain(hInst, forceServer), dijalankan thread
 *    sendiri oleh ChatGabungStart() yang dipanggil WinMain GameMenu.
 *  - Peran server/client dipaksa dari exe gabungan (Server/Client),
 *    bukan mode.txt/argumen. Sisanya persis: hanya server poll Telegram,
 *    inbox HTTP 18900 server->client, routing reply [PC-xx], /semua,
 *    /clear, /utang, miscall, deleteWebhook saat server start.
 *  - v2 MANDIRI (13 Des 2026, Ade: kalau gabungan jalan, folder lama
 *    mau dihapus): SEMUA config/state/inbox/log chat dibaca/ditulis
 *    di folder exe gabungan sendiri, TIDAK ada fallback runtime ke
 *    folder chat lama. Bat pasang menyalin config lama sekali (kalau
 *    tujuan belum ada), sesudah itu folder lama aman dihapus. Mutex
 *    lama dipertahankan: chat lama yang masih jalan menghalangi
 *    poller kedua.
 * ============================================================================
 * ChatClient.c - Program chat kecil warnet Jink.Net
 * ----------------------------------------------------------------------------
 * Native Win32 C (MinGW), GUI subsystem, tanpa console.
 * TIDAK menyentuh GameMenu (port 18899) sama sekali - program ini berdiri
 * sendiri dan hanya bicara ke api.telegram.org via HTTPS (WinHTTP).
 *
 * Cara kerja:
 *  - Jendela chat 360x470 di pojok kanan bawah (di atas taskbar).
 *  - Minimize -> tombol bulat kecil di pojok kanan bawah (badge merah =
 *    pesan belum dibaca). Klik tombol -> jendela kebuka lagi.
 *  - Start SILENT: waktu dibuka (mis. dari Startup) jendela chat TIDAK
 *    kebuka, cuma tombol bulat kecil yang muncul.
 *  - Worker thread poll Telegram (getUpdates) tiap ~3 detik. TIDAK ada
 *    busy loop: UI pakai GetMessage (blokir), worker pakai
 *    WaitForMultipleObjects dengan timeout. Idle -> CPU ~0%.
 *  - Pesan "/semua ..." dari Ade -> pop-up di TENGAH layar (Pemberitahuan).
 *  - Balasan Ade (reply ke pesan "[PC xx] ...") -> bubble masuk di PC xx.
 *  - Token + chat id dibaca dari telegram.txt (di sebelah exe) sebelum
 *    tiap request, jadi bisa diganti tanpa rebuild / tanpa restart.
 *  - PERBAIKAN 2 Des 2026 (bug duplikat): dedup per update_id di memori
 *    (bubble/pop-up tidak bisa muncul 2x), offset getUpdates punya cadangan
 *    di %TEMP% kalau folder exe tidak bisa ditulis, dan single-instance
 *    pakai mutex "Global\" + kunci file ChatClient.lock.
 *  - VERSI 3 (2 Des 2026): (1) pesan biasa Ade masuk ke "PC terakhir"
 *    (lastPc: kirim-sendiri 60 menit / reply tanpa batas waktu, tahan
 *    restart via last-pc.txt); (2) bootstrap lama yang MEMBUANG pesan
 *    tertunda diganti catch-up: pesan <=60 menit tetap ditampilkan,
 *    pesan lebih tua dilewati (anti-banjir), offset tetap maju;
 *    (3) watchdog polling: interval kembali 3 detik begitu ada poll
 *    sukses, kalau tidak ada sukses >60 detik reset state polling;
 *    (4) HttpGet pakai NO_PROXY supaya tidak bisa menggantung di
 *    deteksi proxy (tiap request sesi baru + timeout pendek).
 *  - VERSI 4 (2 Des 2026, malam): TIDAK ubah routing sama sekali (v3
 *    sudah benar) — hanya diagnosa + kemasan: (1) log diagnostik
 *    ChatClient.log di sebelah exe: tiap poll gagal, tiap pesan yang
 *    DI-DROP beserta alasannya (lastPc kosong / bukan PC ini / pesan
 *    lama / chat id beda), tiap reset watchdog, tiap ganti status
 *    token; ISI PESAN TIDAK PERNAH ditulis ke log; (2) jendela chat
 *    menampilkan peringatan kalau token/chat id kosong (mis. karena
 *    telegram.txt ketimpa placeholder dari zip); (3) zip v4 TIDAK
 *    berisi telegram.txt / nama-*.txt lagi, jadi token Ade tidak bisa
 *    ketimpa waktu extract-all — yang ada telegram.txt.contoh.
 *  - VERSI 5 (2 Des 2026, malam): PERBAIKAN BUG TERIMA PESAN di folder
 *    bersama. Kalau folder program dipakai bareng beberapa PC client
 *    (diskless, F:\Aoo\Chat-JinkNet yang sama), file state yang dulu
 *    SATU untuk semua PC (last-update.txt, last-pc.txt, ChatClient.lock)
 *    sekarang PER-PC: last-update-PC_01.txt, last-pc-PC_01.txt,
 *    ChatClient-PC_01.lock. Satu PC tidak bisa lagi memajukan offset
 *    PC lain sampai pesannya hilang. Log ChatClient.log tiap barisnya
 *    diawali nama PC supaya ketahuan baris itu dari PC mana. Routing,
 *    pop-up, watchdog, dedup, catch-up, NO_PROXY — TIDAK berubah.
 *  - VERSI 6 (2 Des 2026, malam): PERBAIKAN ARSITEKTUR — SATU poller.
 *    AKAR MASALAH v5 (terbukti di lapangan + dok resmi Telegram Bot
 *    API): getUpdates punya SATU antrean bersama per bot token.
 *    "An update is considered confirmed as soon as getUpdates is
 *    called with an offset higher than its update_id" dan update yang
 *    sudah dikonfirmasi "will no longer be returned". Dengan 10 client
 *    + server semua polling token yang sama, tiap update HANYA sampai
 *    ke SATU instance (yang polling duluan + majuin offset); sisanya
 *    tidak pernah lihat update itu. File offset per-PC (v5) TIDAK
 *    BISA memperbaiki ini — masalahnya di server Telegram, bukan
 *    file lokal. Bukti: PC-01 kirim jalan ("[PC-01] test" sampai
 *    Telegram) tapi reply Ade ke pesan itu TIDAK PERNAH muncul di
 *    PC-01 (tidak ada SHOW/DROP di log, tidak ada bubble masuk).
 *    v6: SATU poller saja — SERVER yang polling getUpdates; server
 *    menulis tiap pesan yang lolos routing ke inbox file di subfolder
 *    inbox\ (folder exe bersama, semua client bisa baca); client
 *    BERHENTI polling Telegram dan membaca inbox file-nya sendiri
 *    tiap ~3 detik. Mode dibaca dari file LOKAL per-mesin
 *    C:\Chat-JinkNet\mode.txt (isi "server" = SERVER, selain itu =
 *    CLIENT; file ini TIDAK BOLEH di folder exe yang bersama).
 *    Kirim tetap via Telegram (tidak berubah). Client yang berhasil
 *    kirim juga menulis last-pc.txt bersama (atomik) supaya server
 *    tahu PC terakhir buat routing pesan biasa. lastPc server kini
 *    dua slot (REPLY dari reply yang dilihat + SELF dari
 *    last-pc.txt bersama), yang terbaru dan belum kedaluwarsa yang
 *    dipakai. Pop-up y=120, NO_PROXY, "[PC xx] ", cara kirim,
 *    nama file config — TIDAK BERUBAH.
 *  - VERSI 7 (2 Des 2026, malam): SATU PERUBAHAN — lokasi + isi mode.txt.
 *    Server Ade di-Deep Freeze: drive C: direset tiap restart, jadi
 *    mode.txt v6 di C:\Chat-JinkNet\ hilang dan server balik jadi CLIENT.
 *    v7: mode.txt PINDAH ke folder exe (F:\Aoo\Chat-JinkNet\mode.txt,
 *    folder yang sama dengan ChatClient.exe — aman dari Deep Freeze)
 *    dan isinya BUKAN lagi "server", melainkan NAMA KOMPUTER server
 *    (mis. DESKTOP-EA41PA0). Tiap instance membandingkan isi file itu
 *    (trim + case-insensitive) dengan nama komputernya sendiri: cocok =
 *    SERVER, tidak cocok / file tidak ada = CLIENT. Karena folder exe
 *    dipakai bersama semua PC, file mode.txt yang sama dibaca semua
 *    instance — tapi cuma server yang namanya cocok. Isi lama "server"
 *    (format v6) otomatis jadi CLIENT. File mode.txt lama di C: sudah
 *    TIDAK dibaca lagi. Routing, pop-up (y=120), inbox, offset,
 *    lastPc, NO_PROXY, "[PC xx] " — TIDAK BERUBAH.
 *  - VERSI 8 (2 Des 2026, malam): DUA PERUBAHAN — argumen "server" +
 *    log diagnosis MODE. mode.txt ternyata rapuh di lapangan (server
 *    tetap CLIENT walau mode.txt sudah berisi DESKTOP-EA41PA0 — entah
 *    ada karakter tersembunyi, atau nama komputer yang terbaca berbeda).
 *    v8: (1) jalankan exe dengan argumen "server"
 *    (ChatClient.exe server) = SERVER langsung, tanpa peduli mode.txt;
 *    mode.txt tetap dibaca sebagai FALLBACK kalau tanpa argumen.
 *    (2) log diagnosis MODE di ChatClient.log menampilkan isi mode.txt
 *    yang terbaca + nama komputer + hasil akhir + sumber keputusan
 *    (arg/mode.txt), supaya ketahuan kenapa jadi SERVER/CLIENT.
 *    Routing, pop-up (y=120), inbox, offset, lastPc, NO_PROXY,
 *    "[PC xx] " — TIDAK BERUBAH.
 *  - VERSI 9 (3 Des 2026, dini hari): CARA LAIN ganti loop .bat (Ade:
 *    "ga bagus kl gitu, cari cara lain"). Server berhenti sesudah
 *    bootstrap 00:14:06 dan reply baru tidak masuk-masuk padahal Ade
 *    sudah tunggu bermenit-menit. v9: (1) HEARTBEAT log tiap 60 detik
 *    (offset + lastPc + jumlah poll sukses/gagal) supaya ketahuan
 *    server masih hidup atau mati tanpa tebak-tebakan; (2) poll gagal
 *    mencatat error_code Telegram (mis. 409 Conflict = ada poller lain)
 *    supaya penyebab ketahuan dari log; (3) watchdog diperkuat: kalau
 *    tidak ada poll sukses >60 detik, reset state + paksa poll ulang
 *    (sebelumnya watchdog cuma jalan saat PollOutcome dipanggil dengan
 *    ok=0, dan poll sukses-kosong menunda watchdog selamanya).
 *    Server tetap silent tanpa jendela, jalan dari Jalanin-Server.bat
 *    (tanpa loop .bat). Routing, pop-up, inbox, offset — TIDAK BERUBAH.
 *  - VERSI 10 (3 Des 2026, siang): v9 jalan tapi balasan Ade tetap
 *    tidak masuk; log nunjukin lastPc=PC-09 (PC mati) + offset diam di
 *    994626123 walau poll sukses terus (kosong=0). v10: (1) reply LAMA
 *    (catch-up/bootstrap) TIDAK BOLEH lagi membajak lastPc — cuma reply
 *    segar yang mencatat PC terakhir, supaya pesan tidak nyasar ke PC
 *    yang sudah mati; (2) log "POLL STALE" kalau poll mengembalikan
 *    update tapi offset tidak maju (update lama berulang), supaya
 *    ketahuan dari log kenapa pesan baru tidak masuk.
 *    Routing, pop-up, inbox, offset — TIDAK BERUBAH selain itu.
 *  - VERSI 11 (3 Des 2026, sore): v10 jalan, lastPc SUDAH benar
 *    (PC-01) tapi balasan Ade TETAP tidak masuk; log v10 nunjukin
 *    "POLL STALE: maxId=994626060 offset=994626134" berulang 220x —
 *    poll sukses terus tapi Telegram selalu mengembalikan update LAMA
 *    yang sama (994626060), offset tidak pernah maju. Penyebab: URL
 *    getUpdates dibangun pakai wsprintfW dengan "%lld" — wsprintfW
 *    (API Windows, BUKAN CRT) TIDAK mendukung %lld, jadi offset yang
 *    terkirim ke Telegram SALAH (bukan 994626134), Telegram tidak
 *    pernah mengonfirmasi update lama itu. Buktinya: bootstrap (URL
 *    tanpa offset, tanpa %lld) SELALU berhasil ambil pesan baru, tapi
 *    poll biasa (URL pakai %lld) selalu balik ke update lama. v11:
 *    (1) ganti "%lld" jadi "%I64d" (format 64-bit yang didukung
 *    wsprintfW) di URL getUpdates; (2) log satu-kali "POLL URL" yang
 *    menampilkan offset ASLI di URL (bukti offset yang terkirim).
 *    Routing, pop-up, inbox, offset, lastPc — TIDAK BERUBAH selain itu.
 *  - VERSI 12 (3 Des 2026, sore): v11 SERVER sudah benar (log: POLL
 *    URL offset=994626136 benar, offset maju 994626136->994626139,
 *    INBOX reply/biasa -> PC-01 ditulis, kosong naik) tapi Ade lapor
 *    pesan tetap tidak muncul LIVE di PC-01 — baru muncul sesudah
 *    client di-restart. Jadi server beres, yang macet sisi CLIENT
 *    (baca inbox). v12: (1) log diagnosis CLIENT "INBOX POLL" tiap
 *    ada data baru (file, ukuran, offset sebelum/sesudah, jumlah
 *    baris ditampilkan) + log kalau file inbox tidak bisa dibuka;
 *    (2) log satu-kali "INBOX PATH" di startup client (nama PC +
 *    file inbox yang dibaca) supaya ketahuan kalau client baca file
 *    yang salah. TIDAK ada perubahan perilaku, cuma log.
 *  - VERSI 13 (4 Des 2026): v12 SERVER terbukti kirim (log: 6x INBOX
 *    reply/biasa -> PC-09 jam 13:51-13:56, lastPc=PC-09) tapi jendela
 *    PC-09 tetap kosong; log 13:59 dan log 14:06 tidak mungkin file
 *    yang sama (baris yang terbukti ada di satu view hilang di view
 *    lain) dan inbox shared tetap 669 byte — artinya program jalan
 *    dari DUA folder berbeda: server yang hidup nulis inbox ke folder
 *    lain, client baca folder shared. v13: (1) baris START mencatat
 *    folder exe (ketahuan copy mana yang jalan dari log mana pun);
 *    (2) baris INBOX dicatat SESUDAH tulis, lengkap dengan hasil
 *    tulis + ukuran file (bukti kirim, bukan klaim) dan log GAGAL
 *    TULIS dengan path kalau append gagal; (3) HEARTBEAT client tiap
 *    60 detik (ukuran file inbox + offset baca) supaya ketahuan
 *    client masih hidup/polling atau tidak. Routing, pop-up, inbox,
 *    offset, lastPc — TIDAK BERUBAH.
 *  - VERSI 14 (4 Des 2026): GANTI PENGIRIMAN INBOX — DARI FILE KE HTTP.
 *    AKAR MASALAH v13: folder bersama F: itu drive game CCBoot dari
 *    server; tulisannya nyampe ke client TAPI TELAT MENITAN (bukti:
 *    server tulis inbox 851 byte jam 14:19:22, client baca 831 byte
 *    terus s.d. 14:23:39; pesan 13:51-14:15 baru kebaca 14:18). Buat
 *    chat yang butuh hitungan detik, delay itu fatal — dan Ade
 *    menolak topologi share/mapped drive ("JANGAN GITU TOPOLOGINYA,
 *    JANGAN MAIN SHARE", "YANG UDAH BISA KAYAK DRIVE Z GW RUSAK
 *    NANTI"). v14: (1) SERVER membuka listener HTTP (Winsock,
 *    0.0.0.0:18900, thread terpisah): GET /inbox?pc=<TAG>&off=<N>
 *    mengembalikan byte mentah inbox\<TAG>.txt dari offset N sampai
 *    EOF (header X-Start-Offset + X-File-Size; kalau off > ukuran
 *    file, dikembalikan seluruh file dari byte 0); GET /ping
 *    mengembalikan "OK". File inbox TETAP ditulis lokal di server
 *    seperti biasa (penyimpanan durable); HTTP cuma jalur bacanya.
 *    (2) CLIENT tidak lagi membaca file inbox — tiap poll, client
 *    GET http://<server>:18900/inbox?pc=<TAG>&off=<N> (WinHTTP,
 *    plain HTTP). Alamat server dari server.txt di sebelah exe
 *    (baris pertama bukan-komentar, IP/hostname, default
 *    192.168.1.2). Offset (inbox-read-*.txt), filter segar 60 menit,
 *    tampilan bubble/pop-up, SEMUA.txt, CLIENT HB — TIDAK BERUBAH
 *    (HB mencatat byte HTTP terakhir, bukan ukuran file).
 *    (3) TIDAK ADA share/mapped drive: tidak ada SMB, tidak ada
 *    net use, tidak ada sentuhan ke Z: atau share lain. Routing,
 *    pop-up (y=120), mode.txt, dedup, lock, LogDiag, %I64d —
 *    TIDAK BERUBAH.
 *    v14.2: bekas chat KEHAPUS tiap client start (habis PC restart,
 *    customer baru tidak lihat chat customer lama). Client minta
 *    server mengosongkan inbox\<TAG>.txt miliknya lewat
 *    GET /clear?pc=<TAG> (SEMUA.txt TIDAK boleh dihapus — itu
 *    broadcast bersama semua PC), lalu reset offset lokal ke 0.
 *    Sebelum v14.2, bekas chat bisa muncul lagi kalau file penanda
 *    "sudah dibaca" (inbox-read-*.txt) hilang — mis. habis jalanin
 *    Reset-Chat-Server.bat yang memang menghapus file itu.
 *    v14.3: pop-up /semua HANYA muncul saat Ade kirim /semua (live).
 *    Tiap client start, client langsung loncat ke ujung SEMUA.txt
 *    (baca ukuran file, offset = ukuran) — broadcast lama TIDAK
 *    pernah muncul lagi pas client nyala, walau umurnya < 60 menit.
 *    Yang diubah CUMA ini: inbox sendiri (/clear v14.2), poll,
 *    filter 60 menit, routing — TIDAK BERUBAH.
 *    v14.4 (12 Des 2026, malam): poll getUpdates gagal terus
 *    "HttpGet NULL" di warnet (reply + /semua tidak masuk, kirim
 *    dari PC tetap jalan). Akar diagnosa: HttpGet membuang body
 *    saat status HTTP bukan 200, jadi error Telegram (409 poller
 *    lain/webhook, 401 token, 429) tidak pernah kelihatan di log.
 *    Perbaikan: (1) HttpGet tetap mengembalikan body utuh walau
 *    status bukan 200 (pemanggil tetap wajib cek "ok":true) dan
 *    status HTTP terakhir disimpan di g_lastHttpStatus untuk log
 *    POLL GAGAL; (2) server memanggil deleteWebhook SEKALI saat
 *    start (webhook yang nyangkut membuat getUpdates selalu 409;
 *    desain program ini polling, tidak pernah pakai webhook).
 *    Routing, inbox, pop-up, dedup, watchdog — TIDAK BERUBAH.
 *    v14.5 (12 Des 2026, malam): fitur "miscall" — tombol
 *    "Panggil Operator" di jendela chat CLIENT (server tidak punya
 *    UI, jadi otomatis client saja). Klik tombol -> kirim
 *    "[PC-xx] MINTA PANGGILAN" lewat jalur kirim yang sudah ada,
 *    diulang tiap 5 detik maks 12x (1 menit) supaya HP Ade bunyi
 *    berkali-kali. Berhenti kalau: 12x terkirim (timeout, kirim
 *    penutup "panggilan berhenti (tidak dijawab)"), tombol diklik
 *    lagi (batal, kirim penutup "panggilan dibatalkan"), atau ada
 *    pesan operator baru masuk inbox (dijawab, tanpa penutup).
 *    Sesudah berhenti tombol nonaktif 30 detik (anti-spam).
 *    Yang disentuh HANYA: tombol baru di atas baris input (area
 *    pesan menyusut setinggi tombol), timer 1 detik di jendela
 *    utama, dan hook berhenti-di-jawab di WM_APP_INCOMING.
 *    Routing, inbox, pop-up /semua, /clear, deleteWebhook, log
 *    http=/error_code= — TIDAK BERUBAH.
 *    v14.6 (13 Des 2026): kontrol Buku Utang GameMenu dari Telegram
 *    (perintah /utang: daftar, semua, per nama, tambah, bayar, lunas,
 *    belum, hapus, bantuan). Server chat membaca/menulis utang.txt
 *    GameMenu langsung (path dari utang-path.txt atau kandidat
 *    D:\Game Menu Server\...), lalu memicu GameMenu reload lewat
 *    UTANG_LIST TCP 18899 sesudah tiap tulis. Perintah lama catch-up
 *    tidak dieksekusi. Detail di modul utang di bawah SendTelegram.
 *    Routing, inbox, pop-up, /clear, deleteWebhook, miscall —
 *    TIDAK BERUBAH.
 *    v14.7 (13 Des 2026): perbaikan balasan /utang kepotong. Daftar
 *    panjang sekarang dipecah jadi beberapa pesan Telegram (maks
 *    ~1400 char per pesan, potong di batas baris) dan dikirim
 *    berurutan; buffer balasan diperbesar 3400 -> 16384. Buffer
 *    SendTelegram diperbesar (utf8 8192, enc 24576, path 32768)
 *    dan UrlEncode tidak lagi memotong di tengah urutan %XX (dulu
 *    daftar berhenti di tengah baris, mis. "#14 Billing%2", nama
 *    lain tidak terkirim). Perintah /utang lain, miscall, routing,
 *    inbox, pop-up, /clear, deleteWebhook — TIDAK BERUBAH.
 *    v14.8 (13 Des 2026): akar masalah balasan /utang kepotong yang
 *    sebenarnya. Di warnet server sudah v14.7 (log START v14.7,
 *    UTANG list tampil=19) tapi pesan tetap berhenti persis di
 *    "#14 Billing%2". Penyebabnya: SendTelegram membangun URL pakai
 *    wsprintfW, yang outputnya dibatasi 1024 karakter (dokumentasi
 *    Windows) — URL terpotong di 1024 char, di tengah urutan %XX,
 *    sebesar apa pun buffer path-nya. Perbaikan: wsprintfW di
 *    SendTelegram diganti _snwprintf (CRT, batas = ukuran buffer).
 *    Pemecahan pesan v14.7 tetap dipertahankan. wsprintfW lain di
 *    file ini semua string pendek (path, jam, label, getUpdates,
 *    deleteWebhook) dan TIDAK diubah. Miscall, /utang, routing,
 *    inbox, pop-up, /clear, deleteWebhook — TIDAK BERUBAH.
 *    v14.9 (13 Des 2026): miscall anti-spam. Ade: panggilan lama
 *    kayak spam chat (12 pesan "MINTA PANGGILAN" menumpuk). Sekarang
 *    client tetap kirim pesan panggilan baru tiap 5 detik supaya HP
 *    Ade bunyi berulang kayak dering, tapi pesan panggilan
 *    sebelumnya dihapus otomatis (deleteMessage) sesudah yang baru
 *    terkirim -- di chat Telegram cuma kelihatan 1 pesan panggilan.
 *    Panggilan berhenti (dijawab/timeout/batal): ring terakhir ikut
 *    dihapus; pesan penutup timeout/batal tetap satu pesan normal.
 *    Perbaikan v14.8 (daftar /utang utuh) + bat anti-CMD-nyangkut
 *    dipertahankan. Routing, inbox, pop-up, /clear, deleteWebhook,
 *    /utang, tombol/cooldown/timer miscall -- TIDAK BERUBAH.
 *    v14.10 (13 Des 2026): tampilan daftar /utang -- kolom PC yang
 *    tadinya IP mentah (192.168.1.5) sekarang diterjemahkan jadi
 *    nama PC (PC-01 dst) lewat pc-nama.txt di folder yang sama
 *    dengan utang.txt terpilih, format "IP=nama" satu baris per PC,
 *    dibaca segar tiap perintah (sama seperti pc_nama() GameMenu;
 *    Ade bisa edit tanpa restart). IP yang tidak ada di daftar dan
 *    "Operator" tampil apa adanya. Isi utang.txt TIDAK diubah,
 *    ini cuma tampilan balasan Telegram. Miscall anti-spam, bat
 *    anti-CMD-nyangkut, perintah /utang lain, routing, inbox,
 *    pop-up, /clear, deleteWebhook -- TIDAK BERUBAH.
 *    v14.11 (13 Des 2026): interval ring miscall bisa diatur Ade
 *    sendiri lewat call-interval.txt di sebelah exe (satu angka
 *    detik, valid 3-30, dibaca saat panggilan mulai; file tidak
 *    ada / isi rusak / di luar rentang -> default 10 detik, dulu
 *    tetap 5). Bukti warnet: ring terkirim tiap 5 detik dan ring
 *    lama terhapus persis desain, tapi HP Ade cuma bunyi sekali --
 *    Telegram tidak membunyikan ulang notifikasi secepat itu untuk
 *    chat yang sama, jadi jedanya dilonggarkan dan bisa diatur.
 *    Timeout tetap 60 detik, maks ring = 60/interval (maks 20),
 *    cooldown 30 detik tidak berubah. Anti-spam hapus ring lama,
 *    /utang + nama PC, bat anti-CMD-nyangkut, routing, inbox,
 *    pop-up, /clear, deleteWebhook -- TIDAK BERUBAH.
 *    v14.12 (13 Des 2026): strategi miscall diganti berdasarkan
 *    bukti warnet. Versi pertama (v14.5/v14.6, ring numpuk tiap 5
 *    detik tanpa dihapus) bunyi terus di HP Ade; anti-spam v14.9
 *    (kirim baru, hapus ring lama) cuma bunyi sekali padahal log
 *    client membuktikan ring terkirim 12x. Kesimpulan: yang
 *    membunuh bunyi ulang adalah penghapusan ring sebelumnya,
 *    bukan intervalnya (sama-sama 5 detik). Sekarang: selama
 *    panggilan ring dikirim tiap interval TANPA menghapus ring
 *    sebelumnya (numpuk sementara, bunyi berulang), worker
 *    menyimpan semua message_id ring; saat panggilan berakhir
 *    (dijawab/timeout/batal) SEMUA ring dihapus sekaligus, chat
 *    bersih lagi. Default interval kembali 5 detik (terbukti),
 *    call-interval.txt tetap bisa diatur Ade 3-30. /utang + nama
 *    PC, bat anti-CMD-nyangkut, routing, inbox, pop-up, /clear,
 *    deleteWebhook, tombol/timer/cooldown -- TIDAK BERUBAH.
 *    v14.13 (13 Des 2026): tampilan daftar /utang -- nama pelanggan
 *    di kepala kelompok dibuat mencolok (ikon orang + nama TEBAL,
 *    total akhir juga tebal) supaya jelas beda dari baris utang di
 *    bawahnya, permintaan Ade. Warna teks tidak bisa diubah bot di
 *    Telegram, jadi pakai parse_mode=HTML. SEMUA teks dinamis
 *    (nama, barang, pc, jam, query) di-escape HTML (& < >) dan
 *    teks bantuan statis menulis &lt;nama&gt; dsb, supaya tidak ada
 *    < > & mentah yang membuat Telegram menolak balasan. Pesan chat
 *    client biasa tetap teks polos "[PC-01] isi", miscall tetap.
 *    Perintah /utang lain, nama PC di kolom pc, CMD bat, routing,
 *    inbox, pop-up, /clear, deleteWebhook -- TIDAK BERUBAH.
 * ========================================================================== */
#define _WIN32_WINNT 0x0601
#define WIN32_LEAN_AND_MEAN
/* v14: winsock2.h HARUS sebelum windows.h (kalau windows.h duluan,
 * winsock.h ikut ketarik dan bentrok dengan winsock2.h). */
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <windowsx.h>
#include <winhttp.h>
#include <stdlib.h> /* wcstoll (v14, baca X-Start-Offset) */
#include <wchar.h>  /* wcstoll dideklarasikan di wchar.h (MinGW-w64), bukan stdlib.h */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include <time.h>
#include <io.h> /* v54 _open_osfhandle fallback tmpfile %TEMP% */
#include <fcntl.h> /* v54 _O_BINARY */

#ifndef EM_SETCUEBANNER
#define EM_SETCUEBANNER 0x1501
#endif

/* --- ukuran & warna ------------------------------------------------------ */
#define WIN_W 360
#define WIN_H 470
#define TITLE_H 36
#define INPUT_Y (WIN_H - 46)
#define INPUT_H 36
/* v14.5: tombol Panggil Operator, satu baris penuh di atas input.
 * Area pesan berakhir di MSG_BOTTOM (dulu INPUT_Y). */
#define CALL_BTN_H 34
#define CALL_Y (INPUT_Y - CALL_BTN_H - 8)
#define MSG_BOTTOM (CALL_Y - 6)
#define CALL_INTERVAL_DEFAULT 5  /* v14.12: jeda ring bawaan (detik), terbukti bunyi terus */
#define CALL_INTERVAL_MIN 3      /* v14.11: interval terkecil yang valid */
#define CALL_INTERVAL_MAX 30     /* v14.11: interval terbesar yang valid */
#define CALL_MAX_SEND_CAP 64     /* v44: server simpan ring semua client (per panggilan maks 20 dari UI) */
#define CALL_TIMEOUT_SEC 60     /* berhenti sesudah 1 menit */
#define CALL_COOLDOWN_SEC 30    /* tombol nonaktif sesudah berhenti */
#define FAB_SIZE 56
#define POP_W 440
#define POP_H 210
#define POLL_OK_MS 2000 /* v14.1: 2 detik (dulu 3 detik) — normal, efisien, aman: client cek inbox + server cek Telegram tiap 2 detik. 1 detik bikin 3x request buat selisih ~1 detik doang, nggak worth it. */
#define POLL_MAX_MS 30000
#define MAX_MSGS 200
#define MAX_TEXT 1000
#define MAX_SENDQ 16
/* v14.9: jenis item antrean kirim. NORMAL = pesan chat biasa;
 * RING = pesan panggilan miscall; CALLEND = panggilan berhenti.
 * v14.12: ring TIDAK dihapus satu-satu selama panggilan (itu yang
 * membunuh bunyi ulang); CALLEND menghapus semua ring sekaligus. */
#define SENDQ_NORMAL  0
#define SENDQ_RING    1
#define SENDQ_CALLEND 2

#define COL_TITLE   RGB(37, 99, 235)
#define COL_BUB_IN  RGB(229, 231, 235)
#define COL_BUB_OUT RGB(37, 99, 235)
#define COL_LABEL   RGB(100, 116, 139)
#define COL_TXT_DK  RGB(31, 41, 55)
#define COL_AMBER   RGB(245, 158, 11)
#define COL_NOTICE  RGB(254, 243, 199)

/* --- pesan antar thread (worker -> UI) ----------------------------------- */
#define WM_APP_INCOMING  (WM_APP + 1)  /* lParam = wchar_t* (heap, UI yang free) */
#define WM_APP_BROADCAST (WM_APP + 2)  /* lParam = wchar_t* (heap, UI yang free) */
#define WM_APP_CONFIG    (WM_APP + 3)  /* lParam = ConfigSnap* (heap, UI yang free) */
#define WM_APP_SENDFAIL  (WM_APP + 4)  /* kirim gagal */
#define WM_APP_SHOWCHAT  (WM_APP + 5)  /* instance ke-2 minta tampilkan chat */
#define WM_APP_CHATONOFF (WM_APP + 6)  /* saklar chat ON/OFF dari Pengaturan */

#define ID_EDIT 101
#define ID_BTN_KIRIM 102
#define ID_BTN_OK 103
#define ID_BTN_CALL 104   /* v14.5: Panggil Operator */
#define ID_TIMER_CALL 1   /* v14.5: timer 1 detik miscall */
#define IDM_BUKA 201
#define IDM_KELUAR 202

/* --- struktur ------------------------------------------------------------ */
typedef struct {
    int incoming;               /* 1 = operator, 0 = saya */
    int system;                 /* 1 = baris sistem (tengah, abu-abu) */
    wchar_t text[MAX_TEXT + 1];
    wchar_t timeStr[8];         /* "17:41" */
} ChatMsg;

typedef struct {
    wchar_t opName[64];
    wchar_t pcName[64];
    int configured;
} ConfigSnap;

/* Log diagnostik (v4, definisi di bawah sesudah NowUnix). */
static void LogDiag(const char *fmt, ...);
/* v14.6: perintah /utang (definisi di bawah SendTelegram). */
static void HandleUtangCommand(const wchar_t *textW);

/* v6: hasil routing (SERVER) ditulis ke inbox file, bukan ke UI. */
static long DeliverRouted(int isPopup, const wchar_t *target, const wchar_t *text);
/* v6: baca inbox file (CLIENT). */
static void InboxPoll(void);
/* v44: antrean kirim membawa nama PC pengirim (client -> server /kirim). */
static void QueueSendKindPc(const wchar_t *text, int kind, const wchar_t *pc);

/* --- global UI (hanya disentuh thread UI, kecuali yang ditandai) --------- */
static HINSTANCE g_hInst;
static HWND g_hMain = NULL, g_hFab = NULL, g_hPop = NULL;
static HWND g_hEdit = NULL, g_hBtnKirim = NULL, g_hBtnOk = NULL;
static HWND g_hBtnCall = NULL; /* v14.5 */
/* v14.5: state miscall (hanya thread UI). */
static int g_callActive = 0;   /* sedang memanggil */
static int g_callSent = 0;     /* sudah berapa kali kirim */
static int g_callTick = 0;     /* detik sejak mulai memanggil */
static int g_callCooldown = 0; /* sisa detik tombol nonaktif */
static int g_callInterval = CALL_INTERVAL_DEFAULT; /* v14.11: jeda ring panggilan ini */
static int g_callMaxSend = 12; /* v14.11: maks ring panggilan ini (60/interval) */
static wchar_t g_callBtnText[80] = L"Panggil Operator";
static HFONT g_fTitle, g_fLabel, g_fMsg, g_fInput, g_fBtn;
static ChatMsg g_msgs[MAX_MSGS];
static int g_msgCount = 0;
static int g_scrollOff = 0;
static int g_unread = 0;
static wchar_t g_opName[64] = L"Operator Jink.Net";
static wchar_t g_pcName[64] = L"PC";
static int g_configured = 0;
static int g_cfgWarned = 0; /* sudah tampilkan peringatan token kosong */
static wchar_t g_alertText[MAX_TEXT + 1] = L"";
static WNDPROC g_oldEditProc = NULL;

/* --- global worker ------------------------------------------------------- */
static HANDLE g_hThread = NULL;
static HANDLE g_hStopEvent = NULL;
static HANDLE g_hSendEvent = NULL;
static CRITICAL_SECTION g_csSend;
static wchar_t g_sendQ[MAX_SENDQ][MAX_TEXT + 1];
static int g_sendKind[MAX_SENDQ]; /* v14.9: jenis per slot, CS sama */
static wchar_t g_sendQPc[MAX_SENDQ][64]; /* v44: PC pengirim per slot */
static int g_sendHead = 0, g_sendTail = 0, g_sendCount = 0;
/* v14.12: semua message_id ring panggilan yang masih hidup di
 * chat Ade (numpuk selama panggilan supaya bunyi berulang,
 * dihapus sekaligus saat CALLEND). Hanya disentuh thread worker. */
static long long g_ringMsgIds[CALL_MAX_SEND_CAP];
static wchar_t g_ringPc[CALL_MAX_SEND_CAP][64]; /* v44: ring milik PC mana (server) */
static long long g_ringTime[CALL_MAX_SEND_CAP];  /* v44: unix time ring terkirim */
static int g_ringMsgCount = 0;
static wchar_t g_exeDir[MAX_PATH] = L"";
static long long g_offset = -1;     /* -1 = belum bootstrap */

/* --- mode v7/v8: SERVER (satu-satunya poller getUpdates) / CLIENT (baca
 * inbox file, tidak pernah getUpdates). Dibaca dari mode.txt di FOLDER
 * EXE (isi = NAMA KOMPUTER server; cocok dengan nama komputer mesin
 * ini = SERVER). v8: argumen command-line "server" memaksa SERVER tanpa
 * peduli mode.txt (Jalanin-Server.bat). --- */
static int g_isServer = 0;
/* v2: saklar ON/OFF chat (Pengaturan GameMenu + chat-onoff.txt di
 * folder exe gabungan, isi "on"/"off", default ON). OFF client =
 * tombol+jendela chat sembunyi, poll inbox berhenti. OFF server =
 * poll Telegram + inbox HTTP berhenti. Berlaku langsung. */
static volatile LONG g_chatOn = 1;
/* v8: diagnosis mode — isi mode.txt yang terbaca + sumber keputusan. */
static char g_modeFile[128] = "";   /* isi mode.txt (trim), "" kalau tidak ada/kosong */
static int g_modeFileExists = 0;    /* mode.txt berhasil dibaca */
static int g_modeFromArg = 0;       /* keputusan SERVER dari argumen "server" */

/* --- lastPc SERVER (v6): dua slot, yang terbaru + belum kedaluwarsa yang
 * dipakai sebagai lastPc efektif (RefreshLastPc). REPLY = dari reply Ade
 * yang dilihat di getUpdates (tanpa batas waktu, disimpan di file per-PC
 * last-pc-<TAG>.txt seperti v5). SELF = dari file bersama last-pc.txt
 * yang ditulis client sesudah kirim sukses (TTL 60 menit). --- */
static wchar_t g_lastPcR[64] = L"";  /* slot REPLY */
static long long g_lastPcRTime = 0;
static wchar_t g_lastPcS[64] = L"";  /* slot SELF (last-pc.txt bersama) */
static long long g_lastPcSTime = 0;

/* --- posisi baca inbox (v6, CLIENT): byte offset yang sudah dikonsumsi
 * dari inbox\<TAG>.txt (own) dan inbox\SEMUA.txt (semua). Disimpan di
 * inbox-read-<TAG>.txt (folder exe + %TEMP%, ambil terbesar per baris). --- */
static long long g_inboxOwnOff = 0;
static long long g_inboxSemuaOff = 0;

/* --- v14: alamat server inbox HTTP + byte HTTP terakhir (buat CLIENT HB).
 * g_httpHost dibaca dari server.txt (default 192.168.1.2).
 * v15: port inbox bisa diatur lewat inbox-port.txt di sebelah exe
 * (angka 1-65535, default 18900), dibaca SEKALI saat worker start
 * (ReadInboxPort di PollThread) ke g_httpInboxPort. Port yang tertulis
 * di server.txt ("ip:port") DIABAIKAN — inbox-port.txt adalah
 * satu-satunya sumber port, supaya server bind dan client connect
 * selalu memakai angka yang sama dari file yang sama.
 * g_httpOwnLast/g_httpSemuaLast = byte respons HTTP terakhir
 * (-1 = belum pernah / gagal). --- */
#define HTTP_INBOX_PORT_DEFAULT 18900
static int g_httpInboxPort = HTTP_INBOX_PORT_DEFAULT;
static wchar_t g_httpHost[128] = L"192.168.1.2";
static long g_httpOwnLast = -1;
static long g_httpSemuaLast = -1;
static HANDLE g_hHttpThread = NULL;

/* --- dedup update_id (perbaiki bug 2 Des: satu balasan muncul berkali-kali
 * dan pop-up /semua muncul terus). Dijaga di memori selama satu run:
 * high-water mark + ring buffer 128 id terakhir. Dicek SEBELUM routing di
 * ProcessUpdates, jadi berlaku untuk bubble masuk DAN pop-up /semua. --- */
#define SEEN_N 128
static long long g_seenIds[SEEN_N];
static int g_seenCount = 0, g_seenPos = 0;
static long long g_seenHigh = -1;   /* update_id tertinggi yang sudah diproses */

static int UpdateSeen(long long uid) {
    int i;
    if (uid <= g_seenHigh) return 1; /* sudah lewat: pasti sudah diproses */
    for (i = 0; i < g_seenCount; i++)
        if (g_seenIds[i] == uid) return 1;
    return 0;
}

static void MarkSeen(long long uid) {
    if (uid > g_seenHigh) g_seenHigh = uid;
    g_seenIds[g_seenPos] = uid;
    g_seenPos = (g_seenPos + 1) % SEEN_N;
    if (g_seenCount < SEEN_N) g_seenCount++;
}

/* handle kunci file instance (ChatClient-<TAG>.lock, per-PC sejak v5) —
 * ditahan sampai program keluar */
static HANDLE g_hLockFile = INVALID_HANDLE_VALUE;

/* --- helper kecil -------------------------------------------------------- */
static void NowTimeStr(wchar_t *out) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    wsprintfW(out, L"%02d:%02d", st.wHour, st.wMinute);
}

static HFONT MakeFont(int pt, int bold) {
    HDC dc = GetDC(NULL);
    int px = -MulDiv(pt, GetDeviceCaps(dc, LOGPIXELSY), 72);
    ReleaseDC(NULL, dc);
    return CreateFontW(px,
        0, 0, 0, bold ? FW_BOLD : FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
}

static void TrimW(wchar_t *s) {
    int n = (int)wcslen(s), a = 0, b = n - 1;
    while (a < n && iswspace(s[a])) a++;
    while (b >= a && iswspace(s[b])) b--;
    if (a > 0) memmove(s, s + a, (b - a + 1) * sizeof(wchar_t));
    s[b - a + 1] = L'\0';
}

static int WideToUtf8(const wchar_t *ws, char *out, int outSize) {
    int n = WideCharToMultiByte(CP_UTF8, 0, ws, -1, out, outSize, NULL, NULL);
    if (n <= 0 && outSize > 0) out[0] = '\0';
    return n;
}

static int Utf8ToWide(const char *s, wchar_t *out, int outSize) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s, -1, out, outSize);
    if (n <= 0 && outSize > 0) out[0] = L'\0';
    return n;
}

/* URL-encode teks UTF-8 (untuk query sendMessage).
 * v14.7: berhenti SEBELUM urutan %XX yang tidak muat — hasil encode
 * tidak boleh berakhir di tengah %XX (dulu teks kepotong jadi
 * mis. "...Billing%2" dan sisa pesan hilang). */
static void UrlEncode(const char *src, char *dst, int dstSize) {
    static const char hex[] = "0123456789ABCDEF";
    int j = 0;
    for (int i = 0; src[i]; i++) {
        unsigned char c = (unsigned char)src[i];
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~') {
            if (j + 1 >= dstSize) break;
            dst[j++] = (char)c;
        } else {
            if (j + 3 >= dstSize) break;
            dst[j++] = '%';
            dst[j++] = hex[c >> 4];
            dst[j++] = hex[c & 15];
        }
    }
    dst[j] = '\0';
}

/* v52: file config terkunci deny-read (R,W,D). Program baca:
 * cabut deny file itu sebentar, buka, pasang deny lagi selagi
 * handle terbuka. User biasa tetap tidak bisa buka/edit/hapus;
 * admin tetap bisa bobol (jujur, bukan enkripsi). */
static void CfgIcaclsW(const wchar_t *path, int deny) {
    wchar_t cmd[1200];
    STARTUPINFOW si; PROCESS_INFORMATION pi;
    wsprintfW(cmd, L"cmd.exe /c icacls \"%s\" %s >nul 2>&1", path,
              deny ? L"/deny *S-1-1-0:(R,W,D)" : L"/remove:d *S-1-1-0");
    ZeroMemory(&si, sizeof(si)); si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW; si.wShowWindow = SW_HIDE;
    ZeroMemory(&pi, sizeof(pi));
    if (CreateProcessW(NULL, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW,
                       NULL, NULL, &si, &pi)) {
        WaitForSingleObject(pi.hProcess, 5000);
        CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    }
}
/* Baca seluruh isi file teks (UTF-8, BOM di-skip) ke buffer. 0 = gagal. */
/* v53 CPU: cache isi file per path (kunci mtime+ukuran). Dulu
 * ReadConfig tiap poll 2 dtk membaca ~6 file terkunci, tiap baca
 * spawn cmd+icacls 2x (CPU naik 4%). Isi berubah = mtime/ukuran
 * beda = baca ulang, jadi ganti config tetap langsung berlaku. */
#define RTF_CACHE_MAX 24
static struct { wchar_t path[MAX_PATH]; unsigned long long mtime, size;
                char *isi; size_t len; } g_rtfCache[RTF_CACHE_MAX];
static int g_rtfCacheN = 0;
static SRWLOCK g_rtfLock = SRWLOCK_INIT;
static int ReadTextFileW(const wchar_t *path, char *out, int outSize) {
    WIN32_FILE_ATTRIBUTE_DATA fad;
    int statOk = GetFileAttributesExW(path, GetFileExInfoStandard, &fad) &&
                 !(fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY);
    unsigned long long mt = 0, sz = 0;
    if (statOk) {
        mt = ((unsigned long long)fad.ftLastWriteTime.dwHighDateTime << 32) |
             fad.ftLastWriteTime.dwLowDateTime;
        sz = ((unsigned long long)fad.nFileSizeHigh << 32) | fad.nFileSizeLow;
        AcquireSRWLockShared(&g_rtfLock);
        for (int i = 0; i < g_rtfCacheN; i++) {
            if (wcscmp(g_rtfCache[i].path, path) == 0 &&
                g_rtfCache[i].mtime == mt && g_rtfCache[i].size == sz) {
                size_t n = g_rtfCache[i].len;
                if (n > (size_t)outSize - 1) n = (size_t)outSize - 1;
                memcpy(out, g_rtfCache[i].isi, n);
                out[n] = '\0';
                ReleaseSRWLockShared(&g_rtfLock);
                if (n >= 3 && (unsigned char)out[0] == 0xEF &&
                    (unsigned char)out[1] == 0xBB && (unsigned char)out[2] == 0xBF)
                    memmove(out, out + 3, n - 2);
                return 1;
            }
        }
        ReleaseSRWLockShared(&g_rtfLock);
    }
    FILE *f = _wfopen(path, L"rb");
    if (!f && GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES) {
        /* v53 audit v52: utak-atik deny HANYA kalau marker
         * config-lock.txt ada + basename di daftar kunci, supaya
         * file yang gagal dibuka sebab lain tidak ikut terkunci. */
        static const wchar_t *kunci[] = {
            L"tampilan.txt", L"skin.txt", L"harga.txt", L"pengumuman.txt",
            L"proteksi.txt", L"kata-blokir.txt", L"kata-blokir-tambahan.txt",
            L"kecuali-1game.txt", L"daftar-game.txt", L"password.txt",
            L"barang.txt", L"akun.txt", L"akun_pending.txt", L"pc-nama.txt",
            L"qris.png", L"qris.jpg", L"qris.jpeg", L"telegram.txt",
            L"server.txt", L"nama-pc.txt", L"nama-operator.txt", L"mode.txt",
            L"chat-onoff.txt", L"call-interval.txt", L"utang-path.txt",
            L"tagihan.txt", L"inbox-port.txt", L"kategori.txt",
            L"covers-path.txt", L"teks-berjalan.txt", NULL };
        const wchar_t *base = wcsrchr(path, L'\\');
        base = base ? base + 1 : path;
        int diDaftar = 0;
        for (int i = 0; kunci[i]; i++)
            if (_wcsicmp(base, kunci[i]) == 0) diDaftar = 1;
        wchar_t marker[MAX_PATH];
        wsprintfW(marker, L"%s\\config-lock.txt", g_exeDir);
        if (diDaftar &&
            GetFileAttributesW(marker) != INVALID_FILE_ATTRIBUTES) {
            CfgIcaclsW(path, 0);
            f = _wfopen(path, L"rb");
            CfgIcaclsW(path, 1);
        }
    }
    if (!f) return 0;
    size_t n = fread(out, 1, (size_t)outSize - 1, f);
    fclose(f);
    if (statOk) {
        AcquireSRWLockExclusive(&g_rtfLock);
        int idx = -1;
        for (int i = 0; i < g_rtfCacheN; i++)
            if (wcscmp(g_rtfCache[i].path, path) == 0) idx = i;
        if (idx < 0 && g_rtfCacheN < RTF_CACHE_MAX) idx = g_rtfCacheN++;
        if (idx >= 0) {
            char *isi = (char *)malloc(n + 1);
            if (isi) {
                memcpy(isi, out, n); isi[n] = '\0';
                free(g_rtfCache[idx].isi);
                wcsncpy(g_rtfCache[idx].path, path, MAX_PATH - 1);
                g_rtfCache[idx].path[MAX_PATH - 1] = L'\0';
                g_rtfCache[idx].mtime = mt; g_rtfCache[idx].size = sz;
                g_rtfCache[idx].isi = isi; g_rtfCache[idx].len = n;
            }
        }
        ReleaseSRWLockExclusive(&g_rtfLock);
    }
    out[n] = '\0';
    if (n >= 3 && (unsigned char)out[0] == 0xEF &&
        (unsigned char)out[1] == 0xBB && (unsigned char)out[2] == 0xBF)
        memmove(out, out + 3, n - 2);
    return 1;
}

/* v54 B3: buka file config terkunci buat dibaca fgets seperti
 * biasa. Dulu utang-path.txt/pc-nama.txt/tagihan.txt dibaca
 * _wfopen polos: sesudah relock deny-read, bacaan gagal/kosong
 * (path utang jatuh default, nama PC balik IP, format tagihan
 * balik default). Sekarang isi diambil lewat ReadTextFileW
 * (cache + cabut/pasang deny per file) lalu disalin ke tmpfile;
 * tmpfile msvcrt bisa gagal di root CWD user biasa, fallback
 * %TEMP% FILE_FLAG_DELETE_ON_CLOSE (sama B2 GameMenu). */
static FILE *CfgFopenBacaW(const wchar_t *path) {
    size_t cap = 1024 * 1024;
    char *buf = (char *)malloc(cap);
    FILE *t;
    if (!buf) return NULL;
    if (!ReadTextFileW(path, buf, (int)cap)) { free(buf); return NULL; }
    t = tmpfile();
    if (!t) {
        wchar_t dir[MAX_PATH], tmp[MAX_PATH];
        DWORD dn = GetTempPathW(MAX_PATH, dir);
        if (dn && dn < MAX_PATH && GetTempFileNameW(dir, L"gmp", 0, tmp)) {
            HANDLE h = CreateFileW(tmp, GENERIC_READ | GENERIC_WRITE, 0,
                NULL, CREATE_ALWAYS,
                FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, NULL);
            if (h != INVALID_HANDLE_VALUE) {
                int fd = _open_osfhandle((intptr_t)h, _O_BINARY);
                if (fd >= 0) t = _fdopen(fd, "w+b");
                else CloseHandle(h);
            }
        }
    }
    if (!t) { free(buf); return NULL; }
    fwrite(buf, 1, strlen(buf), t);
    free(buf);
    rewind(t);
    return t;
}

/* Ambil baris ke-idx (0-based) dari buffer, di-trim. 0 = tidak ada. */
static int GetLine(char *buf, int idx, char *out, int outSize) {
    char *p = buf;
    int cur = 0;
    while (*p) {
        char *e = p;
        while (*e && *e != '\n' && *e != '\r') e++;
        if (cur == idx) {
            int len = (int)(e - p);
            if (len > outSize - 1) len = outSize - 1;
            memcpy(out, p, (size_t)len);
            out[len] = '\0';
            /* trim */
            int a = 0, b = len - 1;
            while (a < len && isspace((unsigned char)out[a])) a++;
            while (b >= a && isspace((unsigned char)out[b])) b--;
            if (a > 0) memmove(out, out + a, (size_t)(b - a + 1));
            out[b - a + 1] = '\0';
            return 1;
        }
        cur++;
        p = e;
        while (*p == '\n' || *p == '\r') p++;
    }
    out[0] = '\0';
    return 0;
}

/* Token valid? harus ada ':' , tanpa spasi, bukan placeholder "ISI_...". */
static int TokenValid(const char *t) {
    if (!t || !t[0]) return 0;
    if (strncmp(t, "ISI_", 4) == 0) return 0;
    if (!strchr(t, ':')) return 0;
    for (const char *p = t; *p; p++)
        if (isspace((unsigned char)*p)) return 0;
    return 1;
}

/* Chat id valid? angka saja (boleh minus di depan). */
static int ChatIdValid(const char *c) {
    if (!c || !c[0]) return 0;
    if (strncmp(c, "ISI_", 4) == 0) return 0;
    const char *p = c;
    if (*p == '-') p++;
    if (!*p) return 0;
    for (; *p; p++)
        if (!isdigit((unsigned char)*p)) return 0;
    return 1;
}

/* ============================================================================
 * CONFIG (dibaca worker sebelum tiap poll -> ganti file = langsung berlaku,
 * tanpa restart). Snapshot dikirim ke UI kalau ada yang berubah.
 * ========================================================================== */
static char g_wToken[256] = "";
static char g_wChatId[64] = "";
static wchar_t g_wOpName[64] = L"Operator Jink.Net";
static wchar_t g_wPcName[64] = L"PC";
static int g_wConfigured = 0;

static void BuildPath(const wchar_t *name, wchar_t *out) {
    wsprintfW(out, L"%s\\%s", g_exeDir, name);
}

/* v2: baca saklar chat dari chat-onoff.txt sebelah exe. File tidak
 * ada / isi selain off/0/mati = ON (default). */
static void ChatLoadOnOff(void) {
    wchar_t path[MAX_PATH];
    char buf[64];
    BuildPath(L"chat-onoff.txt", path);
    g_chatOn = 1;
    if (ReadTextFileW(path, buf, sizeof(buf))) {
        char *q = buf;
        while (*q == ' ' || *q == '\t' || *q == '\r' || *q == '\n') q++;
        if (!_strnicmp(q, "off", 3) || q[0] == '0' ||
            !_strnicmp(q, "mati", 4))
            g_chatOn = 0;
    }
}

/* --- nama file state PER-PC (v5) -------------------------------------------
 * Folder program bisa dipakai BERSAMA beberapa PC client (diskless,
 * F:\Aoo\Chat-JinkNet yang sama). File state yang dulu SATU untuk semua
 * PC (last-update.txt, last-pc.txt, ChatClient.lock) jadi rebutan:
 * PC 02 memajukan offset bersama -> update yang ditujukan ke PC 01
 * tidak pernah dilihat PC 01 (hilang); PC 02 juga membaca lastPc PC 01
 * dari file bersama. Mulai v5, semua file state memakai nama PC:
 * last-update-<TAG>.txt, last-pc-<TAG>.txt, ChatClient-<TAG>.lock,
 * TAG = nama PC disanitasi (huruf/angka/'-'/'_' saja, maks 32 karakter).
 * TIDAK ada fallback ke file bersama lama: kalau file per-PC belum ada,
 * program mulai dari -1 (catch-up normal, filter 60 menit tetap jalan).
 * TAG dihitung SEKALI saat start (InitPcTag) dan tidak berubah selama
 * program jalan, supaya Load/Save selalu memakai file yang sama.
 * g_wPcName tetap boleh berubah lewat ReadConfig (tampilan/routing);
 * TAG penyimpanan tidak ikut berubah. --- */
static wchar_t g_pcTag[40] = L"";

/* Sanitasi nama PC untuk nama file: hanya huruf/angka/'-'/'_' yang
 * dipertahankan, karakter lain diganti '_', maks 32 karakter.
 * Nama kosong -> "PC". */
static void SanitizePcName(const wchar_t *name, wchar_t *out, int outSize) {
    int j = 0;
    if (outSize <= 0) return;
    for (int i = 0; name && name[i] && j + 1 < outSize && j < 32; i++) {
        wchar_t c = name[i];
        if ((c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') ||
            (c >= L'0' && c <= L'9') || c == L'-' || c == L'_')
            out[j++] = c;
        else
            out[j++] = L'_';
    }
    out[j] = L'\0';
    if (j == 0) {
        wcsncpy(out, L"PC", outSize - 1);
        out[outSize - 1] = L'\0';
    }
}

/* Nama file state per-PC: "<stem>-<TAG><ext>", mis. "last-update-PC_01.txt".
 * Kalau TAG belum dihitung (kosong), pakai "PC" supaya tidak pernah
 * menghasilkan nama file tanpa TAG. */
static void BuildPerPcFileName(const wchar_t *stem, const wchar_t *ext, wchar_t *out) {
    const wchar_t *tag = g_pcTag[0] ? g_pcTag : L"PC";
    wsprintfW(out, L"%s-%s%s", stem, tag, ext);
}

/* Tentukan nama PC efektif: baris pertama bukan-komentar di nama-pc.txt,
 * kalau tidak ada -> nama komputer Windows (%COMPUTERNAME%). */
static void ResolvePcName(wchar_t *out) {
    wchar_t path[MAX_PATH];
    char buf[1024];
    out[0] = L'\0';
    BuildPath(L"nama-pc.txt", path);
    if (ReadTextFileW(path, buf, sizeof(buf))) {
        /* cari baris pertama yang bukan komentar ';' dan bukan kosong */
        char *p = buf;
        while (*p) {
            char l2[256];
            char *e = p;
            while (*e && *e != '\n' && *e != '\r') e++;
            int len = (int)(e - p);
            if (len > 255) len = 255;
            memcpy(l2, p, (size_t)len);
            l2[len] = '\0';
            int a = 0;
            while (l2[a] && isspace((unsigned char)l2[a])) a++;
            if (l2[a] && l2[a] != ';') {
                Utf8ToWide(l2 + a, out, 64);
                TrimW(out);
                break;
            }
            p = e;
            while (*p == '\n' || *p == '\r') p++;
        }
    }
    if (!out[0]) {
        DWORD n = 64;
        if (!GetComputerNameW(out, &n)) wcscpy(out, L"PC");
    }
}

/* Hitung TAG file per-PC sekali saat start (sebelum mutex/lock/thread).
 * Sekaligus mengisi g_wPcName awal supaya log + UI langsung pakai nama
 * yang benar; ReadConfig nanti tetap memperbaruinya kalau file berubah. */
static void InitPcTag(void) {
    wchar_t name[64];
    ResolvePcName(name);
    wcscpy(g_wPcName, name);
    SanitizePcName(name, g_pcTag, 40);
}

/* Mode SERVER/CLIENT (v7): baca mode.txt dari FOLDER EXE (folder yang
 * sama dengan ChatClient.exe, mis. F:\Aoo\Chat-JinkNet\mode.txt).
 * Isinya NAMA KOMPUTER server (mis. DESKTOP-EA41PA0), di-trim +
 * dibandingkan case-insensitive dengan nama komputer mesin ini
 * (GetComputerNameW). Cocok = SERVER (satu-satunya poller getUpdates).
 * Tidak cocok / file tidak ada / kosong = CLIENT (baca inbox file,
 * tidak pernah getUpdates).
 * KENAPA PINDAH DARI C: (v6)? Server Ade di-Deep Freeze — drive C:
 * direset tiap restart, jadi mode.txt di C:\Chat-JinkNet\ hilang dan
 * server balik jadi CLIENT. File di folder exe (F:, bukan C:) aman
 * dari Deep Freeze.
 * KENAPA ISINYA NAMA KOMPUTER, bukan "server" (v6)? Folder exe DIPAKAI
 * BERSAMA semua PC, jadi file mode.txt yang sama dibaca semua instance.
 * Kalau isinya "server", semua PC akan jadi SERVER. Dengan nama komputer,
 * cuma mesin yang namanya cocok yang jadi SERVER; sisanya CLIENT.
 * Isi lama "server" (format v6) tidak akan pernah cocok dengan nama
 * komputer manapun, jadi otomatis CLIENT — tidak perlu penanganan khusus.
 * mode.txt dibuat di server dengan Buat-Mode-Server.bat (double-click di
 * server; dia menulis %COMPUTERNAME% ke mode.txt di folder yang sama).
 * v8: ReadMode juga menyimpan isi file (trim) ke g_modeFile +
 * g_modeFileExists untuk log diagnosis MODE; argumen command-line
 * "server" (HasServerArg, dicek di wWinMain) memaksa SERVER dan menang
 * atas hasil ReadMode ini. */
static void ReadMode(void) {
    wchar_t path[MAX_PATH];
    char buf[128];
    wchar_t comp[64];
    DWORD nComp = 64;
    int a, b, len, i;

    g_isServer = 0;
    g_modeFile[0] = '\0';
    g_modeFileExists = 0;
    BuildPath(L"mode.txt", path);
    if (!ReadTextFileW(path, buf, sizeof(buf))) return;
    g_modeFileExists = 1;
    /* trim whitespace depan/belakang (ReadTextFileW sudah buang BOM) */
    a = 0;
    while (buf[a] && isspace((unsigned char)buf[a])) a++;
    b = (int)strlen(buf) - 1;
    while (b >= a && isspace((unsigned char)buf[b])) b--;
    len = b - a + 1;
    /* simpan isi (trim) untuk log diagnosis MODE (v8) */
    if (len > 0) {
        int m = len < (int)sizeof(g_modeFile) - 1 ? len : (int)sizeof(g_modeFile) - 1;
        memcpy(g_modeFile, buf + a, (size_t)m);
        g_modeFile[m] = '\0';
    }
    if (len <= 0) return;
    if (!GetComputerNameW(comp, &nComp)) return;
    /* bandingkan case-insensitive (ASCII): isi file vs nama komputer */
    if ((int)wcslen(comp) != len) return;
    for (i = 0; i < len; i++) {
        char c = buf[a + i];
        wchar_t w = comp[i];
        if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
        if (w >= L'A' && w <= L'Z') w = (wchar_t)(w - L'A' + L'a');
        if ((wchar_t)(unsigned char)c != w) return;
    }
    g_isServer = 1;
}

/* v8: cek apakah command line mengandung token "server" (case-insensitive,
 * token dipisah spasi/tab). Dipakai Jalanin-Server.bat supaya mode SERVER
 * eksplisit tanpa mengandalkan mode.txt (mode.txt rapuh di lapangan:
 * karakter tersembunyi / nama komputer yang terbaca berbeda). Argumen
 * "server" MENANG atas mode.txt. */
static int HasServerArg(LPWSTR cmd) {
    static const wchar_t kServer[] = L"server";
    wchar_t *p = cmd;
    int i;
    if (!p) return 0;
    while (*p) {
        while (*p == L' ' || *p == L'\t') p++;
        if (!*p) break;
        /* bandingkan 6 huruf pertama token dengan "server" */
        for (i = 0; i < 6; i++) {
            wchar_t c = p[i];
            if (c == L'\0') break; /* token lebih pendek dari 6 huruf */
            if (c >= L'A' && c <= L'Z') c = (wchar_t)(c - L'A' + L'a');
            if (c != kServer[i]) break;
        }
        if (i == 6) {
            /* token harus berakhir tepat setelah 6 huruf */
            wchar_t after = p[6];
            if (after == L'\0' || after == L' ' || after == L'\t')
                return 1;
        }
        while (*p && *p != L' ' && *p != L'\t') p++;
    }
    return 0;
}

/* v15: token/chat id teracak di telegram.txt. Baris boleh berbentuk
 * "ENC1:<hex>" = byte asli di-XOR key tetap "GameMenuPlus" (berulang),
 * lalu ditulis hex (huruf besar/kecil boleh). Decode di tempat SEBELUM
 * validasi TokenValid/ChatIdValid; baris plain (tanpa awalan ENC1:)
 * dibiarkan apa adanya, jadi telegram.txt lama tetap jalan.
 * Ini pengacakan supaya token tidak terbaca sekilas di file, BUKAN
 * enkripsi kuat (key-nya tetap dan ada di exe).
 * ENC1 yang rusak (hex ganjil / bukan hex / kosong) dikosongkan supaya
 * validasi gagal, bukan lolos sebagai token palsu berawalan ENC1:. */
static void DecodeEnc1InPlace(char *s) {
    static const char key[] = "GameMenuPlus";
    const char *hex;
    int hexLen, i, outLen;
    if (!s || _strnicmp(s, "ENC1:", 5) != 0) return; /* plain: biarkan */
    hex = s + 5;
    hexLen = (int)strlen(hex);
    if (hexLen == 0 || (hexLen % 2) != 0) { s[0] = '\0'; return; }
    outLen = hexLen / 2;
    for (i = 0; i < outLen; i++) {
        int v[2], k;
        for (k = 0; k < 2; k++) {
            char c = hex[i * 2 + k];
            if (c >= '0' && c <= '9') v[k] = c - '0';
            else if (c >= 'a' && c <= 'f') v[k] = c - 'a' + 10;
            else if (c >= 'A' && c <= 'F') v[k] = c - 'A' + 10;
            else { s[0] = '\0'; return; }
        }
        /* tulis ke s[i]: i selalu < posisi hex yang dibaca, aman */
        s[i] = (char)(((v[0] << 4) | v[1]) ^
                      (unsigned char)key[i % (int)(sizeof(key) - 1)]);
    }
    s[outLen] = '\0';
}

/* Baca telegram.txt / nama-operator.txt / nama-pc.txt. Kirim snapshot ke UI
 * hanya kalau ada perubahan. */
static void ReadConfig(void) {
    wchar_t path[MAX_PATH];
    char buf[1024], line[512];
    wchar_t opNew[64], pcNew[64];
    char tokNew[256] = "", idNew[64] = "";
    int cfgNew;

    wcscpy(opNew, L"Operator Jink.Net");
    BuildPath(L"nama-operator.txt", path);
    if (ReadTextFileW(path, buf, sizeof(buf)) && GetLine(buf, 0, line, sizeof(line)) && line[0]) {
        wchar_t tmp[64];
        Utf8ToWide(line, tmp, 64);
        TrimW(tmp);
        if (tmp[0]) wcscpy(opNew, tmp);
    }

    ResolvePcName(pcNew); /* v5: logika yang sama, dipakai juga InitPcTag */

    /* v44: token Telegram HANYA di server. Client tidak membaca
     * telegram.txt sama sekali (file itu boleh dihapus dari folder
     * client); kirim chat/ring client lewat server (GET /kirim). */
    BuildPath(L"telegram.txt", path);
    if (g_isServer && ReadTextFileW(path, buf, sizeof(buf))) {
        /* v15: baris 1 token + baris 2 chat id, masing-masing boleh
         * plain atau ENC1:<hex XOR "GameMenuPlus">; decode dulu,
         * baru validasi di bawah. */
        GetLine(buf, 0, line, sizeof(line));
        DecodeEnc1InPlace(line);
        snprintf(tokNew, sizeof(tokNew), "%s", line);
        GetLine(buf, 1, line, sizeof(line));
        DecodeEnc1InPlace(line);
        snprintf(idNew, sizeof(idNew), "%s", line);
    }
    /* v47: salinan sebelah exe kosong/invalid (mis. ketimpa kosong
     * saat Simpan Pengaturan) tapi Data\telegram.txt masih valid
     * -> pakai salinan Data, poll jangan mati. */
    if (g_isServer && !(TokenValid(tokNew) && ChatIdValid(idNew))) {
        wchar_t dpath[MAX_PATH];
        char dbuf[1024], dline[512], dtok[256] = "", did[64] = "";
        wsprintfW(dpath, L"%s\\Data\\telegram.txt", g_exeDir);
        if (ReadTextFileW(dpath, dbuf, sizeof(dbuf))) {
            GetLine(dbuf, 0, dline, sizeof(dline));
            DecodeEnc1InPlace(dline);
            snprintf(dtok, sizeof(dtok), "%s", dline);
            GetLine(dbuf, 1, dline, sizeof(dline));
            DecodeEnc1InPlace(dline);
            snprintf(did, sizeof(did), "%s", dline);
            if (TokenValid(dtok) && ChatIdValid(did)) {
                strcpy(tokNew, dtok);
                strcpy(idNew, did);
                if (!g_wConfigured)
                    LogDiag("CONFIG: telegram.txt sebelah exe kosong/invalid, pakai Data\\telegram.txt");
            }
        }
    }
    cfgNew = g_isServer ? (TokenValid(tokNew) && ChatIdValid(idNew)) : 1;

    if (strcmp(tokNew, g_wToken) != 0 || strcmp(idNew, g_wChatId) != 0 ||
        wcscmp(opNew, g_wOpName) != 0 || wcscmp(pcNew, g_wPcName) != 0 ||
        cfgNew != g_wConfigured) {
        if (cfgNew != g_wConfigured) /* v4: cuma log saat status berubah */
            LogDiag("CONFIG: token/chat id %s",
                    !g_isServer ? "client via server (tanpa telegram.txt)"
                    : cfgNew ? "OK" : "KOSONG/INVALID - pesan tidak masuk/keluar");
        strcpy(g_wToken, tokNew);
        strcpy(g_wChatId, idNew);
        wcscpy(g_wOpName, opNew);
        wcscpy(g_wPcName, pcNew);
        g_wConfigured = cfgNew;
        if (g_hMain) {
            ConfigSnap *snap = (ConfigSnap *)HeapAlloc(GetProcessHeap(), 0, sizeof(ConfigSnap));
            if (snap) {
                wcscpy(snap->opName, opNew);
                wcscpy(snap->pcName, pcNew);
                snap->configured = cfgNew;
                PostMessageW(g_hMain, WM_APP_CONFIG, 0, (LPARAM)snap);
            }
        }
    }
}

/* v15: port inbox HTTP dari inbox-port.txt di sebelah exe.
 * Isi: satu angka 1-65535 (baris kosong / komentar ';'/'#' dilewati).
 * File tidak ada / isi tidak valid = default 18900.
 * Dibaca SEKALI saat worker start (PollThread, server maupun client)
 * ke g_httpInboxPort; ganti port = restart program. Server bind dan
 * client WinHttpConnect sama-sama memakai g_httpInboxPort ini, jadi
 * inbox-port.txt di server dan di client harus berisi angka sama. */
static void ReadInboxPort(void) {
    wchar_t path[MAX_PATH];
    char buf[512];
    g_httpInboxPort = HTTP_INBOX_PORT_DEFAULT;
    BuildPath(L"inbox-port.txt", path);
    if (ReadTextFileW(path, buf, sizeof(buf))) {
        char *p = buf;
        while (*p) {
            char line[128];
            char *e = p;
            int len, a, b;
            while (*e && *e != '\n' && *e != '\r') e++;
            len = (int)(e - p);
            if (len > (int)sizeof(line) - 1) len = (int)sizeof(line) - 1;
            memcpy(line, p, (size_t)len);
            line[len] = '\0';
            a = 0;
            while (a < len && isspace((unsigned char)line[a])) a++;
            b = len - 1;
            while (b >= a && isspace((unsigned char)line[b])) b--;
            if (a <= b && line[a] != ';' && line[a] != '#') {
                char *end = NULL;
                long v;
                line[b + 1] = '\0';
                v = strtol(line + a, &end, 10);
                if (end && *end == '\0' && v >= 1 && v <= 65535)
                    g_httpInboxPort = (int)v;
                break; /* baris isi pertama yang menentukan */
            }
            p = e;
            while (*p == '\n' || *p == '\r') p++;
        }
    }
    LogDiag("HTTP inbox port: %d (inbox-port.txt, default %d)",
            g_httpInboxPort, HTTP_INBOX_PORT_DEFAULT);
}

/* v14: alamat server inbox HTTP (server.txt di sebelah exe).
 * Baris pertama bukan-komentar (';' = komentar, seperti nama-pc.txt)
 * dan bukan-kosong; isinya IP atau hostname. Default 192.168.1.2.
 * v15: port TIDAK diambil dari sini — kalau tertulis "ip:port",
 * bagian ":port" dibuang/diabaikan; port yang dipakai selalu dari
 * inbox-port.txt (g_httpInboxPort, default 18900), supaya tidak ada
 * dua sumber port yang bisa beda antara server dan client.
 * Dibaca sekali saat worker start (CLIENT). */
static void ReadServerAddr(void) {
    wchar_t path[MAX_PATH];
    char buf[512], line[256];
    wcscpy(g_httpHost, L"192.168.1.2");
    BuildPath(L"server.txt", path);
    if (!ReadTextFileW(path, buf, sizeof(buf))) return;
    {
        char *p = buf;
        while (*p) {
            char *e = p;
            while (*e && *e != '\n' && *e != '\r') e++;
            int len = (int)(e - p);
            if (len > 255) len = 255;
            memcpy(line, p, (size_t)len);
            line[len] = '\0';
            /* trim depan/belakang */
            {
                int a = 0, b = len - 1;
                while (a < len && isspace((unsigned char)line[a])) a++;
                while (b >= a && isspace((unsigned char)line[b])) b--;
                if (a <= b && line[a] != ';') {
                    line[b + 1] = '\0';
                    /* buang ":port" kalau ada */
                    {
                        char *colon = strrchr(line + a, ':');
                        if (colon) {
                            int allDigit = 1;
                            char *q;
                            for (q = colon + 1; *q; q++)
                                if (!isdigit((unsigned char)*q)) allDigit = 0;
                            if (allDigit) *colon = '\0';
                        }
                    }
                    Utf8ToWide(line + a, g_httpHost, 128);
                    TrimW(g_httpHost);
                    if (!g_httpHost[0]) wcscpy(g_httpHost, L"192.168.1.2");
                    return;
                }
            }
            p = e;
            while (*p == '\n' || *p == '\r') p++;
        }
    }
}

/* --- offset getUpdates (last-update-<TAG>.txt, PER-PC sejak v5) -----------
 * Perbaiki bug 2 Des: kalau folder exe tidak bisa ditulis (image diskless
 * read-only), SaveOffset lama gagal diam-diam -> offset tidak pernah maju ->
 * update pertama diproses ulang tiap poll. Sekarang ada cadangan di
 * %TEMP%\JinkNetChat\last-update-<TAG>.txt, dan LoadOffset mengambil nilai
 * TERBESAR dari kedua lokasi (offset hanya bergerak maju).
 * v5: nama file PER-PC (TAG = nama PC disanitasi). Dulu satu file bersama
 * untuk semua PC di folder yang sama -> satu PC memajukan offset, PC lain
 * kehilangan pesannya. TIDAK ada fallback ke file bersama lama. --- */
static void BuildTempPath(const wchar_t *name, wchar_t *out) {
    wchar_t dir[MAX_PATH];
    DWORD n = GetTempPathW(MAX_PATH, dir);
    if (n == 0 || n >= MAX_PATH) { out[0] = L'\0'; return; }
    if (dir[n - 1] != L'\\' && n + 1 < MAX_PATH) { dir[n] = L'\\'; dir[n + 1] = L'\0'; n++; }
    wsprintfW(out, L"%sJinkNetChat\\%s", dir, name);
}

static int ReadOffsetFile(const wchar_t *path, long long *out) {
    char buf[64];
    if (!ReadTextFileW(path, buf, sizeof(buf))) return 0;
    long long v = strtoll(buf, NULL, 10);
    if (v <= 0) return 0;
    *out = v;
    return 1;
}

static void LoadOffset(void) {
    wchar_t fname[MAX_PATH], path[MAX_PATH], tpath[MAX_PATH];
    long long best = -1, v;
    BuildPerPcFileName(L"last-update", L".txt", fname);
    BuildPath(fname, path);
    if (ReadOffsetFile(path, &v) && v > best) best = v;
    BuildTempPath(fname, tpath);
    if (tpath[0] && ReadOffsetFile(tpath, &v) && v > best) best = v;
    if (best > 0) g_offset = best;
}

static void SaveOffset(void) {
    wchar_t fname[MAX_PATH], path[MAX_PATH], tpath[MAX_PATH], tdir[MAX_PATH];
    FILE *f;
    BuildPerPcFileName(L"last-update", L".txt", fname);
    BuildPath(fname, path);
    f = _wfopen(path, L"wb");
    if (f) {
        fprintf(f, "%lld", g_offset);
        fclose(f);
    }
    /* cadangan di %TEMP% (best effort, jangan gagalkan apa pun) */
    BuildTempPath(fname, tpath);
    if (tpath[0]) {
        wchar_t *slash = wcsrchr(tpath, L'\\');
        if (slash) {
            wcsncpy(tdir, tpath, (size_t)(slash - tpath));
            tdir[slash - tpath] = L'\0';
            CreateDirectoryW(tdir, NULL);
        }
        f = _wfopen(tpath, L"wb");
        if (f) {
            fprintf(f, "%lld", g_offset);
            fclose(f);
        }
    }
}

/* --- PC terakhir / "balas chat terakhir" (v3, 2 Des 2026; v6: SERVER) ----
 * Pesan biasa Ade (bukan reply, bukan /semua) tidak punya alamat PC, jadi
 * SERVER menulisnya ke inbox "PC terakhir" yang ngobrol dengan Ade.
 * v6: lastPc hanya ada di SERVER (single, authoritative) dan dilacak dari
 * dua slot:
 *  (a) REPLY: getUpdates melihat reply Ade ke "[PC xx] ..." -> slot
 *      REPLY = xx, tanpa batas waktu. Disimpan di last-pc-<TAG>.txt
 *      (sebelah exe, cadangan %TEMP% seperti offset) supaya tahan
 *      restart. Format file: baris 1 = nama PC (UTF-8), baris 2 =
 *      waktu Unix (detik), baris 3 = sumber (1 = reply).
 *  (b) SELF: client yang berhasil mengirim pesan menulis file BERSAMA
 *      last-pc.txt (folder exe, atomik via temp+rename) berisi nama PC
 *      + waktu + sumber 2. SERVER membaca file ini tiap poll.
 *      Berlaku 60 menit (TTL).
 * RefreshLastPc() memilih slot yang terbaru di antara yang masih berlaku
 * (REPLY tidak pernah kedaluwarsa; SELF kedaluwarsa sesudah 60 menit)
 * dan mengisinya ke g_lastPc efektif (yang dipakai routing pesan biasa
 * + PlainMayShow). BATASAN v5 SUDAH TIDAK BERLAKU: dulu PC lain tidak
 * bisa tahu PC ini baru kirim (pengiriman bukan update); sekarang client
 * menulis last-pc.txt bersama, jadi server selalu tahu siapa yang baru
 * kirim. --- */
#define LASTPC_NONE  0
#define LASTPC_REPLY 1
#define LASTPC_SELF  2
#define LASTPC_SELF_TTL_SEC 3600

static wchar_t g_lastPc[64] = L"";
static long long g_lastPcTime = 0;   /* Unix time (detik) saat dicatat */
static int g_lastPcSrc = LASTPC_NONE;

/* Jam Unix sekarang (detik). Dipisah jadi fungsi supaya harness bisa
 * menggantinya dengan jam palsu (uji TTL 60 menit secara deterministik). */
static long long NowUnix(void) { return (long long)time(NULL); }

/* --- log diagnostik (v4) --------------------------------------------------
 * ChatClient.log di sebelah exe, satu baris per kejadian penting. Tujuannya
 * cuma satu: kalau Ade bilang "chat gw ga masuk", 20 baris terakhir file
 * ini langsung menjawab kenapa (token kosong? poll gagal? pesan di-drop
 * karena lastPc bukan PC ini?) tanpa tebak-tebakan. ISI PESAN TIDAK
 * PERNAH ditulis ke log — cuma update_id + alasan routing.
 * Sejak v5 tiap baris diawali nama PC (mis. "PC 01 19:32:10 ...") supaya
 * kalau log dipakai bareng beberapa PC, ketahuan baris itu dari PC mana.
 * Dipanggil hanya dari worker thread, jadi tidak butuh kunci. Jam log =
 * jam lokal PC (WIB). File diputar kalau melewati 64KB. --- */
#define LOGDIAG_MAX 65536
static void LogDiag(const char *fmt, ...) {
    wchar_t path[MAX_PATH];
    FILE *f;
    char line[768], msg[400], pcUtf8[128];
    va_list ap;
    time_t t = (time_t)NowUnix();
    struct tm *tmv = localtime(&t);
    va_start(ap, fmt);
    vsnprintf(msg, sizeof(msg), fmt, ap);
    va_end(ap);
    /* v5: awali dengan nama PC (lihat komentar di atas). */
    WideToUtf8(g_wPcName, pcUtf8, sizeof(pcUtf8));
    if (!pcUtf8[0]) strcpy(pcUtf8, "PC");
    if (tmv)
        snprintf(line, sizeof(line), "%s %02d:%02d:%02d %s\r\n",
                 pcUtf8, tmv->tm_hour, tmv->tm_min, tmv->tm_sec, msg);
    else
        snprintf(line, sizeof(line), "%s ??:??:?? %s\r\n", pcUtf8, msg);
    BuildPath(L"ChatClient.log", path);
    f = _wfopen(path, L"ab");
    if (!f) return;
    fseek(f, 0, SEEK_END);
    if (ftell(f) > LOGDIAG_MAX) {
        fclose(f);
        f = _wfopen(path, L"wb");
        if (!f) return;
        fprintf(f, "--- log diputar (melewati 64KB) ---\r\n");
    }
    fputs(line, f);
    fclose(f);
}

/* Hitung lastPc EFEKTIF (v6) dari dua slot: pilih yang terbaru di antara
 * yang masih berlaku. REPLY tidak pernah kedaluwarsa; SELF kedaluwarsa
 * sesudah 60 menit (LASTPC_SELF_TTL_SEC). Kalau tidak ada yang berlaku,
 * g_lastPc dikosongkan (pesan biasa tidak ditulis ke mana-mana).
 * Dipanggil sesudah tiap perubahan slot + tiap iterasi PollThread
 * (supaya SELF yang kedaluwarsa jatuh kembali ke REPLY). */
static void RefreshLastPc(void) {
    long long now = NowUnix();
    int rValid = (g_lastPcR[0] != L'\0');
    int sValid = (g_lastPcS[0] != L'\0' &&
                  (now - g_lastPcSTime) <= LASTPC_SELF_TTL_SEC);
    if (rValid && sValid) {
        if (g_lastPcRTime >= g_lastPcSTime) {
            wcscpy(g_lastPc, g_lastPcR);
            g_lastPcTime = g_lastPcRTime;
            g_lastPcSrc = LASTPC_REPLY;
        } else {
            wcscpy(g_lastPc, g_lastPcS);
            g_lastPcTime = g_lastPcSTime;
            g_lastPcSrc = LASTPC_SELF;
        }
    } else if (rValid) {
        wcscpy(g_lastPc, g_lastPcR);
        g_lastPcTime = g_lastPcRTime;
        g_lastPcSrc = LASTPC_REPLY;
    } else if (sValid) {
        wcscpy(g_lastPc, g_lastPcS);
        g_lastPcTime = g_lastPcSTime;
        g_lastPcSrc = LASTPC_SELF;
    } else {
        g_lastPc[0] = L'\0';
        g_lastPcTime = 0;
        g_lastPcSrc = LASTPC_NONE;
    }
}

/* Simpan slot REPLY (v6) ke file per-PC last-pc-<TAG>.txt. Hanya slot
 * REPLY yang disimpan di sini (tahan restart); slot SELF dibaca server
 * dari file bersama last-pc.txt tiap poll (ditulis client). */
static void SaveLastPc(void) {
    wchar_t fname[MAX_PATH], path[MAX_PATH], tpath[MAX_PATH], tdir[MAX_PATH];
    char nameUtf8[128];
    FILE *f;
    if (!g_lastPcR[0]) return;
    WideToUtf8(g_lastPcR, nameUtf8, sizeof(nameUtf8));
    BuildPerPcFileName(L"last-pc", L".txt", fname);
    BuildPath(fname, path);
    f = _wfopen(path, L"wb");
    if (f) {
        fprintf(f, "%s\n%lld\n%d\n", nameUtf8, g_lastPcRTime, LASTPC_REPLY);
        fclose(f);
    }
    /* cadangan di %TEMP% (best effort) */
    BuildTempPath(fname, tpath);
    if (tpath[0]) {
        wchar_t *slash = wcsrchr(tpath, L'\\');
        if (slash) {
            wcsncpy(tdir, tpath, (size_t)(slash - tpath));
            tdir[slash - tpath] = L'\0';
            CreateDirectoryW(tdir, NULL);
        }
        f = _wfopen(tpath, L"wb");
        if (f) {
            fprintf(f, "%s\n%lld\n%d\n", nameUtf8, g_lastPcRTime, LASTPC_REPLY);
            fclose(f);
        }
    }
}

/* Catat PC terakhir (v6, dua slot). REPLY: dari reply Ade di getUpdates
 * (server) -> slot REPLY + simpan ke file per-PC. SELF: dari kirim
 * sukses program ini -> slot SELF (di memori saja; yang ditulis ke
 * file bersama last-pc.txt adalah SaveSharedLastPc, dipanggil terpisah
 * sesudah kirim sukses di mode CLIENT). Lalu RefreshLastPc(). */
static void RecordLastPc(const wchar_t *name, int src) {
    if (!name || !name[0]) return;
    if (src != LASTPC_REPLY && src != LASTPC_SELF) return;
    if (src == LASTPC_REPLY) {
        wcsncpy(g_lastPcR, name, 63);
        g_lastPcR[63] = L'\0';
        g_lastPcRTime = NowUnix();
        SaveLastPc();
    } else {
        wcsncpy(g_lastPcS, name, 63);
        g_lastPcS[63] = L'\0';
        g_lastPcSTime = NowUnix();
    }
    RefreshLastPc();
}

static int ReadLastPcFile(const wchar_t *path, wchar_t *name,
                          long long *tm, int *src) {
    char buf[256], line[128];
    if (!ReadTextFileW(path, buf, sizeof(buf))) return 0;
    if (!GetLine(buf, 0, line, sizeof(line)) || !line[0]) return 0;
    Utf8ToWide(line, name, 64);
    TrimW(name);
    if (!name[0]) return 0;
    if (!GetLine(buf, 1, line, sizeof(line))) return 0;
    *tm = strtoll(line, NULL, 10);
    if (*tm <= 0) return 0;
    if (!GetLine(buf, 2, line, sizeof(line))) return 0;
    *src = atoi(line);
    if (*src != LASTPC_REPLY && *src != LASTPC_SELF) return 0;
    return 1;
}

/* Muat slot REPLY dari file per-PC last-pc-<TAG>.txt (exe + %TEMP%,
 * ambil yang waktunya paling baru). Hanya entri src==REPLY yang dipakai
 * (file lama v5 berisi SELF diabaikan — SELF sekarang dari file bersama
 * last-pc.txt yang dibaca tiap poll). Lalu RefreshLastPc(). */
static void LoadLastPc(void) {
    wchar_t fname[MAX_PATH], path[MAX_PATH], tpath[MAX_PATH];
    wchar_t n1[64] = L"", n2[64] = L"";
    long long t1 = 0, t2 = 0;
    int s1 = LASTPC_NONE, s2 = LASTPC_NONE, has1 = 0, has2 = 0;
    BuildPerPcFileName(L"last-pc", L".txt", fname);
    BuildPath(fname, path);
    has1 = ReadLastPcFile(path, n1, &t1, &s1);
    BuildTempPath(fname, tpath);
    if (tpath[0]) has2 = ReadLastPcFile(tpath, n2, &t2, &s2);
    /* ambil yang waktunya paling baru (hanya src REPLY) */
    if (has1 && s1 == LASTPC_REPLY && (!has2 || s2 != LASTPC_REPLY || t1 >= t2)) {
        wcscpy(g_lastPcR, n1); g_lastPcRTime = t1;
    } else if (has2 && s2 == LASTPC_REPLY) {
        wcscpy(g_lastPcR, n2); g_lastPcRTime = t2;
    }
    RefreshLastPc();
}

/* Baca file BERSAMA last-pc.txt (v6, SERVER, tiap poll): ditulis client
 * sesudah kirim sukses (SaveSharedLastPc). Kalau valid (nama, waktu>0,
 * src==SELF) dan waktunya sama/lebih baru dari slot SELF sekarang, pakai
 * sebagai slot SELF. Lalu RefreshLastPc(). File ini SATU untuk semua
 * client (bukan per-PC) — yang menulis terakhir adalah PC terakhir. */
static void LoadSharedLastPc(void) {
    wchar_t path[MAX_PATH];
    wchar_t name[64] = L"";
    long long tm = 0;
    int src = 0;
    BuildPath(L"last-pc.txt", path);
    if (!ReadLastPcFile(path, name, &tm, &src)) return;
    if (src != LASTPC_SELF) return;
    if (tm <= 0) return;
    if (tm < g_lastPcSTime) return; /* jangan mundur */
    wcscpy(g_lastPcS, name);
    g_lastPcSTime = tm;
    RefreshLastPc();
}

/* Tulis file BERSAMA last-pc.txt (v6, CLIENT, sesudah kirim sukses):
 * "<namaPC>\n<unixdate>\n2\n" (format sama seperti file last-pc v5).
 * Ditulis secara ATOMIK: tulis ke last-pc-<TAG>.tmp (nama temp per-PC
 * supaya dua client tidak berebut file temp yang sama), lalu rename
 * ke last-pc.txt (MoveFileEx REPLACE_EXISTING). Kalau rename gagal
 * (server sedang membaca file itu), temp dihapus dan dicoba lagi di
 * kirim sukses berikutnya — server tetap pakai isi lama (TTL 60 mnt). */
static void SaveSharedLastPc(void) {
    wchar_t tmpName[MAX_PATH], tmpPath[MAX_PATH], dstPath[MAX_PATH];
    char nameUtf8[128];
    FILE *f;
    if (!g_wPcName[0]) return;
    WideToUtf8(g_wPcName, nameUtf8, sizeof(nameUtf8));
    BuildPerPcFileName(L"last-pc", L".tmp", tmpName);
    BuildPath(tmpName, tmpPath);
    BuildPath(L"last-pc.txt", dstPath);
    f = _wfopen(tmpPath, L"wb");
    if (!f) return;
    fprintf(f, "%s\n%lld\n2\n", nameUtf8, NowUnix());
    fclose(f);
    if (!MoveFileExW(tmpPath, dstPath, MOVEFILE_REPLACE_EXISTING)) {
        /* rename gagal (mis. server sedang baca) -> buang temp, coba lagi lain kali */
        _wremove(tmpPath);
    }
}

/* Pesan biasa boleh tampil kalau PC ini PC terakhir. */
static int PlainMayShow(void) {
    if (!g_lastPc[0] || g_lastPcSrc == LASTPC_NONE) return 0;
    if (_wcsicmp(g_lastPc, g_wPcName) != 0) return 0;
    if (g_lastPcSrc == LASTPC_REPLY) return 1; /* tanpa batas waktu */
    if (g_lastPcSrc == LASTPC_SELF)
        return (NowUnix() - g_lastPcTime) <= LASTPC_SELF_TTL_SEC;
    return 0;
}

/* --- catch-up bootstrap + watchdog polling (v3) --------------------------
 * CATCHUP_MAX_AGE_SEC: pesan lebih tua dari ini tidak ditampilkan saat
 * catch-up (anti-banjir pertama install), tapi offset tetap maju.
 * g_catchUp = 1 selama antrean update tertunda belum habis; jadi 0 begitu
 * satu poll mengembalikan hasil kosong.
 * WATCHDOG: g_lastPollOk = waktu Unix poll sukses terakhir. Kalau tidak
 * ada poll sukses >60 detik, PollOutcome() baca ulang offset + lastPc
 * dari disk dan kembalikan interval ke 3 detik, lalu terus mencoba.
 * Thread polling tidak pernah berhenti kecuali program ditutup. --- */
#define CATCHUP_MAX_AGE_SEC 3600
#define WATCHDOG_NO_OK_SEC 60

static int g_catchUp = 0;
static int g_pollInterval = POLL_OK_MS;
static long long g_lastPollOk = 0;   /* 0 = belum pernah sukses */
static int g_pollFailStreak = 0;     /* poll gagal beruntun (v4, buat log) */
/* v9: heartbeat + statistik poll (bukti server hidup, bukan tebak-tebakan). */
static long long g_lastHeartbeat = 0; /* waktu Unix heartbeat terakhir */
static long long g_pollOkCount = 0;   /* poll sukses (ok:true) sejak start */
static long long g_pollFailCount = 0; /* poll gagal sejak start */
static long long g_pollEmptyCount = 0; /* poll sukses tapi 0 update baru */

static void PollOutcome(int ok) {
    long long now = NowUnix();
    if (ok) {
        g_lastPollOk = now;
        g_pollInterval = POLL_OK_MS;
        g_pollOkCount++;
        return;
    }
    g_pollFailCount++;
    if (g_lastPollOk == 0)
        g_lastPollOk = now; /* jendela watchdog mulai dari kegagalan pertama */
    if (now - g_lastPollOk > WATCHDOG_NO_OK_SEC) {
        /* watchdog: tidak ada sukses >60 detik -> reset state polling */
        LogDiag("WATCHDOG: >60 dtk tanpa poll sukses, reset state polling");
        LoadOffset();
        LoadLastPc();
        g_pollInterval = POLL_OK_MS;
        g_lastPollOk = now; /* jeda watchdog berikutnya 60 detik */
        return;
    }
    /* Backoff ganda, DIJEPIT di POLL_MAX_MS (30 detik). Tanpa jepit,
     * 24000 < 30000 lalu digandakan jadi 48000 — melewati batas (bug yang
     * terbawa dari v2; ketahuan dari harness S12). */
    if (g_pollInterval < POLL_MAX_MS) {
        g_pollInterval *= 2;
        if (g_pollInterval > POLL_MAX_MS) g_pollInterval = POLL_MAX_MS;
    }
}

/* ============================================================================
 * HTTP (WinHTTP, HTTPS ke api.telegram.org). Satu request = satu sesi,
 * timeout pendek supaya jaringan mati tidak menggantung thread.
 * Kembalikan buffer UTF-8 (malloc, caller free) atau NULL kalau gagal.
 * ========================================================================== */
/* v14.4: status HTTP request HttpGet terakhir (0 = gagal jaringan
 * sebelum dapat status). Untuk log POLL GAGAL. */
static DWORD g_lastHttpStatus = 0;

static char *HttpGet(const wchar_t *objPath) {
    HINTERNET hSession = NULL, hConn = NULL, hReq = NULL;
    char *body = NULL;
    size_t cap = 0, len = 0;
    DWORD status = 0, statusLen = sizeof(status);
    int done_ok = 0; /* 1 = body lengkap, 0 = gagal -> NULL (jangan kembalikan
                        body setengah, nanti update_id kepotong dan pesan hilang) */
    g_lastHttpStatus = 0; /* v14.4 */

    /* v3: NO_PROXY — WinHttpOpen dengan DEFAULT_PROXY bisa menggantung di
     * deteksi proxy otomatis (WPAD), satu-satunya panggilan di HttpGet yang
     * tidak tercakup timeout di bawah. Program ini hanya bicara ke
     * api.telegram.org lewat internet langsung (warnet, tanpa proxy),
     * jadi NO_PROXY aman dan membuat tiap request sepenuhnya berbatas. */
    hSession = WinHttpOpen(L"ChatJinkNet/1.0",
        WINHTTP_ACCESS_TYPE_NO_PROXY,
        WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return NULL;
    WinHttpSetTimeouts(hSession, 5000, 5000, 10000, 10000);

    hConn = WinHttpConnect(hSession, L"api.telegram.org",
        INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (!hConn) goto done;

    hReq = WinHttpOpenRequest(hConn, L"GET", objPath, NULL,
        WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
        WINHTTP_FLAG_SECURE);
    if (!hReq) goto done;

    if (!WinHttpSendRequest(hReq, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
            WINHTTP_NO_REQUEST_DATA, 0, 0, 0)) goto done;
    if (!WinHttpReceiveResponse(hReq, NULL)) goto done;
    if (!WinHttpQueryHeaders(hReq,
            WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
            NULL, &status, &statusLen, NULL)) goto done;
    g_lastHttpStatus = status;
    /* v14.4: status bukan 200 TIDAK lagi membuang body. Error
     * Telegram (409/401/429) datang dengan status bukan 200 +
     * body JSON berisi error_code; body itu harus sampai ke
     * pemanggil supaya log bisa menyebut penyebabnya. Pemanggil
     * tetap wajib cek "ok":true sebelum memproses apa pun. */

    for (;;) {
        DWORD avail = 0, rd = 0;
        if (!WinHttpQueryDataAvailable(hReq, &avail)) goto done;
        if (avail == 0) { done_ok = 1; break; }
        if (len + avail + 1 > cap) {
            size_t ncap = (len + avail + 1) * 2;
            char *nb = (char *)realloc(body, ncap);
            if (!nb) goto done;
            body = nb;
            cap = ncap;
        }
        if (!WinHttpReadData(hReq, body + len, avail, &rd)) goto done;
        len += rd;
        if (rd == 0) { done_ok = 1; break; }
    }
    if (body) body[len] = '\0';
    else {
        body = (char *)malloc(1);
        if (body) body[0] = '\0';
    }

done:
    if (hReq) WinHttpCloseHandle(hReq);
    if (hConn) WinHttpCloseHandle(hConn);
    if (hSession) WinHttpCloseHandle(hSession);
    if (!done_ok) { free(body); return NULL; }
    if (!body) return NULL;
    return body;
}

/* v14: HTTP GET ke server inbox lokal (plain HTTP, bukan HTTPS).
 * host = IP/hostname, port = g_httpInboxPort (inbox-port.txt,
 * default 18900). Mengembalikan body
 * (malloc, caller free) + panjangnya di *outLen + offset awal body di
 * *outStart (dari header X-Start-Offset; kalau tidak ada, = reqOff).
 * NULL = gagal (tidak terjangkau / status bukan 200 / body tidak lengkap).
 * Pola sama seperti HttpGet (satu sesi per request, timeout pendek). */
static char *HttpGetLocal(const wchar_t *host, const wchar_t *objPath,
                          long long reqOff, size_t *outLen, long long *outStart) {
    HINTERNET hSession = NULL, hConn = NULL, hReq = NULL;
    char *body = NULL;
    size_t cap = 0, len = 0;
    DWORD status = 0, statusLen = sizeof(status);
    int done_ok = 0; /* 1 = body lengkap, 0 = gagal -> NULL */

    *outLen = 0;
    *outStart = reqOff;

    hSession = WinHttpOpen(L"ChatJinkNet/1.0",
        WINHTTP_ACCESS_TYPE_NO_PROXY,
        WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return NULL;
    WinHttpSetTimeouts(hSession, 5000, 5000, 10000, 10000);

    hConn = WinHttpConnect(hSession, host, (INTERNET_PORT)g_httpInboxPort, 0);
    if (!hConn) goto done;

    /* tanpa WINHTTP_FLAG_SECURE: plain HTTP ke server lokal */
    hReq = WinHttpOpenRequest(hConn, L"GET", objPath, NULL,
        WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, 0);
    if (!hReq) goto done;

    if (!WinHttpSendRequest(hReq, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
            WINHTTP_NO_REQUEST_DATA, 0, 0, 0)) goto done;
    if (!WinHttpReceiveResponse(hReq, NULL)) goto done;
    if (!WinHttpQueryHeaders(hReq,
            WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
            NULL, &status, &statusLen, NULL)) goto done;
    if (status != 200) goto done;

    /* v14: baca X-Start-Offset (offset awal body yang dikirim server;
     * kalau off yang diminta > ukuran file, server kirim dari byte 0). */
    {
        wchar_t hdr[64];
        DWORD hdrLen = sizeof(hdr);
        if (WinHttpQueryHeaders(hReq, WINHTTP_QUERY_CUSTOM,
                L"X-Start-Offset", hdr, &hdrLen, NULL)) {
            long long v = wcstoll(hdr, NULL, 10);
            if (v >= 0) *outStart = v;
        }
    }

    for (;;) {
        DWORD avail = 0, rd = 0;
        if (!WinHttpQueryDataAvailable(hReq, &avail)) goto done;
        if (avail == 0) { done_ok = 1; break; }
        if (len + avail + 1 > cap) {
            size_t ncap = (len + avail + 1) * 2;
            char *nb = (char *)realloc(body, ncap);
            if (!nb) goto done;
            body = nb;
            cap = ncap;
        }
        if (!WinHttpReadData(hReq, body + len, avail, &rd)) goto done;
        len += rd;
        if (rd == 0) { done_ok = 1; break; }
    }
    if (body) body[len] = '\0';
    else {
        body = (char *)malloc(1);
        if (body) body[0] = '\0';
    }

done:
    if (hReq) WinHttpCloseHandle(hReq);
    if (hConn) WinHttpCloseHandle(hConn);
    if (hSession) WinHttpCloseHandle(hSession);
    if (!done_ok) { free(body); return NULL; }
    if (!body) return NULL;
    *outLen = len;
    return body;
}

/* ============================================================================
 * JSON minimal: cukup untuk getUpdates Telegram.
 * - JsonObjectEnd: cari '}' penutup sebuah objek (hormati string/escape).
 * - JsonGetString: ambil nilai string "key":"..." dalam rentang, di-unescape.
 * - JsonGetLong: ambil nilai angka "key":123 dalam rentang.
 * ========================================================================== */
static const char *JsonObjectEnd(const char *p) {
    int depth = 0, inStr = 0;
    for (; *p; p++) {
        char c = *p;
        if (inStr) {
            if (c == '\\') { p++; if (!*p) break; continue; }
            if (c == '"') inStr = 0;
        } else {
            if (c == '"') inStr = 1;
            else if (c == '{') depth++;
            else if (c == '}') {
                depth--;
                if (depth == 0) return p + 1;
            }
        }
    }
    return NULL;
}

/* Tulis 1 code point sebagai UTF-8. Kembalikan jumlah byte. */
static int Utf8Encode(unsigned cp, char *dst) {
    if (cp < 0x80) { dst[0] = (char)cp; return 1; }
    if (cp < 0x800) {
        dst[0] = (char)(0xC0 | (cp >> 6));
        dst[1] = (char)(0x80 | (cp & 0x3F));
        return 2;
    }
    if (cp < 0x10000) {
        dst[0] = (char)(0xE0 | (cp >> 12));
        dst[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
        dst[2] = (char)(0x80 | (cp & 0x3F));
        return 3;
    }
    dst[0] = (char)(0xF0 | (cp >> 18));
    dst[1] = (char)(0x80 | ((cp >> 12) & 0x3F));
    dst[2] = (char)(0x80 | ((cp >> 6) & 0x3F));
    dst[3] = (char)(0x80 | (cp & 0x3F));
    return 4;
}

/* Unescape isi string JSON (tanpa tanda kutip) ke UTF-8. */
static int JsonUnescape(const char *src, int len, char *dst, int dstSize) {
    int j = 0;
    for (int i = 0; i < len && j + 4 < dstSize; i++) {
        char c = src[i];
        if (c != '\\') { dst[j++] = c; continue; }
        if (i + 1 >= len) break;
        char e = src[++i];
        switch (e) {
            case '"': dst[j++] = '"'; break;
            case '\\': dst[j++] = '\\'; break;
            case '/': dst[j++] = '/'; break;
            case 'b': dst[j++] = '\b'; break;
            case 'f': dst[j++] = '\f'; break;
            case 'n': dst[j++] = '\n'; break;
            case 'r': dst[j++] = '\r'; break;
            case 't': dst[j++] = '\t'; break;
            case 'u': {
                if (i + 4 >= len) { i = len; break; }
                unsigned cp = 0;
                for (int k = 1; k <= 4; k++) {
                    char h = src[i + k];
                    cp <<= 4;
                    if (h >= '0' && h <= '9') cp |= (unsigned)(h - '0');
                    else if (h >= 'a' && h <= 'f') cp |= (unsigned)(h - 'a' + 10);
                    else if (h >= 'A' && h <= 'F') cp |= (unsigned)(h - 'A' + 10);
                }
                i += 4;
                /* surrogate pair */
                if (cp >= 0xD800 && cp <= 0xDBFF && i + 6 < len &&
                    src[i + 1] == '\\' && src[i + 2] == 'u') {
                    unsigned lo = 0;
                    for (int k = 3; k <= 6; k++) {
                        char h = src[i + k];
                        lo <<= 4;
                        if (h >= '0' && h <= '9') lo |= (unsigned)(h - '0');
                        else if (h >= 'a' && h <= 'f') lo |= (unsigned)(h - 'a' + 10);
                        else if (h >= 'A' && h <= 'F') lo |= (unsigned)(h - 'A' + 10);
                    }
                    if (lo >= 0xDC00 && lo <= 0xDFFF) {
                        cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                        i += 6;
                    }
                }
                j += Utf8Encode(cp, dst + j);
                break;
            }
            default: dst[j++] = e; break;
        }
    }
    dst[j] = '\0';
    return j;
}

/* Cari "key" lalu ambil string-nya. 1 = ketemu. */
static int JsonGetString(const char *start, const char *end, const char *key,
                         char *out, int outSize) {
    char pat[64];
    snprintf(pat, sizeof(pat), "\"%s\":", key);
    size_t plen = strlen(pat);
    for (const char *p = start; p + plen < end; p++) {
        if (memcmp(p, pat, plen) != 0) continue;
        const char *q = p + plen;
        while (q < end && (*q == ' ' || *q == '\t')) q++;
        if (q >= end || *q != '"') continue;
        q++;
        const char *s = q;
        while (q < end) {
            if (*q == '\\') { q += 2; continue; }
            if (*q == '"') break;
            q++;
        }
        if (q >= end) return 0;
        JsonUnescape(s, (int)(q - s), out, outSize);
        return 1;
    }
    return 0;
}

/* Cari "key" lalu ambil angkanya. 1 = ketemu. */
static int JsonGetLong(const char *start, const char *end, const char *key,
                       long long *out) {
    char pat[64];
    snprintf(pat, sizeof(pat), "\"%s\":", key);
    size_t plen = strlen(pat);
    for (const char *p = start; p + plen < end; p++) {
        if (memcmp(p, pat, plen) != 0) continue;
        const char *q = p + plen;
        while (q < end && (*q == ' ' || *q == '\t')) q++;
        if (q < end && (*q == '-' || (*q >= '0' && *q <= '9'))) {
            *out = strtoll(q, NULL, 10);
            return 1;
        }
    }
    return 0;
}

/* Cari "key":{ lalu kembalikan awal '{' dan akhir objek (lewat JsonObjectEnd). */
static int JsonGetObject(const char *start, const char *end, const char *key,
                         const char **objStart, const char **objEnd) {
    char pat[64];
    snprintf(pat, sizeof(pat), "\"%s\":", key);
    size_t plen = strlen(pat);
    for (const char *p = start; p + plen < end; p++) {
        if (memcmp(p, pat, plen) != 0) continue;
        const char *q = p + plen;
        while (q < end && (*q == ' ' || *q == '\t')) q++;
        if (q < end && *q == '{') {
            const char *e = JsonObjectEnd(q);
            if (!e) return 0;
            *objStart = q;
            *objEnd = e;
            return 1;
        }
    }
    return 0;
}

/* ============================================================================
 * INBOX FILE (v6, distribusi pesan SERVER -> CLIENT).
 * Server (satu-satunya poller getUpdates) menulis tiap pesan yang lolos
 * routing ke subfolder inbox\ di folder exe (bersama, semua client bisa
 * baca). Client membaca inbox file-nya sendiri (InboxPoll) dan TIDAK
 * PERNAH memanggil getUpdates.
 * Format satu baris: "<unixdate>\t<KIND>\t<teks>\n" (KIND = MSG / POPUP).
 * TAB/CR/LF di dalam teks diganti spasi waktu menulis supaya satu pesan
 * = satu baris. Server TIDAK PERNAH truncate inbox (tidak ada race
 * dengan client yang lagi baca; volume pesan warnet kecil, file tetap
 * kecil). Tiap baris ditulis buka-tulis-tutup (tidak ditahan) supaya
 * client bisa baca bersamaan. Client hanya mengonsumsi baris LENGKAP
 * (diakhiri \n), jadi potongan baris yang sedang ditulis server tidak
 * akan terbaca setengah.
 * ========================================================================== */

/* Pastikan subfolder inbox\ ada di folder exe. 1 = ok. */
static int EnsureInboxDir(void) {
    wchar_t path[MAX_PATH];
    BuildPath(L"inbox", path);
    if (CreateDirectoryW(path, NULL)) return 1;
    return GetLastError() == ERROR_ALREADY_EXISTS;
}

/* Nama file inbox untuk satu PC: "inbox\<TAG>.txt" (TAG disanitasi,
 * jadi nama PC aneh tidak bisa keluar dari folder inbox). */
static void BuildInboxPath(const wchar_t *tag, wchar_t *out) {
    wchar_t stag[40], fname[MAX_PATH];
    SanitizePcName(tag, stag, 40);
    wsprintfW(fname, L"inbox\\%s.txt", stag);
    BuildPath(fname, out);
}

/* Append satu baris "<unixdate>\t<KIND>\t<teks>\n" ke inbox\<tag>.txt.
 * v13: kembalikan ukuran file sesudah tulis (>0 = ok, -1 = gagal) dan
 * LOG kegagalan dengan path-nya — dulu gagal tulis diam-diam (pesan
 * hilang untuk client tapi log routing tetap jalan, jadi log menipu). */
static long InboxAppend(const wchar_t *tag, const char *kind, const wchar_t *text) {
    wchar_t path[MAX_PATH];
    FILE *f;
    char utf8[4096], clean[4096];
    int i, j;
    long sz;
    if (!EnsureInboxDir()) {
        LogDiag("INBOX TULIS GAGAL: folder inbox tidak bisa dibuat");
        return -1;
    }
    BuildInboxPath(tag, path);
    WideToUtf8(text, utf8, sizeof(utf8));
    for (i = 0, j = 0; utf8[i] && j + 1 < (int)sizeof(clean); i++) {
        char c = utf8[i];
        if (c == '\t' || c == '\r' || c == '\n') clean[j++] = ' ';
        else clean[j++] = c;
    }
    clean[j] = '\0';
    f = _wfopen(path, L"ab");
    if (!f) {
        char pUtf8[MAX_PATH];
        WideToUtf8(path, pUtf8, sizeof(pUtf8));
        LogDiag("INBOX TULIS GAGAL: tidak bisa buka %s", pUtf8);
        return -1;
    }
    fprintf(f, "%lld\t%s\t%s\n", NowUnix(), kind, clean);
    sz = ftell(f);
    fclose(f);
    return sz;
}

/* Hasil routing (v6, SERVER): tulis ke inbox file, BUKAN ke UI.
 * isPopup=1 -> inbox\SEMUA.txt (POPUP, dibaca semua client).
 * isPopup=0 -> inbox\<target>.txt (MSG, dibaca PC target saja).
 * v13: kembalikan ukuran file sesudah tulis (>0) atau -1 kalau gagal,
 * supaya pemanggil bisa mencatat BUKTI tulis di log. */
static long DeliverRouted(int isPopup, const wchar_t *target, const wchar_t *text) {
    if (isPopup) {
        return InboxAppend(L"SEMUA", "POPUP", text);
    } else if (target && target[0]) {
        return InboxAppend(target, "MSG", text);
    }
    return -1;
}

/* ============================================================================
 * HTTP INBOX SERVER (v14, hanya SERVER).
 * Listener Winsock di 0.0.0.0:18900 (thread terpisah) supaya client bisa
 * baca inbox lewat HTTP — bukan lewat file share (F: CCBoot telat
 * menitan, dan Ade menolak topologi share/mapped drive).
 *  - GET /inbox?pc=<TAG>&off=<N> -> byte mentah inbox\<TAG>.txt dari
 *    offset N sampai EOF (Content-Type: text/plain) + header
 *    X-Start-Offset (offset awal body) + X-File-Size. Kalau off >
 *    ukuran file, dikirim seluruh file dari byte 0 (X-Start-Offset: 0).
 *    File tidak ada = body kosong (200, bukan 404) supaya client
 *    menganggapnya "tidak ada yang baru".
 *  - GET /ping -> body "OK".
 * File inbox TETAP ditulis lokal oleh InboxAppend (penyimpanan durable);
 * HTTP di sini cuma jalur BACA. Satu koneksi dilayani sekuensial (client
 * poll tiap ~3 detik, beban kecil); timeout 5 detik supaya client yang
 * macet tidak memblokir loop accept. Log: satu baris startup + error
 * saja (tidak ada log per-request).
 * ========================================================================== */

static int HttpSendAll(SOCKET s, const char *buf, size_t len) {
    size_t sent = 0;
    while (sent < len) {
        int n = send(s, buf + sent, (int)(len - sent), 0);
        if (n <= 0) return 0;
        sent += (size_t)n;
    }
    return 1;
}

/* Baca satu request HTTP (sampai \r\n\r\n atau buffer penuh) lalu jawab.
 * Hanya GET /ping dan GET /inbox?pc=<TAG>&off=<N> yang dilayani. */
static void HttpHandleInboxConn(SOCKET cs) {
    char req[16384]; /* v44: /kirim teks panjang url-encoded */
    int got = 0;
    for (;;) {
        int n = recv(cs, req + got, (int)sizeof(req) - 1 - got, 0);
        if (n <= 0) return; /* client tutup / timeout */
        got += n;
        req[got] = '\0';
        if (strstr(req, "\r\n\r\n")) break;
        if (got >= (int)sizeof(req) - 1) break; /* header terlalu besar */
    }
    {
        char method[16] = "", target[12288] = "";
        if (sscanf(req, "%15s %12287s", method, target) != 2) {
            const char *r = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
            HttpSendAll(cs, r, strlen(r));
            return;
        }
        if (strcmp(method, "GET") != 0) {
            const char *r = "HTTP/1.1 405 Method Not Allowed\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
            HttpSendAll(cs, r, strlen(r));
            return;
        }
        if (strcmp(target, "/ping") == 0) {
            const char *r = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: 2\r\nConnection: close\r\n\r\nOK";
            HttpSendAll(cs, r, strlen(r));
            return;
        }
        if (strncmp(target, "/clear", 6) == 0 && (target[6] == '\0' || target[6] == '?')) {
            /* v14.2: client minta hapus bekas chat-nya sendiri tiap start
             * (habis PC restart, customer baru tidak lihat chat customer
             * lama). Hanya inbox\<pc>.txt miliknya yang dikosongkan;
             * SEMUA.txt (broadcast bersama semua PC) TIDAK boleh dihapus
             * dari sini. BuildInboxPath men-sanitasi TAG, jadi pc aneh
             * tidak bisa keluar dari folder inbox. */
            char pc[64] = "";
            const char *q = strchr(target, '?');
            if (q) {
                const char *p = strstr(q + 1, "pc=");
                if (p) {
                    int i = 0;
                    p += 3;
                    while (*p && *p != '&' && i + 1 < (int)sizeof(pc))
                        pc[i++] = *p++;
                    pc[i] = '\0';
                }
            }
            if (!pc[0] || _stricmp(pc, "SEMUA") == 0) {
                const char *r = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
                HttpSendAll(cs, r, strlen(r));
                return;
            }
            {
                wchar_t tagW[64], path[MAX_PATH];
                FILE *f;
                Utf8ToWide(pc, tagW, 64);
                BuildInboxPath(tagW, path);
                f = _wfopen(path, L"wb"); /* truncate ke 0 byte */
                if (f) fclose(f);
                LogDiag("INBOX CLEAR: %s (minta client, file inbox dikosongkan)", pc);
            }
            {
                const char *r = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: 2\r\nConnection: close\r\n\r\nOK";
                HttpSendAll(cs, r, strlen(r));
            }
            return;
        }

        if (strncmp(target, "/kirim", 6) == 0 && (target[6] == '\0' || target[6] == '?')) {
            /* v44: client kirim chat/ring/callend lewat server supaya
             * token Telegram cukup di server. GET /kirim?pc=<PC>&
             * kind=normal|ring|callend&text=<url-encoded utf8>.
             * Server mengantre dengan nama PC pengirim; PollThread
             * server yang sendMessage/deleteMessage pakai tokennya. */
            char pcEnc[256] = "", kindS[16] = "", textEnc[8192] = "";
            const char *q = strchr(target, '?');
            if (q) {
                const char *names[3] = {"pc=", "kind=", "text="};
                char *dsts[3] = {pcEnc, kindS, textEnc};
                int caps[3] = {(int)sizeof(pcEnc), (int)sizeof(kindS), (int)sizeof(textEnc)};
                int k;
                q++;
                for (k = 0; k < 3; k++) {
                    const char *pp = strstr(q, names[k]);
                    if (pp && (pp == q || pp[-1] == '&')) {
                        int i = 0;
                        pp += strlen(names[k]);
                        while (*pp && *pp != '&' && i + 1 < caps[k])
                            dsts[k][i++] = *pp++;
                        dsts[k][i] = '\0';
                    }
                }
            }
            {
                /* url-decode %XX dan + -> utf8, lalu ke wide */
                char pcUtf8[256], textUtf8[8192];
                wchar_t pcW[64], textW[MAX_TEXT + 1];
                int kind = SENDQ_NORMAL, okReq = 1;
                const char *srcs[2] = {pcEnc, textEnc};
                char *outs[2] = {pcUtf8, textUtf8};
                int ocaps[2] = {(int)sizeof(pcUtf8), (int)sizeof(textUtf8)};
                int k;
                for (k = 0; k < 2; k++) {
                    int i = 0, j = 0;
                    while (srcs[k][i] && j + 1 < ocaps[k]) {
                        if (srcs[k][i] == '%' && isxdigit((unsigned char)srcs[k][i+1]) &&
                            isxdigit((unsigned char)srcs[k][i+2])) {
                            char hx[3] = {srcs[k][i+1], srcs[k][i+2], '\0'};
                            outs[k][j++] = (char)strtol(hx, NULL, 16);
                            i += 3;
                        } else if (srcs[k][i] == '+') {
                            outs[k][j++] = ' '; i++;
                        } else outs[k][j++] = srcs[k][i++];
                    }
                    outs[k][j] = '\0';
                }
                if (strcmp(kindS, "ring") == 0) kind = SENDQ_RING;
                else if (strcmp(kindS, "callend") == 0) kind = SENDQ_CALLEND;
                else if (kindS[0] && strcmp(kindS, "normal") != 0) okReq = 0;
                Utf8ToWide(pcUtf8, pcW, 64); TrimW(pcW);
                Utf8ToWide(textUtf8, textW, MAX_TEXT + 1);
                if (!pcW[0]) okReq = 0;
                if (kind == SENDQ_NORMAL && !textW[0]) okReq = 0;
                if (!okReq) {
                    const char *r = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
                    HttpSendAll(cs, r, strlen(r));
                    return;
                }
                QueueSendKindPc(textW, kind, pcW);
                LogDiag("KIRIM VIA SERVER: pc=%s kind=%s", pcUtf8, kindS[0] ? kindS : "normal");
            }
            {
                const char *r = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: 2\r\nConnection: close\r\n\r\nOK";
                HttpSendAll(cs, r, strlen(r));
            }
            return;
        }
        if (strncmp(target, "/inbox", 6) == 0 && (target[6] == '\0' || target[6] == '?')) {
            char pc[64] = "";
            long long off = 0;
            const char *q = strchr(target, '?');
            if (q) {
                const char *p;
                q++;
                p = strstr(q, "pc=");
                if (p) {
                    int i = 0;
                    p += 3;
                    while (*p && *p != '&' && i + 1 < (int)sizeof(pc))
                        pc[i++] = *p++;
                    pc[i] = '\0';
                }
                p = strstr(q, "off=");
                if (p) off = strtoll(p + 4, NULL, 10);
            }
            if (off < 0) off = 0;
            if (!pc[0]) {
                const char *r = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
                HttpSendAll(cs, r, strlen(r));
                return;
            }
            /* baca inbox\<pc>.txt (BuildInboxPath men-sanitasi TAG,
             * jadi pc aneh tidak bisa keluar dari folder inbox). */
            {
                wchar_t tagW[64], path[MAX_PATH];
                FILE *f;
                long fsize = 0;
                char *data = NULL;
                long long start;
                char hdr[512];
                Utf8ToWide(pc, tagW, 64);
                BuildInboxPath(tagW, path);
                f = _wfopen(path, L"rb");
                if (f) {
                    fseek(f, 0, SEEK_END);
                    fsize = ftell(f);
                    if (fsize < 0) fsize = 0;
                    if (fsize > 0) {
                        data = (char *)malloc((size_t)fsize);
                        if (data) {
                            size_t rd;
                            fseek(f, 0, SEEK_SET);
                            rd = fread(data, 1, (size_t)fsize, f);
                            fsize = (long)rd; /* kalau terbaca kurang, kirim yang terbaca */
                        } else fsize = 0;
                    }
                    fclose(f);
                }
                start = off;
                if (start > fsize) start = 0; /* off > ukuran -> kirim dari 0 */
                /* snprintf = CRT, %lld BOLEH — aturan %I64d hanya untuk wsprintfW. */
                snprintf(hdr, sizeof(hdr),
                         "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n"
                         "Content-Length: %ld\r\nX-Start-Offset: %lld\r\n"
                         "X-File-Size: %ld\r\nConnection: close\r\n\r\n",
                         (long)(fsize - (long)start), start, fsize);
                HttpSendAll(cs, hdr, strlen(hdr));
                if (data && fsize > start)
                    HttpSendAll(cs, data + start, (size_t)(fsize - (long)start));
                free(data);
            }
            return;
        }
        {
            const char *r = "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
            HttpSendAll(cs, r, strlen(r));
        }
    }
}

static DWORD WINAPI HttpInboxThread(LPVOID lp) {
    WSADATA wsa;
    SOCKET ls = INVALID_SOCKET;
    (void)lp;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        LogDiag("HTTP inbox server: WSAStartup GAGAL");
        return 1;
    }
    ls = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (ls == INVALID_SOCKET) {
        LogDiag("HTTP inbox server: socket GAGAL");
        WSACleanup();
        return 1;
    }
    {
        int opt = 1;
        DWORD to = 5000;
        setsockopt(ls, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof(opt));
        /* timeout supaya accept()/recv()/send() tidak menggantung selamanya */
        setsockopt(ls, SOL_SOCKET, SO_RCVTIMEO, (const char *)&to, sizeof(to));
        setsockopt(ls, SOL_SOCKET, SO_SNDTIMEO, (const char *)&to, sizeof(to));
    }
    {
        struct sockaddr_in addr;
        ZeroMemory(&addr, sizeof(addr));
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = htonl(INADDR_ANY);
        addr.sin_port = htons((unsigned short)g_httpInboxPort);
        if (bind(ls, (struct sockaddr *)&addr, sizeof(addr)) == SOCKET_ERROR) {
            LogDiag("HTTP inbox server: bind port %d GAGAL (%d)", g_httpInboxPort, WSAGetLastError());
            closesocket(ls);
            WSACleanup();
            return 1;
        }
        if (listen(ls, 8) == SOCKET_ERROR) {
            LogDiag("HTTP inbox server: listen GAGAL (%d)", WSAGetLastError());
            closesocket(ls);
            WSACleanup();
            return 1;
        }
    }
    LogDiag("HTTP inbox server: port %d", g_httpInboxPort);
    for (;;) {
        SOCKET cs = accept(ls, NULL, NULL);
        if (cs == INVALID_SOCKET) {
            if (WaitForSingleObject(g_hStopEvent, 0) == WAIT_OBJECT_0) break;
            Sleep(200); /* gagal accept beruntun -> jangan spin */
            continue;
        }
        if (g_chatOn) HttpHandleInboxConn(cs); /* v2 OFF: inbox HTTP berhenti melayani */
        closesocket(cs);
        if (WaitForSingleObject(g_hStopEvent, 0) == WAIT_OBJECT_0) break;
    }
    closesocket(ls);
    WSACleanup();
    return 0;
}

/* ============================================================================
 * PROSES getUpdates (v6: HANYA SERVER yang memanggil ini).
 * Aturan routing (sesuai desain yang disetujui Ade):
 *  - teks diawali "/semua "        -> tulis ke inbox\SEMUA.txt (POPUP);
 *    dibaca + ditampilkan SEMUA client sebagai pop-up tengah layar.
 *  - reply ke pesan "[PC xx] ..."  -> tulis ke inbox\<xx>.txt (MSG);
 *    server mencatat lastPc = xx (sumber reply, tanpa batas waktu).
 *  - pesan biasa (bukan reply, bukan /semua) -> tulis ke inbox PC
 *    terakhir (g_lastPc efektif); kalau lastPc kosong -> diabaikan.
 *  - chat.id harus sama dengan chat id di telegram.txt (abaikan orang lain).
 *  - CATCH-UP: kalau g_catchUp aktif, pesan lebih tua dari 60 menit TIDAK
 *    ditulis ke inbox (tapi offset tetap maju dan lastPc dari reply tetap
 *    dicatat — itu state routing, bukan tampilan).
 * Server TIDAK PERNAH memanggil PostTextToUI (tidak ada UI di server).
 * ========================================================================== */
static void PostTextToUI(UINT msg, const wchar_t *text) {
    size_t n = (wcslen(text) + 1) * sizeof(wchar_t);
    wchar_t *copy = (wchar_t *)HeapAlloc(GetProcessHeap(), 0, n);
    if (!copy) return;
    wcscpy(copy, text);
    if (!PostMessageW(g_hMain, msg, 0, (LPARAM)copy))
        HeapFree(GetProcessHeap(), 0, copy);
}

static int StartsWithI(const wchar_t *s, const wchar_t *prefix) {
    while (*prefix) {
        if (towlower(*s) != towlower(*prefix)) return 0;
        s++; prefix++;
    }
    return 1;
}

static void ProcessUpdates(const char *json) {
    size_t jsonLen = strlen(json);
    const char *jsonEnd = json + jsonLen;
    const char *p = json;
    long long maxId = -1;

    while (p < jsonEnd) {
        const char *idPos = strstr(p, "\"update_id\":");
        if (!idPos || idPos >= jsonEnd) break;
        long long uid = strtoll(idPos + 12, NULL, 10);
        if (uid > maxId) maxId = uid;

        /* Dedup: update yang sama tidak boleh diproses 2x dalam satu run,
         * sekalipun respons yang sama datang lagi (offset basi / file offset
         * hilang / instance ganda). Offset tetap maju lewat maxId di bawah. */
        int seen = UpdateSeen(uid);
        if (!seen) MarkSeen(uid);

        const char *next = strstr(idPos + 1, "\"update_id\":");
        const char *spanEnd = next ? next : jsonEnd;

        /* --- objek "message" di dalam update ini --- */
        const char *msgS = NULL, *msgE = NULL;
        if (!seen && JsonGetObject(idPos, spanEnd, "message", &msgS, &msgE)) {
            long long chatId = 0;
            char textUtf8[2048] = "", rplUtf8[2048] = "";
            int hasText = 0, hasRpl = 0;

            /* chat.id (abaikan pesan dari chat lain) */
            const char *chatS = NULL, *chatE = NULL;
            if (JsonGetObject(msgS, msgE, "chat", &chatS, &chatE))
                JsonGetLong(chatS, chatE, "id", &chatId);

            /* reply_to_message (kalau ada) + teksnya */
            const char *rplS = NULL, *rplE = NULL;
            if (JsonGetObject(msgS, msgE, "reply_to_message", &rplS, &rplE))
                hasRpl = JsonGetString(rplS, rplE, "text", rplUtf8, sizeof(rplUtf8));

            /* teks pesan ini sendiri (setelah objek reply, kalau ada) */
            if (rplE)
                hasText = JsonGetString(rplE, msgE, "text", textUtf8, sizeof(textUtf8));
            else
                hasText = JsonGetString(msgS, msgE, "text", textUtf8, sizeof(textUtf8));

            /* tanggal pesan (Unix time) — untuk filter catch-up. Cari
             * sebelum objek reply_to_message supaya tidak ketemu "date"
             * di dalam reply. Kalau tidak ada, msgDate = 0 (dianggap baru,
             * ditampilkan — aman kalau ragu). */
            long long msgDate = 0;
            {
                const char *dateEnd = rplS ? rplS : msgE;
                JsonGetLong(msgS, dateEnd, "date", &msgDate);
            }

            long long cfgId = strtoll(g_wChatId, NULL, 10);
            if (hasText && chatId == cfgId && textUtf8[0]) {
                wchar_t textW[MAX_TEXT + 1];
                Utf8ToWide(textUtf8, textW, MAX_TEXT + 1);
                TrimW(textW);
                if (textW[0]) {
                    /* Pesan lama saat catch-up: jangan tampilkan. */
                    int isOld = (g_catchUp && msgDate > 0 &&
                                 msgDate < NowUnix() - CATCHUP_MAX_AGE_SEC);
                    /* 0) v14.6: perintah buku utang /utang — ditangani
                     * server, TIDAK di-routing ke PC. Pesan lama
                     * catch-up TIDAK dieksekusi (perintah lama tidak
                     * boleh jalan dua kali). */
                    if (_wcsicmp(textW, L"/utang") == 0 ||
                        StartsWithI(textW, L"/utang ")) {
                        if (isOld)
                            LogDiag("DROP /utang update=%lld: pesan lama (catch-up)", uid);
                        else
                            HandleUtangCommand(textW);
                    }
                    /* 1) broadcast /semua */
                    else if (StartsWithI(textW, L"/semua ")) {
                        wchar_t *rest = textW + 7;
                        while (*rest && iswspace(*rest)) rest++;
                        if (*rest && !isOld) {
                            /* v13: catat SESUDAH tulis, dengan bukti. */
                            long sz = DeliverRouted(1, NULL, rest);
                            if (sz > 0)
                                LogDiag("INBOX /semua update=%lld -> SEMUA (tulis OK size=%ld)", uid, sz);
                            else
                                LogDiag("INBOX /semua update=%lld -> SEMUA GAGAL TULIS", uid);
                        } else if (isOld)
                            LogDiag("DROP /semua update=%lld: pesan lama (catch-up)", uid);
                    }
                    /* 2) reply ke "[PC xx] ..." */
                    else if (hasRpl && rplUtf8[0]) {
                        wchar_t rplW[MAX_TEXT + 1];
                        Utf8ToWide(rplUtf8, rplW, MAX_TEXT + 1);
                        /* ambil nama PC di dalam [ ... ] */
                        if (rplW[0] == L'[') {
                            wchar_t *close = wcschr(rplW, L']');
                            if (close) {
                                wchar_t target[64];
                                size_t n = (size_t)(close - (rplW + 1));
                                if (n > 63) n = 63;
                                wcsncpy(target, rplW + 1, n);
                                target[n] = L'\0';
                                TrimW(target);
                                /* v10: catat PC terakhir HANYA dari reply
                                 * SEGAR. Reply lama (catch-up/bootstrap)
                                 * tidak boleh membajak lastPc ke PC yang
                                 * sudah tidak aktif — itu yang bikin pesan
                                 * nyasar ke PC-09 yang mati (3 Des). */
                                if (!isOld)
                                    RecordLastPc(target, LASTPC_REPLY);
                                if (isOld) {
                                    char tg[128];
                                    WideToUtf8(target, tg, sizeof(tg));
                                    LogDiag("DROP reply update=%lld: pesan lama (catch-up, tujuan %s)",
                                            uid, tg);
                                } else {
                                    /* v6 SERVER: tulis ke inbox PC tujuan
                                     * (bukan "PC ini" — server bukan client).
                                     * v13: catat SESUDAH tulis, dengan bukti. */
                                    char tg[128];
                                    long sz;
                                    WideToUtf8(target, tg, sizeof(tg));
                                    sz = DeliverRouted(0, target, textW);
                                    if (sz > 0)
                                        LogDiag("INBOX reply update=%lld -> %s (tulis OK size=%ld)", uid, tg, sz);
                                    else
                                        LogDiag("INBOX reply update=%lld -> %s GAGAL TULIS", uid, tg);
                                }
                            }
                        }
                    }
                    /* 3) pesan biasa: tulis ke inbox PC terakhir (v6 SERVER).
                     * g_lastPc efektif sudah dihitung RefreshLastPc
                     * (slot terbaru yang masih berlaku); kalau kosong,
                     * pesan tidak ditulis ke mana-mana. */
                    else {
                        if (isOld)
                            LogDiag("DROP biasa update=%lld: pesan lama (catch-up)", uid);
                        else if (g_lastPc[0]) {
                            char nm[128];
                            long sz;
                            WideToUtf8(g_lastPc, nm, sizeof(nm));
                            sz = DeliverRouted(0, g_lastPc, textW);
                            if (sz > 0)
                                LogDiag("INBOX biasa update=%lld -> %s (tulis OK size=%ld)", uid, nm, sz);
                            else
                                LogDiag("INBOX biasa update=%lld -> %s GAGAL TULIS", uid, nm);
                        } else
                            LogDiag("DROP biasa update=%lld: lastPc kosong (belum ada reply/kirim)",
                                    uid);
                    }
                }
            } else if (hasText && textUtf8[0] && chatId != cfgId) {
                /* v4: pesan dari chat lain (bukan Ade) — diabaikan, dicatat */
                LogDiag("DROP update=%lld: chat id %lld beda", uid, chatId);
            }
        }
        if (!next) break;
        p = next;
    }
    /* Hasil kosong: antrean update sudah habis -> catch-up selesai. */
    if (maxId < 0) g_catchUp = 0;
    /* Offset hanya boleh MAJU, tidak pernah mundur: kalau respons yang
     * diproses ternyata berisi update lama (maxId < offset sekarang),
     * offset tetap di tempat (bug 2 Des: offset mundur -> update yang sama
     * diambil ulang sesudah restart -> duplikat lagi). */
    if (maxId >= 0 && maxId + 1 > g_offset) {
        g_offset = maxId + 1;
        SaveOffset();
    } else if (maxId >= 0) {
        /* v10: poll mengembalikan update tapi offset tidak maju
         * (maxId sudah <= offset) — update lama berulang, bukan
         * pesan baru. Log 1x + tiap 20x supaya tidak banjir. */
        static int staleCount = 0;
        staleCount++;
        if (staleCount == 1 || staleCount % 20 == 0)
            LogDiag("POLL STALE: maxId=%lld offset=%lld (update lama berulang, %dx)",
                    maxId, g_offset, staleCount);
    }
}

/* ============================================================================
 * BACA INBOX (v6, CLIENT; v14: LEWAT HTTP, BUKAN FILE).
 * Tiap ~3 detik, baca baris baru dari inbox\<TAG>.txt (pesan untuk PC ini)
 * dan inbox\SEMUA.txt (broadcast). Posisi baca (byte offset yang sudah
 * dikonsumsi) disimpan di inbox-read-<TAG>.txt (folder exe + %TEMP%,
 * ambil terbesar per baris, pola seperti offset v5). Format file:
 * baris 1 = offset inbox sendiri, baris 2 = offset SEMUA.
 * Hanya baris LENGKAP (diakhiri \n) yang diproses; potongan baris di
 * ujung (server sedang menulis) dibiarkan untuk poll berikut.
 * Kalau offset tersimpan > ukuran file (dihapus/dibuat ulang), server
 * mengirim seluruh file dari byte 0 (X-Start-Offset: 0) dan offset
 * reset ke 0. Baris yang tanggalnya lebih tua dari 60 menit
 * dilewati (tidak ditampilkan) tapi offset tetap maju — sama seperti
 * filter catch-up v5, supaya client yang baru install / lama mati tidak
 * kebanjiran pesan lama. MSG -> bubble masuk, POPUP -> pop-up.
 * v14: sumber data BUKAN lagi file di folder bersama (F: CCBoot telat
 * menitan) — client GET http://<server>:18900/inbox?pc=<TAG>&off=<N>.
 * Parsing baris + filter + tampil ke UI TIDAK BERUBAH.
 * ========================================================================== */

static int ReadInboxReadFile(const wchar_t *path, long long *own, long long *semua) {
    char buf[128], line[64];
    if (!ReadTextFileW(path, buf, sizeof(buf))) return 0;
    if (!GetLine(buf, 0, line, sizeof(line))) return 0;
    *own = strtoll(line, NULL, 10);
    if (*own < 0) *own = 0;
    if (!GetLine(buf, 1, line, sizeof(line))) return 0;
    *semua = strtoll(line, NULL, 10);
    if (*semua < 0) *semua = 0;
    return 1;
}

static void LoadInboxRead(void) {
    wchar_t fname[MAX_PATH], path[MAX_PATH], tpath[MAX_PATH];
    long long o1 = -1, s1 = -1, o2 = -1, s2 = -1;
    int has1 = 0, has2 = 0;
    BuildPerPcFileName(L"inbox-read", L".txt", fname);
    BuildPath(fname, path);
    has1 = ReadInboxReadFile(path, &o1, &s1);
    BuildTempPath(fname, tpath);
    if (tpath[0]) has2 = ReadInboxReadFile(tpath, &o2, &s2);
    g_inboxOwnOff = 0;
    g_inboxSemuaOff = 0;
    if (has1) {
        if (o1 > g_inboxOwnOff) g_inboxOwnOff = o1;
        if (s1 > g_inboxSemuaOff) g_inboxSemuaOff = s1;
    }
    if (has2) {
        if (o2 > g_inboxOwnOff) g_inboxOwnOff = o2;
        if (s2 > g_inboxSemuaOff) g_inboxSemuaOff = s2;
    }
}

static void SaveInboxRead(void) {
    wchar_t fname[MAX_PATH], path[MAX_PATH], tpath[MAX_PATH], tdir[MAX_PATH];
    FILE *f;
    BuildPerPcFileName(L"inbox-read", L".txt", fname);
    BuildPath(fname, path);
    f = _wfopen(path, L"wb");
    if (f) {
        fprintf(f, "%lld\n%lld\n", g_inboxOwnOff, g_inboxSemuaOff);
        fclose(f);
    }
    BuildTempPath(fname, tpath);
    if (tpath[0]) {
        wchar_t *slash = wcsrchr(tpath, L'\\');
        if (slash) {
            wcsncpy(tdir, tpath, (size_t)(slash - tpath));
            tdir[slash - tpath] = L'\0';
            CreateDirectoryW(tdir, NULL);
        }
        f = _wfopen(tpath, L"wb");
        if (f) {
            fprintf(f, "%lld\n%lld\n", g_inboxOwnOff, g_inboxSemuaOff);
            fclose(f);
        }
    }
}

/* v14: baca baris baru dari inbox SERVER lewat HTTP GET
 * http://<server>:<inbox-port>/inbox?pc=<TAG>&off=<N> (bukan file share).
 * *pOff = byte offset tersimpan (in/out). Base body = X-Start-Offset
 * dari server (kalau off > ukuran file, server kirim seluruh file
 * dari byte 0 dan base = 0). Parsing baris + filter 60 menit +
 * tampil ke UI SAMA seperti v13 — hanya sumber datanya yang berubah.
 * 1 = berhasil ambil (walau tidak ada baris baru), 0 = gagal HTTP. */
static int InboxPollOne(const wchar_t *tag, long long *pOff) {
    wchar_t objPath[256];
    char *body = NULL;
    size_t n = 0;
    long long reqOff = *pOff;
    long long startOff = reqOff;
    int isSemua = (wcscmp(tag, L"SEMUA") == 0);
    static int httpFailLogged = 0;
    char urlUtf8[384], tagUtf8[64], hostUtf8[128];

    /* v14: "%I64d" untuk offset (wsprintfW tidak dukung %lld) — sama
     * seperti URL getUpdates v11. */
    wsprintfW(objPath, L"/inbox?pc=%s&off=%I64d", tag, reqOff);
    body = HttpGetLocal(g_httpHost, objPath, reqOff, &n, &startOff);
    if (!body) {
        /* v12: diagnosis client — log kalau inbox tidak bisa dibaca
         * (sekali per episode gagal; reset begitu sukses lagi). */
        if (!httpFailLogged) {
            WideToUtf8(g_httpHost, hostUtf8, sizeof(hostUtf8));
            LogDiag("INBOX BACA GAGAL: HTTP %s:%d tidak terjangkau", hostUtf8, g_httpInboxPort);
            httpFailLogged = 1;
        }
        if (isSemua) g_httpSemuaLast = -1; else g_httpOwnLast = -1;
        return 0;
    }
    httpFailLogged = 0;
    if (isSemua) g_httpSemuaLast = (long)n; else g_httpOwnLast = (long)n;

    /* URL lengkap buat log INBOX POLL (format v12, %s = URL, size = byte). */
    WideToUtf8(tag, tagUtf8, sizeof(tagUtf8));
    WideToUtf8(g_httpHost, hostUtf8, sizeof(hostUtf8));
    snprintf(urlUtf8, sizeof(urlUtf8), "http://%s:%d/inbox?pc=%s&off=%lld",
             hostUtf8, g_httpInboxPort, tagUtf8, reqOff);

    if (n == 0) { /* tidak ada yang baru (atau file kosong) */
        *pOff = startOff; /* ikut reset server kalau off > ukuran file */
        free(body);
        return 1;
    }
    {
        char *p = body;
        char *end = body + n;
        long long consumed = startOff;
        int shown = 0; /* v12: jumlah baris yang ditampilkan ke UI */
        while (p < end) {
            char *nl = (char *)memchr(p, '\n', (size_t)(end - p));
            size_t linelen;
            char line[2048];
            char *t1, *t2;
            long long mdate;
            if (!nl) break; /* baris tidak lengkap -> berhenti, jangan konsumsi */
            linelen = (size_t)(nl - p);
            if (linelen > 0 && p[linelen - 1] == '\r') linelen--;
            if (linelen >= sizeof(line)) linelen = sizeof(line) - 1;
            memcpy(line, p, linelen);
            line[linelen] = '\0';
            /* parse "<date>\t<KIND>\t<teks>" */
            t1 = strchr(line, '\t');
            if (t1) {
                *t1 = '\0';
                mdate = strtoll(line, NULL, 10);
                t2 = strchr(t1 + 1, '\t');
                if (t2) {
                    char *kind = t1 + 1;
                    char *txt = t2 + 1;
                    *t2 = '\0';
                    /* tampilkan kalau segar (<=60 mnt) atau tanggal kosong */
                    if (mdate <= 0 || (NowUnix() - mdate) <= CATCHUP_MAX_AGE_SEC) {
                        wchar_t textW[MAX_TEXT + 1];
                        Utf8ToWide(txt, textW, MAX_TEXT + 1);
                        TrimW(textW);
                        if (textW[0]) {
                            if (strcmp(kind, "POPUP") == 0)
                                PostTextToUI(WM_APP_BROADCAST, textW);
                            else /* MSG (atau kind lain) -> bubble masuk */
                                PostTextToUI(WM_APP_INCOMING, textW);
                            shown++;
                        }
                    }
                }
            }
            consumed = startOff + (long long)((nl + 1) - body);
            p = nl + 1;
        }
        *pOff = consumed;
        /* v12: diagnosis client — log tiap ada data baru dibaca. */
        LogDiag("INBOX POLL: %s size=%ld off=%lld -> %lld tampil=%d",
                urlUtf8, (long)n, reqOff, consumed, shown);
    }
    free(body);
    return 1;
}

static void InboxPoll(void) {
    wchar_t tag[40];
    SanitizePcName(g_wPcName, tag, 40);
    InboxPollOne(tag, &g_inboxOwnOff);
    InboxPollOne(L"SEMUA", &g_inboxSemuaOff);
    SaveInboxRead();
}

/* --- v14.2: hapus bekas chat sendiri tiap client start ----------------------
 * Habis PC restart, customer baru tidak boleh lihat chat customer lama.
 * Client minta server mengosongkan inbox\<TAG>.txt miliknya lewat
 * GET /clear?pc=<TAG>, lalu reset offset lokal ke 0. Kalau server tidak
 * terjangkau, lanjut normal (poll biasa tetap jalan; bekas chat mungkin
 * muncul lagi kalau offset lokal hilang — itu yang diperbaiki endpoint
 * ini). SEMUA.txt tidak dihapus (broadcast bersama semua PC).
 * ------------------------------------------------------------------------ */
static void ClientClearOnStart(void) {
    wchar_t tag[40], objPath[128];
    char *body = NULL;
    size_t n = 0;
    long long startOff = 0;
    SanitizePcName(g_wPcName, tag, 40);
    wsprintfW(objPath, L"/clear?pc=%s", tag);
    body = HttpGetLocal(g_httpHost, objPath, 0, &n, &startOff);
    if (body) {
        free(body);
        g_inboxOwnOff = 0;
        SaveInboxRead();
        LogDiag("INBOX CLEAR: minta server kosongkan inbox (start client)");
    } else {
        LogDiag("INBOX CLEAR GAGAL: server tidak terjangkau, lanjut poll biasa");
    }
}

/* --- v14.3: pop-up /semua HANYA saat Ade kirim /semua (live) -------------
 * Tiap client start, loncat ke ujung SEMUA.txt: baca SEMUA.txt dari
 * byte 0 (satu GET, body dibuang), set offset = ukuran file. Broadcast
 * lama tidak pernah tampil lagi pas client nyala — pop-up cuma muncul
 * buat /semua yang datang SESUDAH client jalan (poll biasa).
 * Server tidak terjangkau -> diam, pakai offset lokal (perilaku lama).
 * TIDAK menyentuh inbox sendiri, /clear, poll, filter, routing.
 * ------------------------------------------------------------------------ */
static void SkipSemuaOnStart(void) {
    size_t n = 0;
    long long startOff = 0;
    char *body = HttpGetLocal(g_httpHost, L"/inbox?pc=SEMUA&off=0", 0, &n, &startOff);
    if (!body) {
        LogDiag("SEMUA SKIP GAGAL: server tidak terjangkau, pakai offset lokal");
        return;
    }
    free(body);
    /* body = seluruh SEMUA.txt dari byte 0 -> n = ukuran file saat ini */
    g_inboxSemuaOff = (long long)n;
    SaveInboxRead();
    LogDiag("SEMUA SKIP: loncat ke ujung (off=%lld), pop-up lama tidak tampil", g_inboxSemuaOff);
}

/* --- kirim pesan via sendMessage (GET) ----------------------------------- */
/* v14.7: buffer diperbesar. Balasan /utang dipecah per ~1400 char
 * (UtangSendReply), tapi URL-encode mengembangkan teks 2-3x (spasi,
 * newline, em-dash jadi %XX) — buffer lama (utf8 4096, enc 9216)
 * kepotong di tengah urutan %XX untuk balasan 3400 char.
 * v14.8: itu belum akar masalahnya. URL di bawah dulu dibangun pakai
 * wsprintfW, yang outputnya dibatasi 1024 karakter — URL sendMessage
 * terpotong di 1024 char di tengah urutan %XX (gejala di warnet:
 * pesan berhenti di "#14 Billing%2") walau buffer path 32768.
 * Sekarang pakai _snwprintf (CRT): dalam fungsi wide, %s = wchar_t*
 * (tokenW/chatW/encW semua wide, jadi %s benar), batas output =
 * ukuran buffer yang diberikan. */
/* v14.9: varian yang juga mengembalikan message_id pesan terkirim
 * (buat miscall anti-spam: ring lama dihapus pakai id ini).
 * outMsgId boleh NULL. 0 di outMsgId = id tidak ketemu di respons. */
/* v14.13: varian html=1 menambah parse_mode=HTML (balasan /utang:
 * nama pelanggan tebal). Teks pemanggil WAJIB sudah di-escape. */
static int SendTelegramEx2(const wchar_t *fullText, long long *outMsgId,
                           int html) {
    char utf8[8192], enc[24576];
    wchar_t path[32768];
    wchar_t tokenW[256], chatW[64];
    char *resp = NULL;
    int ok = 0;

    WideToUtf8(fullText, utf8, sizeof(utf8));
    UrlEncode(utf8, enc, sizeof(enc));
    MultiByteToWideChar(CP_UTF8, 0, g_wToken, -1, tokenW, 256);
    MultiByteToWideChar(CP_UTF8, 0, g_wChatId, -1, chatW, 64);
    /* enc adalah ASCII -> konversi aman lewat MultiByte */
    {
        wchar_t encW[24576];
        MultiByteToWideChar(CP_UTF8, 0, enc, -1, encW, 24576);
        /* v14.8: _snwprintf, BUKAN wsprintfW (batas output 1024 char). */
        if (html)
            _snwprintf(path, 32768,
                       L"/bot%s/sendMessage?chat_id=%s&parse_mode=HTML&text=%s",
                       tokenW, chatW, encW);
        else
            _snwprintf(path, 32768, L"/bot%s/sendMessage?chat_id=%s&text=%s",
                       tokenW, chatW, encW);
        path[32767] = L'\0'; /* _snwprintf tidak selalu null-terminate */
    }
    if (outMsgId) *outMsgId = 0;
    resp = HttpGet(path);
    if (resp) {
        if (strstr(resp, "\"ok\":true")) ok = 1;
        if (ok && outMsgId) {
            const char *mid = strstr(resp, "\"message_id\":");
            if (mid) *outMsgId = strtoll(mid + 13, NULL, 10);
        }
        free(resp);
    }
    return ok;
}

static int SendTelegramEx(const wchar_t *fullText, long long *outMsgId) {
    return SendTelegramEx2(fullText, outMsgId, 0);
}

static int SendTelegram(const wchar_t *fullText) {
    return SendTelegramEx(fullText, NULL);
}

/* v14.13: kirim teks yang SUDAH di-escape HTML + tag <b> sengaja. */
static int SendTelegramHtml(const wchar_t *fullText) {
    return SendTelegramEx2(fullText, NULL, 1);
}

/* v14.9: hapus satu pesan bot di chat Ade (ring panggilan lama).
 * Path pendek, wsprintfW aman (%I64d untuk id). 1 = terhapus. */
static int DeleteTelegramMessage(long long msgId) {
    wchar_t tokenW[256], chatW[64], path[512];
    char *resp = NULL;
    int ok = 0;
    if (msgId <= 0) return 0;
    MultiByteToWideChar(CP_UTF8, 0, g_wToken, -1, tokenW, 256);
    MultiByteToWideChar(CP_UTF8, 0, g_wChatId, -1, chatW, 64);
    wsprintfW(path, L"/bot%s/deleteMessage?chat_id=%s&message_id=%I64d",
              tokenW, chatW, msgId);
    resp = HttpGet(path);
    if (resp) {
        if (strstr(resp, "\"ok\":true")) ok = 1;
        free(resp);
    }
    return ok;
}

/* v43 (14 Des 2026): ring miscall tidak kehapus (screenshot Ade
 * 04:04 WIB, 8x [PC-10] MINTA PANGGILAN menumpuk). Akar: id ring
 * cuma disimpan di memori (g_ringMsgIds); program ditutup /
 * exe diganti / restart di tengah panggilan = id hilang, CALLEND
 * tidak pernah jalan, ring nyangkut selamanya. Sekarang id ring
 * ditulis ke ring-ids.txt sebelah exe tiap ring terkirim; saat
 * worker start, sisa id di file itu dihapus semua (pembersihan
 * ring yatim). Hapus gagal dicoba ulang 3x dan id yang tetap
 * gagal DISIMPAN lagi ke file (dicoba lagi start berikutnya),
 * tidak dibuang diam-diam. */
static void RingIdsSave(void) {
    wchar_t path[MAX_PATH];
    FILE *f;
    int i;
    BuildPath(L"ring-ids.txt", path);
    if (g_ringMsgCount <= 0) { DeleteFileW(path); return; }
    f = _wfopen(path, L"w");
    if (!f) {
        LogDiag("PANGGILAN ring-ids.txt gagal ditulis (%d id)", g_ringMsgCount);
        return;
    }
    for (i = 0; i < g_ringMsgCount; i++) {
        char pcUtf8[128];
        WideToUtf8(g_ringPc[i], pcUtf8, sizeof(pcUtf8));
        fprintf(f, "%lld\t%s\n", g_ringMsgIds[i], pcUtf8); /* v44 */
    }
    fclose(f);
}

/* Hapus ring yang tercatat (memori), retry 3x per id. pcFilter
 * NULL/kosong = semua PC; selain itu hanya ring PC itu (v44:
 * CALLEND dari satu client tidak menghapus ring client lain).
 * Id yang tetap gagal dipertahankan di memori + file. */
static void RingDeleteAllPc(const char *why, const wchar_t *pcFilter) {
    int i, attempt, delOk = 0, total = g_ringMsgCount, keep = 0, matched = 0;
    if (total <= 0) { RingIdsSave(); return; }
    for (i = 0; i < total; i++) {
        if (pcFilter && pcFilter[0] && _wcsicmp(g_ringPc[i], pcFilter) != 0) {
            g_ringMsgIds[keep] = g_ringMsgIds[i];
            wcscpy(g_ringPc[keep], g_ringPc[i]);
            g_ringTime[keep] = g_ringTime[i];
            keep++;
            continue;
        }
        matched++;
        int ok = 0;
        for (attempt = 0; attempt < 3 && !ok; attempt++) {
            if (attempt > 0) Sleep(500);
            ok = DeleteTelegramMessage(g_ringMsgIds[i]);
        }
        if (ok) delOk++;
        else {
            LogDiag("PANGGILAN ring id=%lld gagal dihapus 3x (%s)",
                    g_ringMsgIds[i], why);
            g_ringMsgIds[keep] = g_ringMsgIds[i];
            wcscpy(g_ringPc[keep], g_ringPc[i]);
            g_ringTime[keep] = g_ringTime[i];
            keep++;
        }
    }
    g_ringMsgCount = keep;
    RingIdsSave();
    LogDiag("PANGGILAN akhir (%s): hapus %d ring (%d ok, %d gagal disimpan)",
            why, matched, delOk, keep);
}

static void RingDeleteAll(const char *why) { RingDeleteAllPc(why, NULL); }

/* Start worker: bersihkan ring yatim dari sesi sebelumnya. */
static void RingCleanupLeftover(void) {
    wchar_t path[MAX_PATH];
    char buf[4096], *p;
    int n = 0;
    BuildPath(L"ring-ids.txt", path);
    if (!ReadTextFileW(path, buf, sizeof(buf))) return;
    p = buf;
    while (*p && n < CALL_MAX_SEND_CAP) {
        char *end, *eol;
        long long id = strtoll(p, &end, 10);
        if (end == p) break;
        eol = end;
        while (*eol && *eol != '\n' && *eol != '\r') eol++;
        if (id > 0) {
            g_ringMsgIds[n] = id;
            g_ringPc[n][0] = L'\0';
            g_ringTime[n] = 0;
            if (*end == '\t' && eol > end + 1) { /* v44: kolom PC */
                char pcUtf8[128];
                int len = (int)(eol - (end + 1));
                if (len > 127) len = 127;
                memcpy(pcUtf8, end + 1, (size_t)len);
                pcUtf8[len] = '\0';
                Utf8ToWide(pcUtf8, g_ringPc[n], 64);
            }
            n++;
        }
        p = eol;
        while (*p == '\n' || *p == '\r') p++;
    }
    if (n <= 0) { DeleteFileW(path); return; }
    g_ringMsgCount = n;
    LogDiag("PANGGILAN ring yatim dari sesi lalu: %d, dihapus", n);
    RingDeleteAll("start");
}

/* ============================================================================
 * v14.6: KONTROL BUKU UTANG GAMEMENU DARI TELEGRAM (perintah /utang).
 * Ade minta 13 Des 2026: semua perintah buku utang bisa dari bot.
 * Buku utang yang dipakai = aplikasi GameMenu server (file utang.txt,
 * TSV 9 kolom: nama, barang, harga, jumlah, billing, pc, jam, status,
 * dibayar; baris lama 8 kolom valid, dibayar=0; status BELUM/LUNAS;
 * sisa = harga*jumlah - dibayar, billing tidak masuk sisa).
 * Server chat dan GameMenu server di PC yang sama, jadi server chat
 * membaca/menulis file utang.txt langsung. PENTING: GameMenu hanya
 * membaca ulang file saat utang_load() (dialog dibuka / UTANG_LIST),
 * sedangkan utang_add() menulis ulang file dari memori — sesudah
 * setiap tulis dari sini, GameMenu WAJIB dipicu reload lewat TCP
 * 127.0.0.1:18899 kirim "UTANG_LIST\n" supaya edit tidak tertimpa.
 * Path file: utang-path.txt di sebelah exe kalau ada; kalau tidak,
 * Data\utang.txt di folder exe gabungan sendiri (GameMenu+ v2:
 * server di F:\GameMenuPlus), lalu utang.txt di sebelah exe — yang
 * pertama ada. TIDAK ada lagi kandidat path D: lama. File TIDAK dibuat sembarangan di kandidat (bisa jadi
 * buku utang kedua yang kosong); hanya dibuat kalau utang-path.txt
 * eksplisit menunjuk path itu dan perintahnya tambah.
 * Perintah hanya dari chat id Ade (filter yang sudah ada) dan TIDAK
 * dieksekusi untuk pesan lama catch-up (perintah lama tidak boleh
 * jalan dua kali). Routing reply//semua, inbox, pop-up, /clear,
 * deleteWebhook, miscall — TIDAK BERUBAH.
 * ========================================================================== */

typedef struct {
    char *raw;          /* baris asli tanpa CR/LF (dipertahankan apa adanya) */
    int valid;          /* 1 = entri utang valid (8/9 kolom), dihitung id */
    int deleted;
    char nama[128];
    char barang[256];
    char pc[64];
    char jam[32];
    char status[16];
    long long harga, jumlah, billing, dibayar;
} UtangRow;

typedef struct {
    UtangRow *rows;
    int count, cap;
    int validCount;
} UtangFile;

static void UtangTrim(char *s) {
    int n = (int)strlen(s), a = 0, b = n - 1;
    while (a < n && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) a++;
    while (b >= a && (s[b] == ' ' || s[b] == '\t' || s[b] == '\r' || s[b] == '\n')) b--;
    if (a > 0) memmove(s, s + a, b - a + 1);
    s[b - a + 1] = '\0';
}

static void UtangUpper(char *s) {
    for (; *s; s++)
        if (*s >= 'a' && *s <= 'z') *s = (char)(*s - 'a' + 'A');
}

static int UtangEqI(const char *a, const char *b) {
    while (*a && *b) {
        char ca = *a, cb = *b;
        if (ca >= 'a' && ca <= 'z') ca = (char)(ca - 'a' + 'A');
        if (cb >= 'a' && cb <= 'z') cb = (char)(cb - 'a' + 'A');
        if (ca != cb) return 0;
        a++; b++;
    }
    return *a == *b;
}

/* cocok sebagian, case-insensitive ASCII */
static int UtangContainsI(const char *hay, const char *needle) {
    int hn = (int)strlen(hay), nn = (int)strlen(needle), i, j;
    if (nn == 0) return 1;
    for (i = 0; i + nn <= hn; i++) {
        for (j = 0; j < nn; j++) {
            char ca = hay[i + j], cb = needle[j];
            if (ca >= 'a' && ca <= 'z') ca = (char)(ca - 'a' + 'A');
            if (cb >= 'a' && cb <= 'z') cb = (char)(cb - 'a' + 'A');
            if (ca != cb) break;
        }
        if (j == nn) return 1;
    }
    return 0;
}

static int UtangStartsI(const char *s, const char *prefix) {
    int n = (int)strlen(prefix), i;
    for (i = 0; i < n; i++) {
        char ca = s[i], cb = prefix[i];
        if (!ca) return 0;
        if (ca >= 'a' && ca <= 'z') ca = (char)(ca - 'a' + 'A');
        if (cb >= 'a' && cb <= 'z') cb = (char)(cb - 'a' + 'A');
        if (ca != cb) return 0;
    }
    return 1;
}

/* "Rp50.000" — titik ribuan */
static void UtangFmtRp(long long v, char *out, int outSize) {
    char num[32], rev[40];
    int n, i, j = 0, neg = 0;
    if (v < 0) { neg = 1; v = -v; }
    snprintf(num, sizeof(num), "%lld", v);
    n = (int)strlen(num);
    for (i = 0; i < n; i++) {
        if (i > 0 && (n - i) % 3 == 0) rev[j++] = '.';
        rev[j++] = num[i];
    }
    rev[j] = '\0';
    snprintf(out, outSize, "%sRp%s", neg ? "-" : "", rev);
}

/* parse uang: terima "50000", "50.000", "Rp50.000", "50,000" */
static int UtangParseMoney(const char *s, long long *out) {
    char buf[64];
    int j = 0, digits = 0;
    while (*s == ' ' || *s == '\t') s++;
    if ((s[0] == 'R' || s[0] == 'r') && (s[1] == 'p' || s[1] == 'P')) s += 2;
    while (*s == ' ') s++;
    for (; *s && j < 60; s++) {
        if (*s >= '0' && *s <= '9') { buf[j++] = *s; digits++; }
        else if (*s == '.' || *s == ',') { /* pemisah ribuan, lewati */ }
        else if (*s == ' ' || *s == '\t') break;
        else return 0;
    }
    while (*s == ' ' || *s == '\t') s++;
    if (*s || !digits) return 0;
    buf[j] = '\0';
    *out = strtoll(buf, NULL, 10);
    return 1;
}

static int UtangParseId(const char *s, int *out) {
    long long v;
    char *end = NULL;
    while (*s == ' ' || *s == '\t') s++;
    if (*s == '#') s++;
    v = strtoll(s, &end, 10);
    if (end == s || v < 1 || v > 1000000) return 0;
    while (end && (*end == ' ' || *end == '\t')) end++;
    if (end && *end) return 0;
    *out = (int)v;
    return 1;
}

/* buffer balasan utang. v14.7: diperbesar 3400 -> 16384 supaya
 * daftar panjang utuh di buffer, lalu UtangSendReply memecahnya
 * jadi beberapa pesan Telegram. */
#define UTANG_REPLY_MAX 16384
#define UTANG_CHUNK_MAX 1400
typedef struct {
    char buf[UTANG_REPLY_MAX + 256];
    int len;
    int truncated;
} UtangReply;

/* v14.13: escape HTML (& < >) buat teks dinamis di balasan /utang
 * yang sekarang dikirim parse_mode=HTML. Tanpa ini, nama/barang
 * yang mengandung < atau & membuat Telegram menolak balasan.
 * dst harus cukup besar (nama maks 127, barang maks 255 char;
 * escape terburuk 5x). Balik dst. */
static const char *UtangEsc(const char *src, char *dst, int dstSize) {
    int j = 0;
    const char *p;
    if (!src) src = "";
    for (p = src; *p; p++) {
        const char *ent = NULL;
        if (*p == '&') ent = "&amp;";
        else if (*p == '<') ent = "&lt;";
        else if (*p == '>') ent = "&gt;";
        if (ent) {
            int el = (int)strlen(ent);
            if (j + el >= dstSize) break;
            memcpy(dst + j, ent, el);
            j += el;
        } else {
            if (j + 1 >= dstSize) break;
            dst[j++] = *p;
        }
    }
    dst[j] = '\0';
    return dst;
}

static void UtangReplyAdd(UtangReply *r, const char *fmt, ...) {
    va_list ap;
    int room, n;
    if (r->truncated) return;
    room = UTANG_REPLY_MAX - r->len;
    if (room <= 0) { r->truncated = 1; return; }
    va_start(ap, fmt);
    n = vsnprintf(r->buf + r->len, room + 1, fmt, ap);
    va_end(ap);
    if (n < 0) { r->truncated = 1; return; }
    if (n > room) {
        r->len = UTANG_REPLY_MAX;
        r->truncated = 1;
    } else {
        r->len += n;
    }
    r->buf[r->len] = '\0';
}

/* v14.7: kirim balasan utang, dipecah jadi pesan-pesan maks
 * UTANG_CHUNK_MAX char, potong di batas baris (tidak di tengah
 * baris/nama). Satu baris yang lebih panjang dari batas dipotong
 * paksa, tapi tidak di tengah karakter UTF-8. Pesan dikirim
 * sekuensial (SendTelegram sinkron) jadi urutannya benar. */
static void UtangSendReply(UtangReply *r) {
    const char *p;
    int first = 1;
    if (r->truncated)
        strncat(r->buf, "\n... (terpotong, pakai /utang &lt;nama&gt; buat lihat per orang)",
                sizeof(r->buf) - strlen(r->buf) - 1);
    p = r->buf;
    while (*p) {
        char chunk[UTANG_CHUNK_MAX + 64];
        wchar_t wide[UTANG_CHUNK_MAX + 128];
        int room = UTANG_CHUNK_MAX;
        int n, cut, more;
        if (!first) room -= 12; /* ruang penanda "(lanjutan)\n" */
        n = (int)strlen(p);
        more = 0;
        if (n <= room) {
            cut = n;
        } else {
            int i;
            more = 1;
            cut = -1;
            /* cari newline terakhir dalam batas; potong sesudahnya */
            for (i = room; i > 0; i--) {
                if (p[i - 1] == '\n') { cut = i; break; }
            }
            if (cut <= 0) {
                /* satu baris kepanjangan: potong paksa, mundur dari
                 * byte lanjutan UTF-8 (10xxxxxx) */
                cut = room;
                while (cut > 0 && ((unsigned char)p[cut] & 0xC0) == 0x80)
                    cut--;
                if (cut <= 0) cut = room;
            }
        }
        chunk[0] = '\0';
        if (!first) strcat(chunk, "(lanjutan)\n");
        {
            int at = (int)strlen(chunk);
            memcpy(chunk + at, p, cut);
            chunk[at + cut] = '\0';
        }
        if (more) strcat(chunk, "(lanjut...)");
        Utf8ToWide(chunk, wide, UTANG_CHUNK_MAX + 128);
        /* v14.13: balasan utang HTML; tag <b>/entity utuh dalam satu
         * baris, potong di newline tidak membelahnya. */
        SendTelegramHtml(wide);
        p += cut;
        first = 0;
    }
}

static void UtangFree(UtangFile *f) {
    int i;
    for (i = 0; i < f->count; i++) free(f->rows[i].raw);
    free(f->rows);
    f->rows = NULL; f->count = f->cap = f->validCount = 0;
}

static int UtangPush(UtangFile *f, const char *rawLine) {
    UtangRow *r;
    if (f->count >= f->cap) {
        int ncap = f->cap ? f->cap * 2 : 64;
        UtangRow *nr = (UtangRow *)realloc(f->rows, ncap * sizeof(UtangRow));
        if (!nr) return 0;
        f->rows = nr; f->cap = ncap;
    }
    r = &f->rows[f->count];
    memset(r, 0, sizeof(*r));
    r->raw = (char *)malloc(strlen(rawLine) + 1);
    if (!r->raw) return 0;
    strcpy(r->raw, rawLine);
    f->count++;
    return 1;
}

/* parse satu baris; valid = persis 8/9 kolom seperti utang_load GameMenu */
static void UtangParseRow(UtangRow *r) {
    char tmp[2048];
    char *fld[12];
    int nf = 0;
    char *p;
    r->valid = 0;
    if (strlen(r->raw) >= sizeof(tmp)) return;
    strcpy(tmp, r->raw);
    if (!tmp[0]) return;
    fld[nf++] = tmp;
    for (p = tmp; *p && nf < 12; p++) {
        if (*p == '\t') { *p = '\0'; fld[nf++] = p + 1; }
    }
    if (nf != 8 && nf != 9) return;
    strncpy(r->nama, fld[0], sizeof(r->nama) - 1);
    strncpy(r->barang, fld[1], sizeof(r->barang) - 1);
    r->harga = strtoll(fld[2], NULL, 10);
    r->jumlah = strtoll(fld[3], NULL, 10);
    r->billing = strtoll(fld[4], NULL, 10);
    strncpy(r->pc, fld[5], sizeof(r->pc) - 1);
    strncpy(r->jam, fld[6], sizeof(r->jam) - 1);
    strncpy(r->status, fld[7], sizeof(r->status) - 1);
    r->dibayar = (nf == 9) ? strtoll(fld[8], NULL, 10) : 0;
    if (r->dibayar < 0) r->dibayar = 0;
    if (r->dibayar > r->harga * r->jumlah) r->dibayar = r->harga * r->jumlah;
    UtangUpper(r->nama);
    r->valid = 1;
}

static int UtangLoad(const wchar_t *path, UtangFile *f) {
    FILE *fp;
    char line[4096];
    memset(f, 0, sizeof(*f));
    fp = _wfopen(path, L"rb");
    if (!fp) return 0;
    while (fgets(line, sizeof(line), fp)) {
        int n = (int)strlen(line);
        while (n > 0 && (line[n - 1] == '\n' || line[n - 1] == '\r')) line[--n] = '\0';
        if (!UtangPush(f, line)) { fclose(fp); UtangFree(f); return 0; }
    }
    fclose(fp);
    {
        int i;
        for (i = 0; i < f->count; i++) {
            UtangParseRow(&f->rows[i]);
            if (f->rows[i].valid) f->validCount++;
        }
    }
    return 1;
}

/* regenerasi raw dari field (persis format utang_save_locked GameMenu) */
static void UtangRegenRaw(UtangRow *r) {
    char buf[1024];
    char *nr;
    snprintf(buf, sizeof(buf), "%s\t%s\t%lld\t%lld\t%lld\t%s\t%s\t%s\t%lld",
             r->nama, r->barang, r->harga, r->jumlah, r->billing,
             r->pc, r->jam, r->status, r->dibayar);
    nr = (char *)malloc(strlen(buf) + 1);
    if (!nr) return;
    strcpy(nr, buf);
    free(r->raw);
    r->raw = nr;
}

/* tulis aman: file sementara di folder sama, lalu rename menimpa */
static int UtangSave(const wchar_t *path, UtangFile *f) {
    wchar_t tmpPath[MAX_PATH + 32];
    FILE *fp;
    int i, ok = 1;
    wsprintfW(tmpPath, L"%s.tmp-chat", path);
    fp = _wfopen(tmpPath, L"wb");
    if (!fp) return 0;
    for (i = 0; i < f->count && ok; i++) {
        if (f->rows[i].deleted) continue;
        if (fputs(f->rows[i].raw, fp) == EOF) ok = 0;
        else if (fputc('\n', fp) == EOF) ok = 0;
    }
    if (fclose(fp) != 0) ok = 0;
    if (!ok) { DeleteFileW(tmpPath); return 0; }
    if (!MoveFileExW(tmpPath, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(tmpPath);
        return 0;
    }
    return 1;
}

/* picu GameMenu reload buku utang: UTANG_LIST ke 127.0.0.1:18899 */
static int UtangTriggerReload(void) {
    WSADATA wsa;
    SOCKET s;
    struct sockaddr_in addr;
    DWORD timeout = 2000;
    char buf[4096];
    int got = 0, ok = 0;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return 0;
    s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s != INVALID_SOCKET) {
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof(timeout));
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, (const char *)&timeout, sizeof(timeout));
        memset(&addr, 0, sizeof(addr));
        addr.sin_family = AF_INET;
        addr.sin_port = htons(18899);
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        if (connect(s, (struct sockaddr *)&addr, sizeof(addr)) == 0) {
            const char *cmd = "UTANG_LIST\n";
            if (send(s, cmd, (int)strlen(cmd), 0) > 0) {
                for (;;) {
                    int n = recv(s, buf + got, (int)sizeof(buf) - 1 - got, 0);
                    if (n <= 0) break;
                    got += n;
                    buf[got] = '\0';
                    if (strstr(buf, "\nEND") || strncmp(buf, "END", 3) == 0) { ok = 1; break; }
                    if (got >= (int)sizeof(buf) - 1) break;
                }
                if (got > 0 && !ok) ok = 1; /* GameMenu menjawab = reload jalan */
            }
        }
        closesocket(s);
    }
    WSACleanup();
    LogDiag("UTANG reload GameMenu: %s", ok ? "OK" : "GAGAL connect/timeout");
    return ok;
}

/* tentukan path utang.txt. Balik 1 kalau path ketemu (ada, atau eksplisit
 * dari utang-path.txt walau file belum ada). *fromConfig=1 kalau eksplisit. */
static int UtangResolvePath(wchar_t *out, int outSize, int *fromConfig) {
    wchar_t cfgPath[MAX_PATH];
    FILE *fp;
    *fromConfig = 0;
    out[0] = L'\0';
    BuildPath(L"utang-path.txt", cfgPath);
    fp = CfgFopenBacaW(cfgPath); /* v54 B3 */
    if (fp) {
        char line[1024];
        while (fgets(line, sizeof(line), fp)) {
            UtangTrim(line);
            if (!line[0] || line[0] == '#') continue;
            Utf8ToWide(line, out, outSize);
            /* v2: path relatif (mis. Data\utang.txt) = relatif
             * folder exe gabungan, bukan folder kerja proses. */
            if (out[0] && out[1] != L':' && out[0] != L'\\') {
                wchar_t rel[MAX_PATH];
                wcsncpy(rel, out, MAX_PATH - 1);
                rel[MAX_PATH - 1] = L'\0';
                _snwprintf(out, outSize, L"%s\\%s", g_exeDir, rel);
                out[outSize - 1] = L'\0';
            }
            *fromConfig = 1;
            break;
        }
        fclose(fp);
        if (*fromConfig) {
            char pUtf8[MAX_PATH * 2];
            WideToUtf8(out, pUtf8, sizeof(pUtf8));
            LogDiag("UTANG path dari utang-path.txt: %s", pUtf8);
            return 1;
        }
    }
    /* v2: default Data\utang.txt di folder server gabungan sendiri
     * (pc-nama.txt ada di folder Data yang sama). */
    BuildPath(L"Data\\utang.txt", out);
    if (GetFileAttributesW(out) != INVALID_FILE_ATTRIBUTES) {
        char pUtf8[MAX_PATH * 2];
        WideToUtf8(out, pUtf8, sizeof(pUtf8));
        LogDiag("UTANG path default Data sebelah exe: %s", pUtf8);
        return 1;
    }
    out[0] = L'\0';
    {
        /* GameMenu+ v2: TIDAK ada kandidat D:\\Game Menu Server lagi;
         * buku utang hanya dari folder exe gabungan sendiri. */
        BuildPath(L"utang.txt", out);
        if (GetFileAttributesW(out) != INVALID_FILE_ATTRIBUTES) {
            char pUtf8[MAX_PATH * 2];
            WideToUtf8(out, pUtf8, sizeof(pUtf8));
            LogDiag("UTANG path sebelah exe: %s", pUtf8);
            return 1;
        }
        out[0] = L'\0';
    }
    return 0;
}

static UtangRow *UtangById(UtangFile *f, int id) {
    int i, cur = 0;
    for (i = 0; i < f->count; i++) {
        if (!f->rows[i].valid || f->rows[i].deleted) continue;
        cur++;
        if (cur == id) return &f->rows[i];
    }
    return NULL;
}

static long long UtangSisa(UtangRow *r) {
    long long s = r->harga * r->jumlah - r->dibayar;
    return s > 0 ? s : 0;
}

static void UtangReplyBantuan(UtangReply *rep) {
    UtangReplyAdd(rep,
        "Perintah Tagihan:\n"
        "/utang — daftar utang belum lunas\n"
        "/utang semua — termasuk yang sudah lunas\n"
        "/utang &lt;nama&gt; — utang satu orang, contoh: /utang budi\n"
        "/utang nama &lt;nama&gt; — sama, buat nama yang sama kata perintah (mis. /utang nama Lunas)\n"
        "/utang tambah &lt;nama&gt; | &lt;barang&gt; | &lt;harga&gt; | &lt;jumlah&gt;\n"
        "  contoh: /utang tambah Budi | Indomie | 5000 | 2\n"
        "  bentuk sederhana: /utang tambah Budi Indomie 5000 2\n"
        "/utang bayar &lt;id&gt; &lt;jumlah&gt; — contoh: /utang bayar 3 20000\n"
        "/utang lunas &lt;id&gt; — lunasi penuh\n"
        "/utang belum &lt;id&gt; — kembalikan jadi belum lunas\n"
        "/utang hapus &lt;id&gt; — hapus entri\n"
        "/utang hapus nama &lt;nama&gt; — hapus SEMUA utang nama itu\n"
        "  contoh: /utang hapus nama Budi Santoso\n"
        "/utang bantuan — daftar perintah ini\n"
        "id = nomor # di daftar /utang.\n"
        "\nPerintah chat:\n"
        "/semua &lt;pesan&gt; — pop-up pengumuman ke semua PC\n"
        "  contoh: /semua Warnet tutup jam 22.00\n"
        "Reply pesan [PC-xx] — kirim pesan ke PC itu saja\n"
        "Pesan biasa — kirim ke PC terakhir yang chat/panggil");
}

/* v14.10: mapping IP -> nama PC dari pc-nama.txt (folder yang sama
 * dengan utang.txt terpilih), format "IP=nama" satu baris per PC,
 * sama seperti pc_nama() GameMenu. Dibaca segar tiap daftar
 * ditampilkan supaya Ade bisa edit tanpa restart. Baris tanpa '='
 * diabaikan, spasi di sekitar '=' ditrim. File tidak ada / IP tidak
 * terdaftar / "Operator" -> tampil apa adanya. Cuma tampilan
 * balasan Telegram; isi utang.txt tidak diubah. */
#define PCNAMA_MAX 256
typedef struct {
    char ip[64];
    char nama[64];
} PcNama;

static int UtangLoadPcNama(const wchar_t *utangPath, PcNama *map, int maxMap) {
    wchar_t path[MAX_PATH + 32];
    wchar_t *slash;
    FILE *fp;
    char line[512];
    int n = 0;
    wcsncpy(path, utangPath, MAX_PATH + 31);
    path[MAX_PATH + 31] = L'\0';
    slash = wcsrchr(path, L'\\');
    if (!slash) slash = wcsrchr(path, L'/');
    if (slash) wcscpy(slash + 1, L"pc-nama.txt");
    else wcscpy(path, L"pc-nama.txt");
    fp = CfgFopenBacaW(path); /* v54 B3 pc-nama.txt */
    if (!fp) return 0;
    while (n < maxMap && fgets(line, sizeof(line), fp)) {
        char *eq = strchr(line, '=');
        if (!eq) continue;
        *eq = '\0';
        UtangTrim(line);
        UtangTrim(eq + 1);
        if (!line[0] || !eq[1]) continue;
        strncpy(map[n].ip, line, sizeof(map[n].ip) - 1);
        map[n].ip[sizeof(map[n].ip) - 1] = '\0';
        strncpy(map[n].nama, eq + 1, sizeof(map[n].nama) - 1);
        map[n].nama[sizeof(map[n].nama) - 1] = '\0';
        n++;
    }
    fclose(fp);
    return n;
}

/* nama tampil buat kolom pc: hasil mapping kalau ada, selain itu
 * apa adanya (IP mentah / "Operator"). */
static const char *UtangPcDisplay(const PcNama *map, int nMap, const char *pc) {
    int i;
    for (i = 0; i < nMap; i++)
        if (strcmp(map[i].ip, pc) == 0) return map[i].nama;
    return pc;
}

/* v15: format Tagihan opsi 3 final + config tagihan.txt di sebelah exe.
 * Dibaca SEGAR tiap daftar ditampilkan (TagihanLoadCfg dipanggil dari
 * UtangDoList), jadi Ade bisa edit tanpa restart:
 *   format=detail|ringkas      (default detail; nilai lain = detail)
 *   lambang_barang=1|0         (default 1; 0 = entri tanpa emoji barang)
 *   lambang_tanggal=1|0        (default 1; 0 = jam tanpa emoji kalender)
 *   lambang_pc=1|0             (default 1; 0 = PC tanpa emoji monitor)
 *   emoji_orang=emoji          (default orang; kosong = tanpa ikon)
 *   emoji_tanggal=emoji        (default kalender; kosong = tanpa ikon)
 *   emoji_pc=emoji             (default komputer; kosong = tanpa ikon)
 *   emoji_barang_lain=emoji    (default paket, buat barang yang tidak
 *                               ada di daftar lambang; kosong = tanpa)
 *   NamaBarang=emoji           (baris lambang per barang, UTF-8;
 *                               default Billing=🕐, Jajanan=🍿, Es=🧊,
 *                               barang lain 📦; baris config menimpa
 *                               default nama yang sama, nilai kosong =
 *                               barang itu tanpa lambang)
 * Baris kosong dan komentar ';'/'#' dilewati. Nama barang dicocokkan
 * persis (tidak peka huruf besar/kecil); kalau tidak ada yang persis,
 * nama config terpanjang yang jadi awalan barang + spasi/'-' dipakai
 * (mis. "Es Teh" ikut lambang "Es").
 * /utang (mode 0): format=ringkas -> format ringkas v14, selain itu
 * detail opsi 3. /utang semua (mode 1) dan /utang <nama> (mode 2)
 * SELALU detail opsi 3, format=ringkas tidak berlaku di sana
 * (lambang_* tetap berlaku). Perintahnya tetap /utang. */
#define TAGIHAN_LAMBANG_MAX 128
typedef struct {
    char nama[128];
    char lambang[64];   /* emoji UTF-8, boleh kosong */
} TagihanLambang;

typedef struct {
    int ringkas;        /* format=ringkas */
    int lambangBarang;
    int lambangTanggal;
    int lambangPc;
    char emojiOrang[64];        /* UTF-8, boleh kosong = tanpa ikon */
    char emojiTanggal[64];
    char emojiPc[64];
    char emojiBarangLain[64];
    TagihanLambang lambang[TAGIHAN_LAMBANG_MAX];
    int nLambang;
} TagihanCfg;

static void TagihanSetLambang(TagihanCfg *cfg, const char *nama,
                              const char *lambang) {
    int i;
    for (i = 0; i < cfg->nLambang; i++) {
        if (UtangEqI(cfg->lambang[i].nama, nama)) {
            strncpy(cfg->lambang[i].lambang, lambang,
                    sizeof(cfg->lambang[i].lambang) - 1);
            cfg->lambang[i].lambang[sizeof(cfg->lambang[i].lambang) - 1] = '\0';
            return;
        }
    }
    if (cfg->nLambang >= TAGIHAN_LAMBANG_MAX) return;
    strncpy(cfg->lambang[cfg->nLambang].nama, nama,
            sizeof(cfg->lambang[0].nama) - 1);
    cfg->lambang[cfg->nLambang].nama[sizeof(cfg->lambang[0].nama) - 1] = '\0';
    strncpy(cfg->lambang[cfg->nLambang].lambang, lambang,
            sizeof(cfg->lambang[0].lambang) - 1);
    cfg->lambang[cfg->nLambang].lambang[sizeof(cfg->lambang[0].lambang) - 1] = '\0';
    cfg->nLambang++;
}

/* 1/0 dari nilai config; -1 = tidak dikenal (default dipertahankan). */
static int TagihanParseBool(const char *v) {
    if (UtangEqI(v, "1") || UtangEqI(v, "on") || UtangEqI(v, "true") ||
        UtangEqI(v, "ya") || UtangEqI(v, "hidup"))
        return 1;
    if (UtangEqI(v, "0") || UtangEqI(v, "off") || UtangEqI(v, "false") ||
        UtangEqI(v, "tidak") || UtangEqI(v, "mati"))
        return 0;
    return -1;
}

static void TagihanLoadCfg(TagihanCfg *cfg) {
    wchar_t path[MAX_PATH];
    FILE *fp;
    char line[1024];
    int first = 1;
    memset(cfg, 0, sizeof(*cfg));
    cfg->ringkas = 0;           /* default format=detail */
    cfg->lambangBarang = 1;
    cfg->lambangTanggal = 1;
    cfg->lambangPc = 1;
    /* ikon bawaan v19: orang, kalender, komputer, paket (barang lain).
     * Semua bisa diganti Ade di tab Tagihan / tagihan.txt; nilai
     * kosong di file = ikon itu tidak ditampilkan. */
    strncpy(cfg->emojiOrang, "\xF0\x9F\x91\xA4", sizeof(cfg->emojiOrang) - 1);
    strncpy(cfg->emojiTanggal, "\xF0\x9F\x97\x93\xEF\xB8\x8F", sizeof(cfg->emojiTanggal) - 1);
    strncpy(cfg->emojiPc, "\xF0\x9F\x96\xA5\xEF\xB8\x8F", sizeof(cfg->emojiPc) - 1);
    strncpy(cfg->emojiBarangLain, "\xF0\x9F\x93\xA6", sizeof(cfg->emojiBarangLain) - 1);
    /* lambang bawaan: Billing 🕐, Jajanan 🍿, Es 🧊 */
    TagihanSetLambang(cfg, "Billing", "\xF0\x9F\x95\x90");
    TagihanSetLambang(cfg, "Jajanan", "\xF0\x9F\x8D\xBF");
    TagihanSetLambang(cfg, "Es", "\xF0\x9F\xA7\x8A");
    BuildPath(L"tagihan.txt", path);
    fp = CfgFopenBacaW(path); /* v54 B3 */
    if (!fp) {                  /* v34 fallback salinan Data\ */
        BuildPath(L"Data\\tagihan.txt", path);
        fp = CfgFopenBacaW(path);
    }
    if (!fp) return;            /* tidak ada file = semua default */
    while (fgets(line, sizeof(line), fp)) {
        char *eq, *key, *val;
        if (first && (unsigned char)line[0] == 0xEF &&
            (unsigned char)line[1] == 0xBB && (unsigned char)line[2] == 0xBF)
            memmove(line, line + 3, strlen(line + 3) + 1);
        first = 0;
        UtangTrim(line);
        if (!line[0] || line[0] == ';' || line[0] == '#') continue;
        eq = strchr(line, '=');
        if (!eq) {
            /* v34: baris lambang tanpa "=" (mis. "Jus<emoji>")
             * tetap dibaca: nama = bagian awal ASCII, sisa emoji.
             * Dulu baris begini dibuang pas baca ulang. */
            char *p = line;
            while (*p && (unsigned char)*p < 0x80 && *p != ':' && *p != '\t')
                p++;
            if (p > line) {
                char nama[128];
                size_t nl = (size_t)(p - line);
                if (nl >= sizeof(nama)) nl = sizeof(nama) - 1;
                memcpy(nama, line, nl);
                nama[nl] = '\0';
                UtangTrim(nama);
                while (*p == ':' || *p == '\t' || *p == ' ') p++;
                if (nama[0] && nama[0] != '#' && nama[0] != ';')
                    TagihanSetLambang(cfg, nama, p);
            }
            continue;
        }
        *eq = '\0';
        key = line;
        val = eq + 1;
        UtangTrim(key);
        UtangTrim(val);
        if (!key[0]) continue;
        if (UtangEqI(key, "format")) {
            if (UtangEqI(val, "ringkas")) cfg->ringkas = 1;
            else if (UtangEqI(val, "detail")) cfg->ringkas = 0;
            /* nilai lain: abaikan, pertahankan yang berlaku */
        } else if (UtangEqI(key, "lambang_barang")) {
            int b = TagihanParseBool(val);
            if (b >= 0) cfg->lambangBarang = b;
        } else if (UtangEqI(key, "lambang_tanggal")) {
            int b = TagihanParseBool(val);
            if (b >= 0) cfg->lambangTanggal = b;
        } else if (UtangEqI(key, "lambang_pc")) {
            int b = TagihanParseBool(val);
            if (b >= 0) cfg->lambangPc = b;
        } else if (UtangEqI(key, "emoji_orang")) {
            strncpy(cfg->emojiOrang, val, sizeof(cfg->emojiOrang) - 1);
            cfg->emojiOrang[sizeof(cfg->emojiOrang) - 1] = '\0';
        } else if (UtangEqI(key, "emoji_tanggal")) {
            strncpy(cfg->emojiTanggal, val, sizeof(cfg->emojiTanggal) - 1);
            cfg->emojiTanggal[sizeof(cfg->emojiTanggal) - 1] = '\0';
        } else if (UtangEqI(key, "emoji_pc")) {
            strncpy(cfg->emojiPc, val, sizeof(cfg->emojiPc) - 1);
            cfg->emojiPc[sizeof(cfg->emojiPc) - 1] = '\0';
        } else if (UtangEqI(key, "emoji_barang_lain")) {
            strncpy(cfg->emojiBarangLain, val, sizeof(cfg->emojiBarangLain) - 1);
            cfg->emojiBarangLain[sizeof(cfg->emojiBarangLain) - 1] = '\0';
        } else {
            /* baris lambang: NamaBarang=emoji (UTF-8, boleh kosong) */
            TagihanSetLambang(cfg, key, val);
        }
    }
    fclose(fp);
}

/* lambang buat satu barang: cocok persis dulu, lalu awalan terpanjang
 * (diikuti spasi/tab/'-'), terakhir bawaan 📦. */
static const char *TagihanLambangFor(const TagihanCfg *cfg,
                                     const char *barang) {
    char tmp[256];
    int i, best = -1, bestLen = 0;
    strncpy(tmp, barang ? barang : "", sizeof(tmp) - 1);
    tmp[sizeof(tmp) - 1] = '\0';
    UtangTrim(tmp);
    for (i = 0; i < cfg->nLambang; i++)
        if (UtangEqI(cfg->lambang[i].nama, tmp))
            return cfg->lambang[i].lambang;
    for (i = 0; i < cfg->nLambang; i++) {
        int klen = (int)strlen(cfg->lambang[i].nama);
        if (klen > bestLen && UtangStartsI(tmp, cfg->lambang[i].nama) &&
            (tmp[klen] == ' ' || tmp[klen] == '\t' || tmp[klen] == '-')) {
            best = i;
            bestLen = klen;
        }
    }
    if (best >= 0) return cfg->lambang[best].lambang;
    return cfg->emojiBarangLain;  /* default paket, bisa diganti/kosong */
}

/* daftar utang; mode: 0=belum saja, 1=semua, 2=filter nama.
 * v15: mode 0 ikut format= di tagihan.txt (ringkas = format v14,
 * detail = opsi 3); mode 1/2 selalu detail opsi 3. */
static void UtangDoList(UtangFile *f, int mode, const char *namaQuery,
                        const wchar_t *utangPath) {
    UtangReply rep;
    int i, shown = 0, id = 0;
    long long totalBelum = 0;
    char rp[64];
    PcNama pcMap[PCNAMA_MAX];
    int nPcMap = UtangLoadPcNama(utangPath, pcMap, PCNAMA_MAX);
    TagihanCfg cfg;
    int detail;
    TagihanLoadCfg(&cfg);       /* tagihan.txt dibaca tiap daftar */
    detail = (mode != 0 || !cfg.ringkas);
    memset(&rep, 0, sizeof(rep));

    /* v14 opsi 1 Ade: /utang ringkas per orang, urut sisa terbesar.
     * v15: hanya kalau format=ringkas di tagihan.txt. */
    if (!detail) {
        typedef struct { int idx; long long sub; int entries; } Ringkas;
        Ringkas list[4096]; int nlist = 0, a, b;
        UtangReplyAdd(&rep, "Tagihan — belum lunas\n");
        for (i = 0; i < f->count; i++) {
            UtangRow *g = &f->rows[i]; int seen = 0;
            if (!g->valid || g->deleted) continue;
            for (a = 0; a < nlist; a++)
                if (UtangEqI(f->rows[list[a].idx].nama, g->nama)) { seen = 1; break; }
            if (seen) continue;
            if (nlist < 4096) { list[nlist].idx = i; list[nlist].sub = 0; list[nlist].entries = 0; nlist++; }
        }
        for (a = 0; a < nlist; a++) {
            for (i = 0; i < f->count; i++) {
                UtangRow *r = &f->rows[i];
                if (!r->valid || r->deleted) continue;
                if (!UtangEqI(r->nama, f->rows[list[a].idx].nama)) continue;
                if (!UtangEqI(r->status, "LUNAS")) { list[a].sub += UtangSisa(r); list[a].entries++; }
            }
        }
        for (a = 0; a < nlist; a++)
            for (b = a + 1; b < nlist; b++)
                if (list[b].sub > list[a].sub) { Ringkas t = list[a]; list[a] = list[b]; list[b] = t; }
        for (a = 0; a < nlist; a++) {
            char escNama[640];
            if (list[a].entries == 0) continue;
            UtangFmtRp(list[a].sub, rp, sizeof(rp));
            if (cfg.emojiOrang[0]) {
                char escOrang[384];
                UtangReplyAdd(&rep, "\n%s <b>%s</b>  %s \xC2\xB7 %d entri",
                              UtangEsc(cfg.emojiOrang, escOrang, sizeof(escOrang)),
                              UtangEsc(f->rows[list[a].idx].nama, escNama, sizeof(escNama)),
                              rp, list[a].entries);
            } else {
                UtangReplyAdd(&rep, "\n<b>%s</b>  %s \xC2\xB7 %d entri",
                              UtangEsc(f->rows[list[a].idx].nama, escNama, sizeof(escNama)),
                              rp, list[a].entries);
            }
            shown += list[a].entries;
            totalBelum += list[a].sub;
        }
        if (!shown) {
            UtangReplyAdd(&rep, "\nTidak ada utang belum lunas.");
        } else {
            UtangFmtRp(totalBelum, rp, sizeof(rp));
            UtangReplyAdd(&rep, "\n\n<b>Total semua  %s</b>", rp);
            UtangReplyAdd(&rep, "\nDetail: /utang &lt;nama&gt;");
        }
        UtangSendReply(&rep);
        LogDiag("UTANG list mode=0 ringkas tampil=%d totalBelum=%lld", shown, totalBelum);
        return;
    }

    /* detail opsi 3: judul Tagihan, kelompok 👤 nama, entri per barang */
    if (mode == 2) {
        char escQ[1024];
        UtangReplyAdd(&rep, "Tagihan \"%s\":\n",
                      UtangEsc(namaQuery, escQ, sizeof(escQ)));
    }
    else if (mode == 1)
        UtangReplyAdd(&rep, "Tagihan — semua:\n");
    else
        UtangReplyAdd(&rep, "Tagihan\n");

    /* lebar nominal terpanjang di antara entri yang akan tampil,
     * buat padding rata-kanan di dalam <code> (monospace Telegram
     * hanya di <code>; di luar itu huruf proporsional). */
    {
        int maxNominalW = 0;
        int maxBarangW = 0;
        int done[4096];
        int ndone = 0;
        for (i = 0; i < f->count; i++) {
            UtangRow *r = &f->rows[i];
            int w;
            if (!r->valid || r->deleted) continue;
            if (mode == 0 && UtangEqI(r->status, "LUNAS")) continue;
            if (mode == 2 && !UtangContainsI(r->nama, namaQuery)) continue;
            UtangFmtRp(UtangSisa(r), rp, sizeof(rp));
            w = (int)strlen(rp);
            if (w > maxNominalW) maxNominalW = w;
            /* lebar "Barang xN" terpanjang, buat kolom Rp sejajar */
            {
                char bw[320];
                snprintf(bw, sizeof(bw), "%s x%lld", r->barang, r->jumlah);
                w = (int)strlen(bw);
                if (w > maxBarangW) maxBarangW = w;
            }
        }

        /* kelompok per nama, urutan kemunculan pertama di file */
        for (i = 0; i < f->count; i++) {
            UtangRow *g = &f->rows[i];
            int j, seen = 0, groupShown = 0;
            long long sub = 0;
            if (!g->valid || g->deleted) continue;
            for (j = 0; j < ndone; j++)
                if (UtangEqI(f->rows[done[j]].nama, g->nama)) { seen = 1; break; }
            if (seen) continue;
            if (ndone < 4096) done[ndone++] = i;
            if (mode == 2 && !UtangContainsI(g->nama, namaQuery)) continue;
            /* subtotal belum untuk nama ini */
            for (j = 0; j < f->count; j++) {
                UtangRow *r = &f->rows[j];
                if (!r->valid || r->deleted) continue;
                if (!UtangEqI(r->nama, g->nama)) continue;
                if (!UtangEqI(r->status, "LUNAS")) sub += UtangSisa(r);
            }
            /* tampilkan entri nama ini */
            id = 0;
            for (j = 0; j < f->count; j++) {
                UtangRow *r = &f->rows[j];
                int lunas;
                if (!r->valid || r->deleted) continue;
                id++;
                if (!UtangEqI(r->nama, g->nama)) continue;
                lunas = UtangEqI(r->status, "LUNAS");
                if (mode == 0 && lunas) continue;
                if (!groupShown) {
                    char escNama[640];
                    UtangFmtRp(sub, rp, sizeof(rp));
                    /* kepala kelompok: ikon orang (bisa diganti/kosong)
                     * + nama tebal + sisa */
                    if (cfg.emojiOrang[0]) {
                        char escOrang[384];
                        UtangReplyAdd(&rep, "\n%s <b>%s</b> (sisa %s)\n",
                                      UtangEsc(cfg.emojiOrang, escOrang, sizeof(escOrang)),
                                      UtangEsc(g->nama, escNama, sizeof(escNama)), rp);
                    } else {
                        UtangReplyAdd(&rep, "\n<b>%s</b> (sisa %s)\n",
                                      UtangEsc(g->nama, escNama, sizeof(escNama)), rp);
                    }
                    groupShown = 1;
                }
                UtangFmtRp(UtangSisa(r), rp, sizeof(rp));
                {
                    char escBarang[1280], escLambang[384], pad[40], padB[160];
                    const char *lambang = cfg.lambangBarang
                        ? TagihanLambangFor(&cfg, r->barang) : "";
                    int padN = maxNominalW - (int)strlen(rp);
                    int padBN;
                    char bw[320];
                    if (padN < 0) padN = 0;
                    if (padN > (int)sizeof(pad) - 1) padN = (int)sizeof(pad) - 1;
                    memset(pad, ' ', (size_t)padN);
                    pad[padN] = '\0';
                    /* padding sesudah "Barang xN" supaya kolom Rp
                     * mulai di posisi sama tiap entri (rata sejajar) */
                    snprintf(bw, sizeof(bw), "%s x%lld", r->barang, r->jumlah);
                    padBN = maxBarangW - (int)strlen(bw);
                    if (padBN < 0) padBN = 0;
                    if (padBN > (int)sizeof(padB) - 1) padBN = (int)sizeof(padB) - 1;
                    memset(padB, ' ', (size_t)padBN);
                    padB[padBN] = '\0';
                    /* "#id emoji Barang xN<padB>    <code>  Rp nominal</code>" */
                    if (lambang[0])
                        UtangReplyAdd(&rep,
                                      "#%d %s %s x%lld%s    <code>%s%s</code>",
                                      id,
                                      UtangEsc(lambang, escLambang,
                                               sizeof(escLambang)),
                                      UtangEsc(r->barang, escBarang,
                                               sizeof(escBarang)),
                                      r->jumlah, padB, pad, rp);
                    else
                        UtangReplyAdd(&rep,
                                      "#%d %s x%lld%s    <code>%s%s</code>",
                                      id,
                                      UtangEsc(r->barang, escBarang,
                                               sizeof(escBarang)),
                                      r->jumlah, padB, pad, rp);
                }
                if (lunas)
                    UtangReplyAdd(&rep, " [LUNAS]");
                else if (r->dibayar > 0) {
                    char rp2[64];
                    UtangFmtRp(r->dibayar, rp2, sizeof(rp2));
                    UtangReplyAdd(&rep, " (sudah bayar %s)", rp2);
                }
                /* baris kecil: 🗓️ jam · 🖥️ PC (lambang ikut checkbox
                 * lambang_tanggal/lambang_pc; teksnya tetap tampil,
                 * nama PC tetap hasil mapping pc-nama.txt) */
                if (r->jam[0] || r->pc[0]) {
                    char escPc[320], escJam[160];
                    UtangReplyAdd(&rep, "\n  ");
                    if (r->jam[0]) {
                        if (cfg.lambangTanggal && cfg.emojiTanggal[0]) {
                            char escTgl[384];
                            UtangReplyAdd(&rep, "%s ",
                                          UtangEsc(cfg.emojiTanggal, escTgl, sizeof(escTgl)));
                        }
                        UtangReplyAdd(&rep, "%s",
                                      UtangEsc(r->jam, escJam, sizeof(escJam)));
                    }
                    if (r->jam[0] && r->pc[0])
                        UtangReplyAdd(&rep, " \xC2\xB7 ");
                    if (r->pc[0]) {
                        if (cfg.lambangPc && cfg.emojiPc[0]) {
                            char escPcIcon[384];
                            UtangReplyAdd(&rep, "%s ",
                                          UtangEsc(cfg.emojiPc, escPcIcon, sizeof(escPcIcon)));
                        }
                        UtangReplyAdd(&rep, "%s",
                                      UtangEsc(UtangPcDisplay(pcMap, nPcMap, r->pc),
                                               escPc, sizeof(escPc)));
                    }
                }
                UtangReplyAdd(&rep, "\n");
                shown++;
                if (!lunas) totalBelum += UtangSisa(r);
            }
        }
    }
    if (!shown) {
        if (mode == 2)
            {
                char escQ[1024];
                UtangReplyAdd(&rep, "\nTidak ada tagihan atas nama mengandung \"%s\".\n"
                                     "Ketik /utang bantuan buat daftar perintah.",
                              UtangEsc(namaQuery, escQ, sizeof(escQ)));
            }
        else if (mode == 1)
            UtangReplyAdd(&rep, "\nTagihan kosong.");
        else
            UtangReplyAdd(&rep, "\nTidak ada tagihan belum lunas.");
    } else {
        UtangFmtRp(totalBelum, rp, sizeof(rp));
        UtangReplyAdd(&rep, "\n<b>Total belum lunas: %s</b>", rp);
    }
    UtangSendReply(&rep);
    LogDiag("UTANG list mode=%d format=detail tampil=%d totalBelum=%lld pcNama=%d lambang=%d/%d/%d",
            mode, shown, totalBelum, nPcMap,
            cfg.lambangBarang, cfg.lambangTanggal, cfg.lambangPc);
}

/* normalisasi nama buat cocok persis hapus-nama: trim, spasi/tab
 * beruntun jadi satu spasi, huruf besar. Balik 1 kalau hasil
 * tidak kosong dan muat di dst. */
static int UtangNormalizeName(const char *src, char *dst, int dstSize) {
    int j = 0, pendingSpace = 0;
    const char *p;
    if (!src || dstSize < 2) return 0;
    for (p = src; *p; p++) {
        char c = *p;
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            if (j > 0) pendingSpace = 1;
            continue;
        }
        if (pendingSpace) {
            if (j + 1 >= dstSize) return 0;
            dst[j++] = ' ';
            pendingSpace = 0;
        }
        if (j + 1 >= dstSize) return 0;
        if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
        dst[j++] = c;
    }
    dst[j] = '\0';
    return j > 0;
}

/* kenali "hapus<spasi>nama" (spasi/tab berapa pun) di awal rest.
 * Balik penunjuk ke teks sesudah kata "nama", atau NULL kalau
 * bukan perintah hapus-nama (mis. "hapus 3" tetap hapus id). */
static const char *UtangHapusNamaArg(const char *rest) {
    const char *p = rest;
    if (!UtangStartsI(p, "hapus")) return NULL;
    p += 5;
    if (*p != ' ' && *p != '\t') return NULL;
    while (*p == ' ' || *p == '\t') p++;
    if (!UtangStartsI(p, "nama")) return NULL;
    p += 4;
    if (*p && *p != ' ' && *p != '\t') return NULL;
    return p;
}

/* simpan + reload + catatan kalau reload gagal; balik 1 kalau simpan OK */
static int UtangSaveAndReload(const wchar_t *path, UtangFile *f, UtangReply *rep) {
    if (!UtangSave(path, f)) {
        UtangReplyAdd(rep, "\nGAGAL menulis file utang.txt (file terkunci / folder tidak bisa ditulis). Perubahan TIDAK tersimpan.");
        return 0;
    }
    if (!UtangTriggerReload())
        UtangReplyAdd(rep, "\n(GameMenu belum ke-refresh, cek server GameMenu jalan)");
    return 1;
}

static void HandleUtangCommand(const wchar_t *textW) {
    char text[2048];
    char *rest;
    wchar_t path[MAX_PATH];
    int fromConfig = 0, havePath;
    UtangFile f;
    UtangReply rep;

    WideToUtf8(textW, text, sizeof(text));
    UtangTrim(text);
    if (!UtangStartsI(text, "/utang")) return;
    rest = text + 6;
    while (*rest == ' ' || *rest == '\t') rest++;
    UtangTrim(rest);

    memset(&rep, 0, sizeof(rep));
    LogDiag("UTANG perintah diterima: %s", rest[0] ? "(ada argumen)" : "(daftar)");

    if (UtangEqI(rest, "bantuan") || UtangEqI(rest, "help") || UtangEqI(rest, "?")) {
        UtangReplyBantuan(&rep);
        UtangSendReply(&rep);
        return;
    }

    havePath = UtangResolvePath(path, MAX_PATH, &fromConfig);
    if (!havePath) {
        UtangReplyAdd(&rep,
            "File utang.txt GameMenu tidak ketemu.\n"
            "Isi file utang-path.txt di sebelah exe gabungan "
            "dengan satu baris path penuh utang.txt, contoh:\n"
            "Data\\utang.txt\n"
            "Lalu kirim /utang lagi.");
        UtangSendReply(&rep);
        LogDiag("UTANG gagal: file utang.txt tidak ketemu");
        return;
    }

    /* tambah boleh membuat file hanya kalau path eksplisit dari config */
    if (!UtangLoad(path, &f)) {
        if (fromConfig && UtangStartsI(rest, "tambah")) {
            memset(&f, 0, sizeof(f)); /* file baru di path eksplisit */
        } else {
            UtangReplyAdd(&rep, "File utang.txt tidak bisa dibaca. Cek path-nya benar dan file-nya ada.");
            UtangSendReply(&rep);
            LogDiag("UTANG gagal: file tidak bisa dibaca");
            return;
        }
    }

    if (!rest[0]) {
        UtangDoList(&f, 0, NULL, path);
    } else if (UtangStartsI(rest, "nama ")) {
        /* v17: nama pelanggan yang sama kata perintah tetap bisa dicari */
        char *nm = rest + 5; while (*nm == ' ' || *nm == '\t') nm++;
        UtangTrim(nm);
        if (nm[0]) UtangDoList(&f, 2, nm, path);
        else { UtangReplyAdd(&rep, "Format: /utang nama <nama>"); UtangSendReply(&rep); }
    } else if (UtangEqI(rest, "semua")) {
        UtangDoList(&f, 1, NULL, path);
    } else if (UtangStartsI(rest, "tambah ") || UtangEqI(rest, "tambah")) {
        char arg[1024];
        char nama[128] = "", barang[256] = "";
        long long harga = 0, jumlah = 1;
        int okParse = 0;
        strncpy(arg, rest + 6, sizeof(arg) - 1);
        arg[sizeof(arg) - 1] = '\0';
        UtangTrim(arg);
        if (strchr(arg, '|')) {
            char *parts[5];
            int np = 0;
            char *p = arg;
            parts[np++] = p;
            for (; *p && np < 5; p++)
                if (*p == '|') { *p = '\0'; parts[np++] = p + 1; }
            if (np == 3 || np == 4) {
                int i;
                for (i = 0; i < np; i++) UtangTrim(parts[i]);
                strncpy(nama, parts[0], sizeof(nama) - 1);
                strncpy(barang, parts[1], sizeof(barang) - 1);
                okParse = UtangParseMoney(parts[2], &harga);
                if (okParse && np == 4) okParse = UtangParseMoney(parts[3], &jumlah);
            }
        } else {
            char *tok[6];
            int nt = 0;
            char *p = strtok(arg, " \t");
            while (p && nt < 6) { tok[nt++] = p; p = strtok(NULL, " \t"); }
            if (nt == 3 || nt == 4) {
                strncpy(nama, tok[0], sizeof(nama) - 1);
                strncpy(barang, tok[1], sizeof(barang) - 1);
                okParse = UtangParseMoney(tok[2], &harga);
                if (okParse && nt == 4) okParse = UtangParseMoney(tok[3], &jumlah);
            }
        }
        /* bersihkan tab/newline dari nama/barang */
        {
            char *p;
            for (p = nama; *p; p++) if (*p == '\t' || *p == '\n' || *p == '\r') *p = ' ';
            for (p = barang; *p; p++) if (*p == '\t' || *p == '\n' || *p == '\r') *p = ' ';
            UtangTrim(nama); UtangTrim(barang);
            if (strlen(nama) > 40) nama[40] = '\0';
        }
        if (!okParse || !nama[0] || !barang[0] || harga <= 0 || jumlah < 1 || jumlah > 999) {
            UtangReplyAdd(&rep,
                "Format tambah salah. Contoh:\n"
                "/utang tambah Budi | Indomie | 5000 | 2\n"
                "atau: /utang tambah Budi Indomie 5000 2");
            UtangSendReply(&rep);
            LogDiag("UTANG tambah gagal: format salah");
        } else {
            UtangRow nr;
            char jam[32];
            SYSTEMTIME st;
            GetLocalTime(&st);
            snprintf(jam, sizeof(jam), "%02d/%02d %02d:%02d",
                     st.wDay, st.wMonth, st.wHour, st.wMinute);
            UtangUpper(nama);
            memset(&nr, 0, sizeof(nr));
            nr.valid = 1;
            snprintf(nr.nama, sizeof(nr.nama), "%s", nama);
            snprintf(nr.barang, sizeof(nr.barang), "%s", barang);
            nr.harga = harga; nr.jumlah = jumlah; nr.billing = 0;
            strncpy(nr.pc, "Operator", sizeof(nr.pc) - 1);
            snprintf(nr.jam, sizeof(nr.jam), "%s", jam);
            strncpy(nr.status, "BELUM", sizeof(nr.status) - 1);
            nr.dibayar = 0;
            nr.raw = NULL;
            UtangRegenRaw(&nr);
            if (!nr.raw || !UtangPush(&f, nr.raw)) {
                UtangReplyAdd(&rep, "Gagal menambah (memori). Coba lagi.");
                UtangSendReply(&rep);
                free(nr.raw);
            } else {
                UtangRow *added;
                char rp[64];
                free(nr.raw);
                added = &f.rows[f.count - 1];
                UtangParseRow(added);
                f.validCount++;
                UtangFmtRp(UtangSisa(added), rp, sizeof(rp));
                {
                    char escNama[640], escBarang[1280];
                    UtangReplyAdd(&rep, "Utang baru #%d: %s — %s x%lld, sisa %s.",
                                  f.validCount,
                                  UtangEsc(added->nama, escNama, sizeof(escNama)),
                                  UtangEsc(added->barang, escBarang, sizeof(escBarang)),
                                  added->jumlah, rp);
                }
                UtangSaveAndReload(path, &f, &rep);
                UtangSendReply(&rep);
                LogDiag("UTANG tambah OK id=%d", f.validCount);
            }
        }
    } else if (UtangStartsI(rest, "bayar ") || UtangEqI(rest, "bayar")) {
        char arg[256];
        char *tok[4];
        int nt = 0, id = 0;
        long long jumlah = 0;
        char *p;
        strncpy(arg, rest + 5, sizeof(arg) - 1);
        arg[sizeof(arg) - 1] = '\0';
        p = strtok(arg, " \t");
        while (p && nt < 4) { tok[nt++] = p; p = strtok(NULL, " \t"); }
        if (nt != 2 || !UtangParseId(tok[0], &id) ||
            !UtangParseMoney(tok[1], &jumlah) || jumlah <= 0) {
            UtangReplyAdd(&rep, "Format bayar salah. Contoh: /utang bayar 3 20000");
            UtangSendReply(&rep);
            LogDiag("UTANG bayar gagal: format salah");
        } else {
            UtangRow *r = UtangById(&f, id);
            if (!r) {
                UtangReplyAdd(&rep, "Id #%d tidak ada. Cek daftar di /utang.", id);
                UtangSendReply(&rep);
                LogDiag("UTANG bayar gagal: id tidak ada");
            } else if (UtangEqI(r->status, "LUNAS")) {
                {
                    char escNama[640], escBarang[1280];
                    UtangReplyAdd(&rep, "#%d %s — %s sudah LUNAS, tidak diubah.",
                                  id,
                                  UtangEsc(r->nama, escNama, sizeof(escNama)),
                                  UtangEsc(r->barang, escBarang, sizeof(escBarang)));
                }
                UtangSendReply(&rep);
                LogDiag("UTANG bayar: sudah lunas id=%d", id);
            } else {
                long long total = r->harga * r->jumlah;
                char rpBayar[64], rpSisa[64];
                r->dibayar += jumlah;
                if (r->dibayar > total) r->dibayar = total;
                if (r->dibayar >= total) strcpy(r->status, "LUNAS");
                UtangRegenRaw(r);
                UtangFmtRp(jumlah, rpBayar, sizeof(rpBayar));
                UtangFmtRp(UtangSisa(r), rpSisa, sizeof(rpSisa));
                {
                    char escNama[640], escBarang[1280];
                    UtangReplyAdd(&rep, "#%d %s — %s: bayar %s, sisa %s%s.",
                                  id,
                                  UtangEsc(r->nama, escNama, sizeof(escNama)),
                                  UtangEsc(r->barang, escBarang, sizeof(escBarang)),
                                  rpBayar, rpSisa,
                                  UtangEqI(r->status, "LUNAS") ? " [LUNAS]" : "");
                }
                UtangSaveAndReload(path, &f, &rep);
                UtangSendReply(&rep);
                LogDiag("UTANG bayar OK id=%d sisa=%lld", id, UtangSisa(r));
            }
        }
    } else if (UtangHapusNamaArg(rest)) {
        /* /utang hapus nama <nama>: hapus SEMUA entri nama itu,
         * cocok persis sesudah normalisasi (huruf besar, spasi
         * boleh). Backup utang.txt.bak-hapus-nama dulu; kalau
         * backup gagal, penghapusan dibatalkan. */
        char nama[128];
        int i, count = 0;
        long long totalNilai = 0, totalSisa = 0;
        if (!UtangNormalizeName(UtangHapusNamaArg(rest), nama, sizeof(nama))) {
            UtangReplyAdd(&rep, "Format salah. Contoh: /utang hapus nama Budi Santoso");
            UtangSendReply(&rep);
            LogDiag("UTANG hapus-nama gagal: format salah");
        } else {
            for (i = 0; i < f.count; i++) {
                UtangRow *r = &f.rows[i];
                char rowNama[128];
                if (!r->valid || r->deleted) continue;
                if (!UtangNormalizeName(r->nama, rowNama, sizeof(rowNama)))
                    continue;
                if (strcmp(rowNama, nama) != 0) continue;
                count++;
                totalNilai += r->harga * r->jumlah;
                if (!UtangEqI(r->status, "LUNAS")) totalSisa += UtangSisa(r);
            }
            if (count == 0) {
                char escNama[640];
                UtangReplyAdd(&rep, "Tidak ada utang atas nama \"%s\". "
                                    "Tidak ada yang dihapus.",
                              UtangEsc(nama, escNama, sizeof(escNama)));
                UtangSendReply(&rep);
                LogDiag("UTANG hapus-nama: nama tidak ketemu, tidak menghapus");
            } else {
                wchar_t bakPath[MAX_PATH + 32];
                _snwprintf(bakPath, MAX_PATH + 31, L"%s.bak-hapus-nama", path);
                bakPath[MAX_PATH + 31] = L'\0';
                if (!CopyFileW(path, bakPath, FALSE)) {
                    UtangReplyAdd(&rep, "Gagal membuat backup utang.txt.bak-hapus-nama, "
                                        "penghapusan dibatalkan. Tidak ada yang dihapus.");
                    UtangSendReply(&rep);
                    LogDiag("UTANG hapus-nama gagal: backup gagal err=%lu",
                            (unsigned long)GetLastError());
                } else {
                    char rpTotal[64], rpSisa[64], escNama[640];
                    for (i = 0; i < f.count; i++) {
                        UtangRow *r = &f.rows[i];
                        char rowNama[128];
                        if (!r->valid || r->deleted) continue;
                        if (!UtangNormalizeName(r->nama, rowNama, sizeof(rowNama)))
                            continue;
                        if (strcmp(rowNama, nama) == 0) r->deleted = 1;
                    }
                    UtangFmtRp(totalNilai, rpTotal, sizeof(rpTotal));
                    UtangFmtRp(totalSisa, rpSisa, sizeof(rpSisa));
                    UtangReplyAdd(&rep, "Dihapus semua utang %s: %d entri, total %s",
                                  UtangEsc(nama, escNama, sizeof(escNama)),
                                  count, rpTotal);
                    if (totalSisa != totalNilai)
                        UtangReplyAdd(&rep, " (sisa belum lunas %s)", rpSisa);
                    UtangReplyAdd(&rep, ".\nBackup tersimpan di utang.txt.bak-hapus-nama. "
                                        "Nomor id sesudahnya bergeser, cek /utang lagi "
                                        "sebelum perintah berikutnya.");
                    UtangSaveAndReload(path, &f, &rep);
                    UtangSendReply(&rep);
                    LogDiag("UTANG hapus-nama OK entri=%d total=%lld sisa=%lld",
                            count, totalNilai, totalSisa);
                }
            }
        }
    } else if (UtangStartsI(rest, "lunas ") || UtangEqI(rest, "lunas") ||
               UtangStartsI(rest, "belum ") || UtangEqI(rest, "belum") ||
               UtangStartsI(rest, "hapus ") || UtangEqI(rest, "hapus")) {
        int isLunas = UtangStartsI(rest, "lunas");
        int isHapus = UtangStartsI(rest, "hapus");
        const char *arg = rest + (isHapus ? 5 : 5);
        int id = 0;
        UtangRow *r;
        if (!UtangParseId(arg, &id)) {
            UtangReplyAdd(&rep, "Format salah. Contoh: /utang %s 3",
                          isHapus ? "hapus" : (isLunas ? "lunas" : "belum"));
            UtangSendReply(&rep);
            LogDiag("UTANG %s gagal: format salah",
                    isHapus ? "hapus" : (isLunas ? "lunas" : "belum"));
        } else if (!(r = UtangById(&f, id))) {
            UtangReplyAdd(&rep, "Id #%d tidak ada. Cek daftar di /utang.", id);
            UtangSendReply(&rep);
            LogDiag("UTANG gagal: id tidak ada");
        } else if (isHapus) {
            char nama[128], barang[256];
            strncpy(nama, r->nama, sizeof(nama) - 1); nama[sizeof(nama) - 1] = '\0';
            strncpy(barang, r->barang, sizeof(barang) - 1); barang[sizeof(barang) - 1] = '\0';
            r->deleted = 1;
            {
                char escNama[640], escBarang[1280];
                UtangReplyAdd(&rep, "Dihapus #%d: %s — %s.\n"
                                    "Nomor id sesudahnya bergeser, cek /utang lagi sebelum perintah berikutnya.",
                              id,
                              UtangEsc(nama, escNama, sizeof(escNama)),
                              UtangEsc(barang, escBarang, sizeof(escBarang)));
            }
            UtangSaveAndReload(path, &f, &rep);
            UtangSendReply(&rep);
            LogDiag("UTANG hapus OK id=%d", id);
        } else if (isLunas) {
            if (UtangEqI(r->status, "LUNAS")) {
                {
                    char escNama[640], escBarang[1280];
                    UtangReplyAdd(&rep, "#%d %s — %s sudah LUNAS, tidak diubah.",
                                  id,
                                  UtangEsc(r->nama, escNama, sizeof(escNama)),
                                  UtangEsc(r->barang, escBarang, sizeof(escBarang)));
                }
                UtangSendReply(&rep);
            } else {
                r->dibayar = r->harga * r->jumlah;
                strcpy(r->status, "LUNAS");
                UtangRegenRaw(r);
                {
                    char escNama[640], escBarang[1280];
                    UtangReplyAdd(&rep, "#%d %s — %s sekarang LUNAS.", id,
                                  UtangEsc(r->nama, escNama, sizeof(escNama)),
                                  UtangEsc(r->barang, escBarang, sizeof(escBarang)));
                }
                UtangSaveAndReload(path, &f, &rep);
                UtangSendReply(&rep);
            }
            LogDiag("UTANG lunas OK id=%d", id);
        } else { /* belum */
            if (!UtangEqI(r->status, "LUNAS")) {
                {
                    char escNama[640], escBarang[1280];
                    UtangReplyAdd(&rep, "#%d %s — %s memang belum lunas, tidak diubah.",
                                  id,
                                  UtangEsc(r->nama, escNama, sizeof(escNama)),
                                  UtangEsc(r->barang, escBarang, sizeof(escBarang)));
                }
                UtangSendReply(&rep);
            } else {
                char rp[64];
                strcpy(r->status, "BELUM");
                UtangRegenRaw(r);
                UtangFmtRp(UtangSisa(r), rp, sizeof(rp));
                {
                    char escNama[640], escBarang[1280];
                    UtangReplyAdd(&rep, "#%d %s — %s kembali BELUM lunas, sisa %s%s.",
                                  id,
                                  UtangEsc(r->nama, escNama, sizeof(escNama)),
                                  UtangEsc(r->barang, escBarang, sizeof(escBarang)),
                                  rp,
                                  UtangSisa(r) == 0 ? " (sudah terbayar penuh, tinggal statusnya)" : "");
                }
                UtangSaveAndReload(path, &f, &rep);
                UtangSendReply(&rep);
            }
            LogDiag("UTANG belum OK id=%d", id);
        }
    } else if (rest[0] == '/') {
        UtangReplyAdd(&rep, "Perintah tidak dikenal.\n");
        UtangReplyBantuan(&rep);
        UtangSendReply(&rep);
        LogDiag("UTANG perintah tidak dikenal");
    } else {
        /* /utang <nama> */
        UtangDoList(&f, 2, rest, path);
    }
    UtangFree(&f);
}

/* --- antrean kirim (UI -> worker) ---------------------------------------- */
static void QueueSendKindPc(const wchar_t *text, int kind, const wchar_t *pc) {
    EnterCriticalSection(&g_csSend);
    if (g_sendCount < MAX_SENDQ) {
        wcscpy(g_sendQ[g_sendTail], text);
        g_sendKind[g_sendTail] = kind;
        wcsncpy(g_sendQPc[g_sendTail], pc ? pc : L"", 63);
        g_sendQPc[g_sendTail][63] = L'\0';
        g_sendTail = (g_sendTail + 1) % MAX_SENDQ;
        g_sendCount++;
        SetEvent(g_hSendEvent);
    }
    LeaveCriticalSection(&g_csSend);
}

static void QueueSendKind(const wchar_t *text, int kind) {
    QueueSendKindPc(text, kind, g_wPcName);
}

static void QueueSend(const wchar_t *text) {
    QueueSendKind(text, SENDQ_NORMAL);
}

static int DequeueSendPc(wchar_t *out, int *outKind, wchar_t *outPc) {
    int got = 0;
    EnterCriticalSection(&g_csSend);
    if (g_sendCount > 0) {
        wcscpy(out, g_sendQ[g_sendHead]);
        if (outKind) *outKind = g_sendKind[g_sendHead];
        if (outPc) wcscpy(outPc, g_sendQPc[g_sendHead]);
        g_sendHead = (g_sendHead + 1) % MAX_SENDQ;
        g_sendCount--;
        got = 1;
    }
    LeaveCriticalSection(&g_csSend);
    return got;
}

static int DequeueSend(wchar_t *out, int *outKind) {
    return DequeueSendPc(out, outKind, NULL);
}

/* v44: client kirim lewat server (token hanya di server).
 * GET /kirim?pc=&kind=&text= ke inbox HTTP server. 1 = server terima. */
static int ClientSendViaServer(const wchar_t *text, int kind) {
    char pcUtf8[128], textUtf8[4096], pcEnc[384], textEnc[8192];
    wchar_t objPath[9216];
    char *body;
    size_t n = 0;
    long long startOff = 0;
    const wchar_t *kindS = kind == SENDQ_RING ? L"ring"
                      : kind == SENDQ_CALLEND ? L"callend" : L"normal";
    WideToUtf8(g_wPcName, pcUtf8, sizeof(pcUtf8));
    WideToUtf8(text, textUtf8, sizeof(textUtf8));
    UrlEncode(pcUtf8, pcEnc, sizeof(pcEnc));
    UrlEncode(textUtf8, textEnc, sizeof(textEnc));
    {
        wchar_t pcEncW[384], textEncW[8192];
        Utf8ToWide(pcEnc, pcEncW, 384);
        Utf8ToWide(textEnc, textEncW, 8192);
        _snwprintf(objPath, 9216, L"/kirim?pc=%s&kind=%s&text=%s",
                   pcEncW, kindS, textEncW);
    }
    body = HttpGetLocal(g_httpHost, objPath, 0, &n, &startOff);
    if (!body) return 0;
    {
        int ok = (n >= 2 && body[0] == 'O' && body[1] == 'K');
        free(body);
        return ok;
    }
}

/* --- satu kali poll getUpdates. 1 = sukses, 0 = gagal. ------------------ */
static int PollOnce(void) {
    wchar_t tokenW[256], path[512];
    char *resp = NULL;
    int ok = 0;

    MultiByteToWideChar(CP_UTF8, 0, g_wToken, -1, tokenW, 256);

    /* Catch-up (v3, ganti bootstrap lama): kalau belum ada offset yang
     * valid, JANGAN buang pesan yang tertunda. Ambil update tertunda dari
     * yang paling lama (limit 100) dan proses normal; pesan lebih tua dari
     * 60 menit tidak ditampilkan (anti-banjir pertama install) tapi offset
     * tetap maju melewatinya. Mode catch-up aktif sampai satu poll
     * mengembalikan hasil kosong (antrean habis, lihat ProcessUpdates).
     * Bootstrap LAMA (offset=-1&limit=1 lalu lompat ke update terakhir)
     * MEMBUANG semua pesan yang dikirim saat program mati/restart — itu
     * penyebab "kadang ga masuk chat gw" (Ade sering restart/timpa exe). */
    if (g_offset < 0) {
        g_catchUp = 1;
        LogDiag("BOOTSTRAP catch-up: ambil 100 update tertunda (offset belum ada)");
        wsprintfW(path, L"/bot%s/getUpdates?limit=100", tokenW);
        resp = HttpGet(path);
        if (!resp) {
            g_pollFailStreak++;
            if (g_pollFailStreak == 1 || g_pollFailStreak % 20 == 0)
                LogDiag("POLL GAGAL: HttpGet NULL saat bootstrap (gagal %dx, http=%lu)",
                        g_pollFailStreak, (unsigned long)g_lastHttpStatus);
            return 0;
        }
        if (strstr(resp, "\"ok\":true")) {
            ProcessUpdates(resp);
            ok = 1;
            g_pollFailStreak = 0;
            LogDiag("BOOTSTRAP: offset=%lld", g_offset);
            if (g_offset < 0) {
                /* antrean kosong: tidak ada update sama sekali -> offset 0
                 * supaya poll berikut normal (bukan bootstrap lagi). */
                g_offset = 0;
                SaveOffset();
            }
        } else {
            g_pollFailStreak++;
            if (g_pollFailStreak == 1 || g_pollFailStreak % 20 == 0)
                LogDiag("POLL GAGAL: jawaban bukan ok:true saat bootstrap (gagal %dx, http=%lu)",
                        g_pollFailStreak, (unsigned long)g_lastHttpStatus);
        }
        free(resp);
        return ok;
    }

    /* v11: "%I64d", BUKAN "%lld" — wsprintfW (API Windows) tidak
     * mendukung %lld, offset yang terkirim jadi salah dan Telegram
     * selalu mengembalikan update lama yang sama (POLL STALE). */
    wsprintfW(path, L"/bot%s/getUpdates?offset=%I64d&limit=20",
              tokenW, g_offset);
    /* v11: log satu-kali offset ASLI di URL (bukti offset yang terkirim
     * ke Telegram), supaya kalau masih STALE ketahuan dari log. */
    {
        static int urlLogged = 0;
        if (!urlLogged) {
            urlLogged = 1;
            {
                const wchar_t *offPos = wcsstr(path, L"offset=");
                char offUtf8[64] = "";
                if (offPos) WideToUtf8(offPos, offUtf8, sizeof(offUtf8));
                LogDiag("POLL URL: %s", offUtf8[0] ? offUtf8 : "(offset tidak ketemu)");
            }
        }
    }

    resp = HttpGet(path);
    if (!resp) {
        g_pollFailStreak++;
        if (g_pollFailStreak == 1 || g_pollFailStreak % 20 == 0)
            LogDiag("POLL GAGAL: HttpGet NULL (offset=%lld, gagal %dx, http=%lu)",
                    g_offset, g_pollFailStreak, (unsigned long)g_lastHttpStatus);
        return 0;
    }
    if (strstr(resp, "\"ok\":true")) {
        /* v9: hitung poll kosong (result [] = tidak ada update baru). */
        if (strstr(resp, "\"result\":[]"))
            g_pollEmptyCount++;
        ProcessUpdates(resp);
        ok = 1;
        g_pollFailStreak = 0;
    } else {
        /* v9: catat error_code Telegram (409 = ada poller lain yang
         * berebut antrean getUpdates; 401 = token salah; 429 = rate limit). */
        long long ec = 0;
        const char *ecPos = strstr(resp, "\"error_code\":");
        if (ecPos) ec = strtoll(ecPos + 13, NULL, 10);
        g_pollFailStreak++;
        if (g_pollFailStreak == 1 || g_pollFailStreak % 20 == 0)
            LogDiag("POLL GAGAL: jawaban bukan ok:true (offset=%lld, gagal %dx, error_code=%lld, http=%lu)",
                    g_offset, g_pollFailStreak, ec, (unsigned long)g_lastHttpStatus);
    }
    free(resp);
    return ok;
}

/* --- worker thread (v6) ---------------------------------------------------
 * SERVER: baca last-pc.txt bersama -> refresh lastPc -> poll getUpdates
 *   (satu-satunya poller; PollOutcome mengatur interval + watchdog).
 * CLIENT: baca inbox file (InboxPoll); TIDAK PERNAH memanggil getUpdates.
 * Kedua mode: kirim antrean keluar (SendTelegram); sesudah kirim sukses,
 *   client juga menulis last-pc.txt bersama (SaveSharedLastPc) supaya
 *   server tahu PC ini baru kirim. Thread ini TIDAK PERNAH keluar kecuali
 *   stop event; kalau HttpGet gagal terus (server), interval naik maks
 *   30 detik lalu watchdog reset ke 3 detik tiap 60 detik tanpa sukses.
 * ------------------------------------------------------------------------ */
static DWORD WINAPI PollThread(LPVOID lp) {
    HANDLE evts[2];
    (void)lp;

    evts[0] = g_hStopEvent;
    evts[1] = g_hSendEvent;

    /* v15: port inbox dari inbox-port.txt, SEKALI saat start, sebelum
     * server bind / client connect. Ganti port = restart. */
    ReadInboxPort();

    if (g_isServer) {
        LoadOffset();
        LoadLastPc();
        /* v14: mulai server HTTP inbox (port g_httpInboxPort) — thread
         * terpisah, supaya client bisa baca inbox lewat HTTP, bukan
         * file share. */
        if (!g_hHttpThread)
            g_hHttpThread = CreateThread(NULL, 0, HttpInboxThread, NULL, 0, NULL);
    } else {
        ReadServerAddr(); /* v14: alamat server HTTP dari server.txt */
        LoadInboxRead();
        ClientClearOnStart(); /* v14.2: hapus bekas chat sendiri tiap start */
        SkipSemuaOnStart(); /* v14.3: pop-up /semua cuma live, skip yang lama */
        /* v12: diagnosis client — URL inbox HTTP + nama PC. */
        {
            wchar_t tag[40];
            char pcUtf8[128], tagUtf8[128], hostUtf8[128];
            SanitizePcName(g_wPcName, tag, 40);
            WideToUtf8(g_wPcName, pcUtf8, sizeof(pcUtf8));
            WideToUtf8(tag, tagUtf8, sizeof(tagUtf8));
            WideToUtf8(g_httpHost, hostUtf8, sizeof(hostUtf8));
            LogDiag("INBOX PATH: PC=%s tag=%s url=http://%s:%d/inbox ownOff=%lld semuaOff=%lld",
                    pcUtf8, tagUtf8, hostUtf8, g_httpInboxPort,
                    g_inboxOwnOff, g_inboxSemuaOff);
        }
    }
    ReadConfig();
    {
        char pcUtf8[128], exeUtf8[MAX_PATH];
        WideToUtf8(g_wPcName, pcUtf8, sizeof(pcUtf8));
        WideToUtf8(g_exeDir, exeUtf8, sizeof(exeUtf8));
        LogDiag("START v14.13 GameMenu+ %s: PC=%s exe=%s offset=%lld lastPc=%s src=%d token=%s",
                g_isServer ? "SERVER" : "CLIENT",
                pcUtf8, exeUtf8, g_offset,
                g_lastPc[0] ? "(ada)" : "(kosong)", g_lastPcSrc,
                !g_isServer ? "VIA-SERVER" : g_wConfigured ? "OK" : "KOSONG/INVALID");
    }
    /* v43: bersihkan ring yatim sesi lalu sebelum poll jalan */
    if (g_isServer && g_wConfigured && g_chatOn) RingCleanupLeftover(); /* v44: ring milik server */
    /* v14.4: webhook yang nyangkut di bot membuat getUpdates selalu
     * ditolak 409. Program ini desainnya polling, tidak pernah
     * memasang webhook, jadi hapus webhook SEKALI tiap server
     * start (tidak berbahaya kalau memang tidak ada webhook). */
    if (g_isServer && g_wConfigured && g_chatOn) {
        wchar_t tokenW[256], path[512];
        char *resp;
        MultiByteToWideChar(CP_UTF8, 0, g_wToken, -1, tokenW, 256);
        wsprintfW(path, L"/bot%s/deleteWebhook", tokenW);
        resp = HttpGet(path);
        LogDiag("DELETEWEBHOOK: http=%lu ok=%d",
                (unsigned long)g_lastHttpStatus,
                (resp && strstr(resp, "\"ok\":true")) ? 1 : 0);
        if (resp) free(resp);
    }
    /* v8: diagnosis mode — tampilkan isi mode.txt yang terbaca + nama
     * komputer + hasil akhir + sumber keputusan, supaya ketahuan kenapa
     * instance ini jadi SERVER/CLIENT. */
    {
        char compUtf8[128];
        wchar_t comp[64];
        DWORD nComp = 64;
        const char *fileShow;
        if (GetComputerNameW(comp, &nComp))
            WideToUtf8(comp, compUtf8, sizeof(compUtf8));
        else
            strcpy(compUtf8, "(?)");
        if (!g_modeFileExists)
            fileShow = "(tidak ada)";
        else if (g_modeFile[0] == '\0')
            fileShow = "(kosong)";
        else
            fileShow = g_modeFile;
        LogDiag("MODE: arg=%s file='%s' comp='%s' -> %s (%s)",
                g_modeFromArg ? "server" : "-",
                fileShow, compUtf8,
                g_isServer ? "SERVER" : "CLIENT",
                g_modeFromArg ? "arg" : "mode.txt");
    }

    for (;;) {
        if (!g_chatOn) { /* v2 OFF: poll/kirim/inbox berhenti */
            if (WaitForSingleObject(g_hStopEvent, 500) == WAIT_OBJECT_0)
                break;
            continue;
        }
        ReadConfig();

        /* kirim pesan keluar yang mengantre. v44: client lewat
         * server (/kirim, tanpa token); server langsung Telegram. */
        if (!g_isServer) {
            wchar_t item[MAX_TEXT + 1];
            int kind = SENDQ_NORMAL;
            while (DequeueSend(item, &kind)) {
                if (!ClientSendViaServer(item, kind)) {
                    LogDiag("KIRIM GAGAL: server tidak terima /kirim");
                    if (g_hMain)
                        PostMessageW(g_hMain, WM_APP_SENDFAIL, 0, 0);
                }
                if (WaitForSingleObject(g_hStopEvent, 0) == WAIT_OBJECT_0)
                    return 0;
            }
        } else if (g_wConfigured) {
            wchar_t item[MAX_TEXT + 1];
            wchar_t itemPc[64];
            int kind = SENDQ_NORMAL;
            while (DequeueSendPc(item, &kind, itemPc)) {
                if (kind == SENDQ_CALLEND) {
                    /* v14.12: panggilan berhenti — hapus SEMUA ring
                     * panggilan ini sekaligus supaya chat bersih.
                     * Pesan penutup (kalau ada) mengantre sesudah ini
                     * sebagai pesan normal. */
                    /* v43: retry 3x, gagal disimpan ke file */
                    RingDeleteAllPc("callend", itemPc); /* v44: hanya ring PC itu */
                } else {
                    wchar_t full[MAX_TEXT + 64];
                    long long newId = 0;
                    int sent;
                    wsprintfW(full, L"[%s] %s", itemPc[0] ? itemPc : g_wPcName, item);
                    sent = (kind == SENDQ_RING)
                        ? SendTelegramEx(full, &newId)
                        : SendTelegram(full);
                    if (sent) {
                        /* v3/v6: kirim sukses -> PC pengirim jadi PC terakhir
                         * (v44: itemPc dari client /kirim, bukan nama server) */
                        RecordLastPc(itemPc[0] ? itemPc : g_wPcName, LASTPC_SELF);
                        if (kind == SENDQ_RING) {
                            /* v14.12: ring dibiarkan numpuk selama
                             * panggilan (menghapus ring sebelumnya
                             * membunuh bunyi ulang di HP Ade, bukti
                             * warnet v14.9). Simpan id-nya; semua
                             * dihapus sekaligus saat CALLEND. */
                            LogDiag("PANGGILAN ring terkirim id=%lld", newId);
                            if (newId > 0 &&
                                g_ringMsgCount < CALL_MAX_SEND_CAP) {
                                g_ringMsgIds[g_ringMsgCount] = newId;
                                wcscpy(g_ringPc[g_ringMsgCount],
                                       itemPc[0] ? itemPc : g_wPcName);
                                g_ringTime[g_ringMsgCount] = NowUnix();
                                g_ringMsgCount++;
                                RingIdsSave(); /* v43: id awet di file */
                            }
                        }
                    } else {
                        LogDiag("KIRIM GAGAL: sendMessage tidak ok");
                        if (g_hMain)
                            PostMessageW(g_hMain, WM_APP_SENDFAIL, 0, 0);
                    }
                }
                if (WaitForSingleObject(g_hStopEvent, 0) == WAIT_OBJECT_0)
                    return 0;
            }
        } else {
            /* token belum diisi: buang antrean supaya tidak menumpuk */
            wchar_t item[MAX_TEXT + 1];
            while (DequeueSend(item, NULL)) { }
            /* v43: id ring TIDAK dibuang; tetap di ring-ids.txt,
             * dihapus saat token kembali / start berikutnya. */
        }

        if (g_isServer) {
            /* SERVER: baca last-pc.txt bersama (SELF dari client yang baru
             * kirim), refresh lastPc, lalu poll getUpdates. */
            LoadSharedLastPc();
            RefreshLastPc();
            if (g_wConfigured) {
                PollOutcome(PollOnce());
            } else {
                g_pollInterval = POLL_OK_MS;
            }
            /* v9: HEARTBEAT tiap 60 detik — bukti server masih hidup +
             * polling (offset, lastPc, jumlah poll ok/gagal/kosong).
             * Kalau baris ini berhenti, server mati/hang; kalau jalan
             * tapi ok=0 terus, berarti polling gagal (cek error_code). */
            {
                long long nowHb = NowUnix();
                if (g_lastHeartbeat == 0) g_lastHeartbeat = nowHb;
                if (nowHb - g_lastHeartbeat >= 60) {
                    char lp[128];
                    WideToUtf8(g_lastPc, lp, sizeof(lp));
                    LogDiag("HEARTBEAT: offset=%lld lastPc=%s ok=%lld gagal=%lld kosong=%lld",
                            g_offset, lp[0] ? lp : "(kosong)",
                            g_pollOkCount, g_pollFailCount, g_pollEmptyCount);
                    g_lastHeartbeat = nowHb;
                }
            }
        } else {
            /* CLIENT: baca inbox lewat HTTP (v14, tidak pernah getUpdates). */
            InboxPoll();
            g_pollInterval = POLL_OK_MS;
            /* v14: HEARTBEAT client tiap 60 detik (byte HTTP terakhir
             * dari poll terakhir + offset baca) — bukti client masih
             * hidup + polling. -1 = belum pernah / gagal. */
            {
                long long nowHb = NowUnix();
                if (g_lastHeartbeat == 0) g_lastHeartbeat = nowHb;
                if (nowHb - g_lastHeartbeat >= 60) {
                    LogDiag("CLIENT HB: http own=%ld semua=%ld ownOff=%lld semuaOff=%lld",
                            g_httpOwnLast, g_httpSemuaLast,
                            g_inboxOwnOff, g_inboxSemuaOff);
                    g_lastHeartbeat = nowHb;
                }
            }
        }

        /* tidur; bangun cepat kalau ada pesan keluar / perintah stop */
        {
            DWORD w = WaitForMultipleObjects(2, evts, FALSE, (DWORD)g_pollInterval);
            if (w == WAIT_OBJECT_0) break; /* stop */
        }
    }
    return 0;
}

/* ============================================================================
 * UI: pesan, gambar bubble, jendela chat, tombol bulat, pop-up.
 * ========================================================================== */
static int g_atBottom = 1;

static void AddMessage(int incoming, const wchar_t *text) {
    if (g_msgCount >= MAX_MSGS) {
        memmove(g_msgs, g_msgs + 1, (MAX_MSGS - 1) * sizeof(ChatMsg));
        g_msgCount = MAX_MSGS - 1;
    }
    ChatMsg *m = &g_msgs[g_msgCount++];
    m->incoming = incoming;
    m->system = 0;
    wcsncpy(m->text, text, MAX_TEXT);
    m->text[MAX_TEXT] = L'\0';
    NowTimeStr(m->timeStr);
    if (g_atBottom) g_scrollOff = 0x7fffffff; /* paint akan clamp ke bawah */
}

static void AddSystemNote(const wchar_t *text) {
    if (g_msgCount >= MAX_MSGS) {
        memmove(g_msgs, g_msgs + 1, (MAX_MSGS - 1) * sizeof(ChatMsg));
        g_msgCount = MAX_MSGS - 1;
    }
    ChatMsg *m = &g_msgs[g_msgCount++];
    m->incoming = 0;
    m->system = 1;
    wcsncpy(m->text, text, MAX_TEXT);
    m->text[MAX_TEXT] = L'\0';
    m->timeStr[0] = L'\0';
    if (g_atBottom) g_scrollOff = 0x7fffffff;
}

/* Ukur bubble: lebar max 286 (isi 270). Kembalikan w/h bubble. */
static void MeasureBubble(HDC hdc, const wchar_t *text, int *bw, int *bh) {
    RECT rc = {0, 0, 0, 0};
    HFONT old = (HFONT)SelectObject(hdc, g_fMsg);
    DrawTextW(hdc, text, -1, &rc, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
    int w1 = rc.right - rc.left;
    if (w1 <= 270) {
        *bw = w1 + 16;
        *bh = (rc.bottom - rc.top) + 12;
    } else {
        RECT rc2 = {0, 0, 270, 0};
        DrawTextW(hdc, text, -1, &rc2,
                  DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
        *bw = 286;
        *bh = (rc2.bottom - rc2.top) + 12;
    }
    SelectObject(hdc, old);
}

static int MsgTotalHeight(HDC hdc) {
    int total = 8;
    for (int i = 0; i < g_msgCount; i++) {
        ChatMsg *m = &g_msgs[i];
        if (m->system) {
            RECT rc = {0, 0, WIN_W - 24, 0};
            HFONT old = (HFONT)SelectObject(hdc, g_fLabel);
            DrawTextW(hdc, m->text, -1, &rc,
                      DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX | DT_CENTER);
            SelectObject(hdc, old);
            total += (rc.bottom - rc.top) + 10;
        } else {
            int bw, bh;
            MeasureBubble(hdc, m->text, &bw, &bh);
            total += 14 + 2 + bh + 12;
        }
    }
    return total;
}

static int MsgTop(void) { return g_configured ? TITLE_H : TITLE_H + 40; }

static void PlaceBottomRight(HWND hwnd, int w, int h) {
    RECT rc;
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &rc, 0);
    SetWindowPos(hwnd, NULL, rc.right - w - 10, rc.bottom - h - 10,
                 w, h, SWP_NOZORDER);
}

static void PlaceCenter(HWND hwnd, int w, int h) {
    RECT rc;
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &rc, 0);
    SetWindowPos(hwnd, NULL,
                 rc.left + (rc.right - rc.left - w) / 2,
                 rc.top + (rc.bottom - rc.top - h) / 2,
                 w, h, SWP_NOZORDER);
}

static void ShowChat(void) {
    if (!g_chatOn) return; /* v2 OFF */
    PlaceBottomRight(g_hMain, WIN_W, WIN_H);
    ShowWindow(g_hMain, SW_SHOW);
    SetForegroundWindow(g_hMain);
    ShowWindow(g_hFab, SW_HIDE);
    g_unread = 0;
}

static void HideChat(void) {
    ShowWindow(g_hMain, SW_HIDE);
    PlaceBottomRight(g_hFab, FAB_SIZE, FAB_SIZE);
    ShowWindow(g_hFab, SW_SHOWNOACTIVATE);
    InvalidateRect(g_hFab, NULL, TRUE);
}

static void ShowAlert(const wchar_t *text) {
    wcsncpy(g_alertText, text, MAX_TEXT);
    g_alertText[MAX_TEXT] = L'\0';
    PlaceCenter(g_hPop, POP_W, POP_H);
    ShowWindow(g_hPop, SW_SHOW);
    SetWindowPos(g_hPop, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW | SWP_NOACTIVATE);
    InvalidateRect(g_hPop, NULL, TRUE);
}

static void SendCurrentText(void) {
    wchar_t buf[MAX_TEXT + 1];
    GetWindowTextW(g_hEdit, buf, MAX_TEXT + 1);
    TrimW(buf);
    if (!buf[0]) return;
    AddMessage(0, buf);
    SetWindowTextW(g_hEdit, L"");
    QueueSend(buf);
    InvalidateRect(g_hMain, NULL, TRUE);
}

/* --- v14.5: miscall "Panggil Operator" -----------------------------------
 * Klik tombol -> kirim "MINTA PANGGILAN" lewat antrean kirim
 * (worker memberi awalan "[PC-xx] ", sama seperti pesan chat
 * biasa, jadi reply Ade tetap ter-route ke PC ini). Diulang tiap
 * interval detik (call-interval.txt, bawaan 5) supaya HP Ade
 * bunyi berkali-kali.
 * v14.12: ring dikirim sebagai SENDQ_RING dan DIBIARKAN numpuk
 * selama panggilan (menghapus ring sebelumnya membunuh bunyi
 * ulang, bukti warnet v14.9 cuma bunyi sekali). Worker menyimpan
 * semua message_id ring; berhenti mengantre SENDQ_CALLEND yang
 * menghapus semuanya sekaligus sebelum pesan penutup, chat
 * bersih lagi.
 * Berhenti:
 * timeout 60 detik / klik tombol lagi (batal) / pesan operator baru
 * masuk (dijawab, hook di WM_APP_INCOMING). Sesudah berhenti tombol
 * nonaktif 30 detik (anti-spam). Semua state hanya thread UI;
 * timer 1 detik di jendela utama yang menggerakkan hitungan. */
#define CALL_STOP_ANSWERED 0
#define CALL_STOP_TIMEOUT  1
#define CALL_STOP_CANCEL   2

/* v14.11: baca interval ring dari call-interval.txt di sebelah exe
 * (satu angka detik). File tidak ada / isi bukan angka utuh / di
 * luar 3-30 -> default 5 (v14.12). Dibaca tiap CallStart, jadi Ade bisa
 * ganti angka tanpa restart, berlaku panggilan berikutnya. */
static int CallLoadInterval(void) {
    wchar_t path[MAX_PATH];
    char buf[128];
    char *p, *end;
    long v;
    BuildPath(L"call-interval.txt", path);
    if (!ReadTextFileW(path, buf, sizeof(buf)))
        return CALL_INTERVAL_DEFAULT;
    p = buf;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
    if (!*p) return CALL_INTERVAL_DEFAULT;
    v = strtol(p, &end, 10);
    if (end == p) return CALL_INTERVAL_DEFAULT;
    while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') end++;
    if (*end) return CALL_INTERVAL_DEFAULT; /* ada sisa bukan angka: rusak */
    if (v < CALL_INTERVAL_MIN || v > CALL_INTERVAL_MAX)
        return CALL_INTERVAL_DEFAULT;
    return (int)v;
}

static void CallBtnRefresh(void) {
    if (g_callActive)
        wsprintfW(g_callBtnText, L"Batalkan Panggilan (%d/%d)",
                  g_callSent, g_callMaxSend);
    else if (g_callCooldown > 0)
        wsprintfW(g_callBtnText, L"Panggil Operator (tunggu %d dtk)",
                  g_callCooldown);
    else
        wcscpy(g_callBtnText, L"Panggil Operator");
    if (g_hBtnCall) {
        EnableWindow(g_hBtnCall, g_callCooldown > 0 ? FALSE : TRUE);
        InvalidateRect(g_hBtnCall, NULL, TRUE);
    }
}

static void CallStop(int reason) {
    if (!g_callActive) return;
    g_callActive = 0;
    /* v14.12: hapus semua ring dulu (semua alasan), pesan penutup
     * sesudahnya sebagai pesan normal. */
    QueueSendKind(L"", SENDQ_CALLEND);
    if (reason == CALL_STOP_TIMEOUT)
        QueueSend(L"panggilan berhenti (tidak dijawab)");
    else if (reason == CALL_STOP_CANCEL)
        QueueSend(L"panggilan dibatalkan");
    /* dijawab: tanpa pesan penutup */
    LogDiag("PANGGILAN BERHENTI: alasan=%s terkirim=%d",
            reason == CALL_STOP_ANSWERED ? "dijawab" :
            reason == CALL_STOP_TIMEOUT ? "timeout" : "dibatalkan",
            g_callSent);
    AddSystemNote(reason == CALL_STOP_ANSWERED
        ? L"Operator menjawab panggilan."
        : reason == CALL_STOP_TIMEOUT
        ? L"Panggilan berhenti (tidak dijawab)."
        : L"Panggilan dibatalkan.");
    g_callCooldown = CALL_COOLDOWN_SEC;
    CallBtnRefresh();
    if (g_hMain) InvalidateRect(g_hMain, NULL, TRUE);
}

static void CallStart(void) {
    if (g_callActive || g_callCooldown > 0) return;
    g_callActive = 1;
    g_callSent = 0;
    g_callTick = 0;
    g_callInterval = CallLoadInterval();
    g_callMaxSend = CALL_TIMEOUT_SEC / g_callInterval;
    if (g_callMaxSend > CALL_MAX_SEND_CAP) g_callMaxSend = CALL_MAX_SEND_CAP;
    if (g_callMaxSend < 1) g_callMaxSend = 1;
    QueueSendKind(L"MINTA PANGGILAN", SENDQ_RING);
    g_callSent = 1;
    LogDiag("PANGGILAN MULAI interval=%d maks=%d", g_callInterval, g_callMaxSend);
    AddSystemNote(L"Memanggil operator...");
    SetTimer(g_hMain, ID_TIMER_CALL, 1000, NULL);
    CallBtnRefresh();
    InvalidateRect(g_hMain, NULL, TRUE);
}

/* dipanggil tiap detik oleh WM_TIMER selama memanggil / cooldown */
static void CallTimerTick(void) {
    if (g_callActive) {
        g_callTick++;
        if (g_callTick >= CALL_TIMEOUT_SEC) {
            CallStop(CALL_STOP_TIMEOUT);
            return;
        }
        if (g_callTick % g_callInterval == 0 &&
            g_callSent < g_callMaxSend) {
            QueueSendKind(L"MINTA PANGGILAN", SENDQ_RING);
            g_callSent++;
            CallBtnRefresh();
        }
    } else if (g_callCooldown > 0) {
        g_callCooldown--;
        CallBtnRefresh();
        if (g_callCooldown == 0)
            KillTimer(g_hMain, ID_TIMER_CALL);
    } else {
        KillTimer(g_hMain, ID_TIMER_CALL);
    }
}

/* Subclass edit: Enter = kirim. */
static LRESULT CALLBACK EditProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_KEYDOWN && wp == VK_RETURN) {
        SendCurrentText();
        return 0;
    }
    return CallWindowProcW(g_oldEditProc, hwnd, msg, wp, lp);
}

/* Gambar tombol owner-draw (Kirim / OK): biru, teks putih tebal.
 * v14.5: varian warna untuk tombol Panggil Operator (amber saat
 * memanggil, abu-abu saat cooldown); DrawButtonItem tetap biru. */
static void DrawButtonItemColor(DRAWITEMSTRUCT *di, const wchar_t *text,
                                COLORREF color) {
    HBRUSH br = CreateSolidBrush(color);
    HPEN pen = CreatePen(PS_SOLID, 1, color);
    HGDIOBJ oldBr = SelectObject(di->hDC, br);
    HGDIOBJ oldPen = SelectObject(di->hDC, pen);
    RoundRect(di->hDC, di->rcItem.left, di->rcItem.top,
              di->rcItem.right, di->rcItem.bottom, 8, 8);
    SelectObject(di->hDC, oldBr);
    SelectObject(di->hDC, oldPen);
    DeleteObject(br);
    DeleteObject(pen);
    SetTextColor(di->hDC, RGB(255, 255, 255));
    SetBkMode(di->hDC, TRANSPARENT);
    HFONT oldF = (HFONT)SelectObject(di->hDC, g_fBtn);
    DrawTextW(di->hDC, text, -1, (LPRECT)&di->rcItem,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(di->hDC, oldF);
}

static void DrawButtonItem(DRAWITEMSTRUCT *di, const wchar_t *text) {
    DrawButtonItemColor(di, text, COL_TITLE);
}

/* --- jendela chat utama -------------------------------------------------- */
static LRESULT CALLBACK MainProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        HRGN rgn = CreateRoundRectRgn(0, 0, WIN_W, WIN_H, 10, 10);
        SetWindowRgn(hwnd, rgn, TRUE);
        g_hEdit = CreateWindowExW(0, L"EDIT", L"",
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL | ES_LEFT,
            10, INPUT_Y, 272, INPUT_H,
            hwnd, (HMENU)(INT_PTR)ID_EDIT, g_hInst, NULL);
        SendMessageW(g_hEdit, WM_SETFONT, (WPARAM)g_fInput, TRUE);
        SendMessageW(g_hEdit, EM_SETLIMITTEXT, MAX_TEXT, 0);
        SendMessageW(g_hEdit, EM_SETCUEBANNER, 0,
                     (LPARAM)L"Tulis pesan... (Enter = kirim)");
        g_oldEditProc = (WNDPROC)SetWindowLongPtrW(
            g_hEdit, GWLP_WNDPROC, (LONG_PTR)EditProc);
        g_hBtnKirim = CreateWindowW(L"BUTTON", L"Kirim",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
            292, INPUT_Y, 58, INPUT_H,
            hwnd, (HMENU)(INT_PTR)ID_BTN_KIRIM, g_hInst, NULL);
        /* v14.5: tombol Panggil Operator (client saja — server tidak
         * punya UI sama sekali). */
        g_hBtnCall = CreateWindowW(L"BUTTON", L"Panggil Operator",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
            10, CALL_Y, WIN_W - 20, CALL_BTN_H,
            hwnd, (HMENU)(INT_PTR)ID_BTN_CALL, g_hInst, NULL);
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);
        /* latar putih */
        HBRUSH bg = CreateSolidBrush(RGB(255, 255, 255));
        FillRect(hdc, &rc, bg);
        DeleteObject(bg);

        /* title bar biru */
        HBRUSH tb = CreateSolidBrush(COL_TITLE);
        RECT tr = {0, 0, WIN_W, TITLE_H};
        FillRect(hdc, &tr, tb);
        DeleteObject(tb);
        wchar_t title[96];
        wsprintfW(title, L"Chat - %s", g_pcName);
        SetTextColor(hdc, RGB(255, 255, 255));
        SetBkMode(hdc, TRANSPARENT);
        HFONT oldF = (HFONT)SelectObject(hdc, g_fTitle);
        TextOutW(hdc, 12, 9, title, (int)wcslen(title));
        /* kanan atas: titik hijau + nama operator */
        SIZE sz;
        GetTextExtentPoint32W(hdc, g_opName, (int)wcslen(g_opName), &sz);
        SelectObject(hdc, g_fLabel);
        GetTextExtentPoint32W(hdc, g_opName, (int)wcslen(g_opName), &sz);
        int tx = WIN_W - 56 - sz.cx;
        HBRUSH dot = CreateSolidBrush(RGB(74, 222, 128));
        HGDIOBJ oldBr = SelectObject(hdc, dot);
        Ellipse(hdc, tx - 16, 13, tx - 6, 23);
        SelectObject(hdc, oldBr);
        DeleteObject(dot);
        TextOutW(hdc, tx, 11, g_opName, (int)wcslen(g_opName));
        /* tombol minimize + close */
        SelectObject(hdc, g_fTitle);
        TextOutW(hdc, WIN_W - 46, 9, L"\x2013", 1);   /* — */
        TextOutW(hdc, WIN_W - 26, 9, L"X", 1);
        SelectObject(hdc, oldF);

        int top = MsgTop();
        /* bar peringatan kalau token belum diisi */
        if (!g_configured) {
            HBRUSH nb = CreateSolidBrush(COL_NOTICE);
            RECT nr = {0, TITLE_H, WIN_W, TITLE_H + 40};
            FillRect(hdc, &nr, nb);
            DeleteObject(nb);
            SetTextColor(hdc, COL_TXT_DK);
            HFONT old2 = (HFONT)SelectObject(hdc, g_fLabel);
            RECT t1 = {8, TITLE_H + 5, WIN_W - 8, TITLE_H + 22};
            DrawTextW(hdc, L"Token Telegram belum diisi.",
                      -1, &t1, DT_CENTER | DT_SINGLELINE | DT_NOPREFIX);
            RECT t2 = {8, TITLE_H + 22, WIN_W - 8, TITLE_H + 39};
            DrawTextW(hdc, L"Isi telegram.txt di folder program.",
                      -1, &t2, DT_CENTER | DT_SINGLELINE | DT_NOPREFIX);
            SelectObject(hdc, old2);
        }

        /* area pesan (clip supaya tidak menimpa title/input) */
        int viewH = MSG_BOTTOM - top; /* v14.5: di atas tombol Panggil */
        int total = MsgTotalHeight(hdc);
        int maxOff = total - viewH;
        if (maxOff < 0) maxOff = 0;
        if (g_scrollOff > maxOff) g_scrollOff = maxOff;
        if (g_scrollOff < 0) g_scrollOff = 0;
        g_atBottom = (g_scrollOff >= maxOff);

        HRGN clip = CreateRectRgn(0, top, WIN_W, MSG_BOTTOM); /* v14.5 */
        SelectClipRgn(hdc, clip);
        int y = top + 8 - g_scrollOff;
        for (int i = 0; i < g_msgCount; i++) {
            ChatMsg *m = &g_msgs[i];
            if (m->system) {
                RECT cr = {12, 0, WIN_W - 12, 0};
                HFONT old2 = (HFONT)SelectObject(hdc, g_fLabel);
                DrawTextW(hdc, m->text, -1, &cr,
                          DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX | DT_CENTER);
                int h = (cr.bottom - cr.top) + 10;
                RECT sr = {12, y, WIN_W - 12, y + h};
                SetTextColor(hdc, COL_LABEL);
                DrawTextW(hdc, m->text, -1, &sr,
                          DT_CENTER | DT_WORDBREAK | DT_NOPREFIX);
                SelectObject(hdc, old2);
                y += h;
                continue;
            }
            int bw, bh;
            MeasureBubble(hdc, m->text, &bw, &bh);
            int labelH = 14;
            wchar_t label[96];
            if (m->incoming)
                wsprintfW(label, L"%s  %s", g_opName, m->timeStr);
            else
                wsprintfW(label, L"%s  %s", g_pcName, m->timeStr);
            HFONT old2 = (HFONT)SelectObject(hdc, g_fLabel);
            SetTextColor(hdc, COL_LABEL);
            if (m->incoming)
                TextOutW(hdc, 12, y, label, (int)wcslen(label));
            else {
                SIZE ls;
                GetTextExtentPoint32W(hdc, label, (int)wcslen(label), &ls);
                TextOutW(hdc, WIN_W - 12 - ls.cx, y, label, (int)wcslen(label));
            }
            SelectObject(hdc, old2);
            int by = y + labelH + 2;
            int bx = m->incoming ? 12 : WIN_W - 12 - bw;
            HBRUSH bb = CreateSolidBrush(m->incoming ? COL_BUB_IN : COL_BUB_OUT);
            HGDIOBJ oldBr2 = SelectObject(hdc, bb);
            HPEN pn = CreatePen(PS_SOLID, 1, m->incoming ? COL_BUB_IN : COL_BUB_OUT);
            HGDIOBJ oldPn = SelectObject(hdc, pn);
            RoundRect(hdc, bx, by, bx + bw, by + bh, 9, 9);
            SelectObject(hdc, oldBr2);
            SelectObject(hdc, oldPn);
            DeleteObject(bb);
            DeleteObject(pn);
            RECT tr2 = {bx + 8, by + 6, bx + bw - 8, by + bh - 6};
            HFONT old3 = (HFONT)SelectObject(hdc, g_fMsg);
            SetTextColor(hdc, m->incoming ? COL_TXT_DK : RGB(255, 255, 255));
            DrawTextW(hdc, m->text, -1, &tr2, DT_WORDBREAK | DT_NOPREFIX);
            SelectObject(hdc, old3);
            y += labelH + 2 + bh + 12;
        }
        SelectClipRgn(hdc, NULL);
        DeleteObject(clip);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_LBUTTONDOWN: {
        int x = GET_X_LPARAM(lp), yy = GET_Y_LPARAM(lp);
        if (yy < TITLE_H) {
            if (x >= WIN_W - 48 && x < WIN_W - 28) { HideChat(); return 0; }
            if (x >= WIN_W - 28 && x < WIN_W - 8) { HideChat(); return 0; }
            ReleaseCapture();
            SendMessageW(hwnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
            return 0;
        }
        break;
    }
    case WM_MOUSEWHEEL: {
        int delta = GET_WHEEL_DELTA_WPARAM(wp);
        g_scrollOff -= (delta / 120) * 40;
        InvalidateRect(hwnd, NULL, TRUE);
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wp) == ID_BTN_KIRIM) { SendCurrentText(); return 0; }
        if (LOWORD(wp) == ID_BTN_CALL) { /* v14.5 */
            if (g_callActive) CallStop(CALL_STOP_CANCEL);
            else CallStart();
            return 0;
        }
        break;
    case WM_TIMER: /* v14.5 */
        if (wp == ID_TIMER_CALL) { CallTimerTick(); return 0; }
        break;
    case WM_DRAWITEM: {
        DRAWITEMSTRUCT *di = (DRAWITEMSTRUCT *)lp;
        if (di->CtlID == ID_BTN_KIRIM) { DrawButtonItem(di, L"Kirim"); return TRUE; }
        if (di->CtlID == ID_BTN_CALL) { /* v14.5 */
            DrawButtonItemColor(di, g_callBtnText,
                g_callActive ? COL_AMBER :
                g_callCooldown > 0 ? COL_LABEL : COL_TITLE);
            return TRUE;
        }
        break;
    }
    case WM_APP_INCOMING: {
        wchar_t *text = (wchar_t *)lp;
        if (text) {
            /* v14.5: pesan operator baru = panggilan dijawab */
            if (g_callActive) CallStop(CALL_STOP_ANSWERED);
            AddMessage(1, text);
            HeapFree(GetProcessHeap(), 0, text);
            if (IsWindowVisible(hwnd)) {
                InvalidateRect(hwnd, NULL, TRUE);
            } else {
                g_unread++;
                InvalidateRect(g_hFab, NULL, TRUE);
            }
        }
        return 0;
    }
    case WM_APP_BROADCAST: {
        wchar_t *text = (wchar_t *)lp;
        if (text) {
            ShowAlert(text);
            HeapFree(GetProcessHeap(), 0, text);
        }
        return 0;
    }
    case WM_APP_CONFIG: {
        ConfigSnap *snap = (ConfigSnap *)lp;
        if (snap) {
            wcscpy(g_opName, snap->opName);
            wcscpy(g_pcName, snap->pcName);
            g_configured = snap->configured;
            /* v4: peringatan di jendela chat kalau token kosong — ini
             * penyebab "dua arah mati padahal tombol bulat ada" yang
             * paling sering (telegram.txt ketimpa placeholder dari zip). */
            if (!snap->configured && !g_cfgWarned) {
                AddSystemNote(L"Token/chat id belum diisi — cek telegram.txt, JANGAN timpa dari zip (isinya placeholder).");
                g_cfgWarned = 1;
            } else if (snap->configured && g_cfgWarned) {
                AddSystemNote(L"Token OK — chat tersambung lagi.");
                g_cfgWarned = 0;
            }
            HeapFree(GetProcessHeap(), 0, snap);
            InvalidateRect(hwnd, NULL, TRUE);
        }
        return 0;
    }
    case WM_APP_SENDFAIL:
        AddSystemNote(g_isServer
            ? L"Pesan gagal terkirim. Cek internet / token Telegram."
            : L"Pesan gagal terkirim. Cek server GameMenu+ jalan.");
        InvalidateRect(hwnd, NULL, TRUE);
        return 0;
    case WM_APP_SHOWCHAT:
        ShowChat();
        return 0;
    case WM_APP_CHATONOFF: /* v2 saklar dari Pengaturan */
        if (!g_chatOn) {
            if (g_callActive) CallStop(CALL_STOP_CANCEL);
            ShowWindow(g_hMain, SW_HIDE);
            ShowWindow(g_hFab, SW_HIDE);
            ShowWindow(g_hPop, SW_HIDE);
        } else {
            PlaceBottomRight(g_hFab, FAB_SIZE, FAB_SIZE);
            ShowWindow(g_hFab, SW_SHOWNOACTIVATE);
            InvalidateRect(g_hFab, NULL, TRUE);
        }
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

/* --- tombol bulat kecil (fab) -------------------------------------------- */
static LRESULT CALLBACK FabProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        HRGN rgn = CreateEllipticRgn(0, 0, FAB_SIZE, FAB_SIZE);
        SetWindowRgn(hwnd, rgn, TRUE);
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        HBRUSH br = CreateSolidBrush(COL_TITLE);
        HGDIOBJ oldBr = SelectObject(hdc, br);
        Ellipse(hdc, 0, 0, FAB_SIZE, FAB_SIZE);
        SelectObject(hdc, oldBr);
        DeleteObject(br);
        /* gelembung chat putih */
        HBRUSH wb = CreateSolidBrush(RGB(255, 255, 255));
        oldBr = SelectObject(hdc, wb);
        HPEN pn = CreatePen(PS_SOLID, 1, RGB(255, 255, 255));
        HGDIOBJ oldPn = SelectObject(hdc, pn);
        RoundRect(hdc, 15, 17, 41, 33, 6, 6);
        POINT tri[3] = {{20, 32}, {27, 32}, {19, 40}};
        Polygon(hdc, tri, 3);
        SelectObject(hdc, oldBr);
        SelectObject(hdc, oldPn);
        DeleteObject(wb);
        DeleteObject(pn);
        /* dua garis isi gelembung (biru) */
        HPEN bl = CreatePen(PS_SOLID, 2, COL_TITLE);
        oldPn = SelectObject(hdc, bl);
        MoveToEx(hdc, 20, 22, NULL); LineTo(hdc, 36, 22);
        MoveToEx(hdc, 20, 27, NULL); LineTo(hdc, 30, 27);
        SelectObject(hdc, oldPn);
        DeleteObject(bl);
        /* badge merah */
        if (g_unread > 0) {
            wchar_t num[8];
            if (g_unread > 99) wcscpy(num, L"99+");
            else wsprintfW(num, L"%d", g_unread);
            HBRUSH rb = CreateSolidBrush(RGB(220, 38, 38));
            oldBr = SelectObject(hdc, rb);
            HPEN wp2 = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
            oldPn = SelectObject(hdc, wp2);
            Ellipse(hdc, 34, 0, 54, 20);
            SelectObject(hdc, oldBr);
            SelectObject(hdc, oldPn);
            DeleteObject(rb);
            DeleteObject(wp2);
            SetTextColor(hdc, RGB(255, 255, 255));
            SetBkMode(hdc, TRANSPARENT);
            HFONT oldF = (HFONT)SelectObject(hdc, g_fLabel);
            RECT br2 = {34, 0, 54, 20};
            DrawTextW(hdc, num, -1, &br2,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            SelectObject(hdc, oldF);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_LBUTTONDOWN:
        ShowChat();
        return 0;
    case WM_RBUTTONDOWN: {
        HMENU menu = CreatePopupMenu();
        AppendMenuW(menu, MF_STRING, IDM_BUKA, L"Buka Chat");
        AppendMenuW(menu, MF_STRING, IDM_KELUAR, L"Keluar");
        POINT pt = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        ClientToScreen(hwnd, &pt);
        SetForegroundWindow(hwnd);
        TrackPopupMenu(menu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, hwnd, NULL);
        PostMessageW(hwnd, WM_NULL, 0, 0);
        DestroyMenu(menu);
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wp) == IDM_BUKA) ShowChat();
        else if (LOWORD(wp) == IDM_KELUAR) PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

/* --- pop-up broadcast (tengah layar, topmost) ---------------------------- */
static LRESULT CALLBACK PopProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        HRGN rgn = CreateRoundRectRgn(0, 0, POP_W, POP_H, 12, 12);
        SetWindowRgn(hwnd, rgn, TRUE);
        g_hBtnOk = CreateWindowW(L"BUTTON", L"OK",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
            (POP_W - 100) / 2, POP_H - 48, 100, 36,
            hwnd, (HMENU)(INT_PTR)ID_BTN_OK, g_hInst, NULL);
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        HBRUSH bg = CreateSolidBrush(RGB(255, 255, 255));
        RECT rc;
        GetClientRect(hwnd, &rc);
        FillRect(hdc, &rc, bg);
        DeleteObject(bg);
        /* header kuning */
        HBRUSH hb = CreateSolidBrush(COL_AMBER);
        RECT hr = {0, 0, POP_W, 44};
        FillRect(hdc, &hr, hb);
        DeleteObject(hb);
        /* segitiga peringatan putih */
        POINT tri[3] = {{28, 10}, {46, 36}, {10, 36}};
        HBRUSH wb = CreateSolidBrush(RGB(255, 255, 255));
        HGDIOBJ oldBr = SelectObject(hdc, wb);
        HPEN pn = CreatePen(PS_SOLID, 1, RGB(255, 255, 255));
        HGDIOBJ oldPn = SelectObject(hdc, pn);
        Polygon(hdc, tri, 3);
        SelectObject(hdc, oldBr);
        SelectObject(hdc, oldPn);
        DeleteObject(wb);
        DeleteObject(pn);
        SetTextColor(hdc, COL_AMBER);
        SetBkMode(hdc, TRANSPARENT);
        HFONT oldF = (HFONT)SelectObject(hdc, g_fTitle);
        TextOutW(hdc, 25, 14, L"!", 1);
        SetTextColor(hdc, RGB(255, 255, 255));
        TextOutW(hdc, 56, 11, L"Pemberitahuan", 13);
        SelectObject(hdc, oldF);
        /* isi pesan (tengah, word wrap) */
        RECT mr = {20, 58, POP_W - 20, 140};
        HFONT old2 = (HFONT)SelectObject(hdc, g_fMsg);
        SetTextColor(hdc, COL_TXT_DK);
        DrawTextW(hdc, g_alertText, -1, &mr,
                  DT_CENTER | DT_WORDBREAK | DT_NOPREFIX);
        SelectObject(hdc, old2);
        /* dari Operator — posisi FINAL v2 (2 Des, disetujui Ade):
         * label di y=120, bawah tinta ≈135, atas tombol OK di 162 ->
         * jarak ≈27px. Sebelumnya y=142 (jarak cuma ~6-8px, dempet);
         * v1 sempat y≈104 (jarak ~43px, terlalu ke tengah). Label tetap
         * di bawah titik tengah vertikal pop-up (105). */
        wchar_t from[96];
        wsprintfW(from, L"dari %s", g_opName);
        HFONT old3 = (HFONT)SelectObject(hdc, g_fLabel);
        SetTextColor(hdc, COL_LABEL);
        SIZE fs;
        GetTextExtentPoint32W(hdc, from, (int)wcslen(from), &fs);
        TextOutW(hdc, (POP_W - fs.cx) / 2, 120, from, (int)wcslen(from));
        SelectObject(hdc, old3);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_LBUTTONDOWN: {
        int yy = GET_Y_LPARAM(lp);
        if (yy < 44) {
            ReleaseCapture();
            SendMessageW(hwnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
        }
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wp) == ID_BTN_OK) { ShowWindow(hwnd, SW_HIDE); return 0; }
        break;
    case WM_DRAWITEM: {
        DRAWITEMSTRUCT *di = (DRAWITEMSTRUCT *)lp;
        if (di->CtlID == ID_BTN_OK) { DrawButtonItem(di, L"OK"); return TRUE; }
        break;
    }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

/* ============================================================================
 * WinMain
 * ========================================================================== */
static void RegisterWinClass(const wchar_t *name, WNDPROC proc) {
    WNDCLASSEXW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = proc;
    wc.hInstance = g_hInst;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = name;
    RegisterClassExW(&wc);
}

static int ChatGabungMain(HINSTANCE hInst, int forceServer) {
    HANDLE hMutex;
    MSG msg;
    g_hInst = hInst;

    /* folder exe (untuk telegram.txt, nama-*.txt, file state per-PC) */
    {
        wchar_t full[MAX_PATH], *slash;
        GetModuleFileNameW(NULL, full, MAX_PATH);
        wcscpy(g_exeDir, full);
        slash = wcsrchr(g_exeDir, L'\\');
        if (slash) *slash = L'\0';
    }

    /* GABUNGAN v2 MANDIRI: g_exeDir SELALU folder exe gabungan
     * sendiri. Semua config chat (telegram.txt, nama-*.txt,
     * server.txt, utang-path.txt, call-interval.txt, inbox, state,
     * lock, log) tinggal di sini; tidak ada fallback ke folder chat
     * lama, jadi folder lama aman dihapus sesudah bat pasang
     * menyalin config ke sini. */

    /* v5: hitung TAG file per-PC SEBELUM mutex/lock/thread — nama file
     * state (offset/lastPc/lock) memakai TAG ini. */
    ChatLoadOnOff(); /* v2 saklar ON/OFF chat */
    InitPcTag();

    /* v7: baca mode SERVER/CLIENT dari mode.txt di FOLDER EXE (isinya
     * nama komputer server; cocok dengan nama komputer mesin ini =
     * SERVER). Server = satu-satunya poller getUpdates, jalan silent
     * tanpa UI. Client = baca inbox file, dengan UI chat seperti biasa.
     * v8: argumen command-line "server" (Jalanin-Server.bat) memaksa
     * SERVER tanpa peduli mode.txt — menang atas mode.txt. */
    ReadMode();
    /* GABUNGAN: peran dipaksa exe gabungan (GameMenuPlusServer = server
     * chat, GameMenuPlusClient = client chat), menang atas mode.txt,
     * sama seperti argumen "server" dulu. */
    g_isServer = forceServer ? 1 : 0;
    g_modeFromArg = forceServer ? 1 : 0;

    /* single instance: instance ke-2 cukup menampilkan chat yang sudah jalan.
     * Perbaiki bug 2 Des (bubble/pop-up muncul berkali-kali): mutex LOKAL saja
     * tidak menghalangi instance di SESI lain (service/winlogon vs sesi user),
     * jadi coba "Global\" dulu (lintas sesi), fallback ke nama lokal kalau
     * tidak punya hak (user biasa). Ditambah kunci file eksklusif (best
     * effort, PER-PC sejak v5): kalau file lock sedang dipegang instance
     * lain -> keluar. */
    hMutex = CreateMutexW(NULL, FALSE, L"Global\\JinkNetChatClientMutex");
    if (!hMutex) hMutex = CreateMutexW(NULL, FALSE, L"JinkNetChatClientMutex");
    if (hMutex && GetLastError() == ERROR_ALREADY_EXISTS) {
        HWND prev = FindWindowW(L"JinkChatMain", NULL);
        if (prev) PostMessageW(prev, WM_APP_SHOWCHAT, 0, 0);
        CloseHandle(hMutex);
        return 0;
    }
    {
        wchar_t lockName[MAX_PATH], lockPath[MAX_PATH];
        HANDLE hLock;
        /* v5: kunci file PER-PC — dulu satu ChatClient.lock di folder bersama
         * (share mode 0) memblokir PC kedua sampai keluar dari program.
         * Mutex Global\ di atas tetap per-mesin (tidak memblokir PC lain),
         * jadi tidak diubah. */
        BuildPerPcFileName(L"ChatClient", L".lock", lockName);
        BuildPath(lockName, lockPath);
        hLock = CreateFileW(lockPath, GENERIC_READ | GENERIC_WRITE, 0, NULL,
                            CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hLock == INVALID_HANDLE_VALUE &&
            GetLastError() == ERROR_SHARING_VIOLATION) {
            /* instance lain (sesi mana pun) sedang jalan */
            if (hMutex) CloseHandle(hMutex);
            return 0;
        }
        /* hLock valid -> tahan sampai program keluar (ditutup di akhir
         * wWinMain). Kalau gagal karena alasan lain (mis. folder read-only),
         * lanjut saja: mutex di atas yang menjaga. */
        if (hLock != INVALID_HANDLE_VALUE) g_hLockFile = hLock;
    }

    if (g_isServer) {
        /* v6 SERVER: jalan SILENT tanpa UI sama sekali (tidak ada jendela
         * chat / tombol bulat / pop-up — server tidak butuh itu; yang
         * polling + menulis inbox hanya worker thread). Pastikan folder
         * inbox\ ada. Berhenti lewat Task Manager -> Akhiri tugas. */
        EnsureInboxDir();
    } else {
        g_fTitle = MakeFont(15, 1);
        g_fLabel = MakeFont(11, 0);
        g_fMsg = MakeFont(13, 0);
        g_fInput = MakeFont(13, 0);
        g_fBtn = MakeFont(13, 1);

        RegisterWinClass(L"JinkChatMain", MainProc);
        RegisterWinClass(L"JinkChatFab", FabProc);
        RegisterWinClass(L"JinkChatPop", PopProc);

        /* jendela utama: dibuat tersembunyi (start silent) */
        g_hMain = CreateWindowExW(WS_EX_TOOLWINDOW, L"JinkChatMain", L"Chat Jink.Net",
            WS_POPUP, 0, 0, WIN_W, WIN_H, NULL, NULL, g_hInst, NULL);
        /* tombol bulat: yang tampil waktu start */
        g_hFab = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, L"JinkChatFab" /* v4: tombol chat tidak merebut fokus GameMenu */, L"Chat Jink.Net",
            WS_POPUP, 0, 0, FAB_SIZE, FAB_SIZE, NULL, NULL, g_hInst, NULL);
        /* pop-up broadcast: tersembunyi sampai ada /semua */
        g_hPop = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, L"JinkChatPop" /* v4: pop-up tidak merebut fokus */,
            L"Pemberitahuan", WS_POPUP, 0, 0, POP_W, POP_H,
            NULL, NULL, g_hInst, NULL);

        if (!g_hMain || !g_hFab || !g_hPop) return 1;

        PlaceBottomRight(g_hFab, FAB_SIZE, FAB_SIZE);
        if (g_chatOn) { /* v2 OFF: tombol chat tidak tampil */
            ShowWindow(g_hFab, SW_SHOWNOACTIVATE);
            UpdateWindow(g_hFab);
        }
    }

    /* worker thread: poll Telegram + antrean kirim */
    InitializeCriticalSection(&g_csSend);
    g_hStopEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
    g_hSendEvent = CreateEventW(NULL, FALSE, FALSE, NULL);
    g_hThread = CreateThread(NULL, 0, PollThread, NULL, 0, NULL);

    /* message loop: blokir di GetMessage -> CPU ~0% waktu idle */
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    /* bersih-bersih */
    if (g_hStopEvent) SetEvent(g_hStopEvent);
    if (g_hThread) {
        WaitForSingleObject(g_hThread, 5000);
        CloseHandle(g_hThread);
    }
    if (g_hStopEvent) CloseHandle(g_hStopEvent);
    if (g_hSendEvent) CloseHandle(g_hSendEvent);
    DeleteCriticalSection(&g_csSend);
    if (g_hLockFile != INVALID_HANDLE_VALUE) CloseHandle(g_hLockFile);
    if (hMutex) CloseHandle(hMutex);
    return (int)msg.wParam;
}

/* ============================================================================
 * GABUNGAN: pintu masuk modul chat, dipanggil WinMain GameMenu.
 * Chat jalan di thread sendiri dengan message loop sendiri, persis
 * seperti proses ChatClient lama. GameMenu ditutup -> proses keluar,
 * thread chat ikut berhenti (state sudah tersimpan berkala seperti lama).
 * ========================================================================== */
static HINSTANCE g_gabungHInst = NULL;
static int g_gabungIsServer = 0;
static DWORD WINAPI ChatGabungThread(LPVOID lp) {
    (void)lp;
    return (DWORD)ChatGabungMain(g_gabungHInst, g_gabungIsServer);
}
void ChatGabungStart(HINSTANCE hInst, int isServer) {
    g_gabungHInst = hInst;
    g_gabungIsServer = isServer;
    CreateThread(NULL, 0, ChatGabungThread, NULL, 0, NULL);
}

/* v2: saklar ON/OFF chat dari Pengaturan GameMenu. SetOn menulis
 * chat-onoff.txt di folder exe gabungan (self-service: edit manual
 * isi on/off juga bisa, berlaku saat program start berikutnya) dan
 * menerapkan langsung tanpa restart. */
int ChatGabungGetOn(void) { return g_chatOn ? 1 : 0; }
void ChatGabungSetOn(int on) {
    InterlockedExchange(&g_chatOn, on ? 1 : 0);
    if (g_exeDir[0]) {
        wchar_t path[MAX_PATH];
        FILE *fp;
        BuildPath(L"chat-onoff.txt", path);
        fp = _wfopen(path, L"wb");
        if (fp) {
            fputs(on ? "on\r\n" : "off\r\n", fp);
            fclose(fp);
        }
    }
    LogDiag("CHAT saklar: %s", on ? "ON" : "OFF");
    if (g_hMain) PostMessageW(g_hMain, WM_APP_CHATONOFF, 0, 0);
}
