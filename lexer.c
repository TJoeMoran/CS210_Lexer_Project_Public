#include "lexer.h"
#define NUM_KEYWORDS 37
#define NUM_OPERATORS 10

//global constant arrays
const char* const KEYWORDS[] = {"accessor", "and", "array", "begin", "bool", "case", "character", 
                                "constant", "else", "elsif", "end", "exit", "function", "if", "in", 
                                "integer", "interface","is", "loop", "module", "mutator", "natural", 
                                "null", "of", "or", "other", "out", "positive", "procedure", "range", 
                                "return", "struct", "subtype", "then", "type", "when", "while"};
const char* const DOUBLE_OPS[] = {":=", "..", "<<", ">>", "<>", "<=", ">=", "**", "!=", "=>"};

int peek(FILE* inputFile)
{
    int c = fgetc(inputFile);
    //ungetc(c, inputFile);
    if(c != EOF)
    {
        ungetc(c, inputFile);
    }
    return c;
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

int startComment(FILE* inputFile, char c)
{
    if(c == '/' && peek(inputFile) == '*')
        return 1;
    return 0;
}

int endComment(FILE* inputFile, char c)
{
    if(c == '*' && peek(inputFile) == '/')
        return 1;
    return 0;
}

int endNum(FILE* inputFile)
{
    static int isDec = 0;
    char next = peek(inputFile);
    if(isdigit(next) || next == '#') //num literal continues
    {
        return 0;
    }
    else
    {
        if(next == '.' && !isDec)
        {
            int c = fgetc(inputFile);
            int cNext;
            //get 2nd next character
            if(c != EOF)
            {
                cNext = peek(inputFile);
                ungetc(c, inputFile);
            }
            else
            {
                perror("Error reading character\n");
            }
            //check for double dot
            if(cNext == '.')
            {
                isDec = 0; 
                return 1;
            }
            else
            {
                isDec = 1;
                return 0;
            }
        }
        else
        {
            isDec = 0; 
            return 1;
        }
    }
}

int endString(FILE* inputFile)
{
    char next = peek(inputFile);
    if(next == '\"')
    {
        return 1;
    }
    return 0;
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
    if(!(isalnum(peek(inputFile)) || peek(inputFile) == '_'))
        return 1;
    return 0;
}

int endCharLit(FILE* inputFile)
{
    char next = peek(inputFile);
    if(next == '\'')
    {
        return 1;
    }
    return 0;
}

int startOperator(FILE* inputFile, char c)
{
    if(strchr(".<>()+-*/|&;,:[]=!", c))
        return 1;
    return 0;
}

int endOperator(FILE* inputFile, char c)
{
    char str[3];
    char next = peek(inputFile);
    str[0] = c;
    str[1] = next;
    str[2] = '\0';

    for(int i = 0; i < NUM_OPERATORS; i++)
    {
        if(!(strcmp(str, DOUBLE_OPS[i])))
        {
            return 0;
        }
    }
    return 1;
}