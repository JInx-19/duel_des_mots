# 05 | Duel des mots

## 1. Présentation

**Duel des mots** est un jeu en langage C dans lequel un joueur, ou deux joueurs en duel, doivent former des mots à partir d'un tirage de lettres proposé par l'application. Chaque proposition est contrôlée à l'aide d'un dictionnaire. Les mots valides rapportent des points selon leur longueur et, éventuellement, un bonus lorsque toutes les lettres du tirage sont utilisées.

Le projet correspond au sujet **05 – Duel des mots** du document *Sujets de mini-projets en langage C 2026-2027*. Il met en œuvre deux structures de données avancées ayant chacune un rôle concret :

- une **liste chaînée**, pour les mots trouvés et les résultats ;
- un **arbre binaire de recherche (ABR)**, pour organiser et consulter le dictionnaire.

Le programme propose également plusieurs fonctions complémentaires : indices, solveur de fin de manche, Hall of Fame et administration du dictionnaire.

## 2. Fonctionnalités

### 2.1. Modes de jeu

- **Solo :** un joueur joue une manche et essaie de trouver des mots.
- **Duel :** deux joueurs jouent à tour de rôle avec le même tirage. Chacun possède son propre score et sa propre liste de mots trouvés. Le meilleur score remporte le duel ; une égalité est également possible.

Trois niveaux de difficulté sont disponibles :

| Niveau | Nombre de lettres | Voyelles |
|---|---:|---:|
| Facile | 9 | 4 |
| Moyen | 7 | 3 |
| Difficile | 6 | 2 |

**À propos du tirage :** le code actuel utilise des réservoirs prédéfinis de voyelles et de consonnes et un compteur statique pour produire des tirages cycliques. Il ne fait pas appel à un générateur aléatoire. Pour chaque manche, le programme essaie au maximum 500 tirages afin d'en trouver un permettant de former au moins trois mots du dictionnaire. Si ce seuil n'est pas atteint après ces essais, le dernier tirage généré est conservé.

### 2.2. Validation des mots

Un mot proposé est accepté uniquement si :

1. il contient au moins deux lettres ;
2. la saisie contient uniquement des lettres et est normalisée en majuscules ;
3. chaque lettre est disponible dans le tirage en quantité suffisante ;
4. le mot existe dans le dictionnaire ;
5. le même joueur ne l'a pas déjà trouvé pendant cette manche.

Les mots trouvés par un joueur ne sont pas partagés avec l'autre joueur : chacun gère sa propre liste.

### 2.3. Barème

- **10 points par lettre** du mot ;
- **bonus de 50 points** si le mot utilise toutes les lettres du tirage ;
- **pénalité de 10 points** lorsqu'un indice est demandé. Le score ne descend pas en dessous de zéro à la suite de cette pénalité.

### 2.4. Commandes pendant une manche

| Saisie | Action |
|---|---|
| Un mot | Proposer un mot |
| `?` | Demander un indice : longueur et première lettre d'un mot encore non trouvé |
| `!` | Réafficher le tirage |
| `-` | Annuler le dernier mot trouvé et retirer ses points |
| `*` | Terminer sa manche |

En mode Duel, lorsqu'un joueur termine, l'autre continue jusqu'à ce qu'il termine également.

## 3. Correspondance avec les modules obligatoires du sujet

Le sujet 05 demande cinq modules obligatoires. Voici leur correspondance avec les fonctions présentes dans le code.

| Module demandé | Réalisation dans le programme |
|---|---|
| Gestion des lettres proposées | `tirage_t`, `tirer_lettres`, `generer_tirage` et `afficher_tirage` gèrent les lettres, leur nombre et les occurrences de chaque lettre. |
| Gestion et consultation du dictionnaire | Chargement dans l'ABR avec `charger_dictionnaire`, recherche avec `existe_elt`, affichage alphabétique avec `parcours_infixe` et ajout depuis le menu du dictionnaire. |
| Vérification des mots et de leur composition | `normaliser_mot`, `mot_formable` et `traiter_mot` contrôlent la saisie, les lettres disponibles, l'existence dans le dictionnaire et les doublons pour un joueur. |
| Gestion des mots trouvés et du score | Chaque `joueur_t` possède une liste `trouves` et un score. `calculer_points`, `ajouter_fin` et `retirer_dernier` assurent le calcul, l'enregistrement et l'annulation. |
| Déroulement et fin d'une partie | `jouer_partie`, `tour_joueur` et `afficher_recapitulatif` organisent les tours, l'arrêt des joueurs et le bilan final. |

Les cinq modules obligatoires du sujet sont ainsi représentés dans le code.

## 4. Modules complémentaires

Le sujet demande au moins deux modules complémentaires pertinents, distincts des modules obligatoires. Le programme en propose plusieurs.

### 4.1. Système d'indices

