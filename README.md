# Projet_matrices_muesli

Mini-projet en C fournissant des utilitaires simples pour vecteurs et matrices (mini-BLAS) et un démonstrateur qui résout un petit problème de moindres carrés sous contrainte (x >= 0) pour reconstituer une recette de muesli à partir d'un profil nutritionnel cible et de quelques ingrédients connus.

## Prérequis pour machines personnelles

- VSCode
- Windows : installez soit WSL, soit MinGW, soit Docker
- Debian (Ubuntu, Mint, *etc.*) : voir `Dockerfile`
- MacOS : idem Debian et/ou installez Docker

## Compilation

Compiler les tests, les exécuter puis compiler les programmes :

```sh
make
```

Nettoyer les exécutables :

```sh
make clean
```

## Exécution

### Programmes démonstrateurs

**Programme principal** (démonstration du solveur) :

```sh
./app/main
```

**Benchmark** (produit matrice‑vecteur) :

```sh
./app/bench_matvec
```

### Tests unitaires

**Compiler et exécuter tous les tests** :

```sh
make check
```

**Tests par catégorie** :

```sh
make test/0_vec@check      # Tests sur les vecteurs
make test/1_mat@check      # Tests sur les matrices
make test/2_io@check       # Tests du data_loader (parsing robuste)
```

Les tests dans `test/2_io.c` vérifient notamment la gestion d'erreurs du `data_loader` sur des fichiers malformés (dimensions négatives, valeurs manquantes, directives inconnues, *etc.*)

## Que fait `./app/main` ? 

Il s'agit du programme principal :

1. **Chargement des données** :
   - Charge la matrice nutritionnelle `app/data/muesli_nutrition_matrix.txt`
   - Charge le vecteur cible `app/data/muesli_target_nutrition_vector.txt`
   - **Gestion d'erreurs** : arrêt immédiat avec message explicite si le chargement échoue (code retour < 0)

2. **Résolution** :
   - Appelle `projected_gradient(A, y, &x, max_iter, tol, param)` pour résoudre :
     ```
     min_x ||A x - y||^2  t.q. x >= 0
     ```
   - Paramètres : `max_iter = 10000`, `tol = 1e-6`, `param = 0.0001`
   - Le paramètre `param` sert de `c` pour la condition d'Armijo (ou de `beta` si règle décroissante activée)

3. **Comparaison** (validation) :
   - Construit une recette exemple `x_given` (valeurs codées en dur dans `main.c`) et la normalise en proportions
   - Compare ligne par ligne : `A * x_given_prop` vs `A * x_obtained`
   - Compare composante par composante : `x_given_prop` vs `x_obtained`

4. **Nettoyage** : libère toutes les allocations (`mat_delete`, `vec_delete`) avant sortie

## Le solveur `projected_gradient`

### Algorithme
- **Initialisation** : `x` initialisé au vecteur 1 (point intérieur strictement positif)
- **Gradient** : calcul `g = A^T (A x - y)`
- **Règle de pas** : deux modes implémentés (choix via `#define BONUS_ARMIJO` dans `projected_gradient.c`) :
  - **Règle d'Armijo (activée par défaut)** : recherche linéaire par backtracking avec `alpha` initial = 1.0
    - Condition d'acceptation : `f(x_{k+1}) ≤ f(x_k) - c·alpha·||g||²` où `c = param` (paramètre passé à la fonction)
    - Réduction du pas : `alpha ← tau·alpha` avec `tau = 0.5` si condition non satisfaite
    - Pas minimal : `alpha ≥ 1e-12` pour éviter la stagnation
  - **Règle décroissante simple** : `alpha = param/(1+iter)` (si `BONUS_ARMIJO` n'est pas défini)
- **Projection** : composante par composante sur `[0,+∞[`
- **Critère d'arrêt** : `|f(x^{k}) - f(x^{k-1})| < tol` ou atteinte de `max_iter`

### Robustesse et gestion d'erreurs
- **Préconditions** : le solveur vérifie (via `assert()`) que :
  - `A` et `y` sont non-NULL
  - `max_iter > 0`
  - le système est sur-déterminé (`A->m > A->n`)
- **Code de retour** :
  - `0` si convergence atteinte (`diff < tol`)
  - `-1` si `max_iter` atteint sans convergence
- **Nettoyage** : tous les vecteurs/matrices temporaires (`grad`, `resid`, `A_x`, `At`) sont systématiquement libérés avant le retour
- **Pas minimal** : `alpha` est plafonné à `1e-12` pour éviter la stagnation
- **Affichage diagnostique** : la méthode utilisée (Armijo ou décroissante) et les statistiques de convergence sont affichées sur `stderr`

### Chargement des données (`data_loader`)
Le module `data_loader` lit des fichiers texte au format suivant :
```
dims : M x N
cols : nom_col1 nom_col2 ...        # Optionnel : nom des colonnes (matrices uniquement)
labels : nom_ligne1 nom_ligne2 ...  # Optionnel : nom des lignes
data : 
<bloc de M×N valeurs numériques>
```
- **Propriétés obligatoires** : `dims` (format `M x N` ou `N`) et `data`
- **Propriétés optionnelles** : `cols` et `labels` (séparateurs : espaces ou tabulations)
- **Gestion d'erreurs** : 
  - `vec_load` et `mat_load` retournent `-1` en cas d'échec
  - Les pointeurs de sortie (`*v`, `*m`) sont mis à `NULL` si erreur
  - Messages explicites sur `stderr` (fichier manquant, format incorrect, valeur manquante/non numérique, dimensions négatives)
- **Validation** : vérification dimensions/nombre de valeurs, détection dims != 2 pour matrices
- **Support** : `/dev/stdin` comme chemin spécial, commentaires `#` permis avant `data:`
- **Tests** : `test/data/io/` contient cas limites et malformés (voir `test/2_io.c`)


## Structure du dépôt

```
.
├── app/                  # Programmes démonstrateurs
│   ├── main.c            # Démonstration du solveur sur données muesli
│   ├── bench_matvec.c    # Micro-benchmark produit matrice-vecteur
│   └── data/             # Données d'entrée (matrices et vecteurs)
│       ├── muesli_nutrition_matrix.txt
│       └── muesli_target_nutrition_vector.txt
├── include/              # En-têtes publics
│   ├── blas/             # API mini-BLAS : vec, mat, data_loader
│   │   ├── vec.h
│   │   ├── mat.h
│   │   └── data_loader.h
│   ├── muesli/           # API solveur
│   │   └── projected_gradient.h
│   ├── logging.h         # Macros de journalisation
│   └── unitest.h         # Framework de tests unitaires
├── src/                  # Implémentations
│   ├── blas/             # Vecteurs, matrices, I/O
│   │   ├── vec.c
│   │   ├── mat.c
│   │   └── data_loader.c
│   ├── muesli/           # Solveur gradient projeté
│   │   └── projected_gradient.c
│   └── unitest/
│       └── unitest.c
├── test/                 # Tests unitaires
│   ├── 0_vec.c, 1_mat.c, 2_io.c
│   └── data/             # Jeux de tests (formats corrects et malformés)
│       └── io/           # Jeu de tests pour (erreurs de) parsing
├── Makefile              # Build rules (cibles usuelles dans .Makefile.inc)
```
