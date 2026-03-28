#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#pragma warning(disable: 4996 6054 6031 6262)

enum {
    MAX_ETUDIANTS = 100,
    NB_UE = 6,
    NB_SEMESTRES = 6,
    MAX_NOM = 31
};

const float NOTE_MIN = 0.f;
const float NOTE_MAX = 20.f;

/* Statut d'un étudiant */
typedef enum {
    STATUT_EN_COURS = 0,
    STATUT_DEMISSION,
    STATUT_DEFAILLANCE,
    STATUT_AJOURNE,
    STATUT_DIPLOME
} StatutEtudiant;

/* Structure représentant un étudiant */
typedef struct {
    char prenom[MAX_NOM];
    char nom[MAX_NOM];
    /* notes[semestre][ue] : semestre indexé 0..NB_SEMESTRES-1, ue indexé 0..NB_UE-1 */
    float notes[NB_SEMESTRES][NB_UE];
    int note_connue[NB_SEMESTRES][NB_UE]; /* 0 si inconnue, 1 si connue */
    int dernier_semestre; /* index du dernier semestre atteint (0-based). initialisé à 0 */
    StatutEtudiant statut;
    char codeUE[NB_SEMESTRES][NB_UE][4];
} Etudiant;

/* Structure Promotion */
typedef struct {
    int nbEtudiants;
    Etudiant etudiants[MAX_ETUDIANTS];
} Promotion;

/* ---------- Utilitaires ---------- */

/* Troncature au millième pour affichage à 1 décimale sans arrondi */
float tronque_1decimal(float x) {
    /* floorf(x * 10) / 10 */
    return floorf(x * 10.f) / 10.f;
}
/* Retourne le code texte d'une note d'UE (SP1: ADM si >=10 sinon AJ) */
const char* code_for_note(float note) {
    if (note >= 10.0f) return "ADM";
    else return "AJ";
}

/* ---------- Fonctions principales ---------- */

/* Inscription d'un étudiant */
void inscrire(Promotion* p, const char* prenom, const char* nom) {
    /* Vérification des limites */
    if (p->nbEtudiants >= MAX_ETUDIANTS) {
        return;
    }
    /* Vérifier qu'aucun étudiant connu ne porte le même prénom ET le même nom */
    for (int i = 0; i < p->nbEtudiants; ++i) {
        if (strcmp(p->etudiants[i].prenom, prenom) == 0 &&
            strcmp(p->etudiants[i].nom, nom) == 0) {
            printf("Nom incorrect\n");
            return;
        }
    }
    /* Inscrire */
    int idx = p->nbEtudiants;
    /* Copier les chaînes */
    strncpy(p->etudiants[idx].prenom, prenom, MAX_NOM - 1);
    p->etudiants[idx].prenom[MAX_NOM - 1] = '\0';
    strncpy(p->etudiants[idx].nom, nom, MAX_NOM - 1);
    p->etudiants[idx].nom[MAX_NOM - 1] = '\0';
    /* Initialiser notes inconnues */
    for (int s = 0; s < NB_SEMESTRES; ++s) {
        for (int u = 0; u < NB_UE; ++u) {
            p->etudiants[idx].notes[s][u] = 0.0f;
            p->etudiants[idx].note_connue[s][u] = 0;
        }
    }
    p->etudiants[idx].dernier_semestre = 0; /* S1 (index 0) */
    p->etudiants[idx].statut = STATUT_EN_COURS;
    p->nbEtudiants++;
    printf("Inscription enregistree (%d)\n", idx + 1);
}

/* Enregistrement d'une note */
void Note(Promotion* p, int id, int ue, float note) {
    /* id attendu 1..nbEtudiants */
    if (id < 1 || id > p->nbEtudiants) {
        printf("Identifiant incorrect\n");
        return;
    }
    Etudiant* e = &p->etudiants[id - 1];
    /* Vérifier que l'étudiant est "en cours" (sinon "Etudiant hors formation") */
    if (e->statut != STATUT_EN_COURS) {
        printf("Etudiant hors formation\n");
        return;
    }
    else if (ue < 1 || ue > NB_UE) {
        printf("UE incorrecte\n");
        return;
    }
    /* Note : réel entre 0 et 20 */
    else if (!(note >= NOTE_MIN && note <= NOTE_MAX)) {
        printf("Note incorrecte\n");
        return;
    }
    /* Stocker la note dans le semestre courant (dernier_semestre) */
    int s = e->dernier_semestre;
    int u_idx = ue - 1;
    e->notes[s][u_idx] = note;
    e->note_connue[s][u_idx] = 1;
    printf("Note enregistree\n");
}

