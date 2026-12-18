# Remote TV dari HP — ESP32-C3 + IR Blaster

Remote TV hilang atau rusak? ESP32-C3 kecil ini membuka halaman
tombol remote di browser HP lewat WiFi. Tombol yang ditekan
diterjemahkan menjadi kode inframerah NEC 38 kHz, menggerakkan
transistor 2N2222, dan LED inframerah berkedip persis seperti
remote TV asli.

Video YouTube (Short): https://youtube.com/shorts/sZ5mr1VMR7g
Video tutorial lengkap: https://www.youtube.com/watch?v=q1-We0gpafc
Channel: Sagalana — https://www.youtube.com/@sagalana8347

## Rangkaian

![Skema](schematic.png)

| Dari | Ke | Catatan |
|---|---|---|
| Adaptor USB 5V | pin 5V + GND ESP32-C3 | charger HP 5V 1A atau lebih |
| GPIO4 ESP32-C3 | resistor 220 ohm -> basis 2N2222 | sinyal IR 38 kHz |
| Emitor 2N2222 | GND | GND bersama |
| Kolektor 2N2222 | katoda LED IR 940 nm | |
| Anoda LED IR | resistor 100 ohm -> 5V | arus LED sekitar 38 mA |

Arus LED mengalir 5V -> R100 -> anoda -> katoda -> kolektor ->
emitor -> GND. GPIO4 hanya menggerakkan basis lewat R220, jangan
hubungkan GPIO4 langsung ke LED. LED IR tidak terlihat mata,
cek kedipnya pakai kamera HP.

## Cara kerja

1. Isi `WIFI_SSID` dan `WIFI_PASS` di bagian konfigurasi sketch.
2. Upload sketch ke ESP32-C3 (board ESP32C3 Dev Module).
3. Buka Serial Monitor 115200, catat alamat IP yang tercetak.
   Kalau WiFi rumah tidak terjangkau dalam 15 detik, ESP32-C3
   membuka hotspot `RemoteTV-ESP32`, sambungkan HP ke sana lalu
   buka `http://192.168.4.1`.
4. Buka alamat itu di browser HP, tekan tombol Power / Volume /
   Channel / Mute. Arahkan LED IR ke sensor TV, uji jarak dekat
   dulu sebelum dipasang permanen.

## Kode NEC wajib disesuaikan

Tabel tombol di sketch adalah contoh remote NEC generik alamat
`0x00` (Power `0x45`, Volume+ `0x46`, Volume- `0x47`,
Channel+ `0x44`, Channel- `0x40`, Mute `0x43`), bukan kode merek
tertentu. Kode tiap merek TV berbeda. Baca kode remote aslimu
dengan penerima TSOP dan contoh ReceiveDemo library IRremote,
lalu ganti alamat dan perintah di tabel `TOMBOL`.

## Library

- IRremote 4.7.1 (ZIP di folder `libraries/`)

## Verifikasi compile

arduino-cli 1.6.0, ESP32 core 4.0.0, board `esp32:esp32:esp32c3`:
sketch 1.078.903 byte (82% flash), RAM global 40.468 byte (12%).

Catatan jujur: desain dan kode terverifikasi compile, belum
dites fisik sebagai satu alat jadi.

## Lisensi

MIT — lihat `LICENSE`.
