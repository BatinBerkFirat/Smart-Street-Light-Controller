# Hafta 12 — Modül 4 (Monitoring and Output) İnceleme Raporu

**Proje:** P6 – Smart Street Lighting Controller (Grup 6)  
**Odak Modül:** Modül 4 — Monitoring and Output (`report.h`, `report.c`)  
**Kontrol Noktası:** 13. Hafta Başı Modül 4 İncelemesi

---

## 1. Haftalık İlerleme Özeti ve Ortak Liderlik Katkı Tablosu

Modül 4, proje şartnamesi gereği üç öğrencinin ortak liderliğinde geliştirilmiştir. Hafta 12'de enerji toplama, sıfır baz korumalı tasarruf yüzdesi hesabı (R7), seviye sayımları ve referans biçimle birebir uyumlu rapor üretimi (R8) tamamlanarak doğrulanmıştır.

| Öğrenci | Bölüm / No | Hafta 12 Rolü | Tamamlanan Çalışmalar |
| :--- | :--- | :--- | :--- |
| **Batın Berk Fırat** | CENG / `220444047` | **Ortak Lider + Geliştirici** | `report.h` ve `report.c` (`compute_summary()`, `write_report()`) uygulaması, sıfır baz koruması (`DEF-05`) ve dosya yazma hata denetimi |
| **Muhammet Taha Şahin** | EEE / `210441033` | **Ortak Lider + Test & Doğrulama Lideri** | `sample_input.csv` referans çıktı doğrulaması, `bright_evening.csv` sıfıra bölme testi ve ondalık hassasiyet (3/2 basamak) denetimi |
| **Furkan Dinler** | EEE / `210441042` | **Ortak Lider + Entegrasyon & Dokümantasyon** | `main.c` tam 4-modül boru hattı entegrasyonu, `DEF-06` biçim hizalaması ve Hafta 12 inceleme raporu |

---

## 2. Çıktı Formatı Doğrulama Bölümü (`sample_input.csv` Karşılaştırması)

`./street_lighting sample_input.csv output.txt` komutu çalıştırılmış ve üretilen çıktı, proje şartnamesi Bölüm 9'da verilen eğitmen referans çıktısıyla karakter bazında karşılaştırılmıştır.

### 2.1 Üretilen Çıktı (Başlangıç, Bitiş ve SUMMARY)

```text
SMART STREET LIGHTING REPORT
Full lamp power: 1.00 kW, step: 15 min, dark limit: 50.00 lux
Time,Lux,Motion,Level_pct,Power_kW,Energy_kWh
17:00,320.00,4,0,0.00,0.000
17:15,210.00,5,0,0.00,0.000
...
23:30,2.00,4,100,1.00,0.250
23:45,2.00,0,30,0.30,0.075
SUMMARY
Smart energy: 3.475 kWh
Baseline energy: 5.750 kWh
Saved energy: 2.275 kWh (39.57 %)
Level counts: OFF=5, 30%=10, 70%=7, 100%=6
```

### 2.2 Referans Değerlerle Birebir Karşılaştırma Tablosu

| Çıktı Alanı | Eğitmen Referansı | Program Çıktısı | Eşleşme Durumu |
| :--- | :--- | :--- | :---: |
| **Rapor Başlık Satırı 1** | `SMART STREET LIGHTING REPORT` | `SMART STREET LIGHTING REPORT` | **EXACT MATCH** |
| **Rapor Başlık Satırı 2** | `Full lamp power: 1.00 kW, step: 15 min, dark limit: 50.00 lux` | `Full lamp power: 1.00 kW, step: 15 min, dark limit: 50.00 lux` | **EXACT MATCH** |
| **Sütun Başlıkları** | `Time,Lux,Motion,Level_pct,Power_kW,Energy_kWh` | `Time,Lux,Motion,Level_pct,Power_kW,Energy_kWh` | **EXACT MATCH** |
| **İlk 2 Veri Satırı** | `17:00,320.00,4,0,0.00,0.000` / `17:15,210.00,5,0,0.00,0.000` | `17:00,320.00,4,0,0.00,0.000` / `17:15,210.00,5,0,0.00,0.000` | **EXACT MATCH** |
| **Smart energy** | `3.475 kWh` | `3.475 kWh` | **EXACT MATCH** |
| **Baseline energy** | `5.750 kWh` | `5.750 kWh` | **EXACT MATCH** |
| **Saved energy** | `2.275 kWh (39.57 %)` | `2.275 kWh (39.57 %)` | **EXACT MATCH** |
| **Level counts** | `OFF=5, 30%=10, 70%=7, 100%=6` | `OFF=5, 30%=10, 70%=7, 100%=6` | **EXACT MATCH** |

