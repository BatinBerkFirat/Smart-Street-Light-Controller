/*
 * Modül: Modül 4 - İzleme ve Çıktı (report.c)
 * Modül Sorumlusu: Tüm Ekip Ortak
 *   - Batın Berk Fırat (220444047, CENG)
 *   - Muhammet Taha Şahin (210441033, EEE)
 *   - Furkan Dinler (210441042, EEE)
 * Görevler: Akıllı ve baz enerjileri toplama, tasarruf (kWh ve %, Baseline=0 korumalı)
 *           hesabı, seviye sayımları ve formatlı rapor dosyasını yazma.
 */

#include "report.h"

#include <stdio.h>

static void compute_summary(const Record records[], int count, Summary *summary) {
    int i;

    summary->smart_energy_kwh    = 0.0;
    summary->baseline_energy_kwh = 0.0;
    summary->saved_energy_kwh    = 0.0;
    summary->saved_percent       = 0.0;
    summary->count_off           = 0;
    summary->count_30            = 0;
    summary->count_70            = 0;
    summary->count_100           = 0;

    for (i = 0; i < count; i++) {
        summary->smart_energy_kwh    += records[i].energy_kwh;
        summary->baseline_energy_kwh += records[i].baseline_energy_kwh;

        switch (records[i].level_pct) {
            case LEVEL_OFF:
                summary->count_off++;
                break;
            case LEVEL_LOW:
                summary->count_30++;
                break;
            case LEVEL_MED:
                summary->count_70++;
                break;
            case LEVEL_HIGH:
                summary->count_100++;
                break;
            default:
                break;
        }
    }

    summary->saved_energy_kwh = summary->baseline_energy_kwh - summary->smart_energy_kwh;
    if (summary->saved_energy_kwh < 0.0 && summary->saved_energy_kwh > -FLOAT_TOLERANCE) {
        summary->saved_energy_kwh = 0.0;
    }

    if (summary->baseline_energy_kwh <= FLOAT_TOLERANCE) {
        summary->saved_percent = 0.0;
    } else {
        summary->saved_percent = (summary->saved_energy_kwh / summary->baseline_energy_kwh) * 100.0;
    }
}

int write_report(const char *filename, const Record records[], int count) {
    FILE *fp;
    Summary summary;
    int i;
    int write_err;

    if (filename == NULL || records == NULL || count <= 0) {
        fprintf(stderr, "ERROR: invalid arguments to write_report\n");
        return 1;
    }

    compute_summary(records, count, &summary);

    fp = fopen(filename, "w");
    if (fp == NULL) {
        fprintf(stderr, "ERROR: cannot open output file '%s'\n", filename);
        return 1;
    }

    fprintf(fp, "SMART STREET LIGHTING REPORT\n");
    fprintf(fp, "Full lamp power: %.2f kW, step: %d min, dark limit: %.2f lux\n",
            FULL_LAMP_POWER_KW, STEP_MINUTES, DARK_LIMIT_LUX);
    fprintf(fp, "Time,Lux,Motion,Level_pct,Power_kW,Energy_kWh\n");

    for (i = 0; i < count; i++) {
        fprintf(fp, "%s,%.2f,%d,%d,%.2f,%.3f\n",
                records[i].time,
                records[i].lux,
                records[i].motion_count,
                records[i].level_pct,
                records[i].power_kw,
                records[i].energy_kwh);
    }

    fprintf(fp, "SUMMARY\n");
    fprintf(fp, "Smart energy: %.3f kWh\n", summary.smart_energy_kwh);
    fprintf(fp, "Baseline energy: %.3f kWh\n", summary.baseline_energy_kwh);
    fprintf(fp, "Saved energy: %.3f kWh (%.2f %%)\n",
            summary.saved_energy_kwh, summary.saved_percent);
    fprintf(fp, "Level counts: OFF=%d, 30%%=%d, 70%%=%d, 100%%=%d\n",
            summary.count_off, summary.count_30, summary.count_70, summary.count_100);

    write_err = ferror(fp);
    if (fclose(fp) != 0 || write_err) {
        fprintf(stderr, "ERROR: failed to write output file '%s'\n", filename);
        return 1;
    }

    return 0;
}
