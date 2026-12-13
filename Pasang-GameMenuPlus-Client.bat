@echo off
REM ==================================================================
REM  Pasang-GameMenuPlus-Client.bat - GameMenu+ v4 (CLIENT)
REM  v2 MANDIRI: semua pengaturan chat tinggal di folder program
REM  GameMenu+ ini, TIDAK lagi baca folder lama.
REM  CARA: extract zip ini DI FOLDER GameMenu client PC ini, lalu
REM  jalanin file ini. Bat ini MIGRASI config lama sekali dari
REM  C:\Chat-JinkNet (hanya kalau file tujuan belum ada, tidak
REM  menimpa). Sesudah GameMenu+ terbukti jalan, folder lama BOLEH
REM  DIHAPUS. Server GameMenu+ ada di C:\GameMenuPlus di PC server;
REM  client ini tidak berubah.
REM  PENTING: sebelum jalanin GameMenu+, MATIKAN dulu GameMenu
REM  client lama DAN chat client lama di PC ini (tombol chat dobel
REM  kalau jalan bareng).
REM ==================================================================
if /I "%COMPUTERNAME%"=="NAMA-PC-SERVER" (
  echo INI SERVER. File ini buat PC client, bukan server.
  ping -n 4 127.0.0.1 >nul
  exit /b 1
)
if not exist "%~dp0GameMenuPlusClient.exe" (
  echo GameMenuPlusClient.exe tidak ketemu di sebelah file ini.
  echo Extract dulu semua isi zip ke folder GameMenu client, baru jalanin file ini.
  pause
  exit /b 1
)
echo PC: %COMPUTERNAME%
echo Folder: %~dp0
echo.
echo [1/3] Migrasi pengaturan chat lama ke folder ini...
REM Hanya menyalin kalau file tujuan BELUM ada. Isi file tidak ditampilkan.
if not exist "%~dp0telegram.txt" if exist "C:\Chat-JinkNet\telegram.txt" copy /Y "C:\Chat-JinkNet\telegram.txt" "%~dp0telegram.txt" >nul
if not exist "%~dp0nama-pc.txt" if exist "C:\Chat-JinkNet\nama-pc.txt" copy /Y "C:\Chat-JinkNet\nama-pc.txt" "%~dp0nama-pc.txt" >nul
if not exist "%~dp0server.txt" if exist "C:\Chat-JinkNet\server.txt" copy /Y "C:\Chat-JinkNet\server.txt" "%~dp0server.txt" >nul
if not exist "%~dp0nama-operator.txt" if exist "C:\Chat-JinkNet\nama-operator.txt" copy /Y "C:\Chat-JinkNet\nama-operator.txt" "%~dp0nama-operator.txt" >nul
if not exist "%~dp0call-interval.txt" if exist "C:\Chat-JinkNet\call-interval.txt" copy /Y "C:\Chat-JinkNet\call-interval.txt" "%~dp0call-interval.txt" >nul
if not exist "%~dp0utang-path.txt" if exist "C:\Chat-JinkNet\utang-path.txt" copy /Y "C:\Chat-JinkNet\utang-path.txt" "%~dp0utang-path.txt" >nul
if exist "%~dp0nama-pc.txt" (
  echo Pengaturan chat siap di folder ini.
) else (
  echo PERINGATAN: nama-pc.txt belum ada di folder ini dan tidak ketemu di folder lama.
  echo Buat nama-pc.txt berisi nama PC ini, contoh: PC-01
)
echo [2/3] Pastikan alamat server GameMenu benar di Data\tampilan.txt...
REM Folder client baru = Data kosong = server= default 192.168.1.1
REM (MikroTik) dan client tidak akan ketemu server GameMenu.
REM Server GameMenu ada di 192.168.1.2 port 18899. Baris lain di
REM tampilan.txt tidak diubah; file lama dibackup tampilan.txt.bak.
set "GM_DIR=%~dp0"
powershell -NoProfile -ExecutionPolicy Bypass -Command "$dir=$env:GM_DIR.TrimEnd('\'); $data=Join-Path $dir 'Data'; New-Item -Force -ItemType Directory $data | Out-Null; $f=Join-Path $data 'tampilan.txt'; $lines=@(); if (Test-Path $f) { if (-not (Test-Path ($f+'.bak'))) { Copy-Item $f ($f+'.bak') }; $lines=@(Get-Content $f) }; $adaServer=$false; $adaPort=$false; $out=@(); foreach ($l in $lines) { if ($l -match '^\s*server=') { $out+='server=192.168.1.2'; $adaServer=$true } elseif ($l -match '^\s*port=') { $out+='port=18899'; $adaPort=$true } else { $out+=$l } }; if (-not $adaServer) { $out+='server=192.168.1.2' }; if (-not $adaPort) { $out+='port=18899' }; Set-Content -Path $f -Value $out -Encoding ASCII"
if errorlevel 1 echo PERINGATAN: gagal membetulkan Data\tampilan.txt, cek server=192.168.1.2 manual.
echo [3/3] GameMenu+ siap: GameMenuPlusClient.exe
echo.
echo LANGKAH TES:
echo   1. Matikan GameMenu client lama DAN chat client lama di PC ini.
echo   2. Jalanin GameMenuPlusClient.exe di folder ini.
echo   3. Cek GameMenu tampil seperti biasa + tombol chat bulat muncul.
echo   4. Kalau sudah terbukti jalan, folder lama C:\Chat-JinkNet boleh dihapus.
pause
