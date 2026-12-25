# Projets en C · Mehdi Zermani

Cinq travaux de programmation de l’ESIEA, de la manipulation de tableaux à la représentation de nombres binaires. Les deux niveaux du jeu de vaisseaux sont regroupés.

| Projet | Sujet | Fichier compilé |
|---|---|---|
| [Produits palindromes](Projet%20Semestre%201/Palindromes/) | Boucles imbriquées, miroir décimal | Original |
| [Automate cellulaire](Projet%20Semestre%201/Automate%20cellulaire/) | Matrices et mises à jour simultanées | Original |
| [BigBinary](Projet%20Semestre%202/BigBinary/) | Tableaux de bits et gestion de la mémoire | Démonstration |
| [Vaisseaux](Projet%20Semestre%201/Vaisseaux/) | Coordonnées, tirs et décompte des équipes | Deux démonstrations |
| [Potoos](InterSemestriel/Potoos/) | Tri fusion et permutation d’indices | Démonstration sans le correcteur de cours |

## Compiler et tester

Sous Linux ou WSL avec GCC, GNU Make et Python 3, depuis la racine du dépôt :

```sh
make
make test
echo 1000000 | "./Projet Semestre 1/Palindromes/exemple"
"./Projet Semestre 1/Automate cellulaire/exemple" < "Projet Semestre 1/Automate cellulaire/entree.txt"
make clean
```

## Provenance

Les six sources C portant leurs noms de remise reprennent à l’identique les fichiers fournis par Mehdi Zermani. Les fichiers `demo.c`, les exemples, les tests et la documentation ont été préparés avec l’aide de l’IA pour le portfolio. Les variantes sont séparées pour que les travaux remis à l’école restent identifiables.

Les tests vérifient les cas décrits dans chaque dossier. Les exercices d’origine supposent des entrées bien formées et de petites dimensions. Utiliser les exemples fournis. Le programme BigBinary d’origine présente des erreurs de gestion mémoire. Le niveau 1 d’origine lit des positions non initialisées et le programme Potoos dépend d’une fonction absente. La commande `make` choisit les versions de démonstration pour ces exercices.
