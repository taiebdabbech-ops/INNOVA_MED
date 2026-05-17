
#include <stdio.h>
#include <string.h>

#include "utils.h"
#include "patient.h"
#include "attente.h"
#include "consultation.h"
#include "caisse.h"
#include "config.h"

/* ======= sécurité médecin ======= */
static void load_code_medecin(char out[32]) {
    FILE *f = fopen(FILE_MEDECIN_CODE_TXT, "r");
    if (!f) {
        strncpy(out, DEFAULT_CODE_MEDECIN, 31);
        out[31] = '\0';
        return;
    }
    fgets(out, 32, f);
    fclose(f);
    trim_newline(out);
    if (out[0] == '\0') {
        strncpy(out, DEFAULT_CODE_MEDECIN, 31);
        out[31] = '\0';
    }
}

static int login_medecin(void) {
    char stored[32], entered[32];
    load_code_medecin(stored);
    read_line("Code confidentiel medecin : ", entered, sizeof(entered));
    if (strcmp(stored, entered) == 0) return 1;
    printf("Code incorrect.\n");
    return 0;
}

/* ======= bilans ======= */
static void bilan_par_date(void) {
    char date[16];
    read_line("Date (JJ/MM/AAAA) : ", date, sizeof(date));
    int tmp;
    if (!date_to_yyyymmdd(date, &tmp)) { printf("Format invalide.\n"); return; }

    attente_afficher_par_date(date);

    float tot = caisse_total_jour(date);
    if (tot < 0.0001f) printf("TOTAL CAISSE (%s): 0.00 (pas de donnees)\n", date);
    else printf("TOTAL CAISSE (%s): %.2f\n", date, tot);
}

static void bilan_par_periode(void) {
    char d1[16], d2[16];
    read_line("Date debut (JJ/MM/AAAA) : ", d1, sizeof(d1));
    read_line("Date fin   (JJ/MM/AAAA) : ", d2, sizeof(d2));

    int a, b;
    if (!date_to_yyyymmdd(d1, &a) || !date_to_yyyymmdd(d2, &b)) {
        printf("Format invalide.\n"); return;
    }

    float tot = caisse_total_periode(d1, d2);
    if (tot < 0.0001f) printf("Pas de donnees sur cette periode.\n");
    else printf("TOTAL CAISSE (%s -> %s): %.2f\n", d1, d2, tot);
}

/* ======= menus ======= */
static void menu_secretaire(void) {
    for (;;) {
        printf("\n=== SECRETAIRE ===\n");
        printf("1) Creer patient\n");
        printf("2) Modifier patient (CIN)\n");
        printf("3) Lister patients\n");
        printf("4) Ajouter a la file (CIN)\n");
        printf("5) Export fiche au stagiaire\n");
        printf("6) Bilan par date\n");
        printf("7) Total caisse par periode\n");
        printf("0) Retour\n");

        int ch = read_int_range("Choix : ", 0, 7);
        if (ch == 0) return;

        if (ch == 1) {
            patients_add_new(NULL);
        } else if (ch == 2) {
            char cin[20];
            read_line("CIN : ", cin, sizeof(cin));
            patients_update_by_cin(cin);
        } else if (ch == 3) {
            patients_list_all();
        } else if (ch == 4) {
            char cin[20];
            read_line("CIN : ", cin, sizeof(cin));
            Patient p;
            if (!patients_find_by_cin(cin, &p)) {
                printf("Patient introuvable => creation.\n");
                if (!patients_add_new(&p)) continue;
            }
            attente_add_from_patient(&p);
        } else if (ch == 5) {
            int nf = read_int_range("NumFiche : ", 1, 1000000);
            envoyer_au_stagiaire(nf);
        } else if (ch == 6) {
            bilan_par_date();
        } else if (ch == 7) {
            bilan_par_periode();
        }
    }
}

static void menu_medecin(void) {
    if (!login_medecin()) return;

    for (;;) {
        printf("\n=== MEDECIN ===\n");
        printf("1) Voir file d'attente (aujourd'hui)\n");
        printf("2) Prendre prochain patient FIFO (etat->TRAITE) + consultation\n");
        printf("3) Consulter dossier medical\n");
        printf("4) Total caisse global\n");
        printf("0) Retour\n");

        int ch = read_int_range("Choix : ", 0, 4);
        if (ch == 0) return;

        if (ch == 1) {
            attente_afficher_du_jour();
        } else if (ch == 2) {
            int nf;
            if (!attente_prendre_prochain(&nf)) {
                printf("Aucun patient EN_ATTENTE aujourd'hui.\n");
            } else {
                printf("Patient pris (Fiche %d) -> TRAITE\n", nf);
                consultations_add_for_patient(nf);
            }
        } else if (ch == 3) {
            int nf = read_int_range("NumFiche : ", 1, 1000000);
            consulter_dossier_medical(nf);
        } else if (ch == 4) {
            printf("TOTAL CAISSE GLOBAL: %.2f\n", caisse_lire_total());
        }
    }
}

int main(void) {
    for (;;) {
        printf("\n===========================\n");
        printf("      INNOVA' MED\n");
        printf("===========================\n");
        printf("1) Secretaire\n");
        printf("2) Medecin\n");
        printf("0) Quitter\n");

        int ch = read_int_range("Choix : ", 0, 2);
        if (ch == 0) break;
        if (ch == 1) menu_secretaire();
        if (ch == 2) menu_medecin();
    }
    return 0;
}
