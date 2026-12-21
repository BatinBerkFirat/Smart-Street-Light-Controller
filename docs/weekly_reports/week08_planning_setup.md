# Hafta 8 — Planlama ve Kurulum Raporu (Week 8 Planning & Setup Report)

**Proje:** P6 – Smart Street Lighting Controller (`./street_lighting input.csv output.txt`)  
**Grup:** Grup 6 (2 EEE + 1 CENG)  
**Üyeler:**
- **Batın Berk Fırat** (CENG, `220444047`) — Modül 1 Lideri (`input.c`, `input.h`)
- **Muhammet Taha Şahin** (EEE, `210441033`) — Modül 2 Lideri (`analysis.c`, `analysis.h`)
- **Furkan Dinler** (EEE, `210441042`) — Modül 3 Lideri (`control.c`, `control.h`)
- **Ortak Sorumluluk:** Modül 4 (`report.c`, `report.h`), `common.h`, `main.c`, `Makefile`

**Kontrol Noktası:** 9. Hafta Başı Planlama ve Kurulum İncelemesi  
**Hedef Dil ve Araçlar:** ISO C99 (`gcc -std=c99 -Wall -Wextra -Werror`), GNU `make`, Git (tamamen ücretsiz ve açık kaynak araçlar).

---

## 1. Ekip Rolleri ve Haftalık Rotasyon Tablosu (9–12. Haftalar)

3 kişilik ekip yapısında, proje şartnamesi Bölüm 7 gereğince her hafta bir üye iki rolü (Geliştirici + Entegrasyon & Dokümantasyon) eşzamanlı üstlenmekte ve roller haftalık olarak rotasyona tabi tutulmaktadır.

| Hafta | Odak Modül | Modül Lideri (Module Leader) | Geliştirici (Developer) | Test & Doğrulama Lideri (Test & Verification Lead) | Entegrasyon & Dokümantasyon Lideri (Integration & Documentation Lead) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Hafta 9** | **M1** – Input & Data Processing (`input.c/h`) | Batın Berk Fırat (`220444047`) | Muhammet Taha Şahin (`210441033`) | Furkan Dinler (`210441042`) | Muhammet Taha Şahin (`210441033`) |
| **Hafta 10** | **M2** – Engineering Analysis (`analysis.c/h`) | Muhammet Taha Şahin (`210441033`) | Furkan Dinler (`210441042`) | Batın Berk Fırat (`220444047`) | Furkan Dinler (`210441042`) |
| **Hafta 11** | **M3** – Decision & Control (`control.c/h`) | Furkan Dinler (`210441042`) | Batın Berk Fırat (`220444047`) | Muhammet Taha Şahin (`210441033`) | Batın Berk Fırat (`220444047`) |
| **Hafta 12** | **M4** – Monitoring & Output (`report.c/h`) | **Ortak Liderlik** (Batın, Taha, Furkan) | Batın Berk Fırat (`220444047`) | Muhammet Taha Şahin (`210441033`) | Furkan Dinler (`210441042`) |

### Rol Tanımları ve Sorumluluklar
- **Modül Lideri:** Modül sözleşmesini (arayüz, ön/son koşul) tasarlar, görev dağılımını koordine eder, kod incelemesi yapar ve haftalık incelemede tasarımı savunur.
- **Geliştirici:** İlgili modülün `.c`/`.h` kaynak kodunu C99 standartlarına ve sabit dosya kurallarına göre uygular.
- **Test & Doğrulama Lideri:** Normal, sınır değer ve geçersiz girdi test senaryolarını hazırlar; beklenen ve gerçekleşen çıktıları karşılaştırır.
- **Entegrasyon & Dokümantasyon Lideri:** Modüller arası arayüz uyumluluğunu, `Makefile` derleme durumunu, Git birleştirmelerini ve haftalık/nihai dokümantasyonu yönetir.

---

## 2. Git Repository ve Dosya Yapısı Planı

Proje şartnamesi Bölüm 6 uyarınca **yalnızca sabit `.c` ve `.h` dosyaları** kullanılacak, hiçbir ek `.c`/`.h` dosyası eklenmeyecek veya yeniden adlandırılmayacaktır.

