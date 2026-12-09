# Push_swap — Cahier des charges et guide du projet

> Document de référence structuré à partir du sujet **Push_swap, version 1.2** fourni en PDF.  
> Les exigences ci-dessous reprennent le contenu du sujet ; les explications sont reformulées pour faciliter la lecture.

## 1. Objectif du projet

Le projet consiste à écrire en **C** un programme nommé `push_swap` qui trie une liste d'entiers en utilisant deux piles (`a` et `b`) et un ensemble limité d'opérations.

Le programme doit générer une séquence d'instructions qui trie la pile `a` en ordre croissant, avec le plus petit nombre possible d'opérations.

- Au départ, `a` contient les nombres fournis en argument.
- Le premier argument numérique représente le sommet de la pile.
- `b` est initialement vide.
- Les valeurs peuvent être positives ou négatives.
- Les doublons sont interdits.

Le projet porte notamment sur la complexité algorithmique, le choix d'une stratégie de tri et la réduction du nombre d'opérations.

## 2. Règles générales

- Le projet doit être écrit en C et respecter la Norminette.
- Aucun crash ne doit se produire : segmentation fault, bus error, double free, etc.
- Toute mémoire allouée dynamiquement doit être libérée correctement.
- La compilation doit utiliser `cc` avec `-Wall -Wextra -Werror`.
- Le Makefile ne doit pas effectuer de relink inutile.
- Le Makefile doit au minimum fournir les règles :
  - `$(NAME)`
  - `all`
  - `clean`
  - `fclean`
  - `re`
- Les variables globales sont interdites.
- `libft` est autorisée. Si elle est utilisée, ses sources et son Makefile doivent être placés dans un dossier `libft/`, et le Makefile du projet doit compiler la bibliothèque avant le programme.
- Il est recommandé de créer des programmes de test, même s'ils ne sont pas à rendre.

### Travail en groupe

Le sujet fourni indique que le projet doit être réalisé par **exactement deux apprenants**.

- Les deux personnes doivent contribuer réellement et comprendre tous les algorithmes.
- Les deux logins doivent apparaître dans le dépôt.
- Le README doit expliquer les contributions de chacun.
- Les deux personnes doivent être présentes à la défense et capables d'expliquer n'importe quelle partie du code.

## 3. Les deux piles

On manipule deux piles :

- `a` : pile contenant les nombres à trier.
- `b` : pile auxiliaire, vide au début.

Objectif final : `a` doit être triée en ordre croissant, avec le plus petit élément au sommet, et `b` doit être vide.

## 4. Les opérations autorisées

Chaque opération doit être implémentée conformément à son comportement décrit dans le sujet.

| Instruction | Signification | Effet |
|---|---|---|
| `sa` | swap a | Échange les deux premiers éléments de `a`. Ne fait rien si `a` contient moins de deux éléments. |
| `sb` | swap b | Échange les deux premiers éléments de `b`. Ne fait rien si `b` contient moins de deux éléments. |
| `ss` | swap both | Effectue `sa` et `sb` simultanément. |
| `pa` | push a | Déplace le sommet de `b` vers le sommet de `a`. Ne fait rien si `b` est vide. |
| `pb` | push b | Déplace le sommet de `a` vers le sommet de `b`. Ne fait rien si `a` est vide. |
| `ra` | rotate a | Décale `a` vers le haut : son premier élément devient le dernier. |
| `rb` | rotate b | Décale `b` vers le haut : son premier élément devient le dernier. |
| `rr` | rotate both | Effectue `ra` et `rb` simultanément. |
| `rra` | reverse rotate a | Décale `a` vers le bas : son dernier élément devient le premier. |
| `rrb` | reverse rotate b | Décale `b` vers le bas : son dernier élément devient le premier. |
| `rrr` | reverse rotate both | Effectue `rra` et `rrb` simultanément. |

## 5. Mesure obligatoire du désordre (*disorder*)

Le programme doit calculer le désordre de la pile `a` **avant d'effectuer la moindre opération**.

Le désordre est un nombre compris entre `0` et `1` :

