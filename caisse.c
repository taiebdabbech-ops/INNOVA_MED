#include "caisse.h"
#include "config.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>

float caisse_lire_total(void) {
    float total = 0.0f;
    FILE *f = fopen(FILE_CAISSE_TOTAL_TXT, "r");
    if (f) { fscanf(f, "%f", &total); fclose(f); }
    return total;
}

void caisse_ajouter(float montant) {
    float total = caisse_lire_total();
    total += montant;

    FILE *f = fopen(FILE_CAISSE_TOTAL_TXT, "w");
    if (!f) { printf("Erreur ecriture caisse.\n"); return; }
    fprintf(f, "%.2f", total);
    fclose(f);
}

float montant_selon_assurance(AssuranceType a) {
    switch (a) {
        case ASSUR_CNAM:  return PRIX_CNAM;
        case ASSUR_CNRPS: return PRIX_CNRPS;
        case ASSUR_PRIVE: return PRIX_PRIVE;
        default:          return PRIX_PRIVE;
    }
}

void caisse_log_transaction(const char *date, const char *heure,
                            int numFiche, AssuranceType a, float montant) {
    FILE *f = fopen(FILE_CAISSE_LOG_CSV, "a");
    if (!f) { printf("Erreur ecriture log caisse.\n"); return; }
    fprintf(f, "%s;%s;%d;%s;%.2f\n", date, heure, numFiche, assurance_to_str(a), montant);
    fclose(f);
}

float caisse_total_jour(const char *date) {
    FILE *f = fopen(FILE_CAISSE_LOG_CSV, "r");
    if (!f) return 0.0f;

    float total = 0.0f;
    char line[256];

    while (fgets(line, sizeof(line), f)) {
        char d[16], h[16], a[16];
        int nf;
        float m;
        if (sscanf(line, "%15[^;];%15[^;];%d;%15[^;];%f", d, h, &nf, a, &m) == 5) {
            if (strcmp(d, date) == 0) total += m;
        }
    }
    fclose(f);
    return total;
}

float caisse_total_periode(const char *dateDeb, const char *dateFin) {
    int s, e;
    if (!date_to_yyyymmdd(dateDeb, &s) || !date_to_yyyymmdd(dateFin, &e)) return 0.0f;

    FILE *f = fopen(FILE_CAISSE_LOG_CSV, "r");
    if (!f) return 0.0f;

    float total = 0.0f;
    char line[256];

    while (fgets(line, sizeof(line), f)) {
        char d[16], h[16], a[16];
        int nf;
        float m;
        if (sscanf(line, "%15[^;];%15[^;];%d;%15[^;];%f", d, h, &nf, a, &m) == 5) {
            int dd;
            if (date_to_yyyymmdd(d, &dd) && date_in_range_yyyymmdd(dd, s, e)) total += m;
        }
    }
    fclose(f);
    return total;
}

