/*
 * Modül: Modül 3 - Karar ve Kontrol (control.c)
 * Modül Sorumlusu: Furkan Dinler (210441042, EEE)
 * Görevler: Karanlık durumu ve hareket sayısına göre lamba seviyesini
 *           (%0, %30, %70, %100) seçme ve akıllı güç/enerji değerlerini hesaplama.
 */

#include "control.h"
#include "analysis.h"

int choose_level(int is_dark, int motion_count) {
    if (!is_dark) {
        return LEVEL_OFF;
    }

    if (motion_count >= MOTION_HIGH_MIN) {
        return LEVEL_HIGH;
    }
    if (motion_count >= MOTION_MED_MIN) {
        return LEVEL_MED;
    }
    return LEVEL_LOW;
}

void control_records(Record records[], int count) {
    int i;

    for (i = 0; i < count; i++) {
        records[i].level_pct  = choose_level(records[i].is_dark, records[i].motion_count);
        records[i].power_kw   = level_to_power(records[i].level_pct);
        records[i].energy_kwh = power_to_energy(records[i].power_kw);
    }
}
