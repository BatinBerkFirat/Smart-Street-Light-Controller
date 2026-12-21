# Hafta 9 — Modül 1 (Input and Data Processing) İnceleme Raporu

**Proje:** P6 – Smart Street Lighting Controller (Grup 6)  
**Odak Modül:** Modül 1 — Input and Data Processing (`common.h`, `input.h`, `input.c`)  
**Kontrol Noktası:** 10. Hafta Başı Modül 1 İncelemesi

---

## 1. Haftalık İlerleme Özeti ve Rol Bazlı Katkı Tablosu

Hafta 9 boyunca projenin ortak sabitleri ve veri yapıları (`common.h`) kesinleştirilmiş, CSV okuma ve sıkı veri doğrulama mantığı (`input.h`, `input.c`) C99 standardında uygulanmış ve sınır/hata testleriyle doğrulanmıştır.

| Öğrenci | Bölüm / No | Hafta 9 Rolü | Tamamlanan Çalışmalar |
| :--- | :--- | :--- | :--- |
| **Batın Berk Fırat** | CENG / `220444047` | **Modül 1 Lideri** | `common.h` ve `input.h` sözleşmesinin tasarımı, doğrulama kurallarının belirlenmesi, kod incelemesi ve hata satır numarası takibinin denetlenmesi |
| **Muhammet Taha Şahin** | EEE / `210441033` | **Geliştirici + Entegrasyon & Dokümantasyon** | `input.c` içinde `read_records()`, `is_valid_time()`, `parse_lux()`, `parse_motion_count()` ve `parse_csv_line()` fonksiyonlarının kodlanması, `Makefile` taslağı ve Hafta 9 dokümantasyonu |
| **Furkan Dinler** | EEE / `210441042` | **Test & Doğrulama Lideri** | `invalid_records.csv` ve hedefli hata CSV dosyalarının oluşturulması, geçerli/geçersiz girdi testlerinin koşulması, çıkış kodu ve `stderr` doğrulaması |

---

## 2. Modül 1 Sözleşmesi (Module 1 Contract)

### 2.1 `common.h` Sabitleri ve Veri Yapıları

```c
#define MIN_RECORDS        24
#define MAX_RECORDS        500
#define TIME_STR_LEN       6    /* "HH:MM" + '\0' */
#define MAX_LINE_LEN       256

#define FULL_LAMP_POWER_KW 1.00
#define STEP_MINUTES       15
#define TIME_STEP_HOURS    0.25
#define DARK_LIMIT_LUX     50.00
#define FLOAT_TOLERANCE    0.0001

typedef enum {
    LEVEL_OFF  = 0,
    LEVEL_LOW  = 30,
    LEVEL_MED  = 70,
    LEVEL_HIGH = 100
} LampLevel;

typedef struct {
    char   time[TIME_STR_LEN];
    double lux;
    int    motion_count;
    int    is_dark;
    double baseline_power_kw;
    double baseline_energy_kwh;
    int    level_pct;
    double power_kw;
    double energy_kwh;
} Record;
```

### 2.2 `input.h` Fonksiyon Prototipi ve Ön/Son Koşullar

```c
int read_records(const char *filename, Record records[], int max_records, int *record_count);
```

- **Ön Koşullar (Pre-conditions):**
  - `filename != NULL` ve geçerli bir dosya yolu dizesidir.
  - `records != NULL` ve en az `max_records` (proje standardı `MAX_RECORDS = 500`) elemanlık bellek ayrılmıştır.
  - `record_count != NULL` ve `max_records > 0`.
