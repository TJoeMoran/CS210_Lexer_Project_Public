/**
 * @file lexer.h
 * @author Joseph Moran
 * @brief Function definition file
 * @version 0.1
 * @date 2025-09-03
 */
#ifndef LEXER_H
#define LEXER_H
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int peek(FILE* inputFile);
int startComment(FILE* inputFile, char c);
int endComment(FILE* inputFile, char c);
int endNum(FILE* inputFile);
int endString(FILE* inputFile);
int endCharLit(FILE* inputFile);
int isKeyword(const char* token);
int endToken(FILE* inputFile);
int startOperator(FILE* inputFile, char c);
int endOperator(FILE* inputFile, char c);

#endif