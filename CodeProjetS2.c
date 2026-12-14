#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>  // pour _mkdir sur Windows

#define MAXA 100
#define MAXB 100

// Convertit une chaîne ASCII en hexadécimal
void ascii(const char *mot, char *result) {
    int i;
    char buffer[3];
    result[0] = '\0';
    for (i = 0; i < strlen(mot); i++) {
        sprintf(buffer, "%02X", (unsigned char)mot[i]);
        strcat(result, buffer);
    }
}

// Inverse une chaîne
void miroir(const char *mot, char *result) {
    int len = strlen(mot);
    for (int i = 0; i < len; i++) {
        result[i] = mot[len - i - 1];
    }
    result[len] = '\0';
}

// Convertit une chaîne hexadécimale en binaire
void hex2bin(const char *hex, char *bin) {
    bin[0] = '\0';
    for (int i = 0; hex[i] != '\0'; i++) {
        switch (toupper(hex[i])) {
            case '0': strcat(bin, "0000"); break;
            case '1': strcat(bin, "0001"); break;
            case '2': strcat(bin, "0010"); break;
            case '3': strcat(bin, "0011"); break;
            case '4': strcat(bin, "0100"); break;
            case '5': strcat(bin, "0101"); break;
            case '6': strcat(bin, "0110"); break;
            case '7': strcat(bin, "0111"); break;
            case '8': strcat(bin, "1000"); break;
            case '9': strcat(bin, "1001"); break;
            case 'A': strcat(bin, "1010"); break;
            case 'B': strcat(bin, "1011"); break;
            case 'C': strcat(bin, "1100"); break;
            case 'D': strcat(bin, "1101"); break;
            case 'E': strcat(bin, "1110"); break;
            case 'F': strcat(bin, "1111"); break;
        }
    }
}

// Compte le nombre de '1' dans une chaîne binaire
int digitun(const char *mot) {
    int count = 0;
    for (int i = 0; i < strlen(mot); i++) {
        if (mot[i] == '1') count++;
    }
    return count;
}

// Multiplie un entier par 2.56 et l'arrondit
int fx(int y) {
    return (int)(y * 2.56 + 0.5);
}

// Construit les matrices A et B et écrit dans le fichier
void construireAetB(const char *mot, FILE *fsend) {
    char A[MAXA][4];
    int B[MAXB][2];
    int cpt = 0, k = 0, sai = 0, sbi = 0;
    int len = strlen(mot);
    int nbLines = len / 4;

    for (int i = 0; i < nbLines; i++) {
        for (int j = 0; j < 4; j++) {
            A[i][j] = mot[cpt++];
            if (A[i][j] == '1') {
                B[k][0] = i + 1;
                B[k][1] = j + 1;
                sai++;
                k++;
            }
        }
    }

    for (int i = 0; i < sai; i++) {
        sbi += B[i][0] + B[i][1];
    }

    fprintf(fsend, "%d", fx(sbi));
    for (int i = 0; i < sai; i++) {
        fprintf(fsend, "%d%d", B[i][0], B[i][1]);
    }
    fprintf(fsend, "\n");
}

// Point d'entrée principal (simulateur de Button1Click)
int main() {
    char texte[1024];
    char mot[256], asciiCode[512], reversed[512], binary[2048];
    int i = 0, l, idebut = 0, ifin = 0;

    printf("Entrez du texte : ");
    fgets(texte, sizeof(texte), stdin);
    texte[strcspn(texte, "\n")] = '\0';  // Remove trailing newline
    l = strlen(texte);

    _mkdir("c:\\vir");  // crée le dossier s'il n'existe pas
    FILE *fsend = fopen("c:\\vir\\hamza.int", "w");

    if (fsend == NULL) {
        perror("Erreur d'ouverture du fichier");
        return 1;
    }

    while (i <= l) {
        int j = 0;
        while (i <= l && texte[i] != ' ' && texte[i] != '\0') {
            mot[j++] = texte[i++];
        }
        mot[j] = '\0';
        ifin = i - 1;

        if (strlen(mot) > 0) {
            ascii(mot, asciiCode);
            miroir(asciiCode, reversed);
            hex2bin(reversed, binary);
            fprintf(fsend, "%s ", mot);
            construireAetB(binary, fsend);
        }

        mot[0] = '\0';
        idebut = i + 1;
        i = idebut;
    }

    fclose(fsend);
    printf("Traitement terminé. Données écrites dans tosend.int\n");

    return 0;
}
