#include <stdio.h>
#include <ctype.h>

int INDENT = 4;

int start = 0;
int isArray = 0;
int isObject = 0;

int doubleQuote = 0;
int colon = 0;

int backSlash = 0;

long get_file_size(FILE *fp) {
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    return size;
}

int isValidKeyChar(char key) {
    return isalnum(key) || key == '_' || key == '-';
}

int isKey() {
    return colon == 0 && doubleQuote == 1;
}

int isValue() {
    return colon == 1 && doubleQuote == 1;
}

int isBackSlash(char key) {
    return key == '\\';
}

int isEscapeLiteral(char key) {
    return 0; // TODO
}

void handleLCB(char *data, long i) {
    if (start == 0) {
        if (data[i] != '\0' && !isspace((unsigned char) data[i]) && (data[i] == '{' || data[i] == '[')) {
            start = 1;
            if (data[i] == '{') {
                printf("Not an array.\n");
                printf("{\n");
                for (int i = 0; i < INDENT; i++) {
                    printf(" ");
                }
            } else if (data[i] == '[') {
                printf("Array");
                isArray = 1;
            }
        }
    } else if (start == 1) {
        if (data[i] == '{') {
            isObject = 1;
            printf("{\n");
            for (int i = 0; i < INDENT*2; i++) {
                printf(" ");
            }
        }
    }
}

int isDoubleQuote(char key) {
    return key == '\"';
}

void handleDoubleQuote() {
    if (doubleQuote == 0) {
        doubleQuote = 1;
        printf("\"");
    } else if (doubleQuote == 1) {
        doubleQuote = 0;
        printf("\"");
    }
}

int isColon(char key) {
    return key == ':';
}

void handleColon() {
    if (colon == 0 && isObject == 0) {
        colon = 1;
        printf(": ");
    } else if (isObject == 1) {
        colon = 0;
        printf(": ");
    }
}

int isComma(char key) {
    return key == ',';
}

int main() {
    FILE *fp;
    fp = fopen("cat.json", "r");
    long size = get_file_size(fp);
    char data[size];
    printf("%ld\n", sizeof(data));

    while (fread(data, 1, size, fp) != 0) {

        for (long i = 0; i < size; i++) {
            handleLCB(data, i);
            
            if (start == 1) {
                if (isDoubleQuote(data[i])) {
                    handleDoubleQuote();
                } else {
                    if (isValidKeyChar(data[i])) {
                        if (doubleQuote == 1) {
                            printf("%c", data[i]);
                        } else if (doubleQuote == 0 && isdigit(data[i])) {
                            printf("%c", data[i]);
                        }
                    } else if (isValue()) {
                        printf("%c", data[i]);
                    }

                    if (doubleQuote == 0) {
                        if (isColon(data[i])) {
                            handleColon();
                        }

                        if (isComma(data[i])) {
                            printf(",\n");

                            if (colon == 1) {
                                colon = 0;
                            }
                            
                            for (int i = 0; i < INDENT; i++) {
                                printf(" ");
                            }

                            if (isObject == 1) {
                                for (int i = 0; i < INDENT; i++) {
                                    printf(" ");
                                }
                            }
                        }

                    }

                    if(data[i] == '}') {
                        if (isObject == 1) {
                            isObject = 0;
                            printf("\n");
                            for (int i = 0; i < INDENT; i++) {
                                printf(" ");
                            }
                            printf("}");
                        } else {
                            printf("\n}\n");
                        }
                    }
                }
            }
        }
    }

    fclose(fp);
    return 0;
}
