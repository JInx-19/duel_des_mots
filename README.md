# 05 \| Duel des mots

## 1. Présentation du projet

**Duel des mots** est une application développée en langage C dans
laquelle un ou deux joueurs doivent former le plus grand nombre possible
de mots à partir d'un ensemble de lettres généré aléatoirement.

Chaque mot proposé est vérifié à l'aide d'un dictionnaire. Le joueur
gagne des points en fonction de la longueur des mots trouvés et peut
obtenir un bonus lorsqu'il utilise toutes les lettres du tirage.

L'application propose plusieurs fonctionnalités complémentaires,
notamment un système d'indices, un solveur automatique, la gestion du
dictionnaire et un classement des meilleurs scores.

Ce projet a pour objectif de mettre en pratique les structures de
données, les algorithmes de recherche, la gestion dynamique de la
mémoire et la sauvegarde persistante des informations.

## 2. Fonctionnalités principales

### 2.1. Gestion des parties

Le programme propose deux modes de jeu :

-   **Mode Solo :** un joueur tente de trouver le maximum de mots
    possibles.
-   **Mode Duel :** deux joueurs jouent à tour de rôle avec le même
    tirage de lettres. Chaque joueur possède son propre score et sa
    propre liste de mots trouvés.

Trois niveaux de difficulté sont disponibles :

  Niveau        Nombre de lettres   Voyelles
  ----------- ------------------- ----------
  Facile                        9          4
  Moyen                         7          3
  Difficile                     6          2

Le tirage est généré aléatoirement et mélangé avant d'être présenté aux
joueurs.

### 2.2. Vérification des mots

Chaque proposition est soumise à plusieurs contrôles :

-   Le mot doit contenir au moins deux lettres.
-   Il doit être composé uniquement de lettres.
-   Il doit pouvoir être formé avec les lettres disponibles dans le
    tirage.
-   Il doit exister dans le dictionnaire.
-   Il ne doit pas avoir déjà été trouvé par le même joueur pendant la
    manche.

### 2.3. Calcul des points

Le système de score repose sur les règles suivantes :

-   Chaque lettre rapporte 10 points.
-   Un bonus de 50 points est accordé lorsqu'un mot utilise toutes les
    lettres du tirage.
-   L'utilisation d'un indice entraîne une pénalité de 10 points.

### 2.4. Commandes disponibles pendant une partie

  Commande   Fonction
  ---------- ------------------------------------
  Un mot     Proposer un mot
  `?`        Obtenir un indice
  `!`        Réafficher les lettres disponibles
  `-`        Annuler le dernier mot trouvé
  `*`        Terminer sa manche

## 3. Modules obligatoires du projet

Conformément au sujet **05 -- Duel des mots**, les modules obligatoires
sont les suivants.

### 3.1. Gestion des lettres proposées

Le programme génère un tirage aléatoire en fonction du niveau de
difficulté sélectionné.

Les lettres sont stockées dans une structure contenant : - Le tableau
des lettres proposées. - Le nombre total de lettres. - Un tableau de
comptage permettant de connaître le nombre d'occurrences de chaque
lettre.

### 3.2. Gestion et consultation du dictionnaire

Le dictionnaire est chargé depuis le fichier `dictionnaire.txt` au
démarrage du programme.

Les mots sont stockés dans un arbre binaire de recherche afin de
faciliter les recherches et d'éviter les doublons.

Le programme permet également de consulter, rechercher et ajouter des
mots au dictionnaire.

### 3.3. Vérification des mots soumis

Lorsqu'un joueur propose un mot, le programme vérifie sa validité et
contrôle que chaque lettre utilisée est disponible en quantité
suffisante dans le tirage.

La recherche dans le dictionnaire permet ensuite de confirmer que le mot
proposé existe.

### 3.4. Gestion des mots trouvés et du score

Les mots trouvés sont enregistrés dans une liste chaînée propre à chaque
joueur.

Le score est calculé selon la longueur du mot et les éventuels bonus.

Le programme empêche un joueur de proposer plusieurs fois le même mot
pendant une manche.

### 3.5. Gestion du déroulement et de la fin d'une partie

Le programme organise les tours des joueurs, permet de terminer une
manche et affiche un récapitulatif final.

En mode Duel, le résultat indique le vainqueur ou une égalité.

## 4. Modules complémentaires

En plus des modules obligatoires, le projet intègre plusieurs
fonctionnalités complémentaires qui enrichissent l'expérience de jeu.

### 4.1. Système d'indices intelligents

Ce module permet au joueur de demander de l'aide lorsqu'il rencontre des
difficultés pour trouver de nouveaux mots.

