# Contribution Record & Final Submission Checklist (Katkı Kaydı ve Final Kontrol Listesi)

**Proje:** P6 – Smart Street Lighting Controller  
**Grup:** Grup 6 (2 EEE + 1 CENG)  
**Dönem:** Hafta 8 – Hafta 14

---

## 1. Hafta Bazlı Rol ve Katkı Kaydı (Hafta 8–14)

| Hafta | Batın Berk Fırat (`220444047`, CENG) | Muhammet Taha Şahin (`210441033`, EEE) | Furkan Dinler (`210441042`, EEE) |
| :---: | :--- | :--- | :--- |
| **Hafta 8** | Planlama, mimari & `common.h` taslağı, Git kurulumu | Gereksinim analizi (R1–R8), test verisi planı | Rol rotasyon tablosu, repo yapısı ve dokümantasyon planı |
| **Hafta 9** | **Modül 1 Lideri:** `input.h` sözleşmesi, doğrulama kuralları, kod incelemesi | **Geliştirici + Entegrasyon/Dok.:** `input.c` uygulaması, `Makefile` taslağı, Hafta 9 raporu | **Test & Doğrulama Lideri:** `invalid_records.csv` ve hata test senaryoları |
| **Hafta 10** | **Test & Doğrulama Lideri:** M2 birim/tolerans testleri, el hesapları doğrulaması | **Modül 2 Lideri:** `analysis.h` tasarımı, `0.0001` tolerans & el hesapları | **Geliştirici + Entegrasyon/Dok.:** `analysis.c` uygulaması, `DEF-02` düzeltmesi, Hafta 10 raporu |
| **Hafta 11** | **Geliştirici + Entegrasyon/Dok.:** `control.c`, M1–M2–M3 entegrasyonu, `DEF-04`, Hafta 11 raporu | **Test & Doğrulama Lideri:** `exact_limit.csv` & `motion_levels.csv` sınır testleri | **Modül 3 Lideri:** Karar tablosu, `control.h` sözleşmesi, kod incelemesi |
| **Hafta 12** | **Ortak Lider + Geliştirici:** `report.h/c`, `DEF-05` sıfır baz koruması | **Ortak Lider + Test Lideri:** `sample_input.csv` referans eşleştirme & `bright_evening.csv` testi | **Ortak Lider + Entegrasyon/Dok.:** `main.c` tam entegrasyon, `DEF-06` biçim düzeltmesi, Hafta 12 raporu |
| **Hafta 13** | Uçtan uca test koşumu, 500/501 sınır testleri, `Makefile` & `README.md` | Doğrulama Matrisi (`verification_matrix.md`) & tüm testlerin çapraz kontrolü | Defect Log (`defect_log.md`) kapanışı, Project Freeze & Hafta 13 raporu |
| **Hafta 14** | Final raporu mimari/kod bölümleri, slayt 1/4/6/10, canlı demo | Final raporu analiz/test bölümleri, slayt 2/5/7/12, canlı demo | Final raporu kontrol/sonuç bölümleri, slayt 3/8/9, savunma S&C ve kontrol listesi |

---

## 2. Öğrenci Bazlı Toplam Katkı Yüzdesi Özeti

| Öğrenci | Bölüm / No | Modül Liderliği | Kodlama & Hata Düzeltme | Test & Doğrulama | Dokümantasyon & Sunum | Toplam Katkı (%) |
| :--- | :---: | :--- | :---: | :---: | :---: | :---: |
| **Batın Berk Fırat** | CENG / `220444047` | M1 + M4 (Ortak) | %34 | %33 | %33 | **%33.3** |
| **Muhammet Taha Şahin** | EEE / `210441033` | M2 + M4 (Ortak) | %33 | %34 | %33 | **%33.3** |
| **Furkan Dinler** | EEE / `210441042` | M3 + M4 (Ortak) | %33 | %33 | %34 | **%33.4** |
| **Toplam** | **Grup 6** | **M1–M4 Eksiksiz** | **%100** | **%100** | **%100** | **%100.0** |

*Beyan:* Grup 6'nın tüm üç üyesi tüm haftalarda eşit ve aktif sorumluluk almış, haftalık rol rotasyonuna tam olarak uymuş ve projenin her aşamasını ortaklaşa doğrulamıştır.

---

## 3. Final Teslim Kontrol Listesi (Section 11 Final Submission Checklist)

| # | Zorunlu Teslim Kalemi (Şartname Bölüm 11) | Proje Dosya Yolu | Doğrulama Durumu |
| :---: | :--- | :--- | :---: |
| 1 | Sabit C / H dosyaları (ek `.c`/`.h` dosyası yok) | `common.h`, `input.c`, `input.h`, `analysis.c`, `analysis.h`, `control.c`, `control.h`, `report.c`, `report.h`, `main.c` | **TAMAM** |
| 2 | `Makefile` (`make` ile `street_lighting` derler) | `Makefile` | **TAMAM** |
| 3 | Derleme ve çalıştırma komutlarını içeren `README` | `README.md` | **TAMAM** |
| 4 | Orijinal değiştirilmemiş `sample_input.csv` | `sample_input.csv` | **TAMAM** |
| 5 | En az 4 ekip üretimi CSV test dosyası | `tests/bright_evening.csv`, `tests/exact_limit.csv`, `tests/motion_levels.csv`, `tests/invalid_records.csv` (+ 5 ek hata CSV'si) | **TAMAM** |
| 6 | Verification matrix (Doğrulama matrisi) | `docs/verification_matrix.md` | **TAMAM** |
| 7 | Defect log (Hata günlüğü) | `docs/defect_log.md` | **TAMAM** |
| 8 | Final report (Nihai proje raporu) | `docs/final_report.md` | **TAMAM** |
| 9 | Presentation file (Sunum planı + sözlü savunma S&C) | `docs/presentation_plan.md` | **TAMAM** |
| 10 | Contribution record (Katkı kaydı) | `docs/contribution_record.md` | **TAMAM** |
| 11 | Haftalık kontrol noktası raporları (Hafta 8–13) | `docs/weekly_reports/week08_*.md` … `week13_*.md` | **TAMAM** |
