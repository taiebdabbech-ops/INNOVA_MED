#include "attente.h"
#include "config.h"
#include "utils.h"
#include "caisse.h"
#include <stdio.h>
#include <string.h>

void attente_add_from_patient(const Patient *p) {
    Attente a;
    memset(&a, 0, sizeof(a));
    a.numFiche = p->numFiche;
    strncpy(a.cin, p->cin, sizeof(a.cin)-1);
    strncpy(a.nom, p->nom, sizeof(a.nom)-1);
    strncpy(a.prenom, p->prenom, sizeof(a.prenom)-1);
    a.assurance = p->assurance;
    get_date_today(a.date);
    get_time_now(a.heure);
    a.servi = 0;

    FILE *f = fopen(FILE_ATTENTE_BIN, "ab");
    if (!f) { printf("Erreur ouverture attente.bin\n"); return; }
    fwrite(&a, sizeof(Attente), 1, f);
    fclose(f);

    float montant = montant_selon_assurance(a.assurance);
    caisse_ajouter(montant);
    caisse_log_transaction(a.date, a.heure, a.numFiche, a.assurance, montant);

    printf("Ajoute a la file: Fiche %d | Etat EN_ATTENTE | Paiement %.2f (%s)\n",
           a.numFiche, montant, assurance_to_str(a.assurance));
}

void attente_afficher_par_date(const char *date) {
    FILE *f = fopen(FILE_ATTENTE_BIN, "rb");
    if (!f) { printf("Pas de donnees pour cette date.\n"); return; }

    Attente a;
    int count = 0;

    printf("\n--- FILE (%s) ---\n", date);
    printf("FICHE  HEURE     NOM           PRENOM        ETAT\n");
    printf("--------------------------------------------------\n");

    while (fread(&a, sizeof(Attente), 1, f) == 1) {
        if (strcmp(a.date, date) == 0) {
            printf("%-5d  %-8s  %-12s  %-12s  %s\n",
                   a.numFiche, a.heure, a.nom, a.prenom,
                   (a.servi ? "TRAITE" : "EN_ATTENTE"));
            count++;
        }
    }
    fclose(f);
    if (!count) printf("Pas de donnees pour cette date.\n");
}

void attente_afficher_du_jour(void) {
    char today[11];
    get_date_today(today);
    attente_afficher_par_date(today);
}

int attente_prendre_prochain(int *outNumFiche) {
    FILE *f = fopen(FILE_ATTENTE_BIN, "rb");
    if (!f) return 0;

    FILE *tmp = fopen("attente_tmp.bin", "wb");
    if (!tmp) { fclose(f); return 0; }

    char today[11];
    get_date_today(today);

    Attente a;
    int found = 0;
    int nf = -1;

    while (fread(&a, sizeof(Attente), 1, f) == 1) {
        if (!found && strcmp(a.date, today) == 0 && a.servi == 0) {
            a.servi = 1;
            found = 1;
            nf = a.numFiche;
        }
        fwrite(&a, sizeof(Attente), 1, tmp);
    }

    fclose(f);
    fclose(tmp);

    remove(FILE_ATTENTE_BIN);
    rename("attente_tmp.bin", FILE_ATTENTE_BIN);

    if (found) { *outNumFiche = nf; return 1; }
    return 0;
}

int attente_marquer_servi_numfiche(int nf) {
    FILE *f = fopen(FILE_ATTENTE_BIN, "rb");
    if (!f) return 0;

    FILE *tmp = fopen("attente_tmp.bin", "wb");
    if (!tmp) { fclose(f); return 0; }

    char today[11];
    get_date_today(today);

    Attente a;
    int found = 0;

    while (fread(&a, sizeof(Attente), 1, f) == 1) {
        if (!found && strcmp(a.date, today) == 0 && a.servi == 0 && a.numFiche == nf) {
            a.servi = 1;
            found = 1;
        }
        fwrite(&a, sizeof(Attente), 1, tmp);
    }

    fclose(f);
    fclose(tmp);

    remove(FILE_ATTENTE_BIN);
    rename("attente_tmp.bin", FILE_ATTENTE_BIN);
    return found;
}
