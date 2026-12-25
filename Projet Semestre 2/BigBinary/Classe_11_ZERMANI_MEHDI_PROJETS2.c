#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BASE 2

typedef struct {
    int *Tdigits;   // Tableau de bits (MSB en Tdigits[0], LSB en Tdigits[Taille-1])
    int Taille;     // Nombre de bits significatifs
    int Signe;      // +1 pour positif, -1 pour négatif, 0 pour nul
} BigBinary;

// Crée un BigBinary vide
BigBinary createBigBinary(int size) {

    BigBinary nb;
    nb.Tdigits = malloc(sizeof(int) * size);
    nb.Taille = size;
    nb.Signe = 0;
    return nb;
}

// Initialisation manuelle
BigBinary initBigBinary(int taille, int signe) {

    BigBinary nb;
    nb.Taille = taille;
    nb.Signe = signe;
    nb.Tdigits = malloc(sizeof(int) * taille);
    for (int i = 0; i < taille; ++i) {
        nb.Tdigits[i] = 0;
    }
    return nb;
}

// Affichage du nombre binaire
void afficheBigBinary(BigBinary nb) {

    if (nb.Signe == -1) printf("-");
    if (nb.Signe == 0 || nb.Taille == 0) {
        printf("0\n");
        return;
    }
    for (int i = 0; i < nb.Taille; ++i) {
        printf("%d", nb.Tdigits[i]);
    }
    printf("\n");
}

void divisePar2(BigBinary *nb) {

    if ((*nb).Signe == 0) { // Si le nombre est nul
        return;
    }

    if ((*nb).Taille == 1) { // Si le nombre n'a qu'un seul bit : il devient 0
        (*nb).Tdigits[0] = 0;
        (*nb).Signe = 0;
        return;
    }

    for (int i = (*nb).Taille - 1; i > 0; --i) {  // Décalage à droite de tous les bits
        (*nb).Tdigits[i] = (*nb).Tdigits[i - 1];
    }

    (*nb).Tdigits[0] = 0; // Le nouveau bit de poids fort est mis à 0

    int tousZeros = 1; // Vérification si le nombre est devenu nul
    int i = 0;
    while (tousZeros && i < (*nb).Taille) {
        if ((*nb).Tdigits[i] != 0) {
        tousZeros = 0;
        }
        i++;
    }

if (tousZeros) {
        (*nb).Signe = 0;
}
}

 // Libération de la mémoire
void libereBigBinary(BigBinary *nb) {

    free(nb->Tdigits);
    nb->Tdigits = NULL;
    nb->Taille = 0;
    nb->Signe = 0;
}

// Création depuis une chaîne binaire
BigBinary creerBigBinaryDepuisChaine(const char *chaine) {

    BigBinary nb;
    int n = strlen(chaine);
    nb.Taille = 0;
    
    // Compter les caractères valides ('0' ou '1')
    for (int i = 0; i < n; ++i) {
        if (chaine[i] == '0' || chaine[i] == '1') {
        nb.Taille++;
        }
    }
    
    nb.Tdigits = malloc(sizeof(int) * nb.Taille);
    nb.Signe = +1;
    int index = 0;
    int tousZeros = 1;
    
    for (int i = 0; i < n; ++i) {
        if (chaine[i] == '0' || chaine[i] == '1') {
        nb.Tdigits[index] = chaine[i] - '0';
        if (nb.Tdigits[index] == 1) tousZeros = 0;
        index++;
        }
    }
    
    if (tousZeros) nb.Signe = 0;
    return nb;
}


BigBinary additionBigBinary(BigBinary A, BigBinary B) {
    int max;
    if (A.Taille > B.Taille) {
        max = A.Taille; // On prend la taille maximale entre A et B
    } 
    
    else {
        max = B.Taille;   // Si B est plus grand, on garde sa taille
    }

    BigBinary R = initBigBinary(max + 1, 1); // On alloue une case en plus pour une éventuelle retenue
    int i, bitA, bitB, somme, retenue = 0;    // Déclaration des variables utilisées dans la boucle

    for (i = 0; i < max; i++) {
        if (i < A.Taille) {
            bitA = A.Tdigits[A.Taille - 1 - i];    // On récupère le bit i en partant de la fin pour A
        } else {
            bitA = 0;    // Si A n’a plus de bits, on ajoute 0
        }
        if (i < B.Taille) {
            bitB = B.Tdigits[B.Taille - 1 - i];  // On récupère le bit i en partant de la fin pour B
        } 
        
        else {
            bitB = 0;    // Si B n’a plus de bits, on ajoute 0
        }
        somme = bitA + bitB + retenue; // Addition des deux bits et de la retenue précédente
        R.Tdigits[R.Taille - 1 - i] = somme % 2; // Le bit de résultat est le modulo 2 de la somme
        if (somme >= 2) {
            retenue = 1;   // Si la somme est 2 ou 3, il y a une retenue
        } else {
            retenue = 0; // Sinon, pas de retenue
        }
    }


    if (retenue == 1) {
        R.Tdigits[0] = 1; // Si une retenue reste après la boucle, on la met en tête du résultat
    } else {
        for (i = 0; i < R.Taille - 1; i++) {
            R.Tdigits[i] = R.Tdigits[i + 1]; // Sinon, on décale tous les bits pour supprimer la case vide en tête
        }
        R.Taille--; // On réduit la taille car la case supplémentaire n’est pas utilisée
    }

return R; // On retourne le résultat de l’addition
}

