# Sunum Slayt Planı ve Bireysel Sözlü Savunma Hazırlığı (Hafta 14)

**Proje:** P6 – Smart Street Lighting Controller (Grup 6)  
**Sunum Ekibi:** Batın Berk Fırat (`220444047`), Muhammet Taha Şahin (`210441033`), Furkan Dinler (`210441042`)  
**Önerilen Süre:** 10–12 dakika sunum + 3–5 dakika canlı demo + bireysel teknik sorular

---

## 1. Sunum Slayt Planı (12 Slayt)

| Slayt # | Slayt Başlığı | Madde İşaretli İçerik | Sunacak Öğrenci |
| :---: | :--- | :--- | :--- |
| **1** | **Kapak: P6 – Smart Street Lighting Controller** | • Proje adı, Grup 6 üyeleri, bölümler (2 EEE + 1 CENG) ve numaralar<br>• Komut satırı arayüzü: `./street_lighting input.csv output.txt` | Batın Berk Fırat |
| **2** | **Problem Tanımı ve Proje Hedefi** | • Klasik sokak aydınlatmasının gece boyu %100 tüketim sorunu<br>• 15 dk adımlı `lux` ve `motion_count` verisiyle akıllı karartma (`0/30/70/100%`)<br>• Baz sisteme göre kWh ve % tasarruf raporlama hedefi | Muhammet Taha Şahin |
| **3** | **Çekirdek Gereksinimler (R1–R8) ve Genel Kurallar** | • R1–R2: 24–500 kayıt, sıkı doğrulama, `ERROR: invalid record at line N`<br>• R3–R6: `50.00 lux` + `0.0001` tolerans, hareket seviyeleri, güç & baz enerji<br>• R7–R8: Tasarruf (`Baseline == 0 → 0.00 %`), 3/2 ondalık formatı, ara yuvarlama yok | Furkan Dinler |
| **4** | **Sistem Mimarisi ve Sabit Dosya Yapısı** | • Boru hattı akışı: `main.c` → `M1 (input)` → `M2 (analysis)` → `M3 (control)` → `M4 (report)`<br>• Yalnızca sabit `.c`/`.h` dosyaları ve `Makefile`<br>• `common.h` içindeki `Record`, `Summary` ve `LampLevel` yapıları | Batın Berk Fırat |
| **5** | **Ekip Rolleri ve Haftalık Rotasyon (Hafta 8–14)** | • 3 kişilik rotasyon matrisi (Modül Lideri, Geliştirici, Test, Entegrasyon & Dokümantasyon)<br>• Modül 4 ortak liderlik ve Git dal/inceleme disiplini | Muhammet Taha Şahin |
| **6** | **Modül 1: Input & Data Processing (`input.c/h`)** | • Başlık kontrolü (LF/CRLF/BOM), tam 3 sütun kontrolü<br>• `HH:MM` (00:00–23:59), `lux >= 0`, yalnızca rakam tam sayı `motion_count >= 0`<br>• İlk hatalı satırda anında çıkış (rapor üretilmez) | Batın Berk Fırat |
| **7** | **Modül 2: Engineering Analysis (`analysis.c/h`)** | • Karanlık tespiti: `lux >= 50.00 - 0.0001` (tolerans mantığı)<br>• $P = 1.00 \times \text{level}/100$, $E = P \times 0.25\text{ h}$<br>• Baz sistem hesabı ve el hesaplamaları özeti | Muhammet Taha Şahin |
| **8** | **Modül 3: Decision & Control (`control.c/h`)** | • Karar doğruluk tablosu: Aydınlık → `%0`; Karanlık + `0 → 30%`, `1–2 → 70%`, `>=3 → 100%`<br>• `#include "analysis.h"` ile M2 formüllerinin tek kaynaktan çağrılması<br>• `exact_limit.csv` ve `motion_levels.csv` sınır testleri | Furkan Dinler |
| **9** | **Modül 4: Monitoring & Output (`report.c/h`)** | • Ara yuvarlama olmadan `double` biriktirme<br>• `Baseline <= 0.0001` için sıfıra bölme koruması (`0.00 %`)<br>• `sample_input.csv` referans çıktısı ile %100 eşleşme (`39.57 %` tasarruf) | Furkan Dinler |
| **10** | **Doğrulama Matrisi ve Hata Günlüğü (Defect Log)** | • 18/18 PASS doğrulama özeti (`sample_input` + 4 zorunlu CSV + ek hata/500 sınır testleri)<br>• Kapatılan 6 kritik hata (`DEF-01`–`DEF-06`): CRLF, `1.5` motion, `49.9999` tolerans, `NaN` koruması | Batın Berk Fırat |
| **11** | **Canlı Demo Akışı (Live Demonstration)** | 1. `make clean && make` (sıfır uyarı derleme)<br>2. `./street_lighting sample_input.csv demo_out.txt` (referans özet gösterimi)<br>3. `./street_lighting tests/bright_evening.csv bright_out.txt` (`0.00 %` gösterimi)<br>4. `./street_lighting tests/exact_limit.csv exact_out.txt` (`49.9999` vs `49.99`)<br>5. `./street_lighting tests/invalid_records.csv err_out.txt` (`stderr` + exit code `1` + dosya oluşmama) | Tüm Ekip (Ortak) |
| **12** | **Sonuç, Kazanımlar ve Soru-Cevap** | • %39.57 enerji tasarrufu başarımı<br>• Modüler C mimarisi ve test-güdümlü doğrulama kazanımları<br>• Bireysel teknik soru-cevap oturumuna geçiş | Muhammet Taha Şahin |

