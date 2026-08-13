#include <limits.h>
#include <stdio.h>
#include <ctype.h>

int INDENT = 4;

long get_file_size(FILE *fp) {
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    return size;
}

int isValidKey(char key) {
    if (isalnum(key) || key == '_')
        return 1;
    return 0;
}

int main() {
    FILE *fp;
    fp = fopen("cat.json", "r");
    long size = get_file_size(fp);
    char data[size];
    // char json[INT_MAX];
    printf("%ld\n", sizeof(data));

    int start = 0;
    int isArray = 0;

    int doubleQuote = 0;

    while (fread(data, 1, size, fp) != 0) {

        for (long i = 0; i < size; i++) {
            if (start == 0) {
                if (data[i] != '\0' && data[i] != ' ' && data[i] != '\n' && (data[i] == '{' || data[i] == '[')) {
                    start = 1;
                    if (data[i] == '{') {
                        printf("Not an array.\n");
                        printf("{\n");
                        for (int i = 0; i < INDENT; i++) {
                            printf(" ");
                        }
                    } else if (data [i] == '[') {
                        printf("Array");
                        isArray = 1;
                    }
                }
            }
            
            if (start == 1) {
                if (data[i] == '\"') {
                    if (doubleQuote == 0) {
                        doubleQuote = 1;
                        printf("\"");
                    } else if (doubleQuote == 1) {
                        doubleQuote = 0;
                        printf("\"");
                    }
                }

                if (isValidKey(data[i])) {
                    if (doubleQuote == 1) {
                        printf("%c", data[i]);
                    } else if (doubleQuote == 0 && isdigit(data[i])) {
                        printf("%c", data[i]);
                    }
                }

                if(doubleQuote == 0) {
                    if (data[i] == ':') {
                        printf(": ");
                    }

                    if (data[i] == ',') {
                        printf(",\n");
                        for (int i = 0; i < INDENT; i++) {
                            printf(" ");
                        }
                    }
                }

                if(data[i] == '}') {
                    printf("\n}\n");
                }
            }
        }
    }

    fclose(fp);
    return 0;
}
