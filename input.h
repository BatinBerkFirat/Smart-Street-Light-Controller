/*
 * Modül: Modül 1 - Girdi ve Veri İşleme (input.h)
 * Modül Sorumlusu: Batın Berk Fırat (220444047, CENG)
 * Görevler: CSV okuma ve veri doğrulama fonksiyon prototipinin tanımlanması.
 */

#ifndef INPUT_H
#define INPUT_H

#include "common.h"

int read_records(const char *filename, Record records[], int max_records, int *record_count);

#endif
