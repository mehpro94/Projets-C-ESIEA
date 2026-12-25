// Adaptation de démonstration avec assistance IA. Original conservé dans Niveau2_Classe_14_MEHDI_ZERMANI_2024.c.
#include <stdio.h>
#include <stdlib.h>

int coupValide(int x, int y, int taille) 
{
    return (x >= 0 && x < taille && y >= 0 && y < 2);
}

void determinerGagnant(int vaisseaux[][2], int nbVaisseaux) 
{
    int vaisseauxNonCoulesAlice = 0;
    int vaisseauxNonCoulesBernard = 0;

    for (int i = 0; i < nbVaisseaux; i++) 
    {
        if (vaisseaux[i][0] != -1) 
        {
            if (i < nbVaisseaux / 2) 
            {
                vaisseauxNonCoulesAlice++;
            } else 
            {
                vaisseauxNonCoulesBernard++;
            }
        }
    }

    if (vaisseauxNonCoulesAlice > vaisseauxNonCoulesBernard) 
    {
        printf("PARTIE FINIE : GAGNANT ALICE : %d à %d\n", vaisseauxNonCoulesAlice, vaisseauxNonCoulesBernard);
    } else if (vaisseauxNonCoulesAlice < vaisseauxNonCoulesBernard) 
    {
        printf("PARTIE FINIE : GAGNANT BERNARD : %d à %d\n", vaisseauxNonCoulesBernard, vaisseauxNonCoulesAlice);
    } else 
    {
        printf("PARTIE FINIE A EGALITE : %d à %d\n", vaisseauxNonCoulesAlice, vaisseauxNonCoulesBernard);
    }
}

// Variante de démonstration. Les positions des vaisseaux sont fournies avant les tirs.
int main(void)
{
    int lignes, effectif, tirs;
    if (scanf("%d%d%d", &lignes, &effectif, &tirs) != 3 ||
        lignes < 1 || lignes > 1000 || effectif < 2 || effectif > 2*lignes ||
        effectif % 2 != 0 || tirs < 0 || tirs > 10000) return EXIT_FAILURE;
    int positions[effectif][2];
    for (int i = 0; i < effectif; ++i) {
        int x, y;
        if (scanf("%d%d", &x, &y) != 2 || !coupValide(x,y,lignes)) return EXIT_FAILURE;
        for (int k = 0; k < i; ++k)
            if (positions[k][0] == x && positions[k][1] == y) return EXIT_FAILURE;
        positions[i][0] = x;
        positions[i][1] = y;
    }
    for (int i = 0; i < tirs; ++i) {
        int x, y;
        if (scanf("%d%d", &x, &y) != 2) return EXIT_FAILURE;
        if (!coupValide(x,y,lignes)) {
            puts("COUP INTERDIT : PARTIE FINIE");
            return EXIT_SUCCESS;
        }
        int touche = 0;
        for (int j = 0; j < effectif; ++j) {
            if (positions[j][0] == x && positions[j][1] == y) {
                positions[j][0] = -1;
                touche = 1;
                break;
            }
        }
        puts(touche ? "Touché" : "Manqué");
    }
    determinerGagnant(positions, effectif);
    return EXIT_SUCCESS;
}
