/**
 * @file lexer.c
 * @author Joseph Moran
 * @brief Function implementation file
 * @version 0.1
 * @date 2025-09-03
 */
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

/**
 * @brief Helper function to peek next character
 * 
 * @param inputFile  file for reading
 * @return int  peeked character
 */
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

/**
 * @brief checks for comment start
 * 
 * @param inputFile file for reading
 * @param c  character read from file
 * @return int  1 for true, 0 for false
 */
int startComment(FILE* inputFile, char c)
{
    if(c == '/' && peek(inputFile) == '*')
        return 1;
    return 0;
}

/**
 * @brief checks for comment end
 * 
 * @param inputFile file for reading
 * @param c  character read from file
 * @return int  1 for true, 0 for false
 */
int endComment(FILE* inputFile, char c)
{
    if(c == '*' && peek(inputFile) == '/')
        return 1;
    return 0;
}

/**
 * @brief check for end of numeric literal
 * 
 * @param inputFile file for reading
 * @return int  1 for true, 0 for false
 */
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

/**
 * @brief check for end of string
 * 
 * @param inputFile file for reading
 * @return int  1 for true, 0 for false
 */
int endString(FILE* inputFile)
{
    char next = peek(inputFile);
    if(next == '\"')
    {
        return 1;
    }
    return 0;
}

/**
 * @brief compares a token against an array of keywords
 * 
 * @param token token to be compared
 * @return int  1 for true, 0 for false
 */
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

/**
 * @brief checks for end of token (identifier or keyword)
 * 
 * @param inputFile file for reading
 * @return int  1 for true, 0 for false
 */
int endToken(FILE* inputFile)
{
    if(!(isalnum(peek(inputFile)) || peek(inputFile) == '_'))
        return 1;
    return 0;
}

/**
 * @brief check for end of character literal
 * 
 * @param inputFile  file for reading
 * @return int  1 for true, 0 for false
 */
int endCharLit(FILE* inputFile)
{
    char next = peek(inputFile);
    if(next == '\'')
    {
        return 1;
    }
    return 0;
}

/**
 * @brief checks for start of operator
 * 
 * @param inputFile file for reading
 * @param c  character read from file
 * @return int  1 for true, 0 for false
 */
int startOperator(FILE* inputFile, char c)
{
    if(strchr(".<>()+-*/|&;,:[]=!", c))
        return 1;
    return 0;
}

/**
 * @brief checks for end of operator
 * 
 * @param inputFile file for reading
 * @param c  character read from file
 * @return int  1 for true, 0 for false
 */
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