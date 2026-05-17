#ifndef CONSULTATION_H
#define CONSULTATION_H

typedef struct {
    int  idConsult;
    int  numFiche;
    char date[11];
    char heure[9];
    int  cotation;
    char description[200];
    char diagnosticSoins[200];
    char traitement[200];
    char analyses[200];
    char imagerie[200];
} Consultation;

typedef struct ConsultationNode {
    Consultation data;
    struct ConsultationNode *next;
} ConsultationNode;

void consultations_add_for_patient(int nf);
void consulter_dossier_medical(int nf);

#endif
