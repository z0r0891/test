# Plan détaillé : push_swap

## 1. Ce que le sujet exige

### Obligatoire

- Programme `push_swap` en C, Norme respectée, sans variable globale.
- Fonctions autorisées : `read`, `write`, `malloc`, `free`, `exit`, plus un `ft_printf` ou équivalent codé par vous. Libft est autorisée.
- Makefile avec `$(NAME)`, `all`, `clean`, `fclean`, `re`, flags `-Wall -Wextra -Werror`, sans relink.
- 11 opérations : `sa sb ss pa pb ra rb rr rra rrb rrr`, une par ligne sur stdout.
- 4 stratégies dans le même binaire : Simple O(n²), Medium O(n√n), Complex O(n log n), Adaptive.
- Sélecteurs : `--simple`, `--medium`, `--complex`, `--adaptive` (défaut), et `--bench`.
- Mesure du désordre avant tout mouvement.
- Gestion d'erreurs : `Error\n` sur **stderr** (non-entier, hors plage int, doublon).
- Aucun argument : aucun affichage.
- README avec les sections demandées.

### Seuils de performance

| Taille | Pass | Bon | Excellent |
|---|---|---|---|
| 100 nombres | < 2000 | < 1500 | < 700 |
| 500 nombres | < 12000 | < 8000 | < 5500 |

### Bonus

Programme `checker`, évalué uniquement si la partie obligatoire est parfaite (tous les benchmarks validés).

## 2. Architecture proposée

```
push_swap/
├── include/
│   └── push_swap.h
├── src/
│   ├── stack/
│   │   ├── stack_init.c
│   │   ├── stack_utils.c
│   │   └── stack_free.c
│   ├── operations/
│   │   ├── push.c
│   │   ├── swap.c
│   │   └── rotate.c
│   └── algorithms/
│       ├── bubble_sort.c
│       ├── chunk_sort.c
│       └── radix_sort.c
└── Makefile
```

### Structures principales

```c
typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
	struct s_node	*back;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	int		size;
}	t_node;

typedef struct s_stats
{
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
	int	total;
}	t_stats;

typedef struct s_ctx
{
	t_node	a;
	t_node	b;
	t_stats	stats;
	int		bench;
	int		strategy;
	double	disorder;
}	t_ctx;
```

Le contexte `t_ctx` passé en paramètre remplace les variables globales (interdites). Chaque opération incrémente son compteur dans `stats` puis écrit son nom sur stdout.

## 3. Étapes de réalisation

### Phase 1 : Fondations (parsing, piles, opérations)

1. **Makefile** : compile libft via son propre Makefile, puis le projet ; pas de relink ; règle `bonus` prévue dès le départ.
2. **Parsing des arguments**
   - Détecter les flags (`--simple`, `--medium`, `--complex`, `--adaptive`, `--bench`) puis les nombres.
   - Rejeter : non-entier (`one`, `+`, `-`, `1a`), dépassement de `INT_MIN/INT_MAX` (conversion via `long`), doublons, chaîne vide.
   - Flag inconnu ou plusieurs sélecteurs de stratégie : décider d'un comportement (Error) et le documenter.
   - Aucun argument : retour immédiat sans rien afficher.
3. **Structure de pile** : liste doublement chaînée (rotations en O(1)).
4. **Les 11 opérations** : une fonction commune qui incrémente le compteur et écrit l'opération. `ss`, `rr`, `rrr` comptent comme **une** opération chacune.
5. **Libération mémoire** : une fonction unique `free_all(ctx)` appelée sur tous les chemins (erreur et succès).

### Phase 2 : Outils communs

1. **Calcul du désordre** : formule exacte du sujet (paires inversées / paires totales), en `double`, avec `n < 2` donnant `0`. Calculé avant le premier mouvement. Complexité O(n²), acceptable car exécuté une seule fois.
2. **Normalisation en index** : remplacer chaque valeur par son rang (0 à n-1). Cela simplifie radix, chunks et comparaisons.
3. **Fonctions utilitaires** : `is_sorted`, position du min/max, coût de rotation (`ra` ou `rra` selon la position la plus proche).

