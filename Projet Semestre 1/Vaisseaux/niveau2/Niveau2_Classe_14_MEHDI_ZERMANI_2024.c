#include <stdio.h>
#include <stdlib.h>

void tailleduplateau(int *a) 
{
    scanf("%d", a);
}

void nombredebateaux(int *b) 
{
    scanf("%d", b);
}

void initialiserPlateau(int plateau[][2], int taille) 
{
    for (int i = 0; i < taille; i++) 
    {
        for (int j = 0; j < 2; j++) 
        {
            plateau[i][j] = 0;
        }
    }
}

void afficherPlateau(int plateau[][2], int taille) 
{
    for (int i = 0; i < taille; i++) 
    {
        for (int j = 0; j < 2; j++) 
        {
            printf("%d ", plateau[i][j]);
        }
        printf("\n");
    }
}

int coupValide(int x, int y, int taille) 
{
    return (x >= 0 && x < taille && y >= 0 && y < 2);
}

int estCoule(int vaisseaux[][2], int nbVaisseaux, int x, int y) 
{
    int count = 0;

    for (int i = 0; i < nbVaisseaux; i++) {
        if (vaisseaux[i][0] == x && vaisseaux[i][1] == y) 
        {
            vaisseaux[i][0] = -1;
            count++;
        }
    }

    return (count == 3);
}

void jouerCoup(int vaisseaux[][2], int nbVaisseaux, int *nbCoups, int x, int y, int taille) 
{
    if (!coupValide(x, y, taille)) 
    {
        printf("COUP INTERDIT : PARTIE FINIE\n");
        return;
    }

    if (estCoule(vaisseaux, nbVaisseaux, x, y)) 
    {
        printf("Coulé\n");
    } else 
    {
        printf("Touché\n");
    }

    (*nbCoups)--;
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

int main() 
{
    int a;
    int b;

    tailleduplateau(&a);
    nombredebateaux(&b);

    int plateau[a][2];
    initialiserPlateau(plateau, a);

    int nbCoups;
    scanf("%d", &nbCoups);

    int vaisseaux[b][2];
    initialiserPlateau(vaisseaux, b);

    for (int coup = 0; coup < nbCoups; coup++) 
    {
        int x, y;
        scanf("%d %d", &x, &y);
        jouerCoup(vaisseaux, b, &nbCoups, x, y, a);
    }

    determinerGagnant(vaisseaux, b);

    printf("TAILLE TABLEAU : %d\n", a);
    printf("NOMBRE DE VAISSEAUX SPATIAUX : %d\n", b);
    printf("NOMBRE DE COUPS : %d\n", nbCoups);

    return 0;
}