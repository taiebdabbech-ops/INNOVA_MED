#ifndef CONFIG_H
#define CONFIG_H

/* fichiers binaires */
#define FILE_PATIENTS_BIN       "patients.bin"
#define FILE_ATTENTE_BIN        "attente.bin"
#define FILE_CONSULTATIONS_BIN  "consultations.bin"

/* caisse */
#define FILE_CAISSE_TOTAL_TXT   "caisse.txt"
#define FILE_CAISSE_LOG_CSV     "caisse_log.csv" /* date;heure;numFiche;assurance;montant */

/* sécurité médecin */
#define FILE_MEDECIN_CODE_TXT   "medecin_code.txt"
#define DEFAULT_CODE_MEDECIN    "1234"

/* export stagiaire */
#define FILE_EXPORT_STAGIAIRE   "stagiaire_export.txt"

/* num fiche */
#define NUM_FICHE_START         100

/* prix selon assurance */
#define PRIX_CNAM               10.0f
#define PRIX_CNRPS              10.0f
#define PRIX_PRIVE              50.0f

#endif

