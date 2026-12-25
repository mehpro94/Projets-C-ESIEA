CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -pedantic
.PHONY: all test clean
all:
	$(CC) $(CFLAGS) "InterSemestriel/Potoos/demo.c" -lm -o "InterSemestriel/Potoos/exemple"
	$(CC) $(CFLAGS) "Projet Semestre 1/Automate cellulaire/Classe_11_ZERMANI_MEHDI_2025_P2.c" -lm -o "Projet Semestre 1/Automate cellulaire/exemple"
	$(CC) $(CFLAGS) "Projet Semestre 1/Palindromes/Classe_11_ZERMANI_MEHDI_2025_P1.c" -lm -o "Projet Semestre 1/Palindromes/exemple"
	$(CC) $(CFLAGS) "Projet Semestre 1/Vaisseaux/niveau1/demo.c" -lm -o "Projet Semestre 1/Vaisseaux/niveau1/exemple"
	$(CC) $(CFLAGS) "Projet Semestre 1/Vaisseaux/niveau2/demo.c" -lm -o "Projet Semestre 1/Vaisseaux/niveau2/exemple"
	$(CC) $(CFLAGS) "Projet Semestre 2/BigBinary/demo.c" -lm -o "Projet Semestre 2/BigBinary/exemple"
test: all
	python3 tests.py
clean:
	rm -f "InterSemestriel/Potoos/exemple"
	rm -f "Projet Semestre 1/Automate cellulaire/exemple"
	rm -f "Projet Semestre 1/Palindromes/exemple"
	rm -f "Projet Semestre 1/Vaisseaux/niveau1/exemple"
	rm -f "Projet Semestre 1/Vaisseaux/niveau2/exemple"
	rm -f "Projet Semestre 2/BigBinary/exemple"