- `0` : la pile est déjà triée dans le bon ordre.
- `1` : la pile est dans l'ordre inverse maximal.
- Entre les deux : la pile contient un certain nombre de paires inversées.

### Calcul

Une paire `(i, j)` est une erreur lorsque `i < j` et `a[i] > a[j]`.

- `mistakes` : nombre de paires inversées.
- `total_pairs` : nombre total de paires, soit `n * (n - 1) / 2`.
- `disorder = mistakes / total_pairs`.

Pseudo-code repris du sujet :

```text
function compute_disorder(stack a):
    mistakes = 0
    total_pairs = 0
    for i from 0 to size(a)-1:
        for j from i+1 to size(a)-1:
            total_pairs += 1
            if a[i] > a[j]:
                mistakes += 1
    return mistakes / total_pairs
```

**Cas particulier à traiter dans l'implémentation :** si `n < 2`, `total_pairs` vaut zéro. Il faut éviter une division par zéro ; le désordre peut être considéré comme `0` pour une pile de zéro ou un élément.

## 6. Les quatre stratégies obligatoires

Le programme doit intégrer quatre stratégies distinctes. La classe de complexité annoncée doit correspondre au **nombre d'opérations Push_swap générées**, et non simplement à la complexité d'un tri classique sur tableau.

### 6.1 Stratégie simple — `O(n²)`

Implémenter au moins un algorithme de cette classe.

Exemples proposés par le sujet :

- Adaptation de l'Insertion Sort.
- Adaptation du Selection Sort.
- Adaptation du Bubble Sort.
- Extraction répétée du minimum ou du maximum.

### 6.2 Stratégie moyenne — `O(n√n)`

Implémenter au moins un algorithme de cette classe.

Exemples proposés :

- Tri par chunks : diviser les éléments en environ `√n` groupes.
- Méthodes de partitionnement par blocs.
- Adaptation du Bucket Sort avec environ `√n` buckets.
- Stratégies fondées sur des intervalles de valeurs (*ranges*).

### 6.3 Stratégie complexe — `O(n log n)`

Implémenter au moins un algorithme de cette classe.

Exemples proposés :

- Radix Sort (LSD ou MSD).
- Adaptation du Merge Sort avec deux piles.
- Adaptation du Quick Sort avec partitionnement des piles.
- Adaptation du Heap Sort.
- Approches utilisant un arbre de Fenwick (*Binary Indexed Tree*).

### 6.4 Stratégie adaptative — conçue par les apprenants

Cette stratégie choisit sa méthode interne selon le désordre calculé avant le tri.

| Régime | Désordre | Complexité exigée dans le modèle Push_swap |
|---|---:|---:|
| Faible | `disorder < 0.2` | `O(n²)` |
| Moyen | `0.2 ≤ disorder < 0.5` | `O(n√n)` |
| Élevé | `disorder ≥ 0.5` | `O(n log n)` |

Le dépôt doit documenter :

1. La justification des seuils choisis.
2. La technique utilisée pour chaque régime.
3. Une justification concise des bornes supérieures de complexité en temps et en espace dans le modèle Push_swap.

## 7. Le programme `push_swap`

### Informations du programme

| Élément | Exigence |
|---|---|
| Nom du programme | `push_swap` |
| Fichiers à rendre | `Makefile`, `*.h`, `*.c` |
| Règles Makefile | `NAME`, `all`, `clean`, `fclean`, `re` |
| Arguments | Une liste d'entiers représentant la pile `a` |
| Libft | Autorisée |
| Description | Trier les piles |

### Fonctions externes indiquées

- `read`
- `write`
- `malloc`
- `free`
- `exit`
- `ft_printf` ou un équivalent écrit par vous-même

### Sélecteur de stratégie

Le programme accepte un sélecteur facultatif :

| Option | Comportement |
|---|---|
| `--simple` | Force la stratégie `O(n²)`. |
| `--medium` | Force la stratégie `O(n√n)`. |
| `--complex` | Force la stratégie `O(n log n)`. |
| `--adaptive` | Force la stratégie adaptative fondée sur le désordre. |
| Aucune option | La stratégie adaptative est utilisée par défaut. |

