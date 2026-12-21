# Hafta 11 — Modül 3 (Decision and Control) İnceleme Raporu

**Proje:** P6 – Smart Street Lighting Controller (Grup 6)  
**Odak Modül:** Modül 3 — Decision and Control (`control.h`, `control.c`)  
**Kontrol Noktası:** 12. Hafta Başı Modül 3 İncelemesi

---

## 1. Haftalık İlerleme Özeti ve Rol Bazlı Katkı Tablosu

Hafta 11'de Modül 3'ün karar mantığı (`choose_level()`, `control_records()`) tamamlanmış, Modül 2'nin güç/enerji fonksiyonlarıyla (`#include "analysis.h"`) entegre edilmiş ve `exact_limit.csv` ile `motion_levels.csv` sınır değer test setleri üzerinde doğrulanmıştır.

| Öğrenci | Bölüm / No | Hafta 11 Rolü | Tamamlanan Çalışmalar |
| :--- | :--- | :--- | :--- |
| **Furkan Dinler** | EEE / `210441042` | **Modül 3 Lideri** | Karar ağacı ve doğruluk tablosunun tasarımı, `control.h` sözleşmesinin oluşturulması ve kod incelemesi |
| **Batın Berk Fırat** | CENG / `220444047` | **Geliştirici + Entegrasyon & Dokümantasyon** | `control.c` uygulaması, `analysis.h` entegrasyonu, `M1 -> M2 -> M3` kısmi entegrasyon ve Hafta 11 raporu |
| **Muhammet Taha Şahin** | EEE / `210441033` | **Test & Doğrulama Lideri** | `tests/exact_limit.csv` ve `tests/motion_levels.csv` sınır testlerinin tasarımı, beklenen/gözlenen karşılaştırmaları |

---

## 2. Karar Mantığı ve Doğruluk Tablosu (Decision Table)

Modül 3 fonksiyon prototipleri (`control.h`):
```c
int  choose_level(int is_dark, int motion_count);
void control_records(Record records[], int count);
```

### Karar Doğruluk Tablosu (R3 & R4)

| Kural # | `is_dark` (M2 Çıktısı) | `motion_count` | `choose_level()` Çıktısı | `level_pct` | `power_kw` (M2) | `energy_kwh` (M2) | Açıklama |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| **D1** | `0` (Aydınlık) | `0` | `LEVEL_OFF` | `0` | `0.00` | `0.000` | Aydınlıkta lambalar kapalı (R3) |
| **D2** | `0` (Aydınlık) | `1` veya `2` | `LEVEL_OFF` | `0` | `0.00` | `0.000` | Aydınlıkta hareket olsa da OFF (R3) |
| **D3** | `0` (Aydınlık) | `>= 3` | `LEVEL_OFF` | `0` | `0.00` | `0.000` | Aydınlıkta yoğun harekette bile OFF (R3) |
| **D4** | `1` (Karanlık) | `0` | `LEVEL_LOW` | `30` | `0.30` | `0.075` | Karanlık + hareket yok → %30 tasarruf modu (R4) |
| **D5** | `1` (Karanlık) | `1` | `LEVEL_MED` | `70` | `0.70` | `0.175` | Karanlık + düşük hareket (1) → %70 (R4) |
| **D6** | `1` (Karanlık) | `2` | `LEVEL_MED` | `70` | `0.70` | `0.175` | Karanlık + düşük hareket (2) → %70 (R4) |
| **D7** | `1` (Karanlık) | `3` | `LEVEL_HIGH` | `100` | `1.00` | `0.250` | Karanlık + eşik hareket (3) → %100 (R4) |
| **D8** | `1` (Karanlık) | `> 3` (örn. `10`) | `LEVEL_HIGH` | `100` | `1.00` | `0.250` | Karanlık + yoğun hareket → %100 (R4) |

---

## 3. Sınır Değer Testleri (Boundary Tests) Tablosu

### 3.1 `tests/exact_limit.csv` (24 Kayıt — Eşik ve Tolerans Testi)

