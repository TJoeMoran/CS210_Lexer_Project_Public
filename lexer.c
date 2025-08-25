#include "lexer.h"

int startComment(FILE* inputFile, FILE* outputFile)
{
    //read next character
    char next = fgetc(inputFile);
    if(next == '*')  //comment start
    {
        fprintf(outputFile, "%c", next);
        return 1;
    }
    else  //no comment start
    {
        ungetc(next, inputFile); //return character to be read again
        return 0;
    }
}

int endComment(FILE* inputFile, FILE* outputFile)
{
    //read next character
    char next = fgetc(inputFile);
    if(next == '/')  //comment end
    {
        fprintf(outputFile, "%c", next);
        return 0;
    }
    else  //no comment end
    {
        ungetc(next, inputFile); //return character to be read again
        return 1;
    }
}

int checkSpace(FILE* inputFile)
{
    //peek at next character
    char next = fgetc(inputFile);
    ungetc(next, inputFile);
    if(next == ' ')  //additional space
    {
        return 1;
    }
    else  //no additional space
    {
        return 0;
    }
}