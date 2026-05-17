#ifndef ATTENTE_H
#define ATTENTE_H

#include "patient.h"

typedef struct {
    int  numFiche;
    char cin[8];
    char nom[50];
    char prenom[50];
    AssuranceType assurance;
    char date[11];
    char heure[9];
    int  servi; /* 0=EN_ATTENTE, 1=TRAITE */
} Attente;

void attente_add_from_patient(const Patient *p);
void attente_afficher_par_date(const char *date);
void attente_afficher_du_jour(void);

int  attente_prendre_prochain(int *outNumFiche);   /* FIFO du jour */
int  attente_marquer_servi_numfiche(int nf);

#endif
