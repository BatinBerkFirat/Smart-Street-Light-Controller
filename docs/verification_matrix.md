# Verification Matrix (Doğrulama Matrisi)

**Proje:** P6 – Smart Street Lighting Controller (Grup 6)  
**Üyeler:** Batın Berk Fırat (`220444047`), Muhammet Taha Şahin (`210441033`), Furkan Dinler (`210441042`)  
**Derleyici:** GCC 16.2.0 (`-std=c99 -Wall -Wextra -Werror -O2`)  
**Genel Durum:** **18 / 18 PASS (%100)**

| Test ID | Kapsanan Gereksinim / Kural | Kullanılan Girdi / CSV | Beklenen Sonuç | Gerçekleşen Sonuç | Durum |
| :--- | :--- | :--- | :--- | :--- | :---: |
| **VM-01** | **R1** (24+ kayıt okuma, `time,lux,motion_count`) | `sample_input.csv` (28 kayıt) | Çıkış `0`, 28 kayıt doğru okunup raporlanır | Çıkış `0`, 28 veri satırı eksiksiz işlendi | **PASS** |
| **VM-02** | **R1** (Maksimum 500 kayıt kapasitesi) | Dinamik `max_500.csv` (500 kayıt) | Çıkış `0`, 500 kayıt işlenir (`70%=500`, `Smart: 87.500 kWh`) | Çıkış `0`, toplam 508 satır, `Smart: 87.500 kWh`, `Saved: 37.500 kWh (30.00 %)` | **PASS** |
| **VM-03** | **R1** (500 kayıt aşımı koruması) | Dinamik `over_501.csv` (501 kayıt) | Çıkış `1`, `stderr`: `ERROR: invalid record at line 502`, rapor yok | Çıkış `1`, `ERROR: invalid record at line 502`, rapor oluşturulmadı | **PASS** |
| **VM-04** | **R2** (Hatalı saat `25:10` ve satır no takibi) | `tests/invalid_records.csv` | Çıkış `1`, `stderr`: `ERROR: invalid record at line 4`, rapor yok | Çıkış `1`, `ERROR: invalid record at line 4`, rapor oluşturulmadı | **PASS** |
| **VM-05** | **R2** (Noktalı saat `7.30` format reddi) | `tests/invalid_time_dot.csv` | Çıkış `1`, `stderr`: `ERROR: invalid record at line 3`, rapor yok | Çıkış `1`, `ERROR: invalid record at line 3`, rapor oluşturulmadı | **PASS** |
| **VM-06** | **R2** (Negatif `lux` reddi) | `tests/invalid_negative_lux.csv` | Çıkış `1`, `stderr`: `ERROR: invalid record at line 4`, rapor yok | Çıkış `1`, `ERROR: invalid record at line 4`, rapor oluşturulmadı | **PASS** |
| **VM-07** | **R2** (Negatif `motion_count` reddi) | `tests/invalid_negative_motion.csv` | Çıkış `1`, `stderr`: `ERROR: invalid record at line 3`, rapor yok | Çıkış `1`, `ERROR: invalid record at line 3`, rapor oluşturulmadı | **PASS** |
| **VM-08** | **R2** (Tam sayı olmayan `motion_count` `1.5` reddi) | `tests/invalid_decimal_motion.csv` | Çıkış `1`, `stderr`: `ERROR: invalid record at line 3`, rapor yok | Çıkış `1`, `ERROR: invalid record at line 3`, rapor oluşturulmadı | **PASS** |
| **VM-09** | **R3** (`lux >= 50.00` tüm lambalar OFF) | `tests/bright_evening.csv` | `OFF=24, 30%=0, 70%=0, 100%=0`, tüm güçler `0.00` | `OFF=24, 30%=0, 70%=0, 100%=0`, tüm satırlar `0,0.00,0.000` | **PASS** |
| **VM-10** | **R3 + Tolerans (`0.0001`)** (`50.00`, `49.9999`, `49.99`, `49.9998`) | `tests/exact_limit.csv` | `50.00` ve `49.9999` → OFF (12); `49.99` ve `49.9998` → Karanlık (12) | `OFF=12, 30%=4, 70%=4, 100%=4`, `Smart: 2.000 kWh`, `Base: 3.000 kWh` | **PASS** |
| **VM-11** | **R4** (Karanlıkta hareket seviyeleri: `0→30%`, `1–2→70%`, `>=3→100%`) | `tests/motion_levels.csv` | `OFF=0, 30%=6, 70%=8, 100%=10` | `OFF=0, 30%=6, 70%=8, 100%=10` | **PASS** |
| **VM-12** | **R5 & R6** (Güç, 15 dk enerji ve baz %100 hesabı) | `tests/motion_levels.csv` & `sample_input.csv` | `motion_levels`: `Smart 4.350`, `Base 6.000`; `sample`: `Smart 3.475`, `Base 5.750` | `motion_levels`: `4.350 / 6.000 kWh`; `sample`: `3.475 / 5.750 kWh` | **PASS** |
| **VM-13** | **R7** (Tasarruf kWh ve % hesabı) | `sample_input.csv` & `tests/exact_limit.csv` | `sample`: `2.275 kWh (39.57 %)`; `exact_limit`: `1.000 kWh (33.33 %)` | `sample`: `2.275 kWh (39.57 %)`; `exact_limit`: `1.000 kWh (33.33 %)` | **PASS** |
| **VM-14** | **R7** (`Baseline == 0` iken `0.00 %` sıfıra bölme koruması) | `tests/bright_evening.csv` | `Saved energy: 0.000 kWh (0.00 %)` (`NaN` yok) | `Saved energy: 0.000 kWh (0.00 %)` | **PASS** |
| **VM-15** | **R8 + Yuvarlama Kuralı** (Tam format, enerji 3 basamak, diğerleri 2 basamak, ara yuvarlama yok) | `sample_input.csv` & `tests/exact_limit.csv` | Referans çıktı ile satır-satır eşleşme; ara yuvarlama olmadan çıktı biçimleme | Eğitmen referans çıktısıyla %100 karakter eşleşmesi | **PASS** |
| **VM-16** | **Genel Kural** (Açılamayan girdi dosyası) | `tests/does_not_exist.csv` | Çıkış `!= 0`, `stderr` hata mesajı, rapor yok | Çıkış `1`, `ERROR: cannot open input file '...'`, rapor oluşturulmadı | **PASS** |
| **VM-17** | **Genel Kural** (Boş girdi dosyası) | `tests/empty_file.csv` | Çıkış `!= 0`, `stderr`: `ERROR: invalid record at line 1`, rapor yok | Çıkış `1`, `ERROR: invalid record at line 1`, rapor oluşturulmadı | **PASS** |
| **VM-18** | **Genel Kural / CLI & Build** (`Makefile` sıfır uyarı + eksik argüman reddi) | `make` + eksik CLI argümanı | `gcc -Wall -Wextra -Werror` çıkış `0`; eksik argümanda çıkış `1` | Derleme 0 uyarı/0 hata; eksik argümanda `Usage:` mesajı ve çıkış `1` | **PASS** |
