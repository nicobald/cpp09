# CPP Module 09

# ex00 - Bitcoin Exchange

## Utilisation

```
cd ex00
make
./btc input.txt
```

Le programme lit `data.csv` (dans le dossier courant) puis le fichier passe en argument.
Chaque ligne du fichier doit etre au format `date | value`.

## Conteneur

`std::map<std::string, double>` : la cle est la date, la valeur est le taux.
La map trie ses cles toute seule, et comme les dates sont au format `AAAA-MM-JJ`
l'ordre alphabetique est aussi l'ordre chronologique. Ca permet de trouver
facilement la date inferieure la plus proche avec `upper_bound`.

## Fonctionnement

### main.cpp

- `argc != 2` : pas d'argument (ou trop), on affiche `Error: could not open file.`
- `std::cout.precision(10)` : par defaut cout affiche 6 chiffres significatifs,
  donc `47115930` sortirait en `4.71159e+07`. Avec 10 les gros resultats
  s'affichent en entier.
- `load_data` puis `process_file` : chacune renvoie 1 si le fichier ne s'ouvre pas.

### load_data

- ouvre `data.csv`, erreur si ca echoue
- un premier `getline` tout seul pour sauter l'en-tete `date,exchange_rate`
- pour chaque ligne : on cherche la virgule, ce qui est avant est la date,
  ce qui est apres est le taux
- `strtod` convertit le taux en double et on le range dans la map

### process_file

- ouvre le fichier, `Error: could not open file.` si ca echoue
- si le premier `getline` echoue le fichier est vide, on sort sans rien afficher
- si la premiere ligne est `date | value` on l'ignore, sinon on la traite
- chaque ligne suivante part dans `process_line`. Cette fonction ne renvoie rien :
  une ligne fausse affiche son erreur et la boucle continue, donc tout le
  fichier est traite

### process_line

1. on cherche le separateur exact `" | "`. Absent : `bad input` avec la ligne
2. la date est avant le separateur, la valeur apres (`pos + 3` saute le separateur)
3. si la date ou la valeur a un mauvais format : `bad input`
4. si la valeur commence par `-` : `not a positive number`
   (test sur le caractere pour que `-0` soit aussi refuse)
5. conversion en double, `too large a number` au dessus de 1000
6. `upper_bound(date)` renvoie la premiere date strictement plus grande
7. si c'est `begin()` il n'y a aucune date inferieure ou egale dans la base : `bad input`
8. `it--` recule d'un cran : on tombe sur la date exacte si elle existe,
   sinon sur la date inferieure la plus proche
9. on affiche `date => valeur = valeur * taux`

### check_date

- 10 caracteres exactement
- tirets aux positions 4 et 7
- tout le reste doit etre des chiffres
- `atoi` sur les 3 morceaux (sans risque, ce sont des chiffres)
- mois entre 1 et 12
- `max_day` = 31 par defaut, 30 pour avril juin septembre novembre,
  28 ou 29 pour fevrier selon `is_leap_year`
- jour entre 1 et `max_day`

### is_leap_year

L'ordre des tests compte :

- divisible par 400 : bissextile (2000, 2400)
- sinon divisible par 100 : pas bissextile (1900, 2100)
- sinon divisible par 4 : bissextile (2012, 2024)
- sinon non

### check_value

- valeur vide refusee
- un `-` au debut est tolere ici, c'est `process_line` qui affiche le bon message
- chaque caractere est soit un chiffre, soit un point, sinon refus
  (ca elimine `abc`, `1e3`, `nan`, `+5`, les espaces)
- il faut au moins un chiffre et au plus un point

## Cas particuliers

| Entree | Sortie |
|---|---|
| date avant 2009-01-02 | `bad input` (pas de date inferieure dans la base) |
| date apres la fin de la base | dernier taux connu |
| `2012-02-29` | valide |
| `2011-02-29`, `2100-02-29` | `bad input` |
| `1000` | valide |
| `1000.01` | `too large a number` |
| `-0` | `not a positive number` |
| `.5` et `5.` | valides (0.5 et 5) |
| fichier vide | rien, pas d'erreur |

