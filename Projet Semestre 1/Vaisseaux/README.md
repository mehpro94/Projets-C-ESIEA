# Vaisseaux · deux niveaux

Les programmes initiaux modélisent deux flottes sur une grille à deux colonnes. Le premier lit des positions non initialisées. Le second place initialement tous les vaisseaux au même endroit. Le décompte des tirs modifie aussi la borne de la boucle.

Les démonstrations proposent une règle explicite : une case distincte par vaisseau, un tir réussi retire un vaisseau. La première moitié des positions appartient à Alice, la seconde à Bernard. Le niveau 2 affiche aussi le résultat de chaque tir. Ces choix de démonstration ne prétendent pas reproduire le barème du cours.

Depuis la racine, après `make` :

```sh
"./Projet Semestre 1/Vaisseaux/niveau1/exemple" < "Projet Semestre 1/Vaisseaux/entree.txt"
"./Projet Semestre 1/Vaisseaux/niveau2/exemple" < "Projet Semestre 1/Vaisseaux/entree.txt"
```

La première ligne donne le nombre de lignes, le nombre pair de vaisseaux puis le nombre de tirs. Suivent les positions puis les tirs, sous forme de couples ligne-colonne indexés à partir de zéro. Dans l’exemple, le même tir est joué deux fois. Alice gagne 1 à 0.