/* Affichage du cursus d'un étudiant */
void Cursus(Promotion* p, int id) {
    if (id < 1 || id > p->nbEtudiants) {
        printf("Identifiant incorrect\n");
        return;
    }
    Etudiant* e = &p->etudiants[id - 1];
    printf("%d %s %s\n", id, e->prenom, e->nom);
    for (int s = 0; s <= e->dernier_semestre; ++s) {
        printf("S%d -", s + 1);
        for (int u = 0; u < NB_UE; ++u) {
            if (!e->note_connue[s][u]) {
                printf(" * (*)");
            }
            else {
                float n = e->notes[s][u];
                float n_aff = tronque_1decimal(n);
                printf(" %.1f (%s)", n_aff, code_for_note(n));
            }
            if (u < NB_UE) {
                printf(" -");
            }
        }
        if (s == e->dernier_semestre) {
            if(e->statut == STATUT_EN_COURS){
                printf(" en cours\n");
            }
            else if (e->statut == STATUT_DEMISSION) {
                printf(" demission\n");
            }
            else if (e->statut == STATUT_DEFAILLANCE) {
                printf(" defaillance\n");
            }
            else if (e->statut == STATUT_AJOURNE) {
                printf(" ajourne\n");
            }
            else if (e->statut == STATUT_DIPLOME) {
                printf(" diplome\n");
            }
            
        }
        else {
            printf("\n");
        }
    }
}
/* Affichage de la liste des étudiants */
void Etudiants(Promotion* p) {
    for (int i = 0; i < p->nbEtudiants; ++i) {
        Etudiant* e = &p->etudiants[i];
        int s = e->dernier_semestre + 1;
        const char* stat;
        switch (e->statut) {
        case STATUT_EN_COURS: stat = "en cours"; break;
        case STATUT_DEMISSION: stat = "demission"; break;
        case STATUT_DEFAILLANCE: stat = "defaillance"; break;
        case STATUT_AJOURNE: stat = "ajourne"; break;
        case STATUT_DIPLOME: stat = "diplome"; break;
        default: stat = "inconnu"; break;
        }
        printf("%d - %s %s - S%d - %s\n", i + 1, e->prenom, e->nom, s, stat);
    }
}

void Demission(Promotion* p, int id) {
    if (id < 1 || id > p->nbEtudiants) {
        printf("Identifiant incorrect\n");
        return;
    }
    Etudiant* e = &p->etudiants[id - 1];
    if (e->statut == STATUT_EN_COURS) {
        e->statut = STATUT_DEMISSION;
        printf("Demission enregistree\n");
    }
    else {
        printf("Etudiant hors formation\n");
    }
}

void Deffaillant(Promotion* p, int id) {
    if (id < 1 || id > p->nbEtudiants) {
        printf("Identifiant incorrect\n");
        return;
    }
    Etudiant* e = &p->etudiants[id - 1];
    if (e->statut == STATUT_EN_COURS) {
        e->statut = STATUT_DEFAILLANCE;
        printf("Defaillance enregistree\n");
    }
    else {
        printf("Etudiant hors formation\n");
    }
}

