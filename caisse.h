#ifndef CAISSE_H
#define CAISSE_H

#include "patient.h"

float caisse_lire_total(void);
void  caisse_ajouter(float montant);

float montant_selon_assurance(AssuranceType a);

void  caisse_log_transaction(const char *date, const char *heure,
                             int numFiche, AssuranceType a, float montant);

float caisse_total_jour(const char *date);
float caisse_total_periode(const char *dateDeb, const char *dateFin);

#endif