La commande `?` permet d'obtenir la longueur et la première lettre d'un mot formable qui n'a pas encore été trouvé par le joueur. Les indices parcourent les solutions possibles et sélectionnent une solution encore disponible. Chaque indice coûte 10 points, sans faire passer le score sous zéro.

**Intérêt :** le joueur reçoit une aide sans que le mot complet lui soit révélé ; la pénalité conserve un enjeu stratégique.

### 4.2. Solveur automatique en fin de manche

À la fin de la manche, le programme parcourt le dictionnaire et identifie les mots pouvant être formés avec le tirage. Il affiche le nombre total de solutions, le nombre de mots manqués par les joueurs et jusqu'à huit mots manqués, avec leur longueur et les points correspondants.

En mode Duel, un mot est considéré comme trouvé s'il figure dans la liste de l'un ou l'autre joueur.

**Intérêt :** le solveur permet de comparer les propositions des joueurs avec les solutions possibles et donne un bilan pédagogique de la manche.

### 4.3. Hall of Fame – Top 10

Les résultats sont enregistrés dans `scores.txt`. Le menu Hall of Fame charge les résultats, les trie par score décroissant dans une liste chaînée et affiche les dix meilleurs résultats : rang, joueur, score, difficulté et nombre de mots trouvés.

**Intérêt :** le classement conserve les performances d'une exécution à l'autre et donne un objectif de progression.

### 4.4. Administration et statistiques du dictionnaire

Le menu Dictionnaire permet de :

- rechercher un mot ;
- afficher tous les mots par ordre alphabétique ;
- consulter le nombre de mots, la hauteur de l'ABR et une hauteur minimale théorique ;
- ajouter un mot au dictionnaire.

Un mot ajouté est inséré dans l'ABR et ajouté au fichier `dictionnaire.txt`.

**Intérêt :** le dictionnaire peut être consulté et enrichi depuis l'application, sans modification manuelle obligatoire du fichier.

## 5. Structures de données et justification

Le code utilise **deux** structures de données avancées parmi celles proposées dans les consignes générales : une liste chaînée et un arbre binaire de recherche. Elles sont toutes les deux utilisées directement dans le fonctionnement du programme.

### 5.1. Liste chaînée simplement chaînée

La structure `element_t` contient :

- `texte` : le mot trouvé ou le nom du joueur dans un résultat ;
- `score` : les points associés ;
- `difficulte` : le niveau enregistré pour un résultat ;
- `nb_mots` : le nombre de mots trouvés pour un résultat ;
- `suivant` : l'adresse de l'élément suivant.

Le type `liste_t` représente la tête de la liste.

La liste est utilisée pour :

- mémoriser les mots trouvés par chaque joueur ;
- rechercher si un mot a déjà été trouvé ;
- retirer le dernier mot trouvé avec `retirer_dernier` ;
- stocker les scores et les maintenir dans l'ordre décroissant avec `inserer_trie` ;
- limiter la liste des scores chargés aux 100 premiers éléments avec `tronquer`.

**Pourquoi une liste chaînée ?**

Le nombre de mots trouvés au cours d'une manche n'est pas connu à l'avance. Une liste chaînée permet d'ajouter dynamiquement des éléments sans fixer à l'avance une capacité maximale. Elle permet aussi de parcourir les mots, de rechercher un élément et de retirer le dernier élément ajouté.

Dans le classement, l'insertion triée permet de conserver les résultats par ordre décroissant de score.

### 5.2. Arbre binaire de recherche (ABR)

La structure `node_t` contient un mot (`mot`), un lien vers le fils gauche et un lien vers le fils droit.

L'ABR est utilisé pour stocker les mots du dictionnaire. La fonction `insert` place chaque mot selon l'ordre lexicographique ; `existe_elt` recherche un mot ; `parcours_infixe` affiche les mots dans l'ordre alphabétique. Les fonctions `nb_noeuds` et `hauteur` calculent les statistiques de l'arbre.

**Pourquoi un ABR ?**

Le dictionnaire peut contenir beaucoup de mots. L'ABR organise les mots selon leur ordre alphabétique et fournit une structure adaptée aux recherches, aux insertions et à l'affichage trié. Il évite également l'insertion d'un mot déjà présent.

**Limite de l'implémentation :** cet ABR n'est pas auto-équilibré. Sa hauteur et les performances des recherches dépendent donc de l'ordre dans lequel les mots sont insérés.

### 5.3. Structures non utilisées

Le code actuel ne définit pas de structure de pile ni de file. La commande `-` retire le dernier élément de la liste chaînée à l'aide de `retirer_dernier` ; elle ne met pas en œuvre une pile distincte. De même, l'alternance des joueurs est gérée par un tableau `joueurs` et un indice `i`, et non par une file.

Cette distinction est importante pour présenter fidèlement les structures réellement implémentées.

## 6. Organisation du code

Le projet est actuellement regroupé dans le fichier source `duel_des_mots.c`. Le code est organisé en groupes de fonctions :