---

## 2. Bireysel Teknik Soru-Cevap Hazırlığı (10 Kritik Soru)

| # | Eğitmenin Sorabileceği Kritik Teknik Soru | Kısa, Net ve Mühendislik Odaklı Cevap |
| :---: | :--- | :--- |
| **1** | **Karanlık eşiğinde neden `0.0001` tolerans kullandınız?** | IEEE-754 kayan nokta (`double`) temsilinde ondalık sayılar tam ikili karşılığa sahip olmayabilir (örn. hesap sonucu `49.99999999999999` çıkabilir). `lux >= 50.00 - 0.0001` kuralı, eşikte olan değerlerin yanlışlıkla karanlık sınıflandırılmasını önler ve şartname genel kuralını doğrudan uygular. |
| **2** | **`Baseline == 0` durumunda (`bright_evening.csv`) sıfıra bölme hatasını nasıl önlediniz?** | `report.c` içindeki `compute_summary()` fonksiyonunda bölme işleminden önce `if (summary->baseline_energy_kwh <= FLOAT_TOLERANCE)` kontrolü yapıyoruz; doğruysa bölme yapılmadan doğrudan `saved_percent = 0.0` atanır, böylece `NaN` oluşmaz ve `0.00 %` yazdırılır. |
| **3** | **Hatalı bir satır tespit edildiğinde rapor dosyasının oluşmadığını nasıl garanti ediyorsunuz?** | `main.c` akışında önce `read_records()` tüm dosyayı okuyup doğrular. Hata varsa `1` döner ve `main()` hemen `return 1;` ile sonlanır; `write_report()` ve `fopen(output, "w")` hiç çağrılmadığı için ne eksik ne de boş rapor dosyası oluşur. |
| **4** | **`motion_count` için `1.5` veya `-1` gibi geçersiz girdileri neden `sscanf("%d")` ile okumadınız?** | `sscanf("%d")`, `"1.5"` dizesinin başındaki `1`'i okuyup `.5` kısmını görmezden gelerek hatalı kaydı kabul eder. Bunun yerine `parse_motion_count()` içinde tüm karakterlerin `isdigit()` olduğunu doğrulayıp `strtol()` ile `*endptr == '\0'` ve taşma (`ERANGE`/`INT_MAX`) kontrolü yapıyoruz. |
| **5** | **Neden hesaplama sırasında yuvarlama yapılmıyor; yalnızca yazdırma aşamasında yuvarlanıyor?** | Her adımda erken yuvarlama yapmak, özellikle 500 kayda varan serilerde kümülatif yuvarlama hatası oluşturur ve toplam enerji/yüzdeyi saptırır. Tüm ara değerler tam `double` hassasiyetinde toplanır, yalnızca `fprintf` sırasında enerji `%.3f`, diğer ondalıklar `%.2f` biçiminde yuvarlanır. |
| **6** | **`Makefile` bağımlılıklarını nasıl kurdunuz? Örneğin `common.h` değişirse ne olur?** | Her `.o` hedefi (`main.o`, `input.o`, `analysis.o`, `control.o`, `report.o`) bağımlılık listesinde `common.h` dosyasını içerir; ayrıca `control.o` hem `control.h` hem `analysis.h` dosyalarına bağlıdır. Böylece `common.h` değiştiğinde `make` tüm modülleri otomatik yeniden derler. |
| **7** | **`control.c` neden `analysis.h` dosyasını `#include` ediyor? Bu kural ihlali midir?** | Hayır; şartname Bölüm 6 açıkça *"Bir modül başka bir modülün fonksiyonuna ihtiyaç duyarsa o modülün `.h` dosyasını dâhil eder"* kuralını koyar. `control_records()` akıllı güç ve enerjiyi `level_to_power()` ve `power_to_energy()` ile hesaplayarak kod tekrarını önler. |
| **8** | **Başlık satırı (satır 1) ile veri satırları arasındaki satır numarası takibini nasıl yapıyorsunuz?** | `read_records()` ilk `fgets()` sonrası `line_num = 1` atar ve başlığı doğrular. Sonraki döngüde her `fgets()` başında `line_num++` yapılır. Böylece 1. veri satırı `line 2`, `k`. veri satırı `line k+1` olarak tam doğru raporlanır. |
| **9** | **500 kayıt sınırını aşan veya 256 karakterden uzun bir satır gelirse program belleği taşırır mı?** | Hayır. `fgets(line, sizeof(line), fp)` satır tamponunu aşmaz; `strchr(line, '\n') == NULL && !feof(fp)` ile aşırı uzun satır yakalanır. Ayrıca `count >= max_records` (`500`) kontrolüyle 501. kayıt (satır 502) diziye yazılmadan reddedilir. |
| **10** | **`exact_limit.csv` çıktısında `49.9998` değeri raporda `50.00` görünmesine rağmen neden lamba yanık?** | Çünkü kural gereği karşılaştırma yuvarlanmamış gerçek `double` değeriyle (`49.9998 < 49.9999` → karanlık) yapılır; `Lux` sütunu ise yalnızca yazdırma anında 2 ondalığa (`%.2f` → `50.00`) yuvarlanır. Bu durum ara yuvarlama yapılmadığının doğrudan kanıtıdır. |