void jury(Promotion* p, int numSem) {
    if (numSem < 1 || numSem > NB_SEMESTRES) {
        printf("Semestre incorrect\n");
        return;
    }
    int semestre_index = numSem - 1;
    int nbTermines = 0;
    /* Vérifie si toutes les notes du semestre sont connues */
    for (int i = 0; i < p->nbEtudiants; ++i) {
        Etudiant* e = &p->etudiants[i];
        if (e->statut != STATUT_EN_COURS) {
            continue;
        }
        /* Si l’étudiant n’est pas encore à ce semestre, on le saute */
        if (e->dernier_semestre < semestre_index) {
            continue;
        }
        /* Vérifier que toutes les notes du semestre sont connues */
        int complet = 1;
        for (int ue = 0; ue < NB_UE; ++ue) {
            if (!e->note_connue[semestre_index][ue]) {
                complet = 0;
                break;
            }
        }
        if (!complet) {
            printf("Des notes sont manquantes\n");
            return;
        }
    }
    /* Cas 1 : semestre impair → passage automatique */
    if (numSem % 2 == 1) {
        for (int i = 0; i < p->nbEtudiants; ++i) {
            Etudiant* e = &p->etudiants[i];
            if (e->statut == STATUT_EN_COURS &&
                e->dernier_semestre == semestre_index) {
                e->dernier_semestre++;
                nbTermines++;
            }
        }
        printf("Semestre termine pour %d etudiant(s)\n", nbTermines);
        return;
    }
    /* Cas 2 : semestre pair → application des règles de jury */
    for (int i = 0; i < p->nbEtudiants; ++i) {
        Etudiant* e = &p->etudiants[i];
        if (e->statut != STATUT_EN_COURS) {
            continue;
        }
        if (e->dernier_semestre < semestre_index) {
            continue;
        }
        /* Calcul du RCUE = moyenne des 6 UEs */
        float somme = 0.0f;
        for (int ue = 0; ue < NB_UE; ++ue) {
            somme += e->notes[semestre_index][ue];
        }
        float rcue = somme / NB_UE;

        /* Vérifie conditions d’ajournement */
        /*int ajourne = 0;
        for (int ue = 0; ue < NB_UE; ++ue) {
            if (e->notes[semestre_index][ue] < 8.0f)
                ajourne = 1;
        }
        if (rcue < 10.0f || ajourne==1) {
            e->statut = STATUT_AJOURNE;
        }
        else {
            e->dernier_semestre++;
            nbTermines++;
        if (numSem == NB_SEMESTRES) {
            e->statut = STATUT_DIPLOME;
        }
        */
        for (int ue = 0; ue < NB_UE; ++ue) {
            float note = e->notes[semestre_index][ue];

            if (note >= 10.0f) {
                strcpy(e->codeUE[semestre_index][ue], "ADM");
            }
            else if (note >= 8.0f) {
                strcpy(e->codeUE[semestre_index][ue], "AJ");
            }
            else {
                strcpy(e->codeUE[semestre_index][ue], "AJB");
            }
        }
        if (rcue >= 10.0f) {
            for (int ue = 0; ue < NB_UE; ++ue) {
                if (strcmp(e->codeUE[semestre_index][ue], "AJ") == 0) {
                    strcpy(e->codeUE[semestre_index][ue], "ADC");
                }
            }
        }
        int ajourne = 0;
        for (int u = 0; u < NB_UE; ++u)
            if (strcmp(e->codeUE[semestre_index][u], "AJB") == 0) {
                ajourne = 1;
            }

        if (rcue < 10.0f || ajourne) {
            e->statut = STATUT_AJOURNE;
        }
        else {
            e->dernier_semestre++;
            int sem_prec = semestre_index - 1;
            if (sem_prec >= 0) {
                for (int u = 0; u < NB_UE; ++u) {
                    if (strcmp(e->codeUE[sem_prec][u], "AJ") == 0 ||
                        strcmp(e->codeUE[sem_prec][u], "AJB") == 0) {
                        strcpy(e->codeUE[sem_prec][u], "ADS");
                    }
                }
            }
            if (numSem == NB_SEMESTRES) {
                e->statut = STATUT_DIPLOME;
            }
            ++nbTermines;
        }
    }
    printf("Semestre termine pour %d etudiant(s)\n", nbTermines);
}

void bilan(Promotion* p, int numAnnee) {
    if (numAnnee < 1 || numAnnee > 3) {
        printf("Annee incorrecte\n");
        return;
    }
    int enCours = 0, demission = 0, defaillance = 0, ajourne = 0, diplome = 0;
    for (int i = 0; i < p->nbEtudiants; ++i) {
        Etudiant* e = &p->etudiants[i];
        if (e->statut == STATUT_EN_COURS) {
            ++enCours;
            break;
        }
        else if(e->statut == STATUT_DEMISSION){
            ++demission;
            break;
        }
        else if (e->statut == STATUT_DEFAILLANCE) {
            ++defaillance;
            break;
        }
        else if (e->statut == STATUT_AJOURNE) {
            ++ajourne;
            break;
        }
        else if (e->statut == STATUT_DIPLOME) {
            ++diplome;
            break;
        }
    }
    printf("%d demission(s)\n", demission);
    printf("%d defaillance(s)\n", defaillance);
    printf("%d en cours\n", enCours);
    printf("%d ajourne(s)\n", ajourne);
    printf("%d passe(s)\n", diplome);
}



int main() {
    Promotion promo;
    promo.nbEtudiants = 0;
    char cmd[MAX_NOM]="";
    int id, ue, sem, annee;
    float note;
    char prenom[MAX_NOM], nom[MAX_NOM];
    do {
        scanf("%s", cmd);
        if (strcmp(cmd, "INSCRIRE") == 0) {
            scanf("%30s %30s", prenom, nom);
            inscrire(&promo, prenom, nom);
        }
        else if (strcmp(cmd, "NOTE") == 0) {
            scanf("%d %d %f", &id, &ue, &note);
            Note(&promo, id, ue, note);
        }
        else if (strcmp(cmd, "CURSUS") == 0) {
            scanf("%d", &id);
            Cursus(&promo, id);
        }
        else if (strcmp(cmd, "ETUDIANTS") == 0) {
            Etudiants(&promo);
        }
        else if (strcmp(cmd, "DEMISSION") == 0) {
            scanf("%d", &id);
            Demission(&promo, id);
        }
        else if (strcmp(cmd, "DEFAILLANCE") == 0) {
            scanf("%d", &id);
            Deffaillant(&promo, id);
        }
        else if (strcmp(cmd, "JURY") == 0) {
            scanf("%d", &sem);
            jury(&promo, sem);
        }
        else if (strcmp(cmd, "BILAN") == 0) {
            scanf("%d", &annee);
            bilan(&promo, annee);
        }
    } while (strcmp(cmd, "EXIT") != 0);
}