Chaque stratégie doit être intégrée au même binaire. Un sélecteur doit fonctionner quelle que soit la taille ou le désordre de l'entrée.

### Sortie standard (`stdout`)

- Afficher uniquement les instructions Push_swap.
- Une instruction par ligne, terminée par `\n`.
- Aucun texte supplémentaire ne doit être mélangé au flux d'opérations.
- Si aucun argument n'est fourni, ne rien afficher et rendre la main.

### Gestion des erreurs

En cas d'erreur, afficher exactement :

```text
Error
```

Le message doit être envoyé sur `stderr` et suivi d'un `\n`.

Exemples d'erreurs mentionnées dans le sujet :

- Argument qui n'est pas un entier.
- Entier hors de la plage autorisée par le type `int`.
- Valeurs dupliquées.

## 8. Mode benchmark — `--bench`

Le mode benchmark est facultatif à l'exécution, mais ses fonctionnalités sont exigées par le sujet fourni.

Après le tri, il doit afficher sur `stderr` :

- Le désordre calculé, en pourcentage avec deux décimales.
- Le nom de la stratégie utilisée.
- La classe de complexité théorique annoncée.
- Le nombre total d'opérations.
- Le nombre de fois où chaque opération a été exécutée :
  `sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`.

Le benchmark ne doit apparaître que lorsque le mode correspondant est demandé. Les instructions de tri restent sur `stdout`.

## 9. Exemples d'utilisation

```bash
# Compilation
make

# Stratégie adaptative (par défaut)
./push_swap 4 67 3 87 23

# Forcer la stratégie simple
./push_swap --simple 5 4 3 2 1

# Forcer la stratégie moyenne
./push_swap --medium 4 67 3 87 23

# Forcer la stratégie complexe
./push_swap --complex 4 67 3 87 23

# Choisir explicitement la stratégie adaptative
./push_swap --adaptive 4 67 3 87 23

# Compter les opérations
ARG="4 67 3 87 23"
./push_swap --adaptive $ARG | wc -l

# Vérifier avec le checker fourni
ARG="4 67 3 87 23"
./push_swap --complex $ARG | ./checker_linux $ARG

# Générer un jeu de 500 nombres aléatoires distincts entre 0 et 9999
shuf -i 0-9999 -n 500 > args.txt
./push_swap $(cat args.txt) | wc -l

# Exemples d'entrées invalides
./push_swap --adaptive 0 one 2 3
./push_swap --simple 3 2 3
```

Le sujet donne notamment `OK` comme résultat attendu lorsque la séquence générée trie correctement la pile avec le checker.

## 10. Objectifs de performance

Le nombre d'opérations est vérifié avec le checker pendant l'évaluation.

| Taille de l'entrée | Minimum requis pour passer | Bonne performance | Excellente performance |
|---:|---:|---:|---:|
| 100 nombres aléatoires | moins de `2000` | moins de `1500` | moins de `700` |
| 500 nombres aléatoires | moins de `12000` | moins de `8000` | moins de `5500` |

Ces seuils sont des objectifs de **nombre d'opérations**, pas des temps d'exécution en secondes.

## 11. README obligatoire

Un fichier `README.md` doit être présent à la racine du dépôt.

Sa toute première ligne doit être en italique et respecter ce modèle :

```markdown
*This project has been created as part of the 42 curriculum by <login1>[, <login2>[, ...]].*
```

Le README doit contenir au minimum :

- **Description** : objectif du projet et aperçu de son fonctionnement.
- **Instructions** : compilation, installation éventuelle et exécution.
- **Resources** : documentation, articles, tutoriels et autres références.
- **Utilisation de l'IA** : préciser les tâches pour lesquelles l'IA a été utilisée et les parties concernées.
- **Algorithmes** : explication détaillée et justification des algorithmes sélectionnés.

Des sections supplémentaires peuvent être ajoutées : exemples d'utilisation, fonctionnalités, choix techniques, benchmark, organisation des fichiers, etc.

L'anglais est recommandé ; la langue principale du campus est également acceptée.

## 12. Bonus : programme `checker`