Le programme sélectionne un mot encore non découvert parmi les solutions
possibles et affiche deux informations : - La longueur du mot. - Sa
première lettre.

L'utilisation d'un indice entraîne une pénalité de 10 points.

**Valeur ajoutée :** cette fonctionnalité apporte une aide progressive
au joueur tout en conservant un aspect stratégique, puisque demander un
indice réduit son score.

### 4.2. Solveur automatique de mots

À la fin de chaque manche, le programme analyse le dictionnaire afin de
déterminer tous les mots pouvant être formés avec les lettres du tirage.

Il affiche : - Le nombre total de mots possibles. - Le nombre de mots
qui n'ont pas été trouvés par les joueurs. - Jusqu'à huit mots
manquants, avec leur longueur et les points qu'ils auraient rapportés.

**Valeur ajoutée :** le solveur permet aux joueurs de découvrir les
possibilités qu'ils ont manquées et de comparer leurs résultats avec les
solutions disponibles. Il apporte également une dimension pédagogique au
jeu.

### 4.3. Classement des meilleurs scores

Le programme conserve les résultats des parties dans le fichier
`scores.txt`.

Le classement affiche les dix meilleurs résultats, avec le nom du
joueur, son score, le niveau de difficulté et le nombre de mots trouvés.

**Valeur ajoutée :** cette fonctionnalité permet de conserver une trace
des performances et encourage les joueurs à améliorer leurs résultats.

### 4.4. Gestion et statistiques du dictionnaire

Le programme propose un menu permettant de : - Rechercher un mot. -
Afficher les mots dans l'ordre alphabétique. - Ajouter un nouveau mot. -
Consulter le nombre total de mots. - Consulter la hauteur de l'arbre
binaire.

**Valeur ajoutée :** cette fonctionnalité permet de gérer et d'examiner
le dictionnaire sans modifier directement le fichier.

## 5. Structures de données utilisées et justification des choix

Le projet utilise quatre structures de données avancées : une liste
chaînée, une pile, une file et un arbre binaire de recherche (ABR).

Chaque structure répond à un besoin précis du fonctionnement de
l'application.

### 5.1. Liste chaînée

La liste chaînée est utilisée pour stocker les mots trouvés par chaque
joueur et pour gérer les résultats du classement.

Chaque élément contient : - Le texte du mot ou le nom du joueur. - Le
score associé. - Le niveau de difficulté. - Le nombre de mots trouvés. -
Un pointeur vers l'élément suivant.

**Pourquoi ce choix ?**

Le nombre de mots trouvés pendant une partie n'est pas connu à l'avance.
Une liste chaînée permet donc d'ajouter dynamiquement des éléments sans
définir une capacité fixe.

Elle facilite également l'insertion, la recherche et la suppression
d'éléments.

Dans le classement, elle permet de maintenir les résultats dans l'ordre
décroissant des scores.

### 5.2. Pile

La pile est utilisée pour gérer l'historique des mots trouvés par chaque
joueur.

Lorsqu'un joueur trouve un mot, celui-ci est empilé dans son historique.

Lorsqu'il utilise la commande `-`, le dernier mot enregistré est dépilé
et supprimé de sa liste de mots trouvés. Les points correspondants sont
également retirés de son score.

**Pourquoi ce choix ?**

La pile fonctionne selon le principe LIFO (*Last In, First Out*),
c'est-à-dire que le dernier élément ajouté est le premier à être retiré.

Ce fonctionnement correspond exactement à l'opération d'annulation du
dernier mot trouvé.

Il permet donc d'implémenter simplement une fonctionnalité d'annulation
sans parcourir tout l'historique.

### 5.3. File

La file est utilisée pour organiser les tours des joueurs en mode Duel.

Les joueurs sont ajoutés dans la file au début de la partie. Après avoir
joué, un joueur qui n'a pas terminé sa manche est replacé à la fin de la
file.

Le joueur situé en tête de la file est toujours celui qui doit jouer.

**Pourquoi ce choix ?**

La file fonctionne selon le principe FIFO (*First In, First Out*),
c'est-à-dire que le premier élément ajouté est le premier à être retiré.

Ce principe permet de respecter naturellement l'ordre de passage des
joueurs et d'assurer une alternance équitable des tours.

Il évite également de gérer manuellement l'ordre des joueurs à chaque
tour.

### 5.4. Arbre binaire de recherche (ABR)

L'arbre binaire de recherche est utilisé pour stocker les mots du
dictionnaire.

Chaque nœud contient un mot et deux liens : - Un lien vers le sous-arbre
gauche, contenant des mots alphabétiquement inférieurs. - Un lien vers
le sous-arbre droit, contenant des mots alphabétiquement supérieurs.

