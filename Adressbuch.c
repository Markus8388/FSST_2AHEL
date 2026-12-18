#include <stdio.h>
#include <string.h>

struct contact { // Datentyp contact mit vor-, nachnamen und emailadresse
    char first_name[50];
    char last_name[50];
    char email_address[50];
};

typedef enum {
    CREATE,
    LIST,
    FIND,
    DELETE,
    EDIT,
} Operations;

void dump_contact(struct contact *c);

void uebersicht() { // Eine Übersicht der Möglichkeiten wird ausgegeben
    printf("\n\nWähle durch eingeben der Zahl aus:\n1. Kontakt anlegen\n2. Kontakte anzeigen\n3. Kontakt suchen\n4. Kontakt löschen\n5. Kontakt bearbeiten\n");
}

struct contact new_contact() { // Ein neuer Kontakt wird angelegt
    struct contact new_person;
    printf("Bitte Vorname eingeben: ");
    scanf("%s", new_person.first_name);
    printf("Bitte Nachnamen eingeben: ");
    scanf("%s", new_person.last_name);
    printf("Bitte E-Mail Adresse eingeben: ");
    scanf("%s", new_person.email_address);
    return new_person;
}

int check(struct contact c, struct contact *contacts, int number_of_contacts) { // Es wird überprüft ob Kontakt c diselbe Email hat wie ein anderer
    for (int i = 0; i < number_of_contacts; i++) { 
        if (strcmp(contacts[i].email_address, c.email_address) == 0) {
            return 1;
        }
    } 
    return 0;
}

void list(int number_of_contacts, struct contact *contacts) { // Die Kontakte auflisten
    if (number_of_contacts == 0) {
        printf("Keine Kontakte vorhanden\n");
        return;
    }

    printf("\n\nalle Kontakte\n");

    for (int i = 0; i < number_of_contacts; i++) {
        dump_contact(&contacts[i]);
    }
}

void find() {

}

void delete_contact() {

}

void edit_contact() {

}

int read_command() { // Command einlesen
    int command;
    printf("Command:");
    while (scanf(" %d", &command) != 1 || (command < 1 || command > 5)) {
        printf("Eingabe ungültig: ");
    }
    return (Operations)(command-1);
} 

void dump_contact(struct contact *c) { // Kontakt ausgeben
    printf("Vorname: %s\n", c->first_name);
    printf("Nachname: %s\n", c->last_name);
    printf("E-Mail Addresse: %s\n", c->email_address);
    printf("-------------------------------------------\n");
}

int main() {
    int running = 1;
    int number_of_contacts = 0;
    struct contact contacts[80];
    while (running) {
        uebersicht();
        int command;
        command = read_command();
        
        if (command == CREATE) {
            struct contact new = new_contact();
            
            while (check(new, contacts, number_of_contacts) == 1) {
                printf("\nEin Kontakt mit dieser E-Mail existiert bereits\n E-Mail Adresse erneut eintippen, oder mit cancel abbrechen\n Eingabe: ");
                char eingabe[50];
                scanf("%s", eingabe);
                if (strcmp(eingabe, "cancel") == 0) {
                    printf("Abbruch");
                    break;
                } else {
                    strcpy(new.email_address, eingabe);
                }
            }
            
            if (check(new, contacts, number_of_contacts) == 0) {
                printf("\nKontakt angelegt, Infos überprüfen: \n\n");
                dump_contact(&new);
                contacts[number_of_contacts] = new;  
                number_of_contacts++;
            }
        } else if (command == LIST) {
            list(number_of_contacts, contacts);
        } else if (command == FIND) {
            find();
        } else if (command == DELETE) {
            delete_contact();
        } else if (command == EDIT) {
            edit_contact();
        }
    }
    return 0;
}