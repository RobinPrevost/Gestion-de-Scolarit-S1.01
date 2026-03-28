# SAÉ S1.01 : Implémentation d'un besoin client - Gestion de Scolarité

Ce projet a été réalisé dans le cadre de la première année de BUT Informatique à l'**IUT de Paris - Rives de Seine**. Il s'agit d'un interpréteur de commandes écrit en **C** permettant de gérer les résultats académiques et les jurys d'étudiants sur un cursus de 3 ans.

## Présentation du projet
L'application simule la gestion des notes et des passages d'année en respectant les règles spécifiques du BUT. Le système suit les étudiants à travers 6 semestres, chacun composé de 6 unités d'enseignement (UE).

### Fonctionnalités principales
* **Gestion des inscriptions** : Enregistrement unique des étudiants avec attribution d'un identifiant.
* **Suivi des notes** : Saisie des notes d'UE (0 à 20) avec modification possible pour le semestre en cours.
* **Calcul des RCUE** : Calcul automatique de la moyenne annuelle par UE (Regroupement Cohérent d'Unités d'Enseignement).
* **Logique de jury** : 
    * Validation par compensation (ADC).
    * Validation par "dette remboursée" (ADS) lorsqu'une UE est validée l'année suivante.
    * Gestion des abandons (Démission / Défaillance).

---

## Spécifications techniques
* **Langage** : C (Standard).
* **Entrées/Sorties** : Lecture sur `stdin` (clavier) et affichage sur `stdout` (écran).
* **Précision numérique** : Utilisation de `float` pour les calculs et de `floorf` pour un affichage tronqué à une décimale sans arrondi.
* **Limites** : Jusqu'à 100 étudiants et 30 caractères maximum pour les noms/prénoms.

---

## ⌨️ Syntaxe des commandes

| Commande | Syntaxe | Description |
| :--- | :--- | :--- |
| **INSCRIRE** | `INSCRIRE <prénom> <nom>` | Inscrit un étudiant et génère un ID. |
| **NOTE** | `NOTE <id> <num_ue> <note>` | Enregistre une note (1 à 6) pour un étudiant. |
| **CURSUS** | `CURSUS <id>` | Affiche le détail des notes et le statut. |
| **JURY** | `JURY <semestre>` | Clôture un semestre et calcule les passages. |
| **DEMISSION** | `DEMISSION <id>` | Enregistre la démission d'un étudiant. |
| **DEFAILLANCE**| `DEFAILLANCE <id>` | Enregistre la défaillance d'un étudiant. |
| **ETUDIANTS** | `ETUDIANTS` | Liste tous les étudiants et leur statut actuel. |
| **BILAN** | `BILAN <année>` | Affiche les statistiques globales d'une année. |
| **EXIT** | `EXIT` | Arrête proprement le programme. |

### Codes de statut et de validation
* **ADM** : UE validée normalement.
* **AJ** : UE non validée.
* **ADC** : Validée par compensation.
* **ADS** : Validée par "surpassement".
* **AJB** : Note de RCUE éliminatoire.

---

## Installation et exécution

### Compilation
Le programme nécessite la bibliothèque mathématique standard.
```bash
gcc -o gestion_scolarite SAE1_01.c -lm
