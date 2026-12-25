#include <stdio.h>

//Fonction pour vérifier si le nombre est palindromique (fonction miroir)
int vrai_palindrome(int n) {

int miroir = 0;
while (n > 0) {
    miroir = miroir * 10 + (n % 10);
    n /= 10;
}
    
    
return miroir;
}

//Plus grand palindrome qui est produit de deux entiers de deux chiffres
int palindrome_2x2_chiffres(int N) {
int palindromemax = 0;
for (int i = 99; i >= 10; i--) {
    for (int j = i; j >= 10; j--) {
    int produit = i * j;
        if (produit <= N && produit == vrai_palindrome(produit) && produit > palindromemax) {
        palindromemax = produit;
        }
    }
    }
    return palindromemax;
}

//Plus grand palindrome qui est produit de 3 entiers de 2 chiffres
int palindrome_3x2_chiffres(int N) {
int palindromemax = 0;
for (int i = 99; i >= 10; i--) {
    for (int j = i; j >= 10; j--) {
        for (int k = j; k >= 10; k--) {
        int produit = i * j * k;
            if (produit <= N && produit == vrai_palindrome(produit) && produit > palindromemax) {
            palindromemax = produit;
            
            }
        }
        }
    }
    return palindromemax;
}

//Plus grand palindrome qui est produit de 2 entiers de 3 chiffres
int palindrome_2x3_chiffres(int N) {
int palindromemax = 0;
for (int i = 999; i >= 100; i--) {
        for (int j = i; j >= 100; j--) {
        int produit = i * j;
            if (produit <= N && produit == vrai_palindrome(produit) && produit > palindromemax) {
            palindromemax = produit;
            }
        }
    }
    return palindromemax;
}

int main() {
    
int N;
    printf("Entrez la borne maximale N: ");
    scanf("%d", &N);

    
int palindrome_2 = palindrome_2x2_chiffres(N);
    printf("Le plus grand palindrome qui est un produit de deux entiers de deux chiffres <= %d est: %d\n", N, palindrome_2);

int palindrome_3 = palindrome_3x2_chiffres(N);
    printf("Le plus grand palindrome qui est un produit de trois entiers de deux chiffres <= %d est: %d\n", N, palindrome_3);

int palindrome_2_3 = palindrome_2x3_chiffres(N);
    printf("Le plus grand palindrome qui est un produit de deux entiers de trois chiffres <= %d est: %d\n", N, palindrome_2_3);

return 0;
}