- **Son Koşullar (Post-conditions):**
  - **Başarılı (`return 0`):** Dosya geçerli başlığa (`time,lux,motion_count`) ve `1 <= *record_count <= max_records` aralığında tamamen geçerli kayıtlara sahiptir. `records[0..*record_count-1]` dizisinde `time`, `lux`, `motion_count` alanları temiz biçimde doldurulmuş, M2/M3 çıktı alanları sıfırlanmıştır.
  - **Dosya Açılamama Hatası (`return 1`):** `stderr`'e açıklayıcı bir hata satırı (`ERROR: cannot open input file '...'`) yazdırılır; `*record_count = 0` olur.
  - **Geçersiz Kayıt Hatası (`return 1`):** İlk hatalı satırda (`N`, başlık = satır `1`) okumayı derhal durdurur, `stderr`'e tam olarak `ERROR: invalid record at line N\n` yazar, dosyayı kapatır ve `1` döner. `main.c` akışı kesildiği için rapor dosyası kesinlikle oluşturulmaz.

---

## 3. Doğrulama Kuralları ve Hata Yönetimi Tablosu

| Alan / Kural | Geçerli Durumlar | Geçersiz Durumlar (Reddedilir) | Hata Satırı ve Çıktı |
| :--- | :--- | :--- | :--- |
| **Dosya Erişimi** | Okunabilir mevcut dosya | Dosya yok / erişim izni yok | `ERROR: cannot open input file '<ad>'`, çıkış kodu `1` |
| **Başlık (Satır 1)** | `time,lux,motion_count` (LF, CRLF veya UTF-8 BOM destekli) | Boş dosya, eksik/fazla sütun, yanlış başlık | `ERROR: invalid record at line 1`, çıkış kodu `1` |
| **Sütun Sayısı** | Tam 2 virgül (3 boş olmayan alan) | 0, 1 veya 3+ virgül; boş alan (`18:00,,2`) | `ERROR: invalid record at line N`, çıkış kodu `1` |
| **`time` (R2)** | Tam 5 karakter `HH:MM`; `00 <= HH <= 23`, `00 <= MM <= 59` | `25:10`, `24:00`, `12:60`, `7.30`, `7:30`, `ab:cd` | `ERROR: invalid record at line N`, çıkış kodu `1` |
| **`lux` (R2)** | Sonlu, negatif olmayan gerçek sayı (`>= 0.0`, `strtod` tam eşleşme) | `-5.0`, `-0.0`, `NaN`, `inf`, `0x10`, `12abc`, boşluk | `ERROR: invalid record at line N`, çıkış kodu `1` |
| **`motion_count` (R2)** | Yalnızca rakam (`0..9`), tam sayı `>= 0` ve `<= INT_MAX` | `-1`, `1.5`, `2.0`, `abc`, `+3`, boş alan | `ERROR: invalid record at line N`, çıkış kodu `1` |
| **Kayıt Kapasitesi (R1)** | `1..500` geçerli veri kaydı (ekip testleri `>= 24` kayıt) | Yalnızca başlık (0 veri satırı → satır 2 hatası) veya 501. kayıt (satır 502) | `ERROR: invalid record at line 2` veya `502`, çıkış kodu `1` |

### Satır Numarası Takibi (`line_num`)
Başlık okunduğunda `line_num = 1` atanır. Her `fgets()` çağrısında `line_num++` yapılır. Böylece 1. veri kaydı `line 2`, 2. veri kaydı `line 3`, ..., `k`. veri kaydı `line (k + 1)` olarak kesin biçimde raporlanır.

---

## 4. Modül 1 Test Planı ve Sonuç Tablosu

