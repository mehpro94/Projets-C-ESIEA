// Adaptation de démonstration avec assistance IA. Original conservé dans Main32.c.
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define AssertNew(ptr) { if (ptr == NULL) { assert(false); abort(); } }

int fonction(int **potoos, int potooCount, int topicCount, int A){
    (void)potooCount;
    int resultat = 0;
    int k = topicCount -1;
    for(int i = 0; i < topicCount; i++){
        resultat += potoos[A][i]*(pow(10, k));
        k = k - 1;
    }
    return resultat;
}




void merge(int tab[], int num[], int left, int middle, int right) {
    int n1 = middle - left + 1;
    int n2 = right - middle;

    int L[n1], R[n2];
    int leftNum[n1], rightNum[n2];

    for (int i = 0; i < n1; i++) {
        L[i] = tab[left + i];
        leftNum[i] = num[left + i];
    }
    for (int j = 0; j < n2; j++) {
        R[j] = tab[middle + 1 + j];
        rightNum[j] = num[middle + 1 + j];
    }

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if ((L[i] < 111 && R[j] < 111 && L[i] < R[j]) || (L[i] < 100 && R[j] >= 111)) {
            tab[k] = L[i];
            num[k] = leftNum[i];
            i++;
        } else {
            tab[k] = R[j];
            num[k] = rightNum[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        tab[k] = L[i];
        num[k] = leftNum[i];
        i++;
        k++;
    }

    while (j < n2) {
        tab[k] = R[j];
        num[k] = rightNum[j];
        j++;
        k++;
    }
}

void mergeSort(int tab[], int num[], int left, int right) {
    if (left < right) {
        int middle = left + (right - left) / 2;

        mergeSort(tab, num, left, middle);
        mergeSort(tab, num, middle + 1, right);

        merge(tab, num, left, middle, right);
    }
}

void optimizePotoos(int **potoos, int potooCount, int topicCount, int *bestPerm) {
    int num[potooCount];
    int tab[potooCount];

    for (int i = 0; i < potooCount ; i++) {
        tab[i] = fonction(potoos, potooCount, topicCount, i);
    }

    for (int i = 0; i < potooCount; i++) {
        num[i] = i;
    }

    mergeSort(tab, num, 0, potooCount - 1);

    for (int i = 0; i < potooCount; i++) {
        bestPerm[i] = num[i];
    }

}

int main()
{
    // Lecture de l'instance
    int potooCount = 0, topicCount = 0;

    int scanCount = scanf("%d %d", &potooCount, &topicCount);
    if (scanCount != 2 || potooCount < 1 || potooCount > 4096 || topicCount < 1 || topicCount > 9) return EXIT_FAILURE;

    int **potoos = (int **)calloc(potooCount, sizeof(int *));
    AssertNew(potoos);

    for (int i = 0; i < potooCount; i++)
    {
        potoos[i] = (int *)calloc(topicCount, sizeof(int));
        AssertNew(potoos[i]);

        for (int j = 0; j < topicCount; j++)
        {
            scanCount = scanf("%d", &(potoos[i][j]));
            if (scanCount != 1 || (potoos[i][j] != 0 && potoos[i][j] != 1)) return EXIT_FAILURE;
        }
    }

    // Calcul de la permutation des ibijaux
    int *perm = (int *)calloc(potooCount, sizeof(int));
    AssertNew(perm);

    optimizePotoos(potoos, potooCount, topicCount, perm);

    // Le correcteur du cours est absent. Afficher les indices à la place du score.
    for (int i = 0; i < potooCount; ++i)
        printf("%d%c", perm[i], i+1 == potooCount ? '\n' : ' ');

    // Libération de la mémoire
    free(perm); perm = NULL;

    for (int i = 0; i < potooCount; i++)
    {
        free(potoos[i]);
    }
    free(potoos); potoos = NULL;

    return EXIT_SUCCESS;
}