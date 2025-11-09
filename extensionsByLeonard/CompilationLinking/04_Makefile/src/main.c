#include <stdio.h>
#include "parser.h"
#include "lexer.h"

int main() {
    const char* input = "sample input";

    printf("Processing: %s\n", input);
    tokenize(input);
    parse(input);

    return 0;
}