Le bonus consiste à créer un programme `checker` qui vérifie si une suite d'instructions trie correctement les piles.

**Attention :** le bonus n'est évalué que si toute la partie obligatoire est parfaite, y compris la validation de tous les benchmarks sans exception.

### Spécification du checker

| Élément | Exigence |
|---|---|
| Nom | `checker` |
| Fichiers | `*.h`, `*.c` |
| Makefile | Règle `bonus` |
| Arguments | Liste d'entiers représentant `a` |
| Description | Exécuter les opérations reçues sur l'entrée standard |

Fonctionnement :

1. Lire les entiers des arguments ; le premier est le sommet de `a`.
2. Si aucun argument n'est fourni, ne rien afficher et s'arrêter.
3. Lire les instructions depuis `stdin`, une instruction par ligne.
4. Exécuter les instructions sur les piles.
5. Afficher `OK\n` si `a` est triée en ordre croissant **et** si `b` est vide.
6. Afficher `KO\n` dans tous les autres cas.
7. En cas d'argument invalide, de doublon ou d'instruction inconnue/mal formée, afficher `Error\n` sur `stderr`.

Exemple :

```bash
./checker 3 2 1 0
rra
pb
sa
rra
pa
```

Le résultat dépend de l'état final des deux piles. Le sujet précise qu'il n'est pas nécessaire de reproduire exactement le comportement du binaire fourni, mais que la gestion des erreurs est obligatoire.

## 13. Soumission et défense

- Seul le contenu présent dans le dépôt Git est évalué.
- Les deux apprenants doivent être identifiés comme contributeurs.
- Le README doit décrire clairement leurs contributions.
- Les deux apprenants doivent être présents à la peer-evaluation.
- Chacun doit pouvoir expliquer et défendre n'importe quelle partie du code.
- Une petite modification du projet peut être demandée pendant l'évaluation ; il faut donc comprendre réellement les structures de données, les opérations et les algorithmes.

## 14. Checklist de validation

### Projet et compilation

- [ ] Projet écrit en C.
- [ ] Norminette sans erreur.
- [ ] Compilation avec `cc -Wall -Wextra -Werror`.
- [ ] Makefile avec `all`, `clean`, `fclean`, `re`.
- [ ] Pas de relink inutile.
- [ ] Aucune variable globale.
- [ ] Pas de crash, double free ou fuite mémoire.

### Entrées et opérations

- [ ] Liste vide ou absence d'arguments gérée conformément au sujet.
- [ ] Nombres positifs et négatifs acceptés.
- [ ] Limites de `int` vérifiées.
- [ ] Arguments non numériques rejetés.
- [ ] Doublons rejetés.
- [ ] Les 11 opérations sont correctes.
- [ ] `a` finit triée en ordre croissant.
- [ ] `b` finit vide.
- [ ] Les opérations sont écrites seules sur `stdout`, une par ligne.
- [ ] Les erreurs sont écrites sous la forme `Error\n` sur `stderr`.

### Algorithmes et benchmark

- [ ] Stratégie simple `O(n²)` intégrée.
- [ ] Stratégie moyenne `O(n√n)` intégrée.
- [ ] Stratégie complexe `O(n log n)` intégrée.
- [ ] Stratégie adaptative intégrée.
- [ ] Désordre calculé avant toute opération.
- [ ] Seuils adaptatifs respectés.
- [ ] Justification des complexités en nombre d'opérations Push_swap documentée.
- [ ] `--bench` affiche les métriques sur `stderr`.
- [ ] Les seuils de performance pour 100 et 500 nombres sont validés.

### Documentation, groupe et bonus

- [ ] README à la racine, avec la première ligne exigée.
- [ ] Description, instructions et ressources présentes.
- [ ] Utilisation de l'IA documentée.
- [ ] Algorithmes expliqués et justifiés.
- [ ] Contributions des deux apprenants documentées.
- [ ] Les deux logins sont présents dans le dépôt.
- [ ] Bonus `checker` réalisé uniquement après validation complète du mandatory.

---

**Source :** *Push_swap — Because Swap_push doesn’t feel as natural*, sujet fourni, version 1.2 (22 pages).
