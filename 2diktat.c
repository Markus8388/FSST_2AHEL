int leet(char* wort) {
    int replaced = 0;

    for (int i = 0; wort != '\0'; i++) {
        if (wort[i] == 'e') {
            wort[i] = '3';
            replaced++;
        }
    }

    if (replaced > 0) {
        return replaced;
    }
}

int main(int argc, char* argv) {
    if (argc != 2) {
        return -1;
    }
}