## Questions pour la soutenance

1. Pourquoi une map et pas un vector ?
2. Que renvoie `upper_bound` si la date est apres la derniere de la base,
   et pourquoi le `it--` marche quand meme ?
3. Pourquoi `2000-02-29` donne `bad input` alors que 2000 est bissextile ?
4. Pourquoi `check_value` accepte le `-` alors que les negatifs sont interdits ?

# ex01 - RPN

## Utilisation

```
cd ex01
make
./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"
```

Le programme prend une expression en notation polonaise inverse dans un seul
argument et affiche le resultat. En cas d'erreur il affiche `Error` sur la
sortie d'erreur.

## Conteneur

`std::stack<int, std::list<int> >` : en notation polonaise inverse un operateur
s'applique toujours aux deux derniers nombres lus. Une pile donne exactement ca :
on empile les nombres, et a chaque operateur on depile les deux du dessus.

Par defaut une stack est construite sur une deque. Ici elle est construite sur
une list pour que la deque reste libre pour l'ex02.

## Fonctionnement

### main.cpp

- `argc != 2` : l'expression doit etre dans un seul argument entre guillemets,
  sinon `Error`
- `RPN rpn;` : cree l'objet, la pile est vide
- `calculate(argv[1])` renvoie 1 en cas d'erreur, le main renvoie alors 1

### calculate

La boucle parcourt la chaine caractere par caractere.

1. un espace : on passe au caractere suivant
2. le caractere suivant doit etre un espace ou la fin de la chaine, sinon `Error`.
   C'est ce qui refuse `10 2 +`, `89+`, `-1 2 +` et `1.5 2 +`
3. un chiffre : on l'empile. `input[i] - '0'` transforme le caractere en nombre
   (`'7' - '0'` = 7)
4. un operateur `+ - * /` : on appelle `do_operation`, `Error` si elle renvoie 1
5. n'importe quel autre caractere : `Error` (parentheses, lettres, tabulation...)

Apres la boucle il doit rester exactement un nombre dans la pile :

- 0 nombre : la chaine etait vide ou ne contenait que des espaces
- 2 nombres ou plus : il manque un operateur (`1 2`)
- 1 nombre : c'est le resultat, on l'affiche avec `top()`

### do_operation

1. s'il y a moins de deux nombres dans la pile on renvoie 1 (`1 +` ou `+`)
2. `top()` lit le nombre du dessus et `pop()` l'enleve. `pop()` ne renvoie rien,
   c'est pour ca qu'il faut les deux
3. le premier depile est `b`, le deuxieme est `a`. L'ordre compte pour `-` et `/` :
   dans `3 4 -` on empile 3 puis 4, donc on depile 4 (b) puis 3 (a) et on calcule
   `a - b` = -1
4. on empile le resultat
5. pour la division, si `b` vaut 0 on renvoie 1 au lieu de diviser

### Exemple pas a pas : `7 7 * 7 -`

| Caractere | Action | Pile |
|---|---|---|
| `7` | empile | 7 |
| `7` | empile | 7 7 |
| `*` | depile 7 et 7, empile 49 | 49 |
| `7` | empile | 49 7 |
| `-` | depile 7 et 49, empile 42 | 42 |

Il reste un seul nombre : on affiche 42.

## Cas particuliers

| Entree | Sortie |
|---|---|
| `5` | 5 |
| `3 4 -` | -1 |
| `7 2 /` | 3 (division entiere) |
| `1 0 /` | `Error` |
| `1 +`, `1 2`, `1 2 + +` | `Error` |
| `(1 + 1)` | `Error` |
| `10 2 +`, `89+` | `Error` |
| chaine vide ou que des espaces | `Error` |
| pas d'argument ou plusieurs | `Error` |
| resultat qui depasse un int | resultat faux, pas de crash |

