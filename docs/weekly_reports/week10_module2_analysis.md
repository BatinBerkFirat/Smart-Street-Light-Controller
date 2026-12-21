# Hafta 10 — Modül 2 (Engineering Analysis) İnceleme Raporu

**Proje:** P6 – Smart Street Lighting Controller (Grup 6)  
**Odak Modül:** Modül 2 — Engineering Analysis (`analysis.h`, `analysis.c`)  
**Kontrol Noktası:** 11. Hafta Başı Modül 2 İncelemesi

---

## 1. Haftalık İlerleme Özeti ve Rol Bazlı Katkı Tablosu

Hafta 10'da Modül 1'den kalan `DEF-02` hatası (ondalıklı `motion_count` reddi) kapatılmış; ardından Modül 2 kapsamında karanlık tespiti (R3 + `0.0001` tolerans), güç ve 15 dakikalık enerji dönüşüm fonksiyonları (R5) ile baz sistem enerji hesabı (R6) eksiksiz uygulanarak el hesaplamalarıyla doğrulanmıştır.

| Öğrenci | Bölüm / No | Hafta 10 Rolü | Tamamlanan Çalışmalar |
| :--- | :--- | :--- | :--- |
| **Muhammet Taha Şahin** | EEE / `210441033` | **Modül 2 Lideri** | `analysis.h` arayüzünün tasarımı, `0.0001` toleranslı karanlık eşiği formülasyonu, el hesaplamalarının hazırlanması ve M2 kod incelemesi |
| **Furkan Dinler** | EEE / `210441042` | **Geliştirici + Entegrasyon & Dokümantasyon** | `analysis.c` (`level_to_power`, `power_to_energy`, `analyse_records`) implementasyonu, `DEF-02` düzeltmesinin M1'e entegrasyonu, `Makefile` güncellemesi ve Hafta 10 raporu |
| **Batın Berk Fırat** | CENG / `220444047` | **Test & Doğrulama Lideri** | M2 birim/sınır testlerinin hazırlanması (`50.00`, `49.9999`, `49.99`, `0.00`), IEEE-754 kayan nokta doğrulaması ve el hesaplarıyla karşılaştırma |

---

## 2. Modül 2 Sözleşmesi (`analysis.h`) ve Tolerans Mantığı

### 2.1 Fonksiyon Prototipleri

```c
double level_to_power(int level_pct);
double power_to_energy(double power_kw);
void   analyse_records(Record records[], int count);
```

### 2.2 Mühendislik Formülleri ve `0.0001` Tolerans Uygulaması

- **Karanlık Tespiti (R3 + Genel Kural):**
  - Eşik: `DARK_LIMIT_LUX = 50.00`, tolerans: `FLOAT_TOLERANCE = 0.0001`.
  - Aydınlık koşulu:
    $$\text{lux} \ge 50.00 - 0.0001 = 49.9999 \implies \text{is\_dark} = 0\text{ (Aydınlık, OFF)}$$
  - Karanlık koşulu:
    $$\text{lux} < 50.00 - 0.0001 \implies \text{is\_dark} = 1\text{ (Karanlık)}$$
  - Kayan nokta gösterimi (IEEE-754 `double`) nedeniyle hesaplanmış veya okunan `50.00` eşiğine çok yakın değerlerde (`49.9999`) istenmeyen karanlık tetiklenmesini önlemek amacıyla şartname gereği `0.0001` tolerans uygulanır.
- **Güç Hesabı (R5):**
  $$P\,(\text{kW}) = 1.00 \times \frac{\text{level\_pct}}{100.0}$$
- **Enerji Hesabı (R5):** Her kayıt 15 dakika ($\Delta t = 15/60 = 0.25\text{ h}$) olduğundan:
  $$E\,(\text{kWh}) = P\,(\text{kW}) \times 0.25$$
- **Baz Sistem (R6):** Karanlık olan her kayıtta baz sistem %100 güçte çalışır ($P_{\text{base}} = 1.00\text{ kW}$, $E_{\text{base}} = 0.250\text{ kWh}$); aydınlıkta $0.00\text{ kW}$ ve $0.000\text{ kWh}$ tüketir.
- **Yuvarlama Kuralı:** Modül 2 içinde hiçbir ara yuvarlama yapılmaz; tüm değerler tam `double` hassasiyetinde saklanır.

---

## 3. El Hesaplamaları (Hand Calculations) Tablosu

Aşağıdaki 6 senaryo, tüm seviye kombinasyonlarını (`0%`, `30%`, `70%`, `100%`) ve kritik `lux` değerlerini (`320.00`, `50.00`, `49.9999`, `49.99`, `12.50`, `0.00`) adım adım doğrulamaktadır:

