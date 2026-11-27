 # Mini-projet C++ : Gestion de la scolarité

Application console (C++17) : étudiants, matières, notes, moyennes pondérées, classement,
sauvegarde / chargement sur fichier texte, exceptions personnalisées, menu interactif.

## Compilation

```bash
g++ -std=c++17 -Wall -Wextra -o scolarite main.cpp Matiere.cpp Etudiant.cpp Classe.cpp Ecole.cpp ErreurScolarite.cpp
```

Tests (jeu d'essai minimal) :

```bash
g++ -std=c++17 -Wall -Wextra -o tests tests.cpp Matiere.cpp Etudiant.cpp Classe.cpp Ecole.cpp ErreurScolarite.cpp
./tests
```

## Utilisation

```bash
./scolarite                    # utilise donnees_scolarite.txt (créé à la première sauvegarde)
./scolarite donnees_test.txt   # utilise le fichier d'exemple fourni
```

Au démarrage, le fichier de données est chargé automatiquement s'il existe (sinon : base vide).

### Menu

| Choix | Action | Fonctionnalité |
|------|--------|----------------|
| 1 | Ajouter un étudiant | F1 |
| 2 | Supprimer un étudiant | F2 |
| 3 | Ajouter une matière | F3 |
| 4 | Saisir une note (0 à 20) | F4 |
| 5 | Bulletin et moyenne pondérée d'un étudiant | F5 |
| 6 | Moyenne d'une classe | F6 |
| 7 | Classement d'une classe | F7 |
| 8 | Sauvegarder | F8 |
| 9 | Recharger depuis le fichier | F9 |
| 10 | Afficher matières et étudiants | |
| 0 | Quitter (propose de sauvegarder s'il y a des changements) | F11 |

## Format du fichier de données

Fichier texte, une ligne par enregistrement, champs séparés par `;`.
Les lignes vides et celles commençant par `#` sont ignorées.

```
MATIERE;nom;coefficient
ETUDIANT;matricule;nom;prenom;classe
NOTE;matricule;matiere;note
```

Règles : une `MATIERE` doit être déclarée avant les `NOTE` qui l'utilisent ; un `ETUDIANT` avant ses `NOTE`.
Les champs ne contiennent pas de `;`. En cas d'erreur de format, le message indique le numéro de ligne
et le chargement est annulé en entier (les données en mémoire ne sont pas modifiées).

## Architecture : 5 classes, un couple .h/.cpp chacune

| Classe | Fichiers | Attributs principaux | Responsabilité |
|--------|----------|----------------------|----------------|
| `Matiere` | `Matiere.h/.cpp` | nom, coefficient | Représenter une matière et son poids |
| `Etudiant` | `Etudiant.h/.cpp` | matricule, nom, prénom, classe, notes (`map<string,double>`) | Représenter un étudiant, calculer sa moyenne pondérée |
| `Classe` | `Classe.h/.cpp` | nom, étudiants (`vector<Etudiant>`) | Regrouper des étudiants, moyenne et classement |
| `Ecole` | `Ecole.h/.cpp` | matières (`vector`), classes (`vector`), nom du fichier | Orchestrer, piloter le menu, `sauvegarder()` / `charger()` |
| `ErreurScolarite` (+ dérivées) | `ErreurScolarite.h/.cpp` | message d'erreur | Signaler les erreurs métier |

`main.cpp` ne contient que la fonction `main`. Aucune variable globale.

### Hiérarchie d'exceptions

`ErreurScolarite` (dérive de `std::runtime_error`) : `NoteInvalideException`, `CoefficientInvalideException`,
`EtudiantIntrouvableException`, `MatiereIntrouvableException`, `ClasseIntrouvableException`,
`FichierIntrouvableException`, `FormatFichierException`, `DonneeInvalideException`, `FinDeSaisieException`.

## Choix de conception

- Moyenne d'un étudiant = Σ(note × coefficient) / Σ(coefficients), sur les matières où il a une note.
- Moyenne d'une classe = moyenne des moyennes des étudiants ayant au moins une note.
- Une note par matière et par étudiant : ressaisir une note remplace l'ancienne.
- `Classe::classement()` trie une copie du vector (ordre d'origine préservé) ; à égalité, ordre alphabétique.
- Une classe qui n'a plus d'étudiants est supprimée.
- `charger()` lit dans une école temporaire : tout ou rien.
