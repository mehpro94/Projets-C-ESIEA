# BigBinary · entiers représentés par des tableaux de bits

L’exercice regroupe les bits, la longueur et le signe dans une structure C. Les opérations utilisent des tableaux dynamiques. Le fichier contient ses données d’exemple.

Après `make`, lancer `"./Projet Semestre 2/BigBinary/exemple"` depuis la racine. Les tests comparent les sept résultats affichés à ceux des entiers Python.

Le programme original copie certaines structures sans dupliquer leurs tableaux et libère plusieurs fois la même zone mémoire. La version de démonstration sépare les buffers, normalise les valeurs intermédiaires et traite le signe de la différence pour l’exemple fourni. Elle vise exclusivement les données pédagogiques intégrées. Les opérations et comparaisons ne couvrent pas tous les entiers signés ni toutes les représentations avec zéros initiaux.
