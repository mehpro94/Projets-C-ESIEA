#include <stdio.h>

void tailleduplateau(int *a) {
    scanf("%d", a); //On récupère la taille du plateau de jeu
}

void seuil_de_vie(int *b) {
    scanf("%d", b); //On récupère le seuil de vie
}

void nombre_iteration (int *c) {
    scanf("%d", c); //On récupère le nombre de fois pour lequel on "joue" au jeu
}

void initialiserPlateau(int taille, int plateau[][taille]) {
    for (int i = 0; i < taille; i++) {
        for (int j = 0; j < taille; j++) {
            scanf("%d", &plateau[i][j]);
        }
    }    //On initialise le plateau selon les valeurs qui nous sont données par le fichier
}

void afficherPlateau(int taille, int plateau[][taille]) {
    for (int i = 0; i < taille; i++) {
        for (int j = 0; j < taille; j++) {
            printf("%d", plateau[i][j]);
        }
        printf("\n");
    }
}

int sommeVoisins(int i, int j, int taille, int plateau[][taille]) {
int somme = 0;
    for (int di = -1; di <= 1; di++) {   //Calcul de la somme des voisins (horizontaux, verticaux et diagonaux)
        for (int dj = -1; dj <= 1; dj++) {
            if (di != 0 && dj != 0){
            //Dans ce cas on fait rien (exclut les voisins en diagonale)
            } else {
                int ni = i + di;
                int nj = j + dj; //Coordonnées des voisins dans la matrice
                if (ni >= 0 && ni < taille && nj >= 0 && nj < taille) {     //Vérifier les limites de la matrice
                    somme += plateau[ni][nj];
            }
            }
        }
    }
return somme;
}

void miseAJourPlateau(int taille, int seuil, int plateau[][taille], int plateauSuivant[][taille]) {
    for (int i = 0; i < taille; i++) {
        for (int j = 0; j < taille; j++) {
            int somme = sommeVoisins(i, j, taille, plateau);
            if (somme > seuil) {
                plateauSuivant[i][j] = 0; //Cellule meurt si le seuil est dépassé
            } else {
                plateauSuivant[i][j] = plateau[i][j];  //La cellule survit et son compteur aussi et le jeu continue
            }
    }
    }
}

int main() {
    
int taille, seuil, iterations;

tailleduplateau(&taille);
seuil_de_vie(&seuil);
nombre_iteration(&iterations);

int plateau[taille][taille];
int plateauSuivant[taille][taille];

initialiserPlateau(taille, plateau);

for (int iter = 0; iter < iterations; iter++) {
    afficherPlateau(taille, plateau);  //Afficher l'état du plateau avant l'itération
    miseAJourPlateau(taille, seuil, plateau, plateauSuivant);

//Copier le plateau suivant dans le plateau utilisé en temps réel pour la prochaine itération
for (int i = 0; i < taille; i++) {
    for (int j = 0; j < taille; j++) {
        plateau[i][j] = plateauSuivant[i][j];
    }
    }
}

return 0;
}