BigBinary soustractionBigBinary(BigBinary A, BigBinary B) {
BigBinary R = initBigBinary(A.Taille, 1); // On initialise le résultat avec la taille de A
    int i, bitA, bitB, diff, emprunt = 0;    // Déclaration des variables nécessaires

    for (i = 0; i < A.Taille; i++) {
        bitA = A.Tdigits[A.Taille - 1 - i]; // On récupère le bit courant de A (depuis la fin)
        if (i < B.Taille) {
            bitB = B.Tdigits[B.Taille - 1 - i];    // On récupère le bit courant de B si disponible
        } 
        
        else {
            bitB = 0; // Sinon, on considère que c’est 0
        }
        diff = bitA - bitB - emprunt;    // Soustraction des bits avec l’emprunt éventuel

        if (diff < 0) {
            diff += 2; // Comme on est en base 2, l'emprunt se fait à 2
            emprunt = 1;   // On active l’emprunt pour la prochaine itération
        } else {
            emprunt = 0;  // Pas d’emprunt nécessaire
        }
        R.Tdigits[R.Taille - 1 - i] = diff;    // On stocke la différence dans le résultat
    }


    while (R.Taille > 1 && R.Tdigits[0] == 0) {
        for (i = 0; i < R.Taille - 1; i++) {
            R.Tdigits[i] = R.Tdigits[i + 1]; // On décale les bits à gauche pour enlever les zéros en tête
        }
        R.Taille--;    // On diminue la taille du résultat
    }

return R;  // On retourne le résultat final de la soustraction
}

bool Egal(BigBinary A, BigBinary B) {

    if (A.Signe == 0 && B.Signe == 0) { // Cas où les deux sont nuls
        return true;
    }
    
    if (A.Signe != B.Signe) { // Signes différents
        return false;
    } 
    
    if (A.Taille != B.Taille){ // Tailles différentes
        return false;
    }

    for (int i = 0; i < A.Taille; i++) { // Comparaison bit par bit
        if (A.Tdigits[i] != B.Tdigits[i]) {
            return false;
        }
    }

return true; // Retourne à la condition de base
}


bool Inferieur(BigBinary A, BigBinary B) {

    if (A.Taille < B.Taille) { // Cas où A a moins de bits que B : A est forcément plus grand
        return true;
    }

    if (A.Taille > B.Taille) { // Cas où A a plus de bits que B : B est forcément plus petit
        return false;
    }

    for (int i = 0; i < A.Taille; i++) { // Même taille : comparaison bit par bit (du MSB au LSB)
        if (A.Tdigits[i] < B.Tdigits[i]) {
            return true; // Dès qu'un bit de A est inférieur : A < B
        }
        if (A.Tdigits[i] > B.Tdigits[i]) {
            return false; // Dès qu'un bit de A est supérieur : A > B
        }
    }


return false; // Retourne à la condition de base si tous les bits sont identiques
}


BigBinary pgcdBigBinary(BigBinary a, BigBinary b) {
    if (a.Signe == 0) { // Cas particuliers
        return b;  // PGCD(0, b) = b
    }
    if (b.Signe == 0) {
        return a;  // PGCD(a, 0) = a
    }

    BigBinary u, v; // Initialisation : u = max(a, b), v = min(a, b)
    if (Inferieur(a, b)) {
        u = b;  // b est plus grand
        v = a;  // a est plus petit
    } 
    else {
        u = a;  // a est plus grand ou égal
        v = b;  // b est plus petit ou égal
    }
    
    while (!Egal(u, v)) { // Tant que non convergence (u != v)
        if (Inferieur(v, u)) {  // Si u > v
            u = soustractionBigBinary(u, v);
        } else {  // Sinon v >= u, donc v = v - u
            v = soustractionBigBinary(v, u);
        }
    }
    
return u; // U et v sont égaux et contiennent le PGCD
}

