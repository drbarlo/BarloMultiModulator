# Dr. Barlo Vintage Mod v1.0 (Windows 64-bit VST3)

Dört efsanevi analog modülasyon pedalını — **MXR Micro Flanger**, **MXR Phase 45/90 (Script & Block)**, **Electro-Harmonix Electric Mistress (Filter Matrix dahil)** ve **Erken 80'ler Ibanez FL-9** — tek kutuda toplayan, `MIX` (0–100%), `MONO / WIDE` stereo yayılımı ve `WET / ALL` yönlendirmeli **666 Hz Çift Butterworth Shelf** (`<666` / `666>`) içeren tamamen algoritmik VST3 eklentisi.

## Özellikler
- **MXR Micro Flanger (Siyah Kasa / Kırmızı LED):** 512 kademeli Reticon SAD512D BBD karakteri, fabrikasyon tatlı-nokta tarama aralığı (`~0.95–7.2 ms`), `RATE` ve `REGEN` kontrolleri.
- **MXR Phase 45 / 90 (Turuncu Kasa):** 2 kademeli (`45`) ve 4 kademeli (`90`) JFET All-Pass faz kaydırıcı + **`SCRIPT / BLOCK`** geri besleme anahtarı (`SPEED` kontrolü).
- **EHX Electric Mistress (Fırçalanmış Gümüş Kasa / Yeşil LED):** 1024 kademeli SAD1024 gümüşi Gilmour karakteri (`~0.45–11.8 ms`), otomatik ses düşmesi telafisi, `RATE / RANGE / COLOR` potansları ve LFO'yu dondurup tarak filtresini elle gezdiren **`FILTER MATRIX`** anahtarı.
- **Ibanez FL-9 (80'ler Metalik Sarı Kasa):** 1024 kademeli Panasonic MN3207 BBD karakteri ve 4 bağımsız potans (`SPEED`, `WIDTH`, `REGEN`, `D-TIME`).
- **Eşit Güçlü `MIX` (`0–100%`):** `%50` konumunda orijinal pedal dengesi (sıfır ses düşmesiyle en derin faz/tarak iptali); `%100` konumunda Cubase **FX Channel (Send)** paralel kullanımı için saf efekt çıkışı.
- **`MONO / WIDE` Stereo Spread:** Kapalıyken (`MONO`) saf klasik mono pedal; açıldığında (`WIDE`) 90° faz kaydırmalı, mono uyumlu geniş stereo alan.
- **`666 Hz` Çift Butterworth Shelf (`<666` / `666>`, `WET / ALL`):** `WET` modunda kuru gitar tonuna dokunmadan sadece efektli kolu şekillendirir; `ALL` modunda tüm çıkışa uygulanır.
- **Sessiz Otomatik Oversampling (`2x` Canlı / `4x` Mixdown) + Tam Gecikme Bildirimi (ADC):** Ön yüzde buton kalabalığı olmadan canlıda hafif `2x`, Cubase *Audio Mixdown* sırasında otomatik `4x` çalışır ve paralel send'lerin faz uyumu için gecikmeyi DAW'a bildirir.

## GitHub Actions ile Windows 64-bit `.vst3` Derleme
1. GitHub'da **`BarloVintageMod`** adında yeni bir **Public** repo açın (lisans: **GNU AGPLv3**).
2. Bu ZIP içindeki `CMakeLists.txt`, `README.md` ve `Source/` klasörünü repoya yükleyin.
3. **Actions -> set up a workflow yourself** üzerinden `build.yml` içeriğini yapıştırıp commit edin.
4. Yeşil tik çıkınca **Artifacts**'ten inen ZIP'i açın — içinden sadece temiz **`Barlo Vintage Mod.vst3`** klasörü çıkacaktır (`.lib`/`.exp` artıkları ayıklanmıştır). Bu klasörü `C:\Program Files\Common Files\VST3\` içine kopyalayın.