### Phase 3 : Les quatre stratégies

#### 3.1 Simple, O(n²) : sélection (extraction du min)

- Pour chaque étape : amener le plus petit élément en haut de A avec `ra` ou `rra` (le chemin le plus court), puis `pb`.
- À la fin, `pa` n fois.
- Cas particuliers dédiés : n=2 (`sa` si besoin), n=3 (au plus 2 opérations), n=5 (push des 2 plus petits, tri de 3, retour).
- Justification : chaque élément coûte au plus O(n) rotations, donc O(n²) opérations.

#### 3.2 Medium, O(n√n) : chunks

- Découper les rangs en environ √n tranches (pour 100 éléments environ 5 à 7 chunks, pour 500 environ 11 à 13 ; à calibrer).
- Phase 1 : pousser vers B tous les éléments du chunk courant, en parcourant A par le chemin le plus court (`ra` ou `rra`). Option : `rb` sur les petits éléments d'un chunk pour pré-trier B.
- Phase 2 : rapatrier dans A en allant toujours chercher le **max** de B (`rb` ou `rrb` selon la distance, puis `pa`).
- Justification : n éléments, chacun coûte O(√n) déplacements, donc O(n√n).
- C'est la stratégie la plus efficace pour viser « excellent » (< 700 pour 100, < 5500 pour 500).

#### 3.3 Complex, O(n log n) : radix LSD binaire

- Sur les index normalisés : pour chaque bit (de 0 à log₂ n), parcourir A : si le bit vaut 0, `pb`, sinon `ra` ; puis tout renvoyer avec `pa`.
- Nombre de passes ≈ ⌈log₂ n⌉, chaque passe coûte O(n), donc O(n log n).
- Alternatives : quick sort par partition sur deux piles, ou merge sort.

#### 3.4 Adaptive (selon le désordre mesuré)

| Désordre | Complexité imposée | Technique suggérée |
|---|---|---|
| < 0.2 | O(n²) | Insertion/sélection adaptée aux listes presque triées |
| 0.2 à < 0.5 | O(n√n) | Chunks |
| >= 0.5 | O(n log n) | Radix (ou meilleur) |

- Pour le régime < 0.2, une insertion qui ne déplace que les éléments hors place est idéale : peu d'inversions donne peu de mouvements.
- Une liste aléatoire a un désordre proche de 0.5. Le résultat d'évaluation dépend donc de ce que fait l'adaptatif autour de ce seuil : testez les deux côtés et gardez le plus performant pour les tailles 100 et 500.
- Les seuils 0.2 et 0.5 sont imposés par le sujet ; le README doit justifier **les techniques choisies** et la borne de complexité de chaque régime.

### Phase 4 : Mode benchmark (`--bench`)

