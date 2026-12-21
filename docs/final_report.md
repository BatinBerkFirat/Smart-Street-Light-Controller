# Final Project Report — P6: Smart Street Lighting Controller

**Ders / Proje:** P6 – Smart Street Lighting Controller  
**Grup:** Grup 6 (2 EEE + 1 CENG)  
**Ekip Üyeleri:**
- **Batın Berk Fırat** (CENG, `220444047`) — Modül 1 Lideri (`input.c/h`)
- **Muhammet Taha Şahin** (EEE, `210441033`) — Modül 2 Lideri (`analysis.c/h`)
- **Furkan Dinler** (EEE, `210441042`) — Modül 3 Lideri (`control.c/h`)
- **Ortak Liderlik:** Modül 4 (`report.c/h`), `common.h`, `main.c`, `Makefile`

---

## 1. Özet (Executive Summary)

Bu projede, bir caddedeki 15 dakikalık ortam aydınlık (`lux`) ve hareket (`motion_count`) ölçümlerini CSV dosyasından okuyarak sokak lambalarının karartma seviyelerini (`0%`, `30%`, `70%`, `100%`) otomatik belirleyen, akıllı sistemin enerji tüketimini gece boyunca tam güç çalışan klasik baz sistemle karşılaştıran ve standartlaştırılmış bir rapor dosyası üreten **Smart Street Lighting Controller** (`./street_lighting input.csv output.txt`) komut satırı programı ISO C99 dilinde geliştirilmiştir.

Proje, şartnamede belirtilen **sabit dosya mimarisine** (`common.h`, `input.c/h`, `analysis.c/h`, `control.c/h`, `report.c/h`, `main.c`, `Makefile`) ve **R1–R8** çekirdek gereksinimlerinin tamamına %100 uygun olarak tamamlanmıştır. Referans `sample_input.csv` veri setinde program, baz sistemin `5.750 kWh` tüketimine karşılık `3.475 kWh` akıllı tüketim ve **`2.275 kWh (39.57 %)`** enerji tasarrufu hesaplayarak eğitmen referans çıktısıyla karakter bazında birebir eşleşmiştir.

---

## 2. Problem Tanımı

Geleneksel sokak aydınlatma sistemleri hava karardığında yaya veya araç trafiğinden bağımsız olarak tüm gece boyunca %100 güçte (`1.00 kW`) çalışmakta ve düşük trafikli saatlerde ciddi enerji israfına yol açmaktadır. Akıllı sokak aydınlatma kontrolcüsü, her 15 dakikalık zaman dilimi ($\Delta t = 0.25\text{ h}$) için:
1. Girdi CSV kayıtlarını sıkı biçim ve aralık kurallarına göre doğrular (R1, R2),
2. `50.00 lux` karanlık sınırını `0.0001` kayan nokta toleransıyla değerlendirerek aydınlık/karanlık durumunu ve baz tüketimi hesaplar (R3, R5, R6),
3. Karanlık dönemlerde hareket sayısına bağlı kademeli karartma uygular (`0 → 30%`, `1–2 → 70%`, `>=3 → 100%`) (R4),
4. Ara yuvarlama yapmadan toplam enerjileri, tasarruf miktarını ve tasarruf yüzdesini hesaplayarak istenen metin formatında raporlar (R7, R8).

---

## 3. Sistem Mimarisi (M1–M4 ve Sabit Dosyalar)

Sistem, dört modülün kesin sırayla çağrıldığı tek yönlü bir veri işleme boru hattı (pipeline) olarak tasarlanmıştır:

```text
main.c
  ├── 1. M1 (input.c / input.h)      : read_records()       → CSV doğrulama ve Record[] doldurma
  ├── 2. M2 (analysis.c / analysis.h): analyse_records()    → is_dark (0.0001 tolerans) ve baz enerji
  ├── 3. M3 (control.c / control.h)  : control_records()    → choose_level() + M2 ile akıllı güç/enerji
  └── 4. M4 (report.c / report.h)    : write_report()       → özet, sıfır baz koruması ve rapor yazımı
```

### Sabit Dosya Envanteri ve Sorumluluklar
- **`common.h`:** Tüm modüller tarafından dâhil edilen ortak sabitler (`MAX_RECORDS=500`, `DARK_LIMIT_LUX=50.00`, `FLOAT_TOLERANCE=0.0001`, `FULL_LAMP_POWER_KW=1.00`, `TIME_STEP_HOURS=0.25`), `LampLevel` numaralandırması, `Record` ve `Summary` yapıları.
- **`input.h` / `input.c` (M1):** `read_records()` fonksiyonu satır numarasını (`header = line 1`) izleyerek `HH:MM` (00:00–23:59), sonlu `lux >= 0` ve tam sayı `motion_count >= 0` doğrulaması yapar. İlk hatalı satırda `stderr`'e `ERROR: invalid record at line N` yazar ve rapor üretilmeden çıkış kodu `1` ile sonlandırır.
- **`analysis.h` / `analysis.c` (M2):** `level_to_power()`, `power_to_energy()` ve `analyse_records()` fonksiyonlarını sağlar. `lux >= 50.00 - 0.0001` koşuluyla karanlık durumunu ve baz güç/enerjiyi ara yuvarlama olmadan hesaplar.
- **`control.h` / `control.c` (M3):** `choose_level()` karar kuralını uygular; `control_records()` içinde `#include "analysis.h"` aracılığıyla M2 formüllerini yeniden kullanarak akıllı güç ve enerjiyi hesaplar.
- **`report.h` / `report.c` (M4):** `compute_summary()` ve `write_report()` ile toplamları, tasarrufu (`Baseline == 0` için `0.00 %` korumalı) ve seviye sayaçlarını hesaplar; enerjiyi `%.3f`, diğer ondalıkları `%.2f` hassasiyetinde dosyaya yazar.
- **`main.c` ve `Makefile`:** Argüman kontrolü (`argc == 3`) yapar, modülleri sırayla yürütür; `Makefile` projeyi `-std=c99 -Wall -Wextra -Werror -O2` bayraklarıyla uyarısız derler.

