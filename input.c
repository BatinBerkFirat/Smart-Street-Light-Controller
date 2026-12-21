/*
 * Modül: Modül 1 - Girdi ve Veri İşleme (input.c)
 * Modül Sorumlusu: Batın Berk Fırat (220444047, CENG)
 * Görevler: CSV dosyasını okuma, başlık/saat/lux/motion_count doğrulaması,
 *           hatalı kayıtta stderr'e "ERROR: invalid record at line N" yazarak
 *           sıfır olmayan kodla çıkma ve temiz kayıtları struct dizisine aktarma.
 */

#include "input.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void strip_line_ending(char *line) {
    size_t len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
        line[--len] = '\0';
    }
}

static int is_valid_time(const char *str) {
    int hour;
    int minute;

    if (strlen(str) != 5) {
        return 0;
    }
    if (!isdigit((unsigned char)str[0]) ||
        !isdigit((unsigned char)str[1]) ||
        str[2] != ':' ||
        !isdigit((unsigned char)str[3]) ||
        !isdigit((unsigned char)str[4])) {
        return 0;
    }

    hour   = (str[0] - '0') * 10 + (str[1] - '0');
    minute = (str[3] - '0') * 10 + (str[4] - '0');

    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        return 0;
    }
    return 1;
}

static int parse_lux(const char *str, double *out_lux) {
    char *endptr = NULL;
    double val;

    if (str[0] == '\0' || isspace((unsigned char)str[0])) {
        return 0;
    }

    if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        return 0;
    }
    if ((str[0] == '+' || str[0] == '-') &&
        str[1] == '0' && (str[2] == 'x' || str[2] == 'X')) {
        return 0;
    }

    errno = 0;
    val = strtod(str, &endptr);

    if (endptr == str || *endptr != '\0' || errno == ERANGE) {
        return 0;
    }
    if (!isfinite(val) || val < 0.0) {
        return 0;
    }
    if (str[0] == '-') {
        return 0;
    }

    *out_lux = val;
    return 1;
}

static int parse_motion_count(const char *str, int *out_motion) {
    size_t i;
    char *endptr = NULL;
    long val;

    if (str[0] == '\0') {
        return 0;
    }

    for (i = 0; str[i] != '\0'; i++) {
        if (!isdigit((unsigned char)str[i])) {
            return 0;
        }
    }

    errno = 0;
    val = strtol(str, &endptr, 10);
    if (endptr == str || *endptr != '\0' || errno == ERANGE) {
        return 0;
    }
    if (val < 0 || val > INT_MAX) {
        return 0;
    }

    *out_motion = (int)val;
    return 1;
}

static int parse_csv_line(char *line, Record *rec) {
    char *comma1;
    char *comma2;
    char *extra_comma;
    char *time_str;
    char *lux_str;
    char *motion_str;

    comma1 = strchr(line, ',');
    if (comma1 == NULL) {
        return 0;
    }
    comma2 = strchr(comma1 + 1, ',');
    if (comma2 == NULL) {
        return 0;
    }
    extra_comma = strchr(comma2 + 1, ',');
    if (extra_comma != NULL) {
        return 0;
    }

    *comma1 = '\0';
    *comma2 = '\0';

    time_str   = line;
    lux_str    = comma1 + 1;
    motion_str = comma2 + 1;

    if (!is_valid_time(time_str)) {
        return 0;
    }
    if (!parse_lux(lux_str, &rec->lux)) {
        return 0;
    }
    if (!parse_motion_count(motion_str, &rec->motion_count)) {
        return 0;
    }

    strcpy(rec->time, time_str);
    rec->is_dark             = 0;
    rec->baseline_power_kw   = 0.0;
    rec->baseline_energy_kwh = 0.0;
    rec->level_pct           = LEVEL_OFF;
    rec->power_kw            = 0.0;
    rec->energy_kwh          = 0.0;

    return 1;
}

int read_records(const char *filename, Record records[], int max_records, int *record_count) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char *header_start;
    int line_num = 0;
    int count = 0;

    if (filename == NULL || records == NULL || record_count == NULL || max_records <= 0) {
        fprintf(stderr, "ERROR: invalid arguments to read_records\n");
        return 1;
    }

    *record_count = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "ERROR: cannot open input file '%s'\n", filename);
        return 1;
    }

    if (fgets(line, sizeof(line), fp) == NULL) {
        fprintf(stderr, "ERROR: invalid record at line 1\n");
        fclose(fp);
        return 1;
    }
    line_num = 1;

    if (strchr(line, '\n') == NULL && !feof(fp)) {
        fprintf(stderr, "ERROR: invalid record at line %d\n", line_num);
        fclose(fp);
        return 1;
    }

    strip_line_ending(line);

    header_start = line;
    if ((unsigned char)header_start[0] == 0xEF &&
        (unsigned char)header_start[1] == 0xBB &&
        (unsigned char)header_start[2] == 0xBF) {
        header_start += 3;
    }

    if (strcmp(header_start, "time,lux,motion_count") != 0) {
        fprintf(stderr, "ERROR: invalid record at line 1\n");
        fclose(fp);
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        line_num++;

        if (strchr(line, '\n') == NULL && !feof(fp)) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_num);
            fclose(fp);
            return 1;
        }

        strip_line_ending(line);

        if (count >= max_records) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_num);
            fclose(fp);
            return 1;
        }

        if (!parse_csv_line(line, &records[count])) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_num);
            fclose(fp);
            return 1;
        }

        count++;
    }

    fclose(fp);

    if (count == 0) {
        fprintf(stderr, "ERROR: invalid record at line 2\n");
        return 1;
    }

    *record_count = count;
    return 0;
}
