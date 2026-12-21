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

#include <stdio.h>

int main(int argc, char *argv[]) {
    Record records[MAX_RECORDS];
    int count = 0;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.csv> <output.txt>\n", argv[0]);
        return 1;
    }

    if (read_records(argv[1], records, MAX_RECORDS, &count) != 0) {
        return 1;
    }

    analyse_records(records, count);
    control_records(records, count);

    if (write_report(argv[2], records, count) != 0) {
        return 1;
    }

    return 0;
}