| Test ID | Senaryo / Girdi | Beklenen `stderr` / Davranış | Beklenen Çıkış Kodu | Gerçekleşen Sonuç | Durum |
| :--- | :--- | :--- | :---: | :--- | :---: |
| **M1-T01** | Normal CSV (`sample_input.csv`, 28 kayıt) | `stderr` boş, 28 kayıt başarıyla okunur | `0` | 28 kayıt hatasız okundu | **PASS** |
| **M1-T02** | Açılamayan dosya (`nonexistent.csv`) | `ERROR: cannot open input file 'nonexistent.csv'`, rapor yok | `1` | Beklenen hata mesajı, çıkış `1`, rapor yok | **PASS** |
| **M1-T03** | Boş dosya (`tests/empty_file.csv`) | `ERROR: invalid record at line 1`, rapor yok | `1` | `ERROR: invalid record at line 1`, çıkış `1` | **PASS** |
| **M1-T04** | Hatalı saat `25:10` (`tests/invalid_records.csv`, satır 4) | `ERROR: invalid record at line 4`, rapor yok | `1` | `ERROR: invalid record at line 4`, çıkış `1` | **PASS** |
| **M1-T05** | Noktalı saat `7.30` (`tests/invalid_time_dot.csv`, satır 3) | `ERROR: invalid record at line 3`, rapor yok | `1` | `ERROR: invalid record at line 3`, çıkış `1` | **PASS** |
| **M1-T06** | Negatif lux `-0.5` (`tests/invalid_negative_lux.csv`, satır 4) | `ERROR: invalid record at line 4`, rapor yok | `1` | `ERROR: invalid record at line 4`, çıkış `1` | **PASS** |
| **M1-T07** | Negatif `motion_count` `-2` (`tests/invalid_negative_motion.csv`, satır 3) | `ERROR: invalid record at line 3`, rapor yok | `1` | `ERROR: invalid record at line 3`, çıkış `1` | **PASS** |
| **M1-T08** | Ondalıklı `motion_count` `1.5` (`tests/invalid_decimal_motion.csv`, satır 3) | `ERROR: invalid record at line 3`, rapor yok | `1` | `ERROR: invalid record at line 3`, çıkış `1` | **PASS** |
| **M1-T09** | Maksimum sınır: tam 500 kayıt | `stderr` boş, 500 kayıt başarıyla okunur | `0` | 500 kayıt hatasız okundu | **PASS** |
| **M1-T10** | Kapasite aşımı: 501 kayıt (satır 502) | `ERROR: invalid record at line 502`, rapor yok | `1` | `ERROR: invalid record at line 502`, çıkış `1` | **PASS** |

---

## 5. Modül 2'ye Hazırlık Notları ve Defect Log Girişi

### Modül 2 Hazırlık Notları
- `read_records()` tüm `lux` değerlerini yuvarlamadan `double` hassasiyetinde `Record.lux` alanına aktarır; böylece Modül 2 (`analysis.c`) `50.00 - 0.0001` tolerans karşılaştırmasını kayıpsız gerçekleştirebilir.
- `common.h` içindeki `DARK_LIMIT_LUX`, `FLOAT_TOLERANCE`, `FULL_LAMP_POWER_KW` ve `TIME_STEP_HOURS` sabitleri dondurularak Modül 2 lideri Muhammet Taha Şahin'e devredilmiştir.

### Defect Log (Hafta 9 Girişleri)

| Hata ID | Modül | Açıklama | Kök Neden | Çözüm | Durum |
| :--- | :---: | :--- | :--- | :--- | :---: |
| **DEF-01** | M1 (`input.c`) | Windows CRLF (`\r\n`) satır sonlu CSV dosyalarında satır 1 başlık doğrulaması başarısız oldu. | İlk taslakta yalnızca `\n` temizlenip `\r` bırakılmıştı. | `strip_line_ending()` fonksiyonu sondaki hem `\r` hem `\n` karakterlerini temizleyecek şekilde güncellendi. | **CLOSED** |
| **DEF-02** | M1 (`input.c`) | `motion_count` alanında `1.5` gibi ondalıklı değerler ilk prototipte `1` olarak okunup kabul edildi. | `sscanf("%d")` çağrısı `.5` artık karakterlerini yok sayıyordu. | `parse_motion_count()` içinde tüm karakterlerin `isdigit()` olduğu doğrulanıp `strtol()` ile `*endptr == '\0'` kontrolüne geçildi. | **OPEN → W10'da Kapatıldı** |
