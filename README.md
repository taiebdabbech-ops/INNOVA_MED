# INNOVA' MED 🏥

Système de gestion de cabinet médical en C, développé avec **CodeBlocks** sous Windows.  
Conçu pour gérer les patients, la file d'attente, les consultations et la caisse d'un cabinet à deux rôles distincts.

---

## Fonctionnalités

### 👩‍💼 Secrétaire
| # | Action |
|---|--------|
| 1 | Créer un patient (CIN, nom, prénom, date de naissance, assurance…) |
| 2 | Modifier un dossier patient par CIN |
| 3 | Lister tous les patients |
| 4 | Ajouter un patient à la file d'attente |
| 5 | Exporter une fiche patient vers le stagiaire |
| 6 | Bilan de caisse par date |
| 7 | Total caisse sur une période |

### 🩺 Médecin *(accès par code confidentiel)*
| # | Action |
|---|--------|
| 1 | Voir la file d'attente du jour |
| 2 | Prendre le prochain patient (FIFO) + saisir la consultation |
| 3 | Consulter le dossier médical complet d'un patient |
| 4 | Afficher le total de caisse global |

---

## Architecture du projet

```
INNOVA_MED/
├── main.c              # Point d'entrée, menus secrétaire & médecin
├── config.h            # Constantes globales (fichiers, prix, code par défaut)
├── patient.c / .h      # CRUD patients, persistance binaire
├── attente.c / .h      # File d'attente FIFO (structure Attente)
├── consultation.c / .h # Dossiers médicaux (liste chaînée)
├── caisse.c / .h       # Gestion caisse (total, log CSV, filtres date)
└── utils.c / .h        # Lecture sécurisée, dates, trim
```

### Persistance
| Fichier | Contenu |
|---------|---------|
| `patients.bin` | Enregistrements patients (binaire) |
| `attente.bin` | File d'attente (binaire) |
| `consultations.bin` | Consultations médicales (binaire) |
| `caisse.txt` | Total caisse cumulé |
| `caisse_log.csv` | Journal des transactions (`date;heure;numFiche;assurance;montant`) |
| `stagiaire_export.txt` | Export fiche patient |

---

## Compilation

### Via CodeBlocks
1. Ouvrir `INNOVA_MED.cbp`
2. **Build → Build** (ou `Ctrl+F9`)

### Via GCC (ligne de commande)
```bash
gcc -o INNOVA_MED main.c patient.c attente.c consultation.c caisse.c utils.c
```

---

## Types d'assurance & tarification

| Assurance | Code | Tarif |
|-----------|------|-------|
| CNAM | 1 | 10.00 TND |
| CNRPS | 2 | 10.00 TND |
| Privé | 3 | 50.00 TND |

---

## Sécurité médecin

Le code confidentiel médecin est stocké dans `medecin_code.txt`.  
En l'absence de ce fichier, le code par défaut est **`1234`** — à modifier dès le premier lancement.

---

## Technologies

- **Langage :** C (C99)
- **IDE :** CodeBlocks 20.03
- **Cible :** Windows (compilé avec MinGW)