| Örnek Zaman | `lux` | `motion_count` | Beklenen `is_dark` | Beklenen `Level_pct` | Beklenen `Power_kW` | Beklenen `Energy_kWh` | Gözlenen Sonuç | Durum |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- | :---: |
| `18:00` | `50.00` | `0` | `0` | `0` | `0.00` | `0.000` | `0, 0.00, 0.000` | **PASS** |
| `18:45` | `50.00` | `3` | `0` | `0` | `0.00` | `0.000` | `0, 0.00, 0.000` | **PASS** |
| `20:00` | `49.9999` | `0` | `0` (tolerans) | `0` | `0.00` | `0.000` | `0, 0.00, 0.000` | **PASS** |
| `20:45` | `49.9999` | `4` | `0` (tolerans) | `0` | `0.00` | `0.000` | `0, 0.00, 0.000` | **PASS** |
| `21:00` | `49.99` | `0` | `1` | `30` | `0.30` | `0.075` | `30, 0.30, 0.075` | **PASS** |
| `21:15` | `49.99` | `1` | `1` | `70` | `0.70` | `0.175` | `70, 0.70, 0.175` | **PASS** |
| `21:30` | `49.99` | `2` | `1` | `70` | `0.70` | `0.175` | `70, 0.70, 0.175` | **PASS** |
| `21:45` | `49.99` | `3` | `1` | `100` | `1.00` | `0.250` | `100, 1.00, 0.250` | **PASS** |
| `23:00` | `49.9998` | `0` | `1` (`<49.9999`) | `30` | `0.30` | `0.075` | `30, 0.30, 0.075` | **PASS** |
| `23:45` | `49.9998` | `5` | `1` (`<49.9999`) | `100` | `1.00` | `0.250` | `100, 1.00, 0.250` | **PASS** |

*Özet kontrol:* 12 kayıt OFF, 4 kayıt %30, 4 kayıt %70, 4 kayıt %100 → Akıllı: `2.000 kWh`, Baz: `3.000 kWh`, Tasarruf: `1.000 kWh (33.33 %)`.

### 3.2 `tests/motion_levels.csv` (24 Kayıt — Hareket Seviyeleri Testi)

| Örnek Zaman | `lux` | `motion_count` | Beklenen `Level_pct` | Beklenen `Power_kW` | Beklenen `Energy_kWh` | Gözlenen Sonuç | Durum |
| :---: | :---: | :---: | :---: | :---: | :---: | :--- | :---: |
| `18:00` | `45.00` | `0` | `30` | `0.30` | `0.075` | `30, 0.30, 0.075` | **PASS** |
| `18:15` | `40.00` | `1` | `70` | `0.70` | `0.175` | `70, 0.70, 0.175` | **PASS** |
| `18:30` | `35.00` | `2` | `70` | `0.70` | `0.175` | `70, 0.70, 0.175` | **PASS** |
| `18:45` | `30.00` | `3` | `100` | `1.00` | `0.250` | `100, 1.00, 0.250` | **PASS** |
| `19:00` | `25.00` | `10` | `100` | `1.00` | `0.250` | `100, 1.00, 0.250` | **PASS** |
| `23:45` | `0.00` | `0` | `30` | `0.30` | `0.075` | `30, 0.30, 0.075` | **PASS** |

*Özet kontrol:* `OFF=0, 30%=6, 70%=8, 100%=10` → Akıllı: `4.350 kWh`, Baz: `6.000 kWh`, Tasarruf: `1.650 kWh (27.50 %)`.

---

## 4. M1 → M2 → M3 Kısmi Entegrasyon Durumu ve Güncel Defect Log

### Kısmi Entegrasyon Durumu
- `main.c` üzerinden `read_records()` → `analyse_records()` → `control_records()` zinciri kesintisiz çalışmaktadır.
- `control.c`, M2 fonksiyonlarını doğrudan `#include "analysis.h"` aracılığıyla çağırarak formül tekrarını engellemiş ve şartname Bölüm 6'daki başlık kuralına uymuştur.
- Bir sonraki aşamada (Hafta 12) `write_report()` (M4) entegre edilerek uçtan uca dosya çıktısı tamamlanacaktır.

### Güncel Defect Log (Hafta 11 Sonu)

| Hata ID | Modül | Açıklama | Kök Neden | Çözüm | Durum |
| :--- | :---: | :--- | :--- | :--- | :---: |
| **DEF-01** | M1 | CRLF satır sonu başlık reddi | `\r` temizlenmemişti | `strip_line_ending()` güncellendi | **CLOSED** |
| **DEF-02** | M1 | Ondalıklı `motion_count` kısmi okuma | `sscanf("%d")` artık karakterleri atladı | `isdigit()` + `strtol()` tam eşleşme eklendi | **CLOSED** |
| **DEF-03** | M2 | `lux = 49.9999` tolerans ihlali | `0.0001` tolerans eksikti | `DARK_LIMIT_LUX - FLOAT_TOLERANCE` kullanıldı | **CLOSED** |
| **DEF-04** | M3 | `control_records()` içinde güç/enerji formülünün yinelenmesi | `analysis.h` dâhil edilmeden doğrudan çarpım yapılmıştı | `control.c` içine `#include "analysis.h"` eklenerek `level_to_power()` ve `power_to_energy()` çağrıldı | **CLOSED** |
