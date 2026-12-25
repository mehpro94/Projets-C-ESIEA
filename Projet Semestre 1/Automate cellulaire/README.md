# Automate cellulaire à seuil

Chaque case additionne sa valeur et celles des quatre voisines orthogonales présentes dans la grille. Si la somme dépasse le seuil, sa nouvelle valeur devient zéro. Deux tableaux permettent de traiter toute une génération avant de modifier la grille.

L’entrée contient la dimension, le seuil, le nombre d’itérations puis les valeurs de la matrice. L’affichage a lieu **avant** chaque mise à jour.

Après `make`, lancer `"./Projet Semestre 1/Automate cellulaire/exemple" < "Projet Semestre 1/Automate cellulaire/entree.txt"` depuis la racine. Avec le seuil 2, le centre de la croix disparaît à la deuxième image et les quatre bras restent actifs.
