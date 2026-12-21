/*
 * Modül: Modül 4 - İzleme ve Çıktı (report.h)
 * Modül Sorumlusu: Tüm Ekip Ortak
 *   - Batın Berk Fırat (220444047, CENG)
 *   - Muhammet Taha Şahin (210441033, EEE)
 *   - Furkan Dinler (210441042, EEE)
 * Görevler: Rapor yazma fonksiyon prototipinin tanımlanması.
 */

#ifndef REPORT_H
#define REPORT_H

#include "common.h"

int write_report(const char *filename, const Record records[], int count);

#endif
