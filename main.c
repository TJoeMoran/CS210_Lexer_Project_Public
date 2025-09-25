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
    FILE* fout = fopen(outputFile, "w"); //output file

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
fflush(fout);  //FOR TESTING
        //if one of the print indicators is set, print character
        //print character unless whtespace (already dealt with in 2nd section)
        // if(printCom || printStr || printKW || printID || printChar || printNum || printOp || printUNK)
        // {

        // }
        // {" (comment)", " (string)", " (keyword)", " (character literal)",
                               //" (numeric literal)", " (operator)", " (identifier)", " (UNK)"};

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


//***************************************************************************************8
        //parse numeric literals
        // if(c >= '0' && c <= '9') //check for num literal start
        // {
        //     isNumLit = 1;
        // }
        // if(isNumLit) //check for num literal end
        // {
        //     isNumLit = endNum(fp);
        //     if(!isNumLit)
        //     {
        //         fprintf(fout, "%s\n", LABELS[4]); //print with label
        //         //isPrint = 1;
        //     }
        //     else
        //     {
        //         fprintf(fout, "%c", c); //print character
        //     }
        //     continue;
        // }

        // //parse strings
        // if(isString) //check for string end
        // {
        //     isString = endString(c);
        //     if(!isString)
        //     {
        //         fprintf(fout, "%s\n", LABELS[1]); //print with label
        //         //isPrint = 1;
        //     }
        //     else
        //     {
        //         fprintf(fout, "%c", c); //print character
        //     }
        //     continue;
        // }
        // if(c == '\"') //check for string start
        // {
        //     isString = 1;
        //     continue;
        // }

        // //print character
        // if(!(isComment && isString && isNumLit && isspace(c)))
        // {
        //     if(startOperator(fp, c)) {fprintf(fout, "\n");}
        //     fprintf(fout, "%c", c);
        //     fflush(fout); //for testing
        // }
        
        // //parse char literals
        // if(isCharLit)
        // {
        //     if(c == '\'')
        //     {
        //         isCharLit = 0;
        //         fprintf(fout, "%s\n", LABELS[3]); //print label
        //         //isPrint = 1;
        //     }
        //     continue;
        // }
        // if(c == '\'')
        // {
        //     isCharLit = 1;
        //     continue;
        // }

        // //parse keywords/identifiers
        // //char token[MAX_TOK_LEN + 1];
        // //static int pos = 0;
        // if((isalpha(c)) && (!isToken)) //start of token
        // {
        //     isToken = 1;
        //     token[pos++] = c;
        //     continue;
        // }
        // else if(isToken && (!endToken(fp)))
        // {
        //     token[pos++] = c;
        //     continue;
        // }
        // else if(isToken)
        // {
        //     isToken = 0; //reset token flag
        //     token[pos++] = c;
        //     token[pos] = '\0'; //add null terminator
        //     if(isKeyword(token)) //keyword
        //     {
        //         fprintf(fout, "%s\n", LABELS[2]); //print label
        //         //isPrint = 1;
        //     }
        //     else //identifier
        //     {
        //         fprintf(fout, "%s\n", LABELS[6]); //print label
        //         //isPrint = 1;
        //     }
        //     pos = 0;
        // }
        // else
        // {
        //     continue;
        // }


        //parse operators
        // if(isOperator(fp, c, &isMultiOp))
        // {
        //     if(isMultiOp) //print extra character
        //     {
        //         c = fgetc(fp);
        //         fprintf(fout, "%c", c);
        //         isMultiOp = 0;
        //     }
        //     fprintf(fout, "%s\n", LABELS[5]); //print label
        //     //isPrint = 1;
        // }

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