### Dizin ve Dosya Ağacı

```text
p6-smart-street-lighting/
├── common.h                     # Ortak sabitler, enum ve struct tanımları (Tüm ekip)
├── input.h                      # M1 fonksiyon prototipi: read_records() (Batın)
├── input.c                      # M1 CSV okuma ve doğrulama uygulaması (Batın)
├── analysis.h                   # M2 fonksiyon prototipleri (Taha)
├── analysis.c                   # M2 karanlık, güç, baz enerji hesaplamaları (Taha)
├── control.h                    # M3 fonksiyon prototipleri (Furkan)
├── control.c                    # M3 karartma seviyesi karar mantığı (Furkan)
├── report.h                     # M4 fonksiyon prototipi: write_report() (Tüm ekip)
├── report.c                     # M4 özet hesaplama ve rapor yazımı (Tüm ekip)
├── main.c                       # M1 -> M2 -> M3 -> M4 ana yürütme akışı (Tüm ekip)
├── Makefile                     # `make` ile `street_lighting` derleme kuralları (Tüm ekip)
├── README.md                    # Derleme, çalıştırma ve test kullanım kılavuzu
├── sample_input.csv             # Eğitmen tarafından verilen orijinal test dosyası (değiştirilmez)
├── tests/
│   ├── bright_evening.csv       # Ek test 1: Tüm kayıtlar lux >= 50.00 (tüm lambalar OFF)
│   ├── exact_limit.csv          # Ek test 2: 50.00, 49.9999, 49.99, 49.9998 sınır değerleri
│   ├── motion_levels.csv        # Ek test 3: Karanlıkta motion_count = 0, 1, 2, 3, 10
│   └── invalid_records.csv      # Ek test 4: Hatalı saat, negatif lux, negatif motion_count
└── docs/
    ├── verification_matrix.md   # R1–R8 ve genel kurallar doğrulama matrisi
    ├── defect_log.md            # Hafta 8–13 hata günlüğü
    ├── final_report.md          # Nihai proje raporu
    ├── presentation_plan.md     # Sunum slayt planı ve sözlü savunma hazırlığı
    ├── contribution_record.md   # Hafta 8–14 ekip katkı kaydı
    └── weekly_reports/          # Haftalık (Hafta 8–13) kontrol noktası raporları
```

### Git Dal (Branch) ve Entegrasyon Politikası
- `main`: Yalnızca `make` ile uyarısız (`-Wall -Wextra -Werror`) derlenen ve testlerden geçen kararlı sürümler.
- Özellik dalları: `feat/m1-input`, `feat/m2-analysis`, `feat/m3-control`, `feat/m4-report`, `docs/reports`.
- Her birleştirme (merge) öncesinde Test Lideri ve Entegrasyon Lideri tarafından en az 1 kod incelemesi (review) yapılır.

---

## 3. Modül Mimarisi ve Veri Akış Planı

Sistem boru hattı (pipeline) mimarisinde tasarlanmıştır. `main.c` dört modülü kesin sırayla çağırır: **M1 → M2 → M3 → M4**. Her `.h` dosyası yalnızca kendi modülünün prototiplerini içerir; başka modülden fonksiyon kullanan `.c` dosyası ilgili `.h` dosyasını dâhil eder (`control.c` → `#include "analysis.h"`).

```text
[input.csv]
    │
    ▼  M1: read_records(filename, records, MAX_RECORDS, &count)
[Record records[MAX_RECORDS]]  (time, lux, motion_count doğrulanmış ham veri)
    │
    ▼  M2: analyse_records(records, count)
[Record records[]]             (+ is_dark, baseline_power_kw, baseline_energy_kwh)
    │
    ▼  M3: control_records(records, count)  [calls choose_level, level_to_power, power_to_energy]
[Record records[]]             (+ level_pct, power_kw, energy_kwh)
    │
    ▼  M4: write_report(output_file, records, count)
[output.txt]                   (Rapor başlığı + satır kayıtları + SUMMARY)
```

### Ortak Veri Yapıları (`common.h`)

