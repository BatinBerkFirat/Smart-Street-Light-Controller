/*
 * Modül: Modül 2 - Mühendislik Analizi (analysis.c)
 * Modül Sorumlusu: Muhammet Taha Şahin (210441033, EEE)
 * Görevler: 0.0001 toleranslı karanlık tespiti (lux < 50.00), seviye-güç ve
 *           güç-enerji dönüşümleri ile baz sistem güç/enerji hesaplamaları.
 */

#include "analysis.h"

double level_to_power(int level_pct) {
    return FULL_LAMP_POWER_KW * ((double)level_pct / 100.0);
}

double power_to_energy(double power_kw) {
    return power_kw * TIME_STEP_HOURS;
}

void analyse_records(Record records[], int count) {
    int i;

    for (i = 0; i < count; i++) {
        if (records[i].lux >= (DARK_LIMIT_LUX - FLOAT_TOLERANCE)) {
            records[i].is_dark             = 0;
            records[i].baseline_power_kw   = level_to_power(LEVEL_OFF);
            records[i].baseline_energy_kwh = power_to_energy(records[i].baseline_power_kw);
        } else {
            records[i].is_dark             = 1;
            records[i].baseline_power_kw   = level_to_power(LEVEL_HIGH);
            records[i].baseline_energy_kwh = power_to_energy(records[i].baseline_power_kw);
        }
    }
}