| Groupe | Fonctions / éléments | Rôle |
|---|---|---|
| Liste chaînée | `creer_element`, `ajouter_fin`, `inserer_trie`, `rechercher_mot`, `retirer_dernier`, `free_list` | Création, parcours, insertion, recherche, retrait et libération des listes |
| ABR | `new_node`, `insert`, `existe_elt`, `parcours_infixe`, `nb_noeuds`, `hauteur`, `free_tree` | Stockage et consultation du dictionnaire |
| Tirage et validation | `tirer_lettres`, `generer_tirage`, `mot_formable`, `normaliser_mot` | Création du tirage et contrôle des mots |
| Joueurs et partie | `init_joueur`, `tour_joueur`, `jouer_partie`, `afficher_recapitulatif` | Gestion des joueurs, des tours et du résultat |
| Fichiers | `charger_dictionnaire`, `ajouter_mot_fichier`, `charger_scores`, `enregistrer_score` | Chargement et sauvegarde des données |
| Menus | `menu_dictionnaire`, `afficher_hall_of_fame`, `afficher_regles`, `main` | Navigation et interaction en console |

## 7. Fichiers et persistance

Le programme utilise deux fichiers texte, définis par les constantes `FICHIER_DICTIONNAIRE` et `FICHIER_SCORES`.

### 7.1. `dictionnaire.txt`

- Contient un mot par ligne.
- Est chargé au démarrage dans l'ABR.
- Les mots sont normalisés en majuscules ; les entrées invalides et les doublons ne sont pas ajoutés à l'arbre.
- Les mots ajoutés depuis le menu sont également écrits dans le fichier.

Le dictionnaire doit exister et contenir au moins un mot valide pour que le programme démarre.

### 7.2. `scores.txt`

Chaque résultat est ajouté sur une ligne au format :

```text
nom_joueur;score;difficulte;nombre_de_mots
```

Exemple de format :

```text
Joueur;120;1;8
```

La difficulté est enregistrée sous forme numérique : `1` pour Facile, `2` pour Moyen et `3` pour Difficile.

Les résultats sont chargés dans une liste triée par score décroissant. Le programme conserve au maximum 100 résultats dans la liste chargée et affiche les dix premiers dans le Hall of Fame. L'enregistrement est effectué en mode ajout afin de conserver les résultats précédents. Un score est sauvegardé pour un joueur uniquement s'il a trouvé au moins un mot.

**Emplacement des fichiers :** les chemins sont relatifs au répertoire de travail courant. Il faut donc lancer le programme depuis le dossier qui contient `dictionnaire.txt` et, s'il existe déjà, `scores.txt`. Le fichier `scores.txt` peut être créé lors du premier enregistrement.

## 8. Compilation et exécution

### Prérequis

- Un compilateur C, par exemple GCC ;
- les fichiers `duel_des_mots.c` et `dictionnaire.txt` ;
- un terminal.

### Compilation

Depuis le dossier du projet :

```bash
gcc -Wall -Wextra -std=c99 duel_des_mots.c -o duel
```

### Exécution

```bash
./duel
```

Le programme charge le dictionnaire au démarrage. Si le fichier est absent, inaccessible ou ne contient aucun mot valide, il affiche une erreur et s'arrête.

## 9. Arborescence attendue du dépôt

```text
Duel-des-mots/
├── duel_des_mots.c
├── dictionnaire.txt
├── scores.txt          # créé / alimenté lors des sauvegardes
└── README.md
```

- `duel_des_mots.c` : code source ;
- `dictionnaire.txt` : dictionnaire nécessaire au démarrage ;
- `scores.txt` : historique des scores, créé ou alimenté par le programme ;
- `README.md` : présentation, documentation et instructions d'exécution.

## 10. Fiabilité et contrôles présents

Le code comporte plusieurs contrôles liés aux consignes générales :

- validation des choix numériques des menus ;
- contrôle des saisies de mots et normalisation en majuscules ;
- vérification de la disponibilité de chaque lettre et de sa quantité ;
- refus des mots absents du dictionnaire ou déjà trouvés par le même joueur ;
- refus des doublons lors de l'insertion dans l'ABR ;
- vérification des échecs d'allocation dans les fonctions de création ;
- vérification de l'ouverture et de l'écriture des fichiers de sauvegarde ;
- libération des listes et de l'arbre à la fin de leur utilisation.

Les fichiers de données doivent respecter les formats indiqués dans cette documentation.

## 11. Conclusion

**Duel des mots** réalise les cinq modules obligatoires du sujet 05 et ajoute plusieurs fonctionnalités complémentaires : indices, solveur, classement persistant et gestion du dictionnaire. La liste chaînée répond aux besoins de stockage dynamique des mots trouvés et des scores, tandis que l'ABR organise le dictionnaire et permet sa recherche et sa consultation alphabétique.

La documentation décrit volontairement les mécanismes réellement présents dans le code : notamment le tirage cyclique, l'utilisation de deux structures avancées et l'absence de pile ou de file distincte.
