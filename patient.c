#include "patient.h"
#include "config.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>

const char* assurance_to_str(AssuranceType a) {
    switch (a) {
        case ASSUR_CNAM:  return "CNAM";
        case ASSUR_CNRPS: return "CNRPS";
        case ASSUR_PRIVE: return "PRIVE";
        default:          return "INCONNU";
    }
}

static int patients_get_next_numfiche(void) {
    FILE *f = fopen(FILE_PATIENTS_BIN, "rb");
    if (!f) return NUM_FICHE_START;

    Patient p;
    int maxNF = NUM_FICHE_START - 1;
    while (fread(&p, sizeof(Patient), 1, f) == 1) {
        if (p.numFiche > maxNF) maxNF = p.numFiche;
    }
    fclose(f);
    return maxNF + 1;
}

static void fiche_filename(int numFiche, char out[64]) {
    snprintf(out, 64, "fiche_%d.txt", numFiche);
}

static void fiche_ecrire(const Patient *p) {
    char fn[64];
    fiche_filename(p->numFiche, fn);

    FILE *f = fopen(fn, "w");
    if (!f) return;

    fprintf(f, "===== FICHE PATIENT =====\n");
    fprintf(f, "Num Fiche      : %d\n", p->numFiche);
    fprintf(f, "CIN            : %s\n", p->cin);
    fprintf(f, "Nom            : %s\n", p->nom);
    fprintf(f, "Prenom         : %s\n", p->prenom);
    fprintf(f, "Telephone      : %s\n", p->tel);
    fprintf(f, "Date Naissance : %s\n", p->dateNaiss);
    fprintf(f, "Etat Civil     : %s\n", p->etatCivil);
    fprintf(f, "Profession     : %s\n", p->profession);
    fprintf(f, "Groupe Sanguin : %s\n", p->groupeSanguin);
    fprintf(f, "Assurance      : %s\n", assurance_to_str(p->assurance));
    fprintf(f, "Antecedents    : %s\n", p->antecedents);
    fclose(f);
}

static void saisir_patient(Patient *p, int isNew) {
    if (isNew) read_line("CIN : ", p->cin, sizeof(p->cin));
    else printf("CIN (non modifiable): %s\n", p->cin);

    read_line("Nom : ", p->nom, sizeof(p->nom));
    read_line("Prenom : ", p->prenom, sizeof(p->prenom));
    read_line("Telephone : ", p->tel, sizeof(p->tel));
    read_line("Date naissance (JJ/MM/AAAA) : ", p->dateNaiss, sizeof(p->dateNaiss));
    read_line("Etat civil : ", p->etatCivil, sizeof(p->etatCivil));
    read_line("Profession : ", p->profession, sizeof(p->profession));
    read_line("Groupe sanguin : ", p->groupeSanguin, sizeof(p->groupeSanguin));

    printf("Assurance: 1=CNAM  2=CNRPS  3=PRIVE\n");
    p->assurance = (AssuranceType)read_int_range("Choix : ", 1, 3);

    read_line("Antecedents : ", p->antecedents, sizeof(p->antecedents));
}

int patients_find_by_cin(const char *cin, Patient *out) {
    FILE *f = fopen(FILE_PATIENTS_BIN, "rb");
    if (!f) return 0;

    Patient p;
    while (fread(&p, sizeof(Patient), 1, f) == 1) {
        if (strcmp(p.cin, cin) == 0) {
            if (out) *out = p;
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

int patients_find_by_numfiche(int nf, Patient *out) {
    FILE *f = fopen(FILE_PATIENTS_BIN, "rb");
    if (!f) return 0;

    Patient p;
    while (fread(&p, sizeof(Patient), 1, f) == 1) {
        if (p.numFiche == nf) {
            if (out) *out = p;
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

int patients_add_new(Patient *created) {
    Patient p;
    memset(&p, 0, sizeof(p));
    p.numFiche = patients_get_next_numfiche();

    saisir_patient(&p, 1);

    Patient tmp;
    if (patients_find_by_cin(p.cin, &tmp)) {
        printf("Erreur: CIN existe deja (Fiche %d)\n", tmp.numFiche);
        return 0;
    }

    FILE *f = fopen(FILE_PATIENTS_BIN, "ab");
    if (!f) { printf("Erreur ouverture patients.bin\n"); return 0; }
    fwrite(&p, sizeof(Patient), 1, f);
    fclose(f);

    fiche_ecrire(&p);
    if (created) *created = p;

    printf("Patient cree. NumFiche=%d\n", p.numFiche);
    return 1;
}

int patients_update_by_cin(const char *cin) {
    FILE *f = fopen(FILE_PATIENTS_BIN, "rb");
    if (!f) { printf("Aucun patient.\n"); return 0; }

    FILE *tmp = fopen("patients_tmp.bin", "wb");
    if (!tmp) { fclose(f); printf("Erreur tmp.\n"); return 0; }

    Patient p;
    int found = 0;

    while (fread(&p, sizeof(Patient), 1, f) == 1) {
        if (strcmp(p.cin, cin) == 0) {
            found = 1;
            saisir_patient(&p, 0);
            fiche_ecrire(&p);
        }
        fwrite(&p, sizeof(Patient), 1, tmp);
    }

    fclose(f);
    fclose(tmp);

    if (!found) { remove("patients_tmp.bin"); printf("Introuvable.\n"); return 0; }

    remove(FILE_PATIENTS_BIN);
    rename("patients_tmp.bin", FILE_PATIENTS_BIN);
    printf("Mise a jour OK.\n");
    return 1;
}

void patients_list_all(void) {
    FILE *f = fopen(FILE_PATIENTS_BIN, "rb");
    if (!f) { printf("Aucun patient.\n"); return; }

    printf("\nFICHE  CIN                 NOM            PRENOM         ASSUR\n");
    printf("---------------------------------------------------------------\n");

    Patient p;
    while (fread(&p, sizeof(Patient), 1, f) == 1) {
        printf("%-5d  %-18s  %-14s  %-14s  %-6s\n",
               p.numFiche, p.cin, p.nom, p.prenom, assurance_to_str(p.assurance));
    }
    fclose(f);
}

void envoyer_au_stagiaire(int numFiche) {
    char fn[64];
    fiche_filename(numFiche, fn);

    FILE *src = fopen(fn, "r");
    if (!src) { printf("Fiche introuvable (%s)\n", fn); return; }

    FILE *dst = fopen(FILE_EXPORT_STAGIAIRE, "a");
    if (!dst) { fclose(src); printf("Erreur export.\n"); return; }

    fprintf(dst, "\n========== EXPORT FICHE %d ==========\n", numFiche);

    char line[256];
    while (fgets(line, sizeof(line), src)) fputs(line, dst);

    fprintf(dst, "====================================\n");

    fclose(src);
    fclose(dst);
    printf("Export OK -> %s\n", FILE_EXPORT_STAGIAIRE);
}