BigBinary multiplicationEgyptienne(BigBinary A, BigBinary B) {
    if (A.Signe == 0 || B.Signe == 0) { // Si l'un des nombres est nul
        return initBigBinary(1, 0);
    }
    
BigBinary resultat = initBigBinary(1, 0); // Initialisation à 0
BigBinary multiple = A; // Copie de A
BigBinary multiplicateur = B; // Copie de B
    
    while (multiplicateur.Signe != 0) { // Tant que B n'est pas nul

        if (multiplicateur.Tdigits[multiplicateur.Taille - 1] == 1) { // Si le bit de poids faible de B est 1
            BigBinary ancienResultat = resultat;
            resultat = additionBigBinary(resultat, multiple);
            libereBigBinary(&ancienResultat);
        }
        
        // Doubler A (addition de A avec lui-même)
        BigBinary ancienmultiple = multiple;
        multiple = additionBigBinary(multiple, multiple);
        libereBigBinary(&ancienmultiple);
        
        // Diviser B par 2 (décalage à droite)
        divisePar2(&multiplicateur);
    }
    
    // Déterminer le signe du résultat
    if (A.Signe != B.Signe) {
        resultat.Signe = -1;
    } else {
        resultat.Signe = 1;
    }
    
libereBigBinary(&multiple);
libereBigBinary(&multiplicateur);
return resultat;
}

BigBinary moduloBigBinary(BigBinary a, BigBinary b) {

    if (b.Signe == 0) { // Division par zéro
        printf("Erreur : modulo par zéro\n");
        return initBigBinary(1, 0);
    }
    
    if (a.Signe == 0) { // a = 0, donc 0 mod b = 0
        return initBigBinary(1, 0);
    }

BigBinary reste = a; // On travaille avec des copies pour ne pas modifier les originaux et on fais une copie de a
BigBinary diviseur = b; // Copie de b

    if (Inferieur(reste, diviseur)) { // Si a < b, alors a mod b = a
        return reste;
    }

    if (Egal(reste, diviseur)) { // Si a = b, alors a mod b = 0
        libereBigBinary(&reste);
        return initBigBinary(1, 0);
    }
    while (!Inferieur(reste, diviseur)) { // Algorithme principal : tant que reste >= diviseur

BigBinary puissance2b = diviseur; // On cherche la plus grande puissance de 2 telle que 2^k * b <= reste, on commence par 1 * b
BigBinary prochainePuissance; // Pour stocker 2 * puissance 2b
    
        while (true) { // On double puissancede 2b tant que 2 * puissance de 2b <= reste
            prochainePuissance = additionBigBinary(puissance2b, puissance2b); // 2 * puissance de 2b
            
            if (Inferieur(reste, prochainePuissance) || Egal(reste, prochainePuissance)) {
                // Si le reste < 2 * puissance 2b ou reste = 2 * puissance de 2b
                if (Egal(reste, prochainePuissance)) {
                    // Cas spécial : le reste = 2 * puissance de 2b exactement
                    libereBigBinary(&puissance2b);
                    puissance2b = prochainePuissance;
                    libereBigBinary(&reste);
                    reste = soustractionBigBinary(reste, puissance2b);
                    libereBigBinary(&puissance2b);
                    break;
                } else {
                    libereBigBinary(&prochainePuissance); // Le reste < 2 * puissance 2b, donc on soustrait puissance 2b
                    BigBinary nouveauReste = soustractionBigBinary(reste, puissance2b);
                    libereBigBinary(&reste);
                    reste = nouveauReste;
                    libereBigBinary(&puissance2b);
                    break;
                }
            } else {
                libereBigBinary(&puissance2b); // Le reste > 2 * puissance 2b donc on continue à doubler
                puissance2b = prochainePuissance;
            }
        }
    if (Inferieur(reste, diviseur)) { // Vérification de la condition d'arrêt
        break;
        }
    }
    
libereBigBinary(&diviseur);
return reste;
}