| Senaryo | `lux` | `motion` | Karşılaştırma (`lux >= 49.9999`) | `is_dark` | Seviye (`%`) | Akıllı Güç $P = 1.00 \times \frac{L}{100}$ | Akıllı Enerji $E = P \times 0.25$ | Baz Güç $P_{\text{base}}$ | Baz Enerji $E_{\text{base}}$ |
| :---: | :---: | :---: | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **S1** | `320.00` | `4` | `320.00 >= 49.9999` (Doğru) | `0` (Aydınlık) | `0%` | `1.00 * 0/100 = 0.00 kW` | `0.00 * 0.25 = 0.000 kWh` | `0.00 kW` | `0.000 kWh` |
| **S2** | `50.00` | `3` | `50.00 >= 49.9999` (Doğru) | `0` (Aydınlık) | `0%` | `1.00 * 0/100 = 0.00 kW` | `0.00 * 0.25 = 0.000 kWh` | `0.00 kW` | `0.000 kWh` |
| **S3** | `49.9999` | `2` | `49.9999 >= 49.9999` (Doğru, tolerans) | `0` (Aydınlık) | `0%` | `1.00 * 0/100 = 0.00 kW` | `0.00 * 0.25 = 0.000 kWh` | `0.00 kW` | `0.000 kWh` |
| **S4** | `49.99` | `0` | `49.99 >= 49.9999` (Yanlış) | `1` (Karanlık) | `30%` | `1.00 * 30/100 = 0.30 kW` | `0.30 * 0.25 = 0.075 kWh` | `1.00 kW` | `0.250 kWh` |
| **S5** | `12.50` | `2` | `12.50 >= 49.9999` (Yanlış) | `1` (Karanlık) | `70%` | `1.00 * 70/100 = 0.70 kW` | `0.70 * 0.25 = 0.175 kWh` | `1.00 kW` | `0.250 kWh` |
| **S6** | `0.00` | `5` | `0.00 >= 49.9999` (Yanlış) | `1` (Karanlık) | `100%` | `1.00 * 100/100 = 1.00 kW` | `1.00 * 0.25 = 0.250 kWh` | `1.00 kW` | `0.250 kWh` |

---

## 4. Modül 2 Birim Testleri ve Beklenen/Gerçekleşen Sonuç Karşılaştırması

| Test ID | Test Edilen Fonksiyon / Durum | Girdi | Beklenen Sonuç | Gerçekleşen Sonuç | Durum |
| :--- | :--- | :--- | :--- | :--- | :---: |
| **M2-T01** | `level_to_power(0)` | `0` | `0.00` kW | `0.00` kW | **PASS** |
| **M2-T02** | `level_to_power(30)` | `30` | `0.30` kW | `0.30` kW | **PASS** |
| **M2-T03** | `level_to_power(70)` | `70` | `0.70` kW | `0.70` kW | **PASS** |
| **M2-T04** | `level_to_power(100)` | `100` | `1.00` kW | `1.00` kW | **PASS** |
| **M2-T05** | `power_to_energy(0.30)` | `0.30` kW | `0.075` kWh | `0.075` kWh | **PASS** |
| **M2-T06** | `power_to_energy(0.70)` | `0.70` kW | `0.175` kWh | `0.175` kWh | **PASS** |
| **M2-T07** | `power_to_energy(1.00)` | `1.00` kW | `0.250` kWh | `0.250` kWh | **PASS** |
| **M2-T08** | `analyse_records` (`lux=50.00`) | `50.00` | `is_dark=0`, `base_P=0.00`, `base_E=0.000` | `is_dark=0`, `base_P=0.00`, `base_E=0.000` | **PASS** |
| **M2-T09** | `analyse_records` (`lux=49.9999`) | `49.9999` | `is_dark=0`, `base_P=0.00`, `base_E=0.000` | `is_dark=0`, `base_P=0.00`, `base_E=0.000` | **PASS** |
| **M2-T10** | `analyse_records` (`lux=49.99`) | `49.99` | `is_dark=1`, `base_P=1.00`, `base_E=0.250` | `is_dark=1`, `base_P=1.00`, `base_E=0.250` | **PASS** |
| **M2-T11** | `analyse_records` (`lux=0.00`) | `0.00` | `is_dark=1`, `base_P=1.00`, `base_E=0.250` | `is_dark=1`, `base_P=1.00`, `base_E=0.250` | **PASS** |

---

## 5. Güncel Defect Log ve Git Entegrasyon Durumu

### Güncel Defect Log (Hafta 10 Sonu)

| Hata ID | Modül | Açıklama | Kök Neden | Çözüm | Durum |
| :--- | :---: | :--- | :--- | :--- | :---: |
| **DEF-01** | M1 | CRLF satır sonu başlık reddi | `\r` temizlenmemişti | `strip_line_ending()` güncellendi | **CLOSED** |
| **DEF-02** | M1 | Ondalıklı `motion_count` (`1.5`) kısmi okuma | `sscanf("%d")` artık karakterleri atladı | `isdigit()` + `strtol()` tam eşleşme eklendi | **CLOSED** |
| **DEF-03** | M2 | `lux = 49.9999` kaydı karanlık sınıflandırıldı | `lux < 50.0` ile toleranssız kontrol yapıldı | `lux >= (DARK_LIMIT_LUX - FLOAT_TOLERANCE)` kuralına geçildi | **CLOSED** |

### Git Entegrasyon Durumu
- `feat/m1-input` ve `feat/m2-analysis` dalları `main` dalına birleştirilmiştir.
- `input.o` ve `analysis.o` nesne dosyaları `gcc -std=c99 -Wall -Wextra -Werror` ile sıfır uyarı ile derlenmektedir.
