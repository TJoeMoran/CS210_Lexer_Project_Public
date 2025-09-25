/**
 * @file main.c
 * @author Joseph Moran
 * @brief This is a lexical analyzer program for the imaginary CCX language. 
 * @version 0.1
 * @date 2025-09-03
 */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "lexer.h"
#define MAX_TOK_LEN 256

//global constant label array
const char* const LABELS[8] = {" (comment)", " (string)", " (keyword)", " (character literal)",
                               " (numeric literal)", " (operator)", " (identifier)", " (UNK)"};

int main(int argc, char*argv[])
{
    //variables
    FILE *fp;
    int c;
    int isComment = 0, isString = 0, isToken = 0, isCharLit = 0,
        isNumLit = 0, isOperator = 0;
    int printCom = 0, printStr = 0, printKW = 0, printChar = 0, 
        printNum = 0, printOp = 0, printID = 0, printUNK = 0;
    static int pos = 0;
    char token[MAX_TOK_LEN + 1];

    //open file
    fp = fopen(argv[1],"r");
    if(!fp)
    {
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }

    //open output file
    char* outputFile = strcat(argv[1], ".lexer");
    FILE* fout = fopen(outputFile, "w");

    //main loop
    while((c = fgetc(fp)) != EOF)
    {
        //********LEXEME START DETECTION********/
        if(isComment || isString || isToken || isCharLit || isNumLit || isOperator || isspace(c))
        {
            //skip to next step
        }
        else if(startComment(fp, c))
        {
            isComment = 1;
        }
        else if(c == '\"')
        {
            isString = 1;
        }
        else if(c == '\'')
        {
            isCharLit = 1;
        }
        else if(isdigit(c))
        {
            isNumLit = 1;
        }
        else if(isalnum(c))
        {
            isToken = 1;
        }
        else if(startOperator(fp, c))
        {
            isOperator = 1;
        }
        else
        {}

        //********LEXEME END DETECTION********************
        if(isComment)
        {
            if((printCom = endComment(fp, c)))
            {
                fprintf(fout, "%c", c); //print '*'
                c = fgetc(fp); 
                isComment = 0;
            }
        }
        else if(isString)
        {
            if((printStr = endString(fp)))
            {
                fprintf(fout, "%c", c); //print last character before '\"'
                c = fgetc(fp); 
                isString = 0;
            }
        }
        else if(isToken) //keyword & identifier
        {
            token[pos++] = c;
            if(endToken(fp))
            {
                token[pos] = '\0';
                pos = 0;
                isToken = 0;
                if(isKeyword(token))
                { 
                    printKW = 1;
                }
                else
                {
                    printID = 1;
                }
            }
        }
        else if(isCharLit)
        {
            if((printChar = endCharLit(fp)))
            {
                fprintf(fout, "%c", c); //print last character before '\''
                c = fgetc(fp); 
                isCharLit = 0;
            }
        }
        else if(isNumLit)
        {
            if((printNum = endNum(fp)))
            {
                isNumLit = 0;
            }
        }
        else if(isOperator)
        {
            if((printOp = endOperator(fp, c)))
            {
                isOperator = 0;
            }
        }
        else if(isspace(c))
        {
            continue;
        }
        else
        {
            printUNK = 1;
        }

        //*********LABEL PRINT SECTION********//
        fprintf(fout, "%c", c);
        if(printCom)
        {
            fprintf(fout, "%s\n", LABELS[0]);
            printCom = 0;
        }
        else if(printStr)
        {
            fprintf(fout, "%s\n", LABELS[1]);
            printStr = 0;
        }
        else if(printKW)
        {
            fprintf(fout, "%s\n", LABELS[2]);
            printKW = 0;
        }
        else if(printID)
        {
            fprintf(fout, "%s\n", LABELS[6]);
            printID = 0;
        }
        else if(printChar)
        {
            fprintf(fout, "%s\n", LABELS[3]);
            printChar = 0;
        }
        else if(printNum)
        {
            fprintf(fout, "%s\n", LABELS[4]);
            printNum = 0;
        }
        else if(printOp)
        {
            fprintf(fout, "%s\n", LABELS[5]);
            printOp = 0;
        }
        else if(printUNK)
        {
            fprintf(fout, "%s\n", LABELS[7]);
            printUNK = 0;
        }
        else
        {}
    }
    
    return 0;
}