| Yapı / Sabit | Tanım | Açıklama |
| :--- | :--- | :--- |
| `MIN_RECORDS` / `MAX_RECORDS` | `24` / `500` | R1 kapsamındaki minimum hedef ve maksimum dizi kapasitesi |
| `FULL_LAMP_POWER_KW` | `1.00` | Tam lamba gücü (kW) |
| `STEP_MINUTES` / `TIME_STEP_HOURS` | `15` / `0.25` | Kayıt zaman adımı (15 dk = 0.25 saat) |
| `DARK_LIMIT_LUX` / `FLOAT_TOLERANCE` | `50.00` / `0.0001` | Karanlık eşiği ve ondalık karşılaştırma toleransı |
| `enum LampLevel` | `LEVEL_OFF=0`, `LEVEL_LOW=30`, `LEVEL_MED=70`, `LEVEL_HIGH=100` | Geçerli karartma yüzdeleri |
| `struct Record` | `time[6]`, `lux`, `motion_count`, `is_dark`, `baseline_power_kw`, `baseline_energy_kwh`, `level_pct`, `power_kw`, `energy_kwh` | Tek bir 15 dakikalık ölçüm ve hesaplama kaydı |
| `struct Summary` | `smart_energy_kwh`, `baseline_energy_kwh`, `saved_energy_kwh`, `saved_percent`, `count_off`, `count_30`, `count_70`, `count_100` | Rapor özet istatistikleri |

### Modül Arayüz Özeti

| Modül | Başlık Dosyası | Fonksiyon Prototipi | Girdi / Çıktı |
| :--- | :--- | :--- | :--- |
| **M1** | `input.h` | `int read_records(const char *filename, Record records[], int max_records, int *record_count);` | CSV okur ve doğrular; başarılıysa `0`, hatada `stderr` mesajı yazıp `!= 0` döner. |
| **M2** | `analysis.h` | `double level_to_power(int level_pct);` | Seviyeyi (`0..100`) güce (kW) çevirir. |
| **M2** | `analysis.h` | `double power_to_energy(double power_kw);` | Gücü (kW) 15 dakikalık enerjiye (kWh) çevirir. |
| **M2** | `analysis.h` | `void analyse_records(Record records[], int count);` | Her kayıt için `is_dark` ve baz güç/enerji değerlerini hesaplar. |
| **M3** | `control.h` | `int choose_level(int is_dark, int motion_count);` | Karanlık ve hareket sayısına göre `0, 30, 70, 100` döner. |
| **M3** | `control.h` | `void control_records(Record records[], int count);` | Her kayıt için `level_pct`, akıllı `power_kw` ve `energy_kwh` değerlerini doldurur. |
| **M4** | `report.h` | `int write_report(const char *filename, const Record records[], int count);` | Enerjileri toplar, tasarrufu hesaplar ve `output.txt` dosyasını üretir. |

---

## 4. Gereksinim Haritalama Tablosu (Requirements Traceability Matrix – Plan)

| Gereksinim ID | Gereksinim Özeti | Sorumlu Modül | Dosya(lar) | Fonksiyon(lar) |
| :--- | :--- | :--- | :--- | :--- |
| **R1** | `time,lux,motion_count` formatında en az 24, en fazla 500 CSV kaydı okuma | M1 | `common.h`, `input.h`, `input.c` | `read_records()` |
| **R2** | Geçersiz `HH:MM` saat, negatif `lux` veya negatif/tam sayı olmayan `motion_count` reddi ve `ERROR: invalid record at line N` | M1 | `input.c`, `main.c` | `read_records()`, `parse_csv_line()`, `is_valid_time()`, `parse_lux()`, `parse_motion_count()` |
| **R3** | `lux < 50.00` (tolerans `0.0001` ile `lux < 50.00 - 0.0001`) karanlık, aksi halde aydınlık (OFF, %0) | M2 & M3 | `analysis.c`, `control.c`, `common.h` | `analyse_records()`, `choose_level()` |
| **R4** | Karanlıkta hareket sayısına göre seviye seçimi (`>=3`→%100, `1–2`→%70, `0`→%30) | M3 | `control.h`, `control.c` | `choose_level()`, `control_records()` |
| **R5** | Lamba gücü `1.00 * level / 100` kW; 15 dk enerji `power * 0.25` kWh (ara yuvarlama yok) | M2 & M3 | `analysis.h`, `analysis.c`, `control.c` | `level_to_power()`, `power_to_energy()`, `control_records()` |
| **R6** | Baz sistem: Karanlık olan her kayıtta %100 güç (`1.00 kW`, `0.250 kWh`), aydınlıkta `0.00 kW` | M2 | `analysis.c` | `analyse_records()` |
| **R7** | `Saved = Baseline - Smart`; `Saved % = (Saved / Baseline) * 100`; `Baseline == 0` ise `0.00 %` | M4 | `report.c` | `compute_summary()`, `write_report()` |
| **R8** | Kayıt başına bir satır + `SUMMARY` (Smart, Baseline, Saved kWh & %, seviye sayımları; enerji 3, diğerleri 2 ondalık) | M4 | `report.h`, `report.c` | `write_report()` |

