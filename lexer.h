#ifndef LEXER_H
#define LEXER_H
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int checkSpace(FILE* inputFile);
int startComment(FILE* inputFile, FILE* outputFile);
int endComment(FILE* inputFile, FILE* outputFile);
int endNum(FILE* inputFile, FILE* outputFile);
int endString(const char c);
int isKeyword(const char* token);
int endToken(FILE* inputFile);
int isOperator(FILE* inputFile, const char c, int* isMulti);

#endif