BigBinary exponentiationModulaire(BigBinary A, unsigned int e, BigBinary N) {
    if (N.Signe == 0) {
        printf("Erreur : modulo par zéro dans exponentiation\n");
        return initBigBinary(1, 0);
    }
    
    if (e == 0) { // A^0 = 1
        BigBinary resultat = initBigBinary(1, 1);
        resultat.Tdigits[0] = 1;
        return resultat;
    }
    
BigBinary resultat = initBigBinary(1, 1);
resultat.Tdigits[0] = 1; // Initialisation à 1
    
BigBinary base = moduloBigBinary(A, N); // A mod N
    
    while (e > 0) {
        if (e % 2 == 1) { // Si l'exposant est impair
            BigBinary temp = multiplicationEgyptienne(resultat, base);
            libereBigBinary(&resultat);
            resultat = moduloBigBinary(temp, N);
            libereBigBinary(&temp);
        }

        BigBinary temp = multiplicationEgyptienne(base, base); // Élever la base au carré
        libereBigBinary(&base);
        base = moduloBigBinary(temp, N);
        libereBigBinary(&temp);
        
        e = e / 2; // Diviser l'exposant par 2
    }
    
libereBigBinary(&base);
return resultat;
}


int main() {
printf("# === PHASE 1 ===\n");
printf("# A1 + B1\n");

    BigBinary A1 = creerBigBinaryDepuisChaine("01000001001101011010111000000010000110001000100011011100001001011110010000101101001000001010100001111111111001010011111010000111110000010101100111110011000001110111001000100001101110111000101101000110011001011101001111110110001101001001111101011111100110001110000000011010101010010010100010111010101101111010011011011101110111110011000011101011000001100000100110000001100000011001101100100100111111110101011001110001111011101100000010111010100101010100010100101100000100100001110011011010011101001100010011101011");
    BigBinary B1 = creerBigBinaryDepuisChaine("10000001001100011000010101011010111011001000100100111110011100010100011101000100001000001101000010110101000000100001101101100101001111010111010001111011001010100011100001000110111101011111101101010111101110110101011101000001011010110010001110100000000010111111101010101001001101110100001000000110111110000110011110001111010100110001101111011010111001101100001111101100000100001110101110001101010111110001100101001000011110100101111000101101010010000000101000111000110100011101011101011110001010001110110101000111");
    
    // A1 + B1
    BigBinary S1 = additionBigBinary(A1, B1);
    printf("SOMME_1: ");
    afficheBigBinary(S1);
    libereBigBinary(&S1);
    
    printf("# A2 - B2\n");

    BigBinary A2 = creerBigBinaryDepuisChaine("00010100110001000110001111100000110111111101100100111000110100010111101011101001000101010110010110001100101110011011001110110010100111011111110110011011001111011110010110010111110011011100101010011111010100000000111111101010111111000111111100110110100000010000010011111010000000110010001100110111011101110011011010001110001010010010100100000010100001000101101000100011110000101111110101111010100000011101001000000011000011100101110000100110101100100110001011000111101011010011101001101111010101111101111001111101");
    BigBinary B2 = creerBigBinaryDepuisChaine("01110011100110111011111010010100000101000110011011011110110111011110100001101100111001110000101000101001100000101111000010101011111100001011001001010011110000011001110110101010000000011000100001011100011101101110100011001000110101100100100011111011101001110110010100110010100010110101111001000010111001101101010001001011010100001011011100110011101000110001001011110001001101110000100111001001111110100000010110010101011010011110101100000100001111111011110010001010011101101010110101111000001110100000001111011000");
    
    // A2 - B2
    BigBinary D2 = soustractionBigBinary(A2, B2);
    printf("DIFF_2: ");
    afficheBigBinary(D2);
    libereBigBinary(&D2);
    
    printf("# A3 == B3 ?\n");

    BigBinary A3 = creerBigBinaryDepuisChaine("11010110000011101110101011100001000100000100010011100100000011101100000101101110100001111001010100000100111001110100111110110000001010110011001010100001110001100100000011101010110101001100100010010110000101001011011011101100001111101010001111000101111110111011111110100111110000110001101110100001110111000110000110011010110001011010000101110110111101010111100100101101100111000111011001111111001110101101110101111100100001110001101110001110001100000010110111001111010110101111010001101100001110011001100001010100");
    BigBinary B3 = creerBigBinaryDepuisChaine("01110110011000110000000111100000011010110111001111110011000000010011101000101100011001000011000101011101101110100000010010001000100101000000101110010010000000011111011111111110100111111010101111011001100001100000001101110101111100100111010000011000001101100011000001101001101000000001100101010101011000011101001001011111001111000101111001110101010000100000101000001101101100101111010010000111111111101001011011101010110110100010111010010000010010000111011001111011110011010010010000010101111101100010001101010100");
    
    // A3 == B3 ?
    bool egal = Egal(A3, B3);
    printf("EQUAL_3: %s\n", egal ? "true" : "false");
    
    printf("# A4 < B4 ?\n");

    BigBinary A4 = creerBigBinaryDepuisChaine("00110111011110011101100001101000110111100111011000011001010001111101011101001001010000110000010110000100111011111011110111001110110111111110110100010100000100111101111010001110010110001111010111100011101001001011110000111111111111000010111010100110100011111100110001001100110010110011101111100001101111100101101010011010010100011100111100101011110101101011111011011111010011001110000010000000001010010000101001001111011100111101010000010001011011101001000111010101100001000101101010100101001010100011100010011011");
    BigBinary B4 = creerBigBinaryDepuisChaine("11110101010101001101100000100100010101111100001010110101000101010010111011001111000000111100100101001100110010011000001110110110101000000100100110100100111011011011000110101001100011001111100110110001111100100111000011000000111100101010110101101001000011010011010101010001100011001111001111111101010010010010000010111100010011000100110011001100101110111100100010001110100001111110010000001010101110010111010010110010010111000001001010100110011001110011010010110111001100110011100010110111000111001001010010011001");
    
    // A4 < B4 ?
    bool inferieur = Inferieur(A4, B4);
    printf("LESS_4: %s\n", inferieur ? "true" : "false");
    
printf("# === PHASE 2 ===\n");
printf("# PGCD\n");

    BigBinary PGCD_A = creerBigBinaryDepuisChaine("10100110000110001111000000110100011000000101110011111100010100100110101110111100111111010001100111101110001000011101001110111110111101111100100101001111011000111000111001011101110100000100101011011110111010000000101100000011110000101111110000001011110010001110101000111111110010011010001010011010000001001001111011011000010001101110000010111011101100111111100001100110001001001001001111101000011000100111111011010000011011111011101000010000011111111100111010011010100100101111011111000001001100100100110110000111");
    BigBinary PGCD_B = creerBigBinaryDepuisChaine("10001110010101011011100010011011110110010100110010000111110111111000111111101111001000111011010010101100000011100011101110001011001110000101110110010101011101011000110110011111101110001000111100001111110010100100101111110001010111010111101110101101000110010010010100011000111100011110011110100111100011101100101101000010101111100110100111100101101001100111100100000110010100111011000011100010011101100111011111010110101110100100111111000110010000100110110011000101100010011100111111010001110101100001000001001110");
    
    // PGCD
    BigBinary PGCD = pgcdBigBinary(PGCD_A, PGCD_B);
    printf("PGCD_1: ");
    afficheBigBinary(PGCD);
    libereBigBinary(&PGCD);
    
    printf("# Modulo\n");

    BigBinary MOD_A = creerBigBinaryDepuisChaine("01010000000101111101011101110101111010110011001000000101111100111010001001000000011001100011111010001011011001000100011101100010010010110011011011101001011101001010010001001000010110010110110110000100110110110000010011100101000110011000100100001111001000110110011100101001010111001110110100111001001110000110101101011111011111010101000110100011111110000001100000101100000011011011101001110100001001100011001000100011100110001010010001100000001001111011110100101001001110001010010110100101000101001001110001100110");
    BigBinary MOD_B = creerBigBinaryDepuisChaine("10000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001");
    
    // MODULO
    BigBinary MOD = moduloBigBinary(MOD_A, MOD_B);
    printf("MOD: ");
    afficheBigBinary(MOD);
    libereBigBinary(&MOD);

    printf("# Exponentiation modulaire\n");

    BigBinary EXP_A = creerBigBinaryDepuisChaine("11100001010001101110011101010000010110000100011010101111000011110110110000110101001101011001000000011100011101101011110110100110111100010000001010011010111001000111111001011001011000001110011100111010110011001101110000011000101011110100010100011100001110110001001111001101010111000101110111010100101001000001010000100010110110000011010000011000001000110110110111000001101110001111010001011110110011110110100110101110100011100001001110100100001000001011101101111101110100001000110000011111110111111000011001010011");
    unsigned int EXP_EXP = 5;
    BigBinary EXP_MOD = creerBigBinaryDepuisChaine("10000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000");

    BigBinary EXP_R = exponentiationModulaire(EXP_A, EXP_EXP, EXP_MOD);
    printf("EXP_M: ");
    afficheBigBinary(EXP_R);

    // Libérations mémoire
    libereBigBinary(&A1); libereBigBinary(&B1);
    libereBigBinary(&A2); libereBigBinary(&B2);
    libereBigBinary(&A3); libereBigBinary(&B3);
    libereBigBinary(&A4); libereBigBinary(&B4);
    libereBigBinary(&PGCD_A); libereBigBinary(&PGCD_B);
    libereBigBinary(&MOD_A); libereBigBinary(&MOD_B);
    libereBigBinary(&EXP_A);
    libereBigBinary(&EXP_MOD);
    libereBigBinary(&EXP_R);

    
    return 0;
}