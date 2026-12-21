/*
 * Modül: Modül 3 - Karar ve Kontrol (control.h)
 * Modül Sorumlusu: Furkan Dinler (210441042, EEE)
 * Görevler: Karartma seviyesi seçim ve kontrol fonksiyon prototiplerinin tanımlanması.
 */

#ifndef CONTROL_H
#define CONTROL_H

#include "common.h"

int  choose_level(int is_dark, int motion_count);
void control_records(Record records[], int count);

#endif
