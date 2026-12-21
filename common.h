/*
 * Modül: Ortak Tanımlar (common.h)
 * Modül Sorumlusu: Tüm Ekip Ortak
 *   - Batın Berk Fırat (220444047, CENG)
 *   - Muhammet Taha Şahin (210441033, EEE)
 *   - Furkan Dinler (210441042, EEE)
 * Görevler: Proje genelindeki sabitler, sınır değerleri, enum ve struct yapılarının tanımlanması.
 */

#ifndef COMMON_H
#define COMMON_H

#define MIN_RECORDS        24
#define MAX_RECORDS        500
#define TIME_STR_LEN       6
#define MAX_LINE_LEN       256

#define FULL_LAMP_POWER_KW 1.00
#define STEP_MINUTES       15
#define TIME_STEP_HOURS    0.25
#define DARK_LIMIT_LUX     50.00
#define FLOAT_TOLERANCE    0.0001

#define MOTION_HIGH_MIN    3
#define MOTION_MED_MIN     1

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

typedef struct {
    double smart_energy_kwh;
    double baseline_energy_kwh;
    double saved_energy_kwh;
    double saved_percent;
    int    count_off;
    int    count_30;
    int    count_70;
    int    count_100;
} Summary;

#endif
