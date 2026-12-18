#include <stdio.h>
#include <string.h>

struct contact {
    char first_name[50];
    char last_name[50];
    char email_address[50];
};

void dump_contact(struct contact *c);

void uebersicht() {
    printf("\n\nWähle durch eingeben der Zahl aus:\n1. Kontakt anlegen\n2. Kontakte anzeigen\n3. Kontakt suchen\n4. Kontakt löschen\n5. Kontakt bearbeiten\n");
}

struct contact new_contact() {
    struct contact new_person;
    printf("Bitte Vorname eingeben: ");
    scanf("%s", new_person.first_name);
    printf("Bitte Nachnamen eingeben: ");
    scanf("%s", new_person.last_name);
    printf("Bitte E-Mail Adresse eingeben: ");
    scanf("%s", new_person.email_address);
    return new_person;
}

int check(struct contact c, struct contact *contacts, int number_of_contacts) {
    for (int i = 0; i < number_of_contacts; i++) {
        if (strcmp(contacts->email_address, c.email_address) != 0) {
            return 1;
        }
    } 
}

void list(int number_of_contacts, struct contact *contacts) {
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

int read_command() {
    int command;
    printf("Command:");
    while (scanf(" %d", &command) != 1 || (command < 1 || command > 5)) {
        printf("Eingabe ungültig: ");
    }
    return command;
} 

void dump_contact(struct contact *c) {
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
        
        if (command == 1) {
            struct contact new = new_contact();
            
            while (check(new, contacts, number_of_contacts) == 1) {
                printf("\nEin Kontakt mit dieser E-Mail existiert bereits\n");
                struct contact new = new_contact();
            }

            printf("\nKontakt angelegt, Infos überprüfen: \n\n");
            dump_contact(&new);
            contacts[number_of_contacts] = new;  
            number_of_contacts++;
        } else if (command == 2) {
            list(number_of_contacts, contacts);
        } else if (command == 3) {
            find();
        } else if (command == 4) {
            delete_contact();
        } else if (command == 5) {
            edit_contact();
        }
    }
    return 0;
}