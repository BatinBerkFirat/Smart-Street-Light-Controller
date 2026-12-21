/*
 * Modül: Ana Program (main.c)
 * Modül Sorumlusu: Tüm Ekip Ortak
 *   - Batın Berk Fırat (220444047, CENG)
 *   - Muhammet Taha Şahin (210441033, EEE)
 *   - Furkan Dinler (210441042, EEE)
 * Görevler: Komut satırı argüman kontrolü ve modülleri sırayla
 *           (input -> analysis -> control -> report) çalıştırma.
 */

#include "common.h"
#include "input.h"
#include "analysis.h"
#include "control.h"
#include "report.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static void read_line_with_default(const char *prompt, const char *def_val,
                                   char *buf, size_t buf_size) {
    printf("%s [%s]: ", prompt, def_val);
    fflush(stdout);

    if (fgets(buf, (int)buf_size, stdin) != NULL) {
        size_t len = strlen(buf);
        while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
            buf[--len] = '\0';
        }
        if (len > 0) {
            return;
        }
    }

    strncpy(buf, def_val, buf_size - 1);
    buf[buf_size - 1] = '\0';
}

static void pause_before_exit(void) {
    char dummy[8];
    printf("\nCikmak icin Enter'a basin...");
    fflush(stdout);
    (void)fgets(dummy, (int)sizeof(dummy), stdin);
}

static void print_file_to_stdout(const char *path) {
    FILE *fp = fopen(path, "r");
    char line[256];
    if (fp == NULL) {
        return;
    }
    printf("\n");
    while (fgets(line, (int)sizeof(line), fp) != NULL) {
        fputs(line, stdout);
    }
    fclose(fp);
}

static int is_valid_time_str(const char *t) {
    int hh, mm;
    if (strlen(t) != 5 || t[2] != ':') {
        return 0;
    }
    if (!isdigit((unsigned char)t[0]) || !isdigit((unsigned char)t[1]) ||
        !isdigit((unsigned char)t[3]) || !isdigit((unsigned char)t[4])) {
        return 0;
    }
    hh = (t[0] - '0') * 10 + (t[1] - '0');
    mm = (t[3] - '0') * 10 + (t[4] - '0');
    return (hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59);
}

static int read_manual_records(Record records[], int max_records, int *record_count) {
    char line[MAX_LINE_LEN];
    int count = 0;

    printf("\n--- Elle Veri Girisi ---\n");
    printf("Her satirda boslukla ayirarak 3 deger girin: SS:DD Lux Hareket\n");
    printf("  - SS:DD   : Saat (00:00 - 23:59, ornek: 18:30)\n");
    printf("  - Lux     : Isik siddeti (>= 0, karanlik siniri: %.0f lux, ornek: 30 veya 12.5)\n",
           DARK_LIMIT_LUX);
    printf("  - Hareket : Hareket sayisi (>= 0 tam sayi; 0=%%30, 1-2=%%70, 3+=%%100)\n");
    printf("Ornek girisler:\n");
    printf("  17:45 90 4\n");
    printf("  18:30 30 3\n");
    printf("  19:30 4 0\n");
    printf("Bitirmek icin hicbir sey yazmadan Enter'a basin.\n\n");

    while (count < max_records) {
        char time_str[32];
        double lux = 0.0;
        int motion = 0;
        char extra = '\0';

        printf("Kayit %d: ", count + 1);
        fflush(stdout);

        if (fgets(line, (int)sizeof(line), stdin) == NULL) {
            break;
        }

        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len == 0) {
            break;
        }

        if (sscanf(line, "%31s %lf %d %c", time_str, &lux, &motion, &extra) != 3) {
            printf("  Hatali format! Ornek: 18:30 30 3\n");
            continue;
        }
        if (!is_valid_time_str(time_str)) {
            printf("  Hatali saat! SS:DD formatinda olmali (00:00 - 23:59).\n");
            continue;
        }
        if (lux < 0.0) {
            printf("  Hatali lux degeri! 0 veya buyuk olmali.\n");
            continue;
        }
        if (motion < 0) {
            printf("  Hatali hareket sayisi! 0 veya buyuk tam sayi olmali.\n");
            continue;
        }

        memset(&records[count], 0, sizeof(Record));
        strncpy(records[count].time, time_str, TIME_STR_LEN - 1);
        records[count].time[TIME_STR_LEN - 1] = '\0';
        records[count].lux = lux;
        records[count].motion_count = motion;
        count++;
    }

    if (count == 0) {
        fprintf(stderr, "Hic kayit girilmedi.\n");
        return 1;
    }

    *record_count = count;
    return 0;
}

int main(int argc, char *argv[]) {
    Record records[MAX_RECORDS];
    int count = 0;
    char choice_buf[16];
    char input_buf[260];
    char output_buf[260];
    const char *input_path = NULL;
    const char *output_path = NULL;
    int interactive = 0;
    int manual_mode = 0;

    if (argc == 1) {
        interactive = 1;
        printf("=== Smart Street Light Controller ===\n");
        printf("1) CSV dosyasindan oku\n");
        printf("2) Elle veri gir\n");
        read_line_with_default("Seciminiz", "1", choice_buf, sizeof(choice_buf));

        if (strcmp(choice_buf, "2") == 0) {
            manual_mode = 1;
        } else {
            read_line_with_default("Girdi CSV dosyasi", "sample_input.csv",
                                   input_buf, sizeof(input_buf));
            input_path = input_buf;
        }

        read_line_with_default("Cikti rapor dosyasi", "output.txt",
                               output_buf, sizeof(output_buf));
        output_path = output_buf;
    } else if (argc == 3) {
        input_path = argv[1];
        output_path = argv[2];
    } else {
        fprintf(stderr, "Usage: %s <input.csv> <output.txt>\n", argv[0]);
        return 1;
    }

    if (manual_mode) {
        if (read_manual_records(records, MAX_RECORDS, &count) != 0) {
            pause_before_exit();
            return 1;
        }
    } else {
        if (read_records(input_path, records, MAX_RECORDS, &count) != 0) {
            if (interactive) {
                pause_before_exit();
            }
            return 1;
        }
    }

    analyse_records(records, count);
    control_records(records, count);

    if (write_report(output_path, records, count) != 0) {
        if (interactive) {
            pause_before_exit();
        }
        return 1;
    }

    if (interactive) {
        printf("\nRapor basariyla olusturuldu: %s\n", output_path);
        print_file_to_stdout(output_path);
        pause_before_exit();
    }

    return 0;
}
