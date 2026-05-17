#ifndef PATIENT_H
#define PATIENT_H

typedef enum {
    ASSUR_CNAM = 1,
    ASSUR_CNRPS = 2,
    ASSUR_PRIVE = 3
} AssuranceType;

typedef struct {
    int  numFiche;
    char cin[20];
    char nom[50];
    char prenom[50];
    char tel[20];
    char dateNaiss[16];
    char etatCivil[20];
    char profession[50];
    char groupeSanguin[10];
    AssuranceType assurance;
    char antecedents[200];
} Patient;

const char* assurance_to_str(AssuranceType a);

/* CRUD */
int  patients_add_new(Patient *created);
int  patients_find_by_cin(const char *cin, Patient *out);
int  patients_find_by_numfiche(int nf, Patient *out);
int  patients_update_by_cin(const char *cin);
void patients_list_all(void);

/* export */
void envoyer_au_stagiaire(int numFiche);

#endif
