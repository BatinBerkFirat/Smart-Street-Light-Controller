/*
 * Modül: Modül 2 - Mühendislik Analizi (analysis.h)
 * Modül Sorumlusu: Muhammet Taha Şahin (210441033, EEE)
 * Görevler: Karanlık tespiti, güç ve enerji dönüşüm fonksiyon prototiplerinin tanımlanması.
 */

#ifndef ANALYSIS_H
#define ANALYSIS_H

#include "common.h"

double level_to_power(int level_pct);
double power_to_energy(double power_kw);
void   analyse_records(Record records[], int count);

#endif
