#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"

int main()
{
    FILE *fp;
    //char line[500];

    //open file
    fp = fopen("files/date.cci","r");
    if(!fp)
    {
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }

    //read from file
    FILE* fout = fopen("out.lexer", "w"); //output file
    char c;
    int isComment = 0;
    while((c = fgetc(fp)) != EOF)
    {
        //ignore spaces and newlines (standardize output)
        if(!isComment && (c == ' '))
        {
            int isSpace;
            if(!(isSpace = checkSpace(fp)))
            {
                fprintf(fout, "\n");
            }
            continue;
        }
        if(!isComment && (c == '\n'))
        {
            continue;
        }

        //print character
        fprintf(fout, "%c", c);
        if(isComment == 1) //check for comment end
        {
            isComment = endComment(fp, fout);
            if(isComment == 0)
            {
                fprintf(fout, " (comment)\n");
            }
            continue;
        }
        if(c == '/') //check for comment start
        {
            isComment = startComment(fp, fout);
            if(isComment == 0)
            {
                fprintf(fout, " (operator)\n");
            }
            continue;
            // char next = fgetc(fp);
            // if(next == '*')
            // {
            //     fprintf(fout, "%c", next);
            //     while(((next = fgetc(fp)) != EOF) && ((next = fgetc(fp)) != '*'))
            //     {
            //         fprintf(fout, "%c", next);
            //         next = fgetc(fp);
            //         fprintf(fout, "%c", next);
            //         if(next == '/')
            //         {
            //             break;
            //         }
            //     }
            //     break;
            // }
        }
        // for(int i = 0; i < (sizeof(line)-1); i++)
        // {
        //     if(line[i] == '/')
        //     {
        //         if(line[i+1] == '*')
        //         {
        //             printf("%c%c", line[i], line[i+1]);
        //             while()
        //         }
        //     }
        // }
    }
    
    return 0;
}