---

## 5. Test Verisi Planı (Test Data Plan)

Orijinal `sample_input.csv` dosyasına ek olarak en az 4 ekip üretimi CSV dosyası planlanmıştır:

| Dosya Adı | Kayıt Sayısı | Test Amacı ve Kapsanan Gereksinimler | Beklenen Çıktı / Davranış |
| :--- | :---: | :--- | :--- |
| `sample_input.csv` | 28 | Eğitmen referans veri seti; karma aydınlık/karanlık ve tüm seviye dağılımları (R1–R8) | Çıkış kodu `0`; `Smart: 3.475 kWh`, `Baseline: 5.750 kWh`, `Saved: 2.275 kWh (39.57 %)`, `OFF=5, 30%=10, 70%=7, 100%=6` |
| `tests/bright_evening.csv` | 24 | Tüm kayıtlar `lux >= 50.00` (50.00–350.00 arası, farklı `motion_count` değerleri); R3 + R7 sıfıra bölme koruması | Çıkış kodu `0`; Tüm lambalar OFF (`OFF=24, 30%=0, 70%=0, 100%=0`), `Smart: 0.000 kWh`, `Baseline: 0.000 kWh`, `Saved: 0.000 kWh (0.00 %)` |
| `tests/exact_limit.csv` | 24 | Eşik ve tolerans sınır testi: `lux = 50.00` (8 kayıt), `49.9999` (4 kayıt), `49.99` (8 kayıt), `49.9998` (4 kayıt) | Çıkış kodu `0`; `50.00` ve `49.9999` → OFF (12 kayıt); `49.99` ve `49.9998` → Karanlık (12 kayıt). `Smart: 2.000 kWh`, `Baseline: 3.000 kWh`, `Saved: 1.000 kWh (33.33 %)`, `OFF=12, 30%=4, 70%=4, 100%=4` |
| `tests/motion_levels.csv` | 24 | Tüm kayıtlar karanlık (`0.0–45.0 lux`); `motion_count = 0, 1, 2, 3, 10` dağılımı (R4, R5, R6) | Çıkış kodu `0`; `OFF=0, 30%=6, 70%=8, 100%=10`, `Smart: 4.350 kWh`, `Baseline: 6.000 kWh`, `Saved: 1.650 kWh (27.50 %)` |
| `tests/invalid_records.csv` | 6 (hatalı) | Hatalı girdi reddi: satır 4'te `25:10`, devamında `7.30`, negatif `lux` (`-5.0`) ve negatif `motion_count` (`-1`) (R2) | Çıkış kodu `!= 0` (`1`); `stderr`: `ERROR: invalid record at line 4`; rapor dosyası oluşturulmaz |

Ek olarak Modül 1 doğrulaması için noktalı saat (`invalid_time_dot.csv`), negatif lux (`invalid_negative_lux.csv`), negatif hareket (`invalid_negative_motion.csv`), ondalıklı hareket (`invalid_decimal_motion.csv`), boş dosya (`empty_file.csv`) ve 500/501 kayıt sınır testleri ayrıca koşulacaktır.
