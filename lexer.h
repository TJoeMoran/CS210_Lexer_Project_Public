#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>
#include <stdlib.h>

int startComment(FILE* inputFile, FILE* outputFile);
int endComment(FILE* inputFile, FILE* outputFile);
int checkSpace(FILE* inputFile);

#endif