## Questions pour la soutenance

1. Pourquoi une stack et pas un autre conteneur ?
2. Pourquoi la stack est construite sur une list ?
3. Dans `do_operation`, pourquoi le premier nombre depile est celui de droite ?
4. Pourquoi faut-il `top()` puis `pop()` ?
5. Pourquoi `1 2` donne `Error` alors que les deux nombres sont valides ?

# ex02 - PmergeMe

## Utilisation

```
cd ex02
make
./PmergeMe 3 5 9 7 4
./PmergeMe `shuf -i 1-100000 -n 3000 | tr "\n" " "`
```

Le programme trie une suite d'entiers positifs avec l'algorithme de
Ford-Johnson (merge-insertion sort). Chaque nombre est un argument separe.
En cas d'erreur il affiche `Error` sur la sortie d'erreur.

Source de l'algorithme : Donald Knuth, The Art of Computer Programming,
volume 3, section 5.3.1, "Merge insertion", page 184.

## Conteneurs

`std::vector<int>` et `std::deque<int>`. Les deux permettent l'acces par
index avec `[]` et l'insertion au milieu, ce dont l'algorithme a besoin.
Il y a une fonction par conteneur (`sort_vector` et `sort_deque`), la logique
est la meme dans les deux.

Difference de temps : un vector est un seul bloc de memoire, une deque est
faite de plusieurs blocs. L'acces par `[]` coute donc plus cher dans la deque,
et elle est plus lente (environ 10 fois sur 3000 elements).

## L'algorithme en 5 etapes

1. on groupe les nombres par paires, dans chaque paire on separe le grand du petit
2. on trie les grands en rappelant la meme fonction (recursion)
3. on range les petits dans le meme ordre que leurs grands tries
4. le premier petit va en tete de la chaine sans comparaison
5. on insere les autres petits par recherche binaire, dans l'ordre de Jacobsthal

Le but de l'algorithme est de faire le moins de comparaisons possible.

## Fonctionnement

### main.cpp

- `argc < 2` : aucun nombre, `Error`
- `check_args` verifie tous les arguments avant de commencer, `Error` si un seul est faux
- `run` fait l'affichage, le tri et la mesure du temps

### check_args

Pour chaque argument :

- vide ou plus de 10 caracteres : erreur (un int a 10 chiffres maximum)
- un caractere qui n'est pas un chiffre : erreur. Ca refuse `-1`, `+3`, `1.5`, `3x`
- `atol` convertit en long, erreur si ca depasse 2147483647 (le plus grand int).
  Le test de longueur juste avant garantit que le long ne deborde pas

### run

- affiche `Before:` avec les arguments tels quels
- `clock()` avant, on remplit le vector avec `atoi`, on trie, `clock()` apres.
  Le remplissage est dans la mesure parce que le sujet demande de compter
  aussi la gestion des donnees
- `(end - start) / CLOCKS_PER_SEC` donne des secondes, `* 1000000` des microsecondes
- pareil pour la deque
- affiche `After:` avec le vector trie, puis les deux temps

### sort_vector (sort_deque est identique)

**Condition d'arret**

- moins de 2 elements : c'est deja trie, on sort. C'est ce qui arrete la recursion

**Etape 1 : les paires**

- la boucle avance de 2 en 2. `i + 1 < v.size()` evite de prendre un element
  qui n'a pas de voisin
- dans chaque paire le plus grand va dans `big`, le plus petit dans `small`,
  au meme index. `big[j]` et `small[j]` forment donc toujours une paire
- si le nombre d'elements est impair, le dernier n'est dans aucune paire

**Etape 2 : la recursion**

- `chain` est une copie de `big`, et on appelle `sort_vector(chain)`
- apres l'appel `chain` contient les grands tries. C'est la chaine principale

**Etape 3 : aligner les petits**

- le tri a melange les grands, il faut retrouver le petit de chacun
- pour chaque grand trie `chain[i]`, on cherche sa valeur dans `big`
  et on ajoute le petit correspondant `small[j]` dans `pend`