Après le tri, écrire sur **stderr** (le flux d'opérations reste sur stdout) :

```
[bench] disorder: 49.93%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 7997
[bench] sa: 0 sb: 0 ss: 0 pa: 500 pb: 500
[bench] ra: 4840 rb: 1098 rr: 0 rra: 0 rrb: 1059 rrr: 0
```

- Désordre en pourcentage avec deux décimales.
- Nom de la stratégie utilisée et sa classe de complexité (pour l'adaptatif, afficher la classe du régime choisi, comme dans l'exemple du sujet).
- Rien ne doit s'afficher sans `--bench`.

### Phase 5 : Optimisations (pour viser « excellent »)

- Fusionner les opérations consécutives : `ra` + `rb` donne `rr`, `rra` + `rrb` donne `rrr`, `sa` + `sb` donne `ss`.
- Supprimer les paires inutiles (`pa` suivi de `pb`, `ra` suivi de `rra`).
- Pour garder ces optimisations, stocker les opérations dans un buffer puis les filtrer avant l'affichage (ajuster les compteurs en conséquence).
- Affiner le nombre de chunks et le sens de rotation dans le chunk.

### Phase 6 : Tests et validation

1. **Cas limites** : 0 argument, 1 argument, déjà trié, ordre inverse, `INT_MIN`/`INT_MAX`, doublons, texte, `""`, signes seuls.
2. **Correction** : vérifier chaque stratégie avec le checker fourni ou le vôtre :
   ```
   ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' '); ./push_swap --simple $ARG | ./checker_linux $ARG
   ```
   Répéter pour `--medium`, `--complex`, `--adaptive`.
3. **Performance** : script qui lance 100 à 500 tirages aléatoires pour n=100 et n=500 et affiche min, moyenne et max. Vérifier que le **pire cas** reste sous les seuils.
4. **Mémoire** : `valgrind --leak-check=full` sur succès et sur erreurs.
5. **Norme** : `norminette` sur tous les `.c` et `.h` (25 lignes par fonction, 5 fonctions par fichier, 4 paramètres max).
6. **Makefile** : `make` deux fois de suite (pas de relink), `make re`, `make fclean`.
7. **Flags** : chaque sélecteur doit fonctionner quelle que soit la taille et le désordre de l'entrée.

### Phase 7 : README

- **Première ligne en italique** : *This project has been created as part of the 42 curriculum by login1, login2.*
- Section **Description** : but et vue d'ensemble.
- Section **Instructions** : compilation, exécution, flags, exemples.
- Section **Resources** : références (articles sur radix, chunk sort, complexité) **et** description précise de l'usage de l'IA (pour quelles tâches, quelles parties).
- **Explication et justification détaillées des 4 algorithmes** : principe, complexité en nombre d'opérations push_swap (temps et espace), pourquoi ce choix.
- **Stratégie adaptative** : rationale, techniques par régime, borne supérieure pour chaque régime.
- **Contributions de chacun des deux membres** (obligatoire).

### Phase 8 : Bonus `checker` (seulement si tout le reste est parfait)

- Lit les opérations sur stdin (une par ligne), les exécute, affiche `OK` si A est triée et B vide, sinon `KO`.
- Erreurs sur stderr : non-entier, doublon, dépassement d'int, instruction inconnue ou mal formée.
- Fichiers `*_bonus.c` / `*_bonus.h`, règle `bonus` dans le Makefile (norme appliquée aussi aux bonus).
- Réutiliser la pile et les opérations de la partie obligatoire (sans l'affichage ni les compteurs).

## 4. Répartition entre les deux membres

Le sujet impose que **les deux** comprennent et sachent défendre tout le code.

| Membre A | Membre B |
|---|---|
| Parsing et gestion d'erreurs | Calcul du désordre et normalisation |
| Piles et 11 opérations | Stratégies simple et medium |
| Makefile et libération mémoire | Stratégies complex et adaptive |
| Mode `--bench` | Optimisation des opérations |
| Checker (bonus) | Scripts de test de performance |
| README : instructions et usage | README : algorithmes et complexité |

Faites une relecture croisée de chaque module et expliquez-vous mutuellement vos algorithmes : en soutenance, une petite modification de code peut être demandée sur n'importe quelle partie.

## 5. Calendrier indicatif

1. **Jours 1-2** : phase 1 (parsing, piles, opérations, Makefile).
2. **Jour 3** : phase 2 (désordre, normalisation) et stratégie simple.
3. **Jours 4-5** : medium (chunks) et complex (radix).
4. **Jour 6** : adaptive et `--bench`.
5. **Jours 7-8** : optimisation et tests de performance.
6. **Jour 9** : norme, valgrind, README.
7. **Jour 10** : bonus checker, relecture croisée, préparation de la soutenance.

## 6. Pièges à éviter

- Compter `ss`, `rr`, `rrr` comme une seule opération.
- Écrire `Error` sur **stdout** au lieu de **stderr**.
- Oublier de libérer la mémoire sur les chemins d'erreur.
- Calculer le désordre après avoir commencé à manipuler les piles.
- Utiliser un `int` pour parser (dépassement non détecté) : passer par un `long`.
- Annoncer une complexité qui ne correspond pas au nombre d'opérations générées (elle se mesure en opérations push_swap, pas en complexité d'un tri sur tableau).
- Tester seulement sur 100 et 500 nombres : vérifier aussi 2, 3, 5 et des tailles impaires.
