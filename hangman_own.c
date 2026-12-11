#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>


void print_chararray(char array[], int wordlengh){ //Funktion um arrays mit datentyp char auszugeben
    for (int i = 0; i < wordlengh; i++){
        printf("%c ", array[i]);
    }
} 

int len(char *wort) {
    int i = 0;
    for (; wort[i] != '\0'; i++) {}
    return i;
}

int main(int argc, char* argv[])
{
    if (argc != 2) {
        printf("Usage: <program> <Wort in Großbuchstaben>");
        return 1;
    }
    system("cls");
    //Variablen festlegen
    srand(time(NULL));
    int random_word = (rand() % 3);
    char *secret = argv[1];
    char guess;
    char guessed_chars[36];
    int wordlengh = len(secret);
    char correct_guesses[wordlengh + 1];
    int versuche = 11;
    int hits;
    int position_guessed_chars = 0;
    int already_guessed = 0;
    
    correct_guesses[wordlengh] = '\0';
    system("cls");

    for (int i = 0; i < wordlengh; i++) {
        correct_guesses[i] = '_';
    }
    
    print_chararray(correct_guesses, wordlengh);
    
    //Schleife wo man ratet
    for (int i = 0; i < versuche;) {
        hits = 0;
        printf("\nGib einen Guess ab: "); 

        while (scanf(" %c", &guess) != 1) { //Buchstaben einlesen und prüfen ob er ok ist
            printf("Ungueltige Eingabe, bitte erneut eingeben: ");
        }

        while(already_guessed != 1){ //Dieser Block schaut das du nicht den selben guess öfters abgibst
            already_guessed = 0;    
            for(int i = 0; i <= position_guessed_chars; i++){ //Es wird geprüft ob du schon mal den selben guess hattest    
                if (guess == guessed_chars[i]){
                        already_guessed++;
                        printf("Diesen Guess hast du schon mal abgegeben, bitte guesse erneut: ");
                        while (scanf(" %c", &guess) != 1) { //Buchstaben einlesen und prüfen ob er ok ist
                            printf("Ungueltige Eingabe, bitte erneut eingeben: ");
                        }
                    }
            }
            already_guessed++;
        }
        
        already_guessed = 0;
        guessed_chars[position_guessed_chars] = guess;
        position_guessed_chars++;
        
        for (int i = 0; i < wordlengh; i++) { //Dein guess wird falls vorhanden in correct_guessed aufgenommen
            if (secret[i] == guess) {
                correct_guesses[i] = guess;
                hits++;
            }
        }

        print_chararray(correct_guesses, wordlengh);

        if (hits == 0){ //Prüfen ob der Buchstabe im Wort vorkommt
            i++;
            printf("\033[33mLeider nein, noch %d Leben\033[0m", versuche - i);
        } else if (strcmp(correct_guesses, secret) == 0){ //Prüfen ob das ganze Wort erraten ist
            printf("\n\033[32mDu hast das Wort %s erraten\033[0m", secret);
            return 0;
        }
    }
    
    printf("\n\033[31mDu hast das Wort leider nicht erraten Es war %s\033[0m", secret);
    return 0;
}

