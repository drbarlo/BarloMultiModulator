# Dr. Barlo Vintage Mod v1.1 (Windows 64-bit VST3)

Altı efsanevi analog modülasyon pedalını (3 BBD Flanger + 3 All-Pass/Optik) tek kutuda toplayan, `MIX` (0-100%), `MONO / WIDE` stereo yayılımı ve `WET / ALL` yönlendirmeli **666 Hz Çift Butterworth Shelf** (`<666` / `666>`) içeren tamamen algoritmik VST3 eklentisi.

## 6 Devre Modu (2x3 Aile Düzeni)
### Analog BBD Flanger Sırası
- **MXR Micro Flanger (Siyah Kasa / Kırmızı LED):** 512 kademeli Reticon SAD512D BBD karakteri, fabrikasyon tatlı-nokta tarama (`~0.95-7.2 ms`), `RATE` ve `REGEN`.
- **EHX Electric Mistress (Fırçalanmış Gümüş Kasa / Yeşil LED):** 1024 kademeli SAD1024 Gilmour karakteri (`~0.45-11.8 ms`), otomatik ses telafisi, `RATE / RANGE / COLOR` ve **`FILTER MATRIX`** anahtarı.
- **Ibanez FL-9 (80'ler Metalik Sarı Kasa):** 1024 kademeli Panasonic MN3207 BBD karakteri ve 4 bağımsız potans (`SPEED`, `WIDTH`, `REGEN`, `D-TIME`).

### All-Pass & Optik Sırası
- **MXR Phase 45 / 90 (MXR Turuncu Kasa):** 2 kademeli (`45`) veya 4 kademeli (`90`) JFET All-Pass + **`SCRIPT / BLOCK`** anahtarı (`SPEED`).
- **Boss PH-1R (1980-85 Japon — Parlak Boss Yeşili / Kırmızı LED):** Geniş bantlı (`~95-3600 Hz`) şeffaf 4 kademeli JFET All-Pass, `RATE`, `DEPTH` ve `0`'daki ipeksi PH-1'den derin vokal rezonansa uzanan kesintisiz `RES`.
- **1969 Shin-Ei Uni-Vibe (Koyu Arduvaz-Lacivert / Sıcak Ampul LED):** Gerçek kademeli 4 kondansatör ağı (`220nF, 15nF, 4.7nF, 0.47nF`), asimetrik akkor ampul + CdS fotosel "kalp atışı" (*throb*) fiziği, **`SPEED` / `INTENSITY` / `LAMP BIAS`** potansları + **`69 VINT / MODERN`** (18V BJT preamp vs temiz modern) ve **`CHORUS / VIBRATO`** anahtarları.

## Mevcut `BarloVintageMod` Reposunda v1.1 Güncellemesi
1. GitHub'da **`BarloVintageMod`** reponuzda **`CMakeLists.txt`**, **`README.md`** ve **`Source/`** içindeki 5 dosyayı bu pakettekilerle değiştirip commit edin.
2. En üstteki en son **Actions** derlemesi yeşil tik olunca **Artifacts**'ten indirip Cubase kapalıyken **`Barlo Vintage Mod.vst3`** klasörünü `C:\Program Files\Common Files\VST3\` içine kopyalayın.