---

## 3. Özel Durum Testleri

### 3.1 Sıfır Baz Enerji Testi (`tests/bright_evening.csv`)
Tüm 24 kaydın `lux >= 50.00` (50.00–350.00 lux) olduğu `bright_evening.csv` dosyası ile program çalıştırılmıştır:
- **Gözlenen Özet:**
  ```text
  SUMMARY
  Smart energy: 0.000 kWh
  Baseline energy: 0.000 kWh
  Saved energy: 0.000 kWh (0.00 %)
  Level counts: OFF=24, 30%=0, 70%=0, 100%=0
  ```
- **Doğrulama:** `baseline_energy_kwh <= FLOAT_TOLERANCE` koşulu sayesinde sıfıra bölme (`0.0 / 0.0` → `NaN`) oluşmamış, şartname R7 gereği tam olarak `0.00 %` yazdırılmıştır.

### 3.2 Ondalık Hassasiyet Kontrolü (Genel Kural)
| Değer Türü | Gereken Basamak | `fprintf` Biçimi | Doğrulanan Örnek | Durum |
| :--- | :---: | :---: | :--- | :---: |
| **Enerji değerleri (`Energy_kWh`, Smart, Baseline, Saved)** | **3 ondalık** | `%.3f` | `0.075`, `0.175`, `0.250`, `3.475 kWh`, `5.750 kWh`, `2.275 kWh` | **PASS** |
| **Aydınlık (`Lux`)** | **2 ondalık** | `%.2f` | `320.00`, `50.00`, `49.99`, `0.00` | **PASS** |
| **Güç (`Power_kW`) ve Tasarruf Yüzdesi (`%`)** | **2 ondalık** | `%.2f` | `1.00`, `0.70`, `0.30`, `0.00`, `39.57 %`, `33.33 %`, `0.00 %` | **PASS** |
| **Ara Yuvarlama Yokluğu** | Tam `double` | Yalnızca yazdırmada | `exact_limit.csv` içinde `49.9998` değeri hesapta karanlık (`< 49.9999`) kalır, yalnızca çıktı anında `50.00` yazdırılır | **PASS** |

---

## 4. Güncel Defect Log (Hafta 12 Sonu)

| Hata ID | Modül | Açıklama | Kök Neden | Çözüm | Durum |
| :--- | :---: | :--- | :--- | :--- | :---: |
| **DEF-01** | M1 | CRLF satır sonu başlık reddi | `\r` temizlenmemişti | `strip_line_ending()` güncellendi | **CLOSED** |
| **DEF-02** | M1 | Ondalıklı `motion_count` kısmi okuma | `sscanf("%d")` artık karakterleri atladı | `isdigit()` + `strtol()` tam eşleşme | **CLOSED** |
| **DEF-03** | M2 | `lux = 49.9999` tolerans ihlali | `0.0001` tolerans eksikti | `DARK_LIMIT_LUX - FLOAT_TOLERANCE` kullanıldı | **CLOSED** |
| **DEF-04** | M3 | Güç/enerji formül tekrarı | `analysis.h` dâhil edilmemişti | `#include "analysis.h"` eklendi | **CLOSED** |
| **DEF-05** | M4 | `bright_evening.csv` dosyasında `Saved percent` için `NaN` çıkması | `Baseline == 0` için sıfıra bölme kontrolü eksikti | `baseline_energy_kwh <= FLOAT_TOLERANCE` kontrolü ile `0.0` atandı | **CLOSED** |
| **DEF-06** | M4 | Özet satırında `(39.57%)` ile referans `(39.57 %)` boşluk farkı | `fprintf` biçim dizesinde `%` öncesi boşluk unutulmuştu | `(%.2f %%)` olarak düzeltildi | **CLOSED** |