---

## 4. Gereksinim Karşılama Özeti (R1–R8)

| ID | Gereksinim | Uygulama ve Doğrulama Özeti | Durum |
| :---: | :--- | :--- | :---: |
| **R1** | 24–500 CSV kaydı (`time,lux,motion_count`) | `MAX_RECORDS = 500`, 28 kayıtlı `sample_input.csv`, 24 kayıtlı ekip CSV'leri ve 500/501 sınır testleriyle doğrulandı. | **SAĞLANDI** |
| **R2** | Hatalı saat, negatif `lux`, negatif/ondalıklı `motion_count` reddi | Sıkı ayrıştırıcı + `ERROR: invalid record at line N` + çıkış `1` + rapor oluşturmama. | **SAĞLANDI** |
| **R3** | `lux < 50.00` karanlık, `>= 50.00` OFF (`0.0001` tolerans) | `lux >= DARK_LIMIT_LUX - FLOAT_TOLERANCE`; `exact_limit.csv` (`50.00`, `49.9999`, `49.99`, `49.9998`) ile doğrulandı. | **SAĞLANDI** |
| **R4** | Karanlıkta seviye: `>=3 → 100%`, `1–2 → 70%`, `0 → 30%` | `choose_level()`; `motion_levels.csv` (`0, 1, 2, 3, 10`) ile doğrulandı. | **SAĞLANDI** |
| **R5** | $P = 1.00 \times L/100$, $E = P \times 0.25$ | `level_to_power()`, `power_to_energy()`; ara yuvarlama yok. | **SAĞLANDI** |
| **R6** | Baz sistem: karanlıkta %100 (`0.250 kWh`), aydınlıkta `0.000 kWh` | `analyse_records()`; el hesapları ve 4 veri setiyle doğrulandı. | **SAĞLANDI** |
| **R7** | Tasarruf (kWh ve %); `Baseline == 0` → `0.00 %` | `compute_summary()`; `bright_evening.csv` ile sıfıra bölme koruması doğrulandı. | **SAĞLANDI** |
| **R8** | Satır kayıtları + `SUMMARY` (3 / 2 ondalık formatı) | `write_report()`; `sample_input.csv` eğitmen referans çıktısıyla %100 birebir eşleşti. | **SAĞLANDI** |

---

## 5. Test ve Doğrulama Sonuçları

Toplam **18 doğrulama maddesi** (`VM-01`–`VM-18`, bkz. `docs/verification_matrix.md`) gerçek derlenmiş ikili dosya (`street_lighting`) üzerinde koşulmuş ve tamamı **PASS** sonucu vermiştir:

| Veri Seti | Smart (kWh) | Baseline (kWh) | Saved (kWh) | Saved (%) | Seviye Dağılımı | Çıkış Kodu |
| :--- | :---: | :---: | :---: | :---: | :--- | :---: |
| `sample_input.csv` | `3.475` | `5.750` | `2.275` | `39.57 %` | `OFF=5, 30%=10, 70%=7, 100%=6` | `0` |
| `tests/bright_evening.csv` | `0.000` | `0.000` | `0.000` | `0.00 %` | `OFF=24, 30%=0, 70%=0, 100%=0` | `0` |
| `tests/exact_limit.csv` | `2.000` | `3.000` | `1.000` | `33.33 %` | `OFF=12, 30%=4, 70%=4, 100%=4` | `0` |
| `tests/motion_levels.csv` | `4.350` | `6.000` | `1.650` | `27.50 %` | `OFF=0, 30%=6, 70%=8, 100%=10` | `0` |
| `tests/invalid_records.csv` | — | — | — | — | `stderr`: `ERROR: invalid record at line 4` | `1` |

---

## 6. Karşılaşılan Zorluklar ve Çözümler

Geliştirme sürecinde 6 teknik hata (`DEF-01`–`DEF-06`, bkz. `docs/defect_log.md`) sistematik testlerle yakalanarak çözülmüştür:
1. **Çapraz Platform Satır Sonları (`DEF-01`):** Windows CRLF (`\r\n`) dosyalarının Linux/C `strcmp` başlık doğrulamasını bozması `strip_line_ending()` ile giderildi.
2. **Sıkı Tamsayı Doğrulaması (`DEF-02`):** `sscanf("%d")` kaynaklı kısmi ayrıştırma (`1.5` → `1`) yerine karakter bazlı `isdigit()` + `strtol()` doğrulaması yazıldı.
3. **Kayan Nokta Eşik Toleransı (`DEF-03`):** `49.9999` sınır değerinin karanlık sayılmasını engellemek için `DARK_LIMIT_LUX - FLOAT_TOLERANCE` uygulandı.
4. **Sıfır Baz Bölme Koruması (`DEF-05`):** Tamamen aydınlık akşam verisinde `0/0 = NaN` riski `baseline_energy_kwh <= FLOAT_TOLERANCE` denetimiyle giderildi.

---

## 7. Sonuç

Grup 6 tarafından geliştirilen **Smart Street Lighting Controller**, haftalık rol rotasyonu, modüler C99 mühendisliği ve kapsamlı doğrulama disiplini ile tüm şartname gereksinimlerini eksiksiz karşılamaktadır. Örnek caddede akşam saatleri boyunca **%39.57** enerji tasarrufu sağlanabildiği nicel olarak gösterilmiştir.
