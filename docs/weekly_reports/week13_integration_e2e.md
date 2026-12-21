# Hafta 13 — Uçtan Uca (End-to-End) Entegrasyon ve Proje Dondurma Raporu

**Proje:** P6 – Smart Street Lighting Controller (Grup 6: Batın Berk Fırat, Muhammet Taha Şahin, Furkan Dinler)  
**Odak:** Tam Entegrasyon, Uçtan Uca Testler, Doğrulama Matrisi, Defect Log Kapanışı ve Project Freeze

---

## 1. Derleme Doğrulaması (`Makefile`)

Proje, GCC 16.2.0 (`MinGW-W64 x86_64-ucrt-posix-seh`) ve GNU Make 4.4.1 kullanılarak `-std=c99 -Wall -Wextra -Werror -O2` bayraklarıyla sıfır hata ve sıfır uyarı ile derlenmiştir:

```text
gcc -std=c99 -Wall -Wextra -Werror -O2 -c main.c -o main.o
gcc -std=c99 -Wall -Wextra -Werror -O2 -c input.c -o input.o
gcc -std=c99 -Wall -Wextra -Werror -O2 -c analysis.c -o analysis.o
gcc -std=c99 -Wall -Wextra -Werror -O2 -c control.c -o control.o
gcc -std=c99 -Wall -Wextra -Werror -O2 -c report.c -o report.o
gcc -std=c99 -Wall -Wextra -Werror -O2 -o street_lighting main.o input.o analysis.o control.o report.o
```

---

## 2. Uçtan Uca (End-to-End) Test Sonuçları

### 2.1 Ana Test Setleri (`sample_input.csv` + 4 Zorunlu Ek CSV)

| Test Senaryosu | Komut | Çıkış Kodu | `stderr` | Üretilen Özet / Çıktı | Durum |
| :--- | :--- | :---: | :--- | :--- | :---: |
| **Referans Senaryo** | `./street_lighting sample_input.csv out_sample.txt` | `0` | *(boş)* | `Smart: 3.475 kWh`, `Baseline: 5.750 kWh`, `Saved: 2.275 kWh (39.57 %)`, `OFF=5, 30%=10, 70%=7, 100%=6` | **PASS** |
| **Aydınlık Akşam** | `./street_lighting tests/bright_evening.csv out_bright.txt` | `0` | *(boş)* | `Smart: 0.000 kWh`, `Baseline: 0.000 kWh`, `Saved: 0.000 kWh (0.00 %)`, `OFF=24, 30%=0, 70%=0, 100%=0` | **PASS** |
| **Tam Sınır & Tolerans** | `./street_lighting tests/exact_limit.csv out_exact.txt` | `0` | *(boş)* | `Smart: 2.000 kWh`, `Baseline: 3.000 kWh`, `Saved: 1.000 kWh (33.33 %)`, `OFF=12, 30%=4, 70%=4, 100%=4` | **PASS** |
| **Hareket Seviyeleri** | `./street_lighting tests/motion_levels.csv out_motion.txt` | `0` | *(boş)* | `Smart: 4.350 kWh`, `Baseline: 6.000 kWh`, `Saved: 1.650 kWh (27.50 %)`, `OFF=0, 30%=6, 70%=8, 100%=10` | **PASS** |
| **Geçersiz Kayıtlar** | `./street_lighting tests/invalid_records.csv out_inv.txt` | `1` | `ERROR: invalid record at line 4` | Rapor dosyası oluşturulmadı (`OUT_CREATED=False`) | **PASS** |

### 2.2 Ek Hata, Kapasite ve CLI Sınır Testleri

| Test Senaryosu | Girdi | Çıkış Kodu | `stderr` | Çıktı Dosyası | Durum |
| :--- | :--- | :---: | :--- | :---: | :---: |
| **Noktalı Saat (`7.30`)** | `tests/invalid_time_dot.csv` | `1` | `ERROR: invalid record at line 3` | Oluşturulmadı | **PASS** |
| **Negatif Lux (`-0.5`)** | `tests/invalid_negative_lux.csv` | `1` | `ERROR: invalid record at line 4` | Oluşturulmadı | **PASS** |
| **Negatif Hareket (`-2`)** | `tests/invalid_negative_motion.csv` | `1` | `ERROR: invalid record at line 3` | Oluşturulmadı | **PASS** |
| **Ondalıklı Hareket (`1.5`)** | `tests/invalid_decimal_motion.csv` | `1` | `ERROR: invalid record at line 3` | Oluşturulmadı | **PASS** |
| **Boş Dosya** | `tests/empty_file.csv` | `1` | `ERROR: invalid record at line 1` | Oluşturulmadı | **PASS** |
| **Olmayan Dosya** | `tests/does_not_exist.csv` | `1` | `ERROR: cannot open input file 'tests\does_not_exist.csv'` | Oluşturulmadı | **PASS** |
| **Eksik CLI Argümanı** | `only_one_arg.csv` | `1` | `Usage: ... <input.csv> <output.txt>` | Oluşturulmadı | **PASS** |
| **500 Kayıt (Maksimum)** | Dinamik `max_500.csv` | `0` | *(boş)* | 508 satır (`Smart: 87.500`, `Base: 125.000`, `Saved: 37.500 (30.00 %)`) | **PASS** |
| **501 Kayıt (Aşım)** | Dinamik `over_501.csv` | `1` | `ERROR: invalid record at line 502` | Oluşturulmadı | **PASS** |

---

## 3. Project Freeze Durumu

- Tüm sabit kaynak dosyaları (`common.h`, `input.c/h`, `analysis.c/h`, `control.c/h`, `report.c/h`, `main.c`, `Makefile`) dondurulmuştur.
- Tüm 6 kayıtlı hata (`DEF-01`–`DEF-06`) kapatılmıştır (0 açık hata).
- Ayrıntılı dokümanlar:
  - Doğrulama Matrisi: `docs/verification_matrix.md`
  - Nihai Hata Günlüğü: `docs/defect_log.md`
  - Kullanım Kılavuzu: `README.md`
