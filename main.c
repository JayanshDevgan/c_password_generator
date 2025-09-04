// main.c

// INCLUDES
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <time.h>

// DEFINES
#define OUT_OF_CASES -2;
#define ARGUMENT_MISMATCH -1;
#define SUCCESS 0;
#define HELP 1;

// PROTOTYPES
static void print_help(void);
static char* generate_password(int length, bool include_symbols, bool include_numbers);

// MAIN FUNCTION
int main(int argc, char* argv[])
{
	srand((unsigned)time(NULL));

	int length = atoi(argv[0]);
	bool include_symbols = atoi(argv[1]);
	bool include_numbers = atoi(argv[2]);

	if (argc == 2 && strcmp(argv[1], "--help") == 0) {
	    print_help();
	    return HELP;
	}
	if (argc > 4) {
        fprintf(stderr, "Argument mismatch! See --help\n");
        return ARGUMENT_MISMATCH;
    }

    if (argc >= 2) {
        length = atoi(argv[1]);
        if (length <= 0) {
            fprintf(stderr, "Length must be a positive integer.\n");
            return ARGUMENT_MISMATCH;
        }
    }
    if (argc >= 3) {
        include_symbols = atoi(argv[2]) != 0;
    }
    if (argc == 4) {
        include_numbers = atoi(argv[3]) != 0;
    }

	char* password = generate_password(length, include_symbols, include_numbers);
	if (!password) {
        fprintf(stderr, "Failed to generate password (allocation error).\n");
        return OUT_OF_CASES;
    }
	
	printf("Generated Password: %s\n", password);
    free(password);
    return SUCCESS;
}

// FUNCTIONS
static void print_help(void) {
    printf(
        "Arguments are: length, include_symbols, include_numbers\n"
        "\tLength:           int  (default 7)\n"
        "\tInclude Symbols:  0/1  (default 1)\n"
        "\tInclude Numbers:  0/1  (default 1)\n"
        "\nExamples:\n"
        "\tprog              # length=7, symbols=1, numbers=1\n"
        "\tprog 12           # length=12, symbols=1, numbers=1\n"
        "\tprog 16 0 1       # length=16, symbols=0, numbers=1\n"
        "\nUse --help to see this message.\n"
    );
}

static char* generate_password(int length, bool include_symbols, bool include_numbers) {
    char allowed[95];
    int count = 0;

    for (int c = 33; c <= 126; ++c) {
        if (!include_symbols && ispunct(c)) continue;
        if (!include_numbers && isdigit(c)) continue;

        if (isalpha(c) || (include_numbers && isdigit(c)) || (include_symbols && ispunct(c))) {
            allowed[count++] = (char)c;
        }
    }

    if (count == 0) {
        for (int c = 'A'; c <= 'Z'; ++c) allowed[count++] = (char)c;
        for (int c = 'a'; c <= 'z'; ++c) allowed[count++] = (char)c;
    }

    char* out = (char*)malloc((size_t)length + 1);
    if (!out) return NULL;

    for (int i = 0; i < length; ++i) {
        out[i] = allowed[rand() % count];
    }
    out[length] = '\0';
    return out;
}