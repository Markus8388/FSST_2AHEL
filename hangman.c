#include <stdio.h>
#include <stdlib.h>

struct HangmanWord {
    char *secret;
    char *guessed;
};

int strlen(char *wort) {
    int sz = 0;
    for (; wort[sz] != '\0'; sz++)
        ;
    return sz;
}

void dump(char *wort) {
    for (int i = 0; wort[i] != '\0'; i++) {
        printf("%c ", wort[i]);
    }
    printf("\n");
}

int is_upper(char c) {
    return c >= 'A' && c <= 'Z';
}

int is_lower(char c) {
    return c >= 'a' && c <= 'z';
}

char normalize(char c) {
    if (!is_upper(c) && !is_lower(c)) // !(is_upper(c) || is_lower(c)) -> De Morgan
        return -1;
    if (is_upper(c))
        return c + ('a' - 'A');
    else
        return c;
}

int check(struct HangmanWord *hw, char c) {
    if (strlen(hw->secret) == 0 || strlen(hw->secret) != strlen(hw->guessed))
        return -1;
    for (int i = 0; hw->secret[i] != '\0'; i++) {
        if (hw->secret[i] == c) {
            hw->guessed[i] = c;
        }
    }
    return 0;
}

char* init(int sz, char c) {
    char *wort = malloc(sizeof(char)*sz + 1);
    for (int i = 0; i < sz; i++) {
        wort[i] = c;
    }
    wort[sz] = '\0';
    return wort;
}

int main() {
    struct HangmanWord hw  = {
        .secret = "MARKUSSZOKACSITS",
        .guessed = init(strlen(hw.secret), '?')
    };
    
    dump(hw.guessed);
    check(&hw, 'S');
    dump(hw.guessed);
    

    //free(wort2);

    return 0;
}