L'ABR permet de : - Rechercher rapidement un mot. - Vérifier l'existence
d'un mot avant son utilisation. - Éviter l'insertion de doublons. -
Afficher les mots dans l'ordre alphabétique grâce au parcours infixe. -
Calculer le nombre de nœuds et la hauteur de l'arbre.

**Pourquoi ce choix ?**

Le dictionnaire peut contenir un grand nombre de mots. Une recherche
séquentielle dans un tableau ou une liste nécessiterait potentiellement
de parcourir de nombreux éléments.

L'ABR permet d'organiser les mots selon leur ordre alphabétique et de
réduire le nombre de comparaisons lors des recherches lorsque l'arbre
est suffisamment équilibré.

Le parcours infixe permet également d'obtenir directement les mots dans
l'ordre alphabétique.

**Remarque :** l'ABR utilisé dans ce projet n'est pas auto-équilibré.
Ses performances dépendent donc de la forme de l'arbre.

## 6. Persistance des données

L'application utilise deux fichiers texte pour conserver les
informations entre les exécutions.

### 6.1. `dictionnaire.txt`

Ce fichier contient les mots du dictionnaire, avec un mot par ligne.

Au démarrage, le programme lit le fichier et insère les mots valides
dans l'ABR.

Lorsqu'un nouveau mot est ajouté depuis le menu du dictionnaire, il est
également enregistré dans ce fichier afin de rester disponible lors des
prochaines exécutions.

### 6.2. `scores.txt`

Ce fichier conserve les résultats des parties.

Chaque ligne contient les informations suivantes, séparées par des
points-virgules :

`nom_joueur;score;difficulte;nombre_de_mots`

Au lancement du Hall of Fame, les résultats sont chargés et organisés
par ordre décroissant des scores.

Le programme conserve au maximum les 100 meilleurs résultats
enregistrés.

## 7. Organisation du programme

Le projet est développé dans un seul fichier source :

`duel_des_mots.c`

Le code est organisé en plusieurs ensembles de fonctions :

  -----------------------------------------------------------------------
  Ensemble                            Responsabilité
  ----------------------------------- -----------------------------------
  Gestion des listes chaînées         Création, insertion, recherche,
                                      suppression et libération

  Gestion de l'ABR                    Insertion, recherche, parcours et
                                      statistiques

  Gestion de la pile                  Empilement, dépilement et
                                      historique

  Gestion de la file                  Ajout et retrait des joueurs

  Gestion du jeu                      Tirage, score, indices et
                                      déroulement des manches

  Gestion des fichiers                Chargement du dictionnaire et
                                      sauvegarde des scores

  Gestion des menus                   Navigation et interactions avec
                                      l'utilisateur
  -----------------------------------------------------------------------

Cette organisation permet de distinguer les différentes responsabilités
du programme et de faciliter sa maintenance.

## 8. Compilation et exécution

### Prérequis

-   Un système disposant d'un compilateur C.
-   GCC.
-   Les fichiers `dictionnaire.txt` et `scores.txt`.

### Compilation sous Linux

Depuis le répertoire du projet, exécuter :

``` bash
gcc -Wall -Wextra -std=c99 duel_des_mots.c -o duel
```

### Exécution

``` bash
./duel
```

Les deux fichiers de données doivent se trouver dans le répertoire
depuis lequel le programme est exécuté, car leurs chemins sont définis
relativement au répertoire courant.

## 9. Contenu du projet

Le dépôt contient les fichiers suivants :

``` text
Duel-des-mots/
│
├── duel_des_mots.c
├── dictionnaire.txt
├── scores.txt
└── README.md
```

-   `duel_des_mots.c` : code source de l'application.
-   `dictionnaire.txt` : base de mots utilisée pendant les parties.
-   `scores.txt` : résultats sauvegardés des joueurs.
-   `README.md` : documentation du projet, de ses fonctionnalités et de
    son utilisation.

## 10. Conclusion

Le projet **Duel des mots** met en pratique plusieurs notions
fondamentales de la programmation en langage C, notamment les structures
de données dynamiques, les fonctions, les pointeurs, les algorithmes de
recherche, la gestion des fichiers et la mémoire dynamique.

L'utilisation combinée d'une liste chaînée, d'une pile, d'une file et
d'un arbre binaire de recherche permet de répondre à différents besoins
du jeu avec des structures adaptées.

Les modules complémentaires, notamment le système d'indices et le
solveur automatique, apportent une réelle valeur ajoutée au
fonctionnement initial du jeu.

Ce projet constitue ainsi une application interactive qui combine
logique de jeu, organisation des données et persistance des
informations.
