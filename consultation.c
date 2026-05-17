#include "consultation.h"
#include "config.h"
#include "utils.h"
#include "patient.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static int consult_next_id(void) {
    FILE *f = fopen(FILE_CONSULTATIONS_BIN, "rb");
    if (!f) return 1;

    Consultation c;
    int maxID = 0;
    while (fread(&c, sizeof(Consultation), 1, f) == 1) {
        if (c.idConsult > maxID) maxID = c.idConsult;
    }
    fclose(f);
    return maxID + 1;
}

static void consult_saisir(Consultation *c) {
    c->cotation = read_int_range("Cotation (0..100) : ", 0, 100);
    read_line("Description : ", c->description, sizeof(c->description));
    read_line("Diagnostic/Soins/Explication : ", c->diagnosticSoins, sizeof(c->diagnosticSoins));
    read_line("Traitement : ", c->traitement, sizeof(c->traitement));
    read_line_optional("Analyses (optionnel) : ", c->analyses, sizeof(c->analyses));
    read_line_optional("Imagerie (optionnel) : ", c->imagerie, sizeof(c->imagerie));
}

void consultations_add_for_patient(int nf) {
    Patient p;
    if (!patients_find_by_numfiche(nf, &p)) {
        printf("Patient introuvable.\n");
        return;
    }

    Consultation c;
    memset(&c, 0, sizeof(c));
    c.idConsult = consult_next_id();
    c.numFiche = nf;
    get_date_today(c.date);
    get_time_now(c.heure);

    printf("\n--- Consultation pour %s %s (Fiche %d) ---\n", p.nom, p.prenom, p.numFiche);
    consult_saisir(&c);

    FILE *f = fopen(FILE_CONSULTATIONS_BIN, "ab");
    if (!f) { printf("Erreur ouverture consultations.bin\n"); return; }
    fwrite(&c, sizeof(Consultation), 1, f);
    fclose(f);

    printf("Consultation enregistree. ID=%d\n", c.idConsult);
}

static ConsultationNode* historique_load(int nf) {
    FILE *f = fopen(FILE_CONSULTATIONS_BIN, "rb");
    if (!f) return NULL;

    ConsultationNode *head = NULL;
    Consultation c;

    while (fread(&c, sizeof(Consultation), 1, f) == 1) {
        if (c.numFiche == nf) {
            ConsultationNode *node = (ConsultationNode*)malloc(sizeof(ConsultationNode));
            if (!node) break;
            node->data = c;
            node->next = head;
            head = node;
        }
    }
    fclose(f);
    return head;
}

static void historique_print_free(ConsultationNode *head) {
    if (!head) { printf("Aucun historique.\n"); return; }

    ConsultationNode *cur = head;
    while (cur) {
        Consultation *c = &cur->data;
        printf("\n[ID %d] %s %s | Cotation %d\n", c->idConsult, c->date, c->heure, c->cotation);
        printf("Description : %s\n", c->description);
        printf("Diagnostic  : %s\n", c->diagnosticSoins);
        printf("Traitement  : %s\n", c->traitement);
        printf("Analyses    : %s\n", c->analyses);
        printf("Imagerie    : %s\n", c->imagerie);
        cur = cur->next;
    }

    cur = head;
    while (cur) {
        ConsultationNode *tmp = cur;
        cur = cur->next;
        free(tmp);
    }
}

void consulter_dossier_medical(int nf) {
    Patient p;
    if (!patients_find_by_numfiche(nf, &p)) {
        printf("Patient introuvable.\n");
        return;
    }

    printf("\n===== DOSSIER MEDICAL =====\n");
    printf("Fiche %d | %s %s | CIN %s | Assurance %s\n",
           p.numFiche, p.nom, p.prenom, p.cin, assurance_to_str(p.assurance));
    printf("Tel: %s | Naiss: %s | EtatCivil: %s | Prof: %s\n",
           p.tel, p.dateNaiss, p.etatCivil, p.profession);
    printf("Groupe sanguin: %s\n", p.groupeSanguin);
    printf("Antecedents: %s\n", p.antecedents);

    ConsultationNode *h = historique_load(nf);
    historique_print_free(h);
}
