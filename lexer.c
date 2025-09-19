#include "lexer.h"
#define NUM_KEYWORDS 37
#define NUM_OPERATORS 10

//global constant arrays
const char* const KEYWORDS[] = {"accessor", "and", "array", "begin", "bool", "case", "character", 
                                "constant", "else", "elsif", "end", "exit", "function", "if", "in", 
                                "integer", "interface","is", "loop", "module", "mutator", "natural", 
                                "null", "of", "or", "other", "out", "positive", "procedure", "range", 
                                "return", "struct", "subtype", "then", "type", "when", "while"};
const char* const OPERATORS[] = {":=", "..", "<<", ">>", "<>", "<=", ">=", "**", "!=", "=>"};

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

int endNum(FILE* inputFile, FILE* outputFile)
{
    //ADD CHECK FOR '.' AND '#'
    static int isDec = 0; //check for decimal character
    //read next character
    char next = fgetc(inputFile);
    if((next >= '0' && next <= '9') || next == '#' || ((next == '.') && (!isDec))) //num literal continues
    {
        if(next == '.')
        {
            isDec = 1;
        }
        ungetc(next, inputFile); //return character to be read again
        return 1;
    }
    else  //num literal end
    {
        ungetc(next, inputFile); //return character to be read again
        isDec = 0; //reset decimal flag
        return 0;
    }
}

int endString(const char c)
{
    if(c == '\"') return 0;
    else return 1;
}

int isKeyword(const char* token)
{
    for(int i = 0; i < NUM_KEYWORDS; i++)
    {
        if(!(strcmp(token, KEYWORDS[i])))
        {
            return 1;
        }
    }
    return 0;
}

int endToken(FILE* inputFile)
{
    char next = fgetc(inputFile);
    if(isalnum(next) || (next == '_'))
    {
        ungetc(next, inputFile);
        return 0;
    }
    else
    {
        ungetc(next, inputFile);
        return 1;
    }
}

int isOperator(FILE* inputFile, const char c, int* isMulti)
{
    //search list of possible starting characters
    if(strchr(".<>()+-*/|&;,:[]=!", c) == NULL){
        return 0;
    }
    else{
        char str[3]; //string for comparison
        char next = fgetc(inputFile);
        str[0] = c;
        str[1] = next;
        str[2] = '\0';

        //check for multichar operators
        for(int i = 0; i < NUM_OPERATORS; i++){
            if(!(strcmp(str, OPERATORS[i]))){
                *isMulti = 1;
                break;
            }
        }
        ungetc(next, inputFile);
    }
    return 1;
}