#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "lexer.h"
#define MAX_TOK_LEN 256

//global constant label array
const char* const LABELS[8] = {" (comment)", " (string)", " (keyword)", " (character literal)",
                               " (numeric literal)", " (operator)", " (identifier)", " (UNK)"};

int main()
{
    FILE *fp;
    char c;
    int isComment = 0, isNumLit = 0, isString = 0, isCharLit = 0, isToken = 0, isMultiOp = 0;

    //open file
    fp = fopen("files/date.cci","r");
    if(!fp)
    {
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }

    //open output file
    FILE* fout = fopen("out.lexer", "w"); //output file

    while((c = fgetc(fp)) != EOF)
    {
        //isPrint = 0;
        //ignore spaces and newlines (standardize output)
        // if(!isComment && (c == ' '))
        // {
        //     int isSpace;
        //     if(!(isSpace = checkSpace(fp)))
        //     {
        //         fprintf(fout, "\n"); //make new line for next token
        //     }
        //     continue;
        // }
        // if(((!isComment) && (!isString)) && ((c == '\n') || (c == ' ')))  //skip newlines
        // {
        //     continue;
        // }

        // //print character
        // if(isComment || isString || (!isspace(c)))
        // {
        //     fprintf(fout, "%c", c);
        //     fflush(fout); //for testing
        // }

        //parse comments
        if(isComment) //check for comment end
        {
            isComment = endComment(fp, fout);
            if(!isComment)
            {
                fprintf(fout, "%c %s\n", c, LABELS[0]); //print character with label
                //isPrint = 1;
            }
            else
            {
                fprintf(fout, "%c", c); //print character
            }
            continue;
        }
        else if(c == '/') //check for comment start
        {
            isComment = startComment(fp, fout);
            if(!isComment)
            {
                fprintf(fout, "%c %s\n", c, LABELS[5]); //slash operator
                //isPrint = 1;
                continue;
            }
        }

        //parse numeric literals
        if(c >= '0' && c <= '9') //check for num literal start
        {
            isNumLit = 1;
        }
        if(isNumLit) //check for num literal end
        {
            isNumLit = endNum(fp, fout);
            if(!isNumLit)
            {
                fprintf(fout, "%s\n", LABELS[4]); //print with label
                //isPrint = 1;
            }
            else
            {
                fprintf(fout, "%c", c); //print character
            }
            continue;
        }

        //parse strings
        if(isString) //check for string end
        {
            isString = endString(c);
            if(!isString)
            {
                fprintf(fout, "%s\n", LABELS[1]); //print with label
                //isPrint = 1;
            }
            else
            {
                fprintf(fout, "%c", c); //print character
            }
            continue;
        }
        if(c == '\"') //check for string start
        {
            isString = 1;
            continue;
        }

        //print character
        if(!(isComment && isString && isNumLit && isspace(c)))
        {
            if(isOperator(fp, c, &isMultiOp)) {fprintf(fout, "\n");}
            fprintf(fout, "%c", c);
            fflush(fout); //for testing
        }
        
        //parse char literals
        if(isCharLit)
        {
            if(c == '\'')
            {
                isCharLit = 0;
                fprintf(fout, "%s\n", LABELS[3]); //print label
                //isPrint = 1;
            }
            continue;
        }
        if(c == '\'')
        {
            isCharLit = 1;
            continue;
        }

        //parse keywords/identifiers
        char token[MAX_TOK_LEN + 1];
        static int pos = 0;
        if((isalpha(c)) && (!isToken)) //start of token
        {
            isToken = 1;
            token[pos++] = c;
            continue;
        }
        else if(isToken && (!endToken(fp)))
        {
            token[pos++] = c;
            continue;
        }
        else if(isToken)
        {
            isToken = 0; //reset token flag
            token[pos++] = c;
            token[pos] = '\0'; //add null terminator
            if(isKeyword(token)) //keyword
            {
                fprintf(fout, "%s\n", LABELS[2]); //print label
                //isPrint = 1;
            }
            else //identifier
            {
                fprintf(fout, "%s\n", LABELS[6]); //print label
                //isPrint = 1;
            }
            pos = 0;
        }
        else
        {
            continue;
        }


        //parse operators
        if(isOperator(fp, c, &isMultiOp))
        {
            if(isMultiOp) //print extra character
            {
                c = fgetc(fp);
                fprintf(fout, "%c", c);
                isMultiOp = 0;
            }
            fprintf(fout, "%s\n", LABELS[5]); //print label
            //isPrint = 1;
        }

        //print character
        // if(!isPrint && (isComment || isString || (!isspace(c)))){
        //     fprintf(fout, "%c", c);
        //     //fflush(fout); //for testing
        // }
        //fprintf(fout, "%c", c);
        //fprintf(fout, "%c%s", c, IDENTIFIERS[7]);
    }
    
    return 0;
}