- `used[j]` note qu'une paire est deja prise. Sans ca, avec des doublons,
  on reprendrait deux fois la meme paire
- a la fin `pend[i]` est le petit de `chain[i]`, donc `pend[i] <= chain[i]`
- l'element seul (taille impaire) est ajoute a la fin de `pend`

**Etape 4 : le premier petit**

- `pend[0]` est plus petit que `chain[0]`, qui est le plus petit des grands.
  Il va donc forcement en premiere place : aucune comparaison

**Etape 5 : l'insertion**

- `prev` et `curr` sont deux nombres de Jacobsthal qui se suivent : 1 et 3,
  puis 3 et 5, puis 5 et 11, puis 11 et 21...
  Le suivant se calcule avec `curr + 2 * prev`
- a chaque tour on insere les petits numero `curr` jusqu'a `prev + 1`,
  en descendant : le 3e puis le 2e, ensuite le 5e puis le 4e, ensuite du 11e au 6e
- `top` : s'il reste moins de petits que `curr`, on part du dernier
- `pend[i - 1]` : les numeros commencent a 1 mais les index a 0
- `limit` est la taille de la zone de recherche : 3, puis 7, puis 15
  (`limit * 2 + 1`). Le petit va avant son grand, et grace a l'ordre de
  Jacobsthal son grand est toujours dans les `limit` premiers elements.
  Pas besoin de chercher plus loin
- `end` : si la chaine est plus courte que `limit` on prend toute la chaine
- `std::lower_bound` fait la recherche binaire dans cette zone et renvoie
  la position ou inserer. `chain.insert` insere le petit
- la boucle s'arrete quand `prev` a depasse le nombre de petits
- `v = chain` : on recopie le resultat dans le conteneur d'origine

**Pourquoi 3, 7, 15 ?** Une recherche binaire parmi 3 elements coute 2
comparaisons, parmi 7 elle en coute 3, parmi 15 elle en coute 4. Parmi 4
elements elle en couterait deja 3. L'ordre de Jacobsthal fait en sorte que la
zone de recherche ait toujours exactement une de ces tailles, pour ne jamais
gaspiller une comparaison.

### Exemple pas a pas : `3 5 9 7 4`

| Etape | Resultat |
|---|---|
| paires | (3,5) et (9,7), 4 reste seul |
| `big` / `small` | big = 5 9, small = 3 7 |
| recursion sur 5 9 | chain = 5 9 |
| `pend` | 3 (petit de 5), 7 (petit de 9), 4 (element seul) |
| premier petit en tete | chain = 3 5 9 |
| insere le 3e petit (4) dans les 3 premiers | chain = 3 4 5 9 |
| insere le 2e petit (7) dans les 3 premiers | chain = 3 4 5 7 9 |

Pour le 7 la zone de recherche est `3 4 5` : il est plus grand que les trois,
donc il va juste apres, c'est a dire juste avant son grand 9.

## Cas particuliers

| Entree | Sortie |
|---|---|
| aucun argument | `Error` |
| `-1 2`, `1 a 3`, `1.5`, `+3` | `Error` |
| `2147483648` | `Error` |
| `"3 5 9"` dans un seul argument | `Error` |
| `42` | Before 42, After 42 |
| doublons | tries normalement |
| `0` | accepte |
| `shuf -i 1-1000 -n 3000` | 1000 elements (shuf ne repete pas sans `-r`) |

## Questions pour la soutenance

1. Pourquoi vector et deque ?
2. Pourquoi la deque est plus lente que le vector ?
3. Pourquoi le premier petit s'insere sans comparaison ?
4. A quoi sert l'ordre de Jacobsthal, pourquoi ne pas inserer les petits dans l'ordre ?
5. A quoi sert `limit` et pourquoi il vaut 3 puis 7 puis 15 ?
6. A quoi sert le tableau `used` ?
7. Qu'est ce qui arrete la recursion ?
