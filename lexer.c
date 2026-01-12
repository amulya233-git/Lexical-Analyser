#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"

// 32 C keywords
char *keywords[] = {
    "auto","break","case","char","const","continue","default","do","double",
    "else","enum","extern","float","for","goto","if","inline","int","long",
    "register","restrict","return","short","signed","sizeof","static","struct",
    "switch","typedef","union","unsigned","void","volatile","while"
};
int num_keywords = 32;

int isKeyword(char *str) 
{
    for(int i = 0; i < num_keywords; i++)
    {
        if(strcmp(str, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

// Check single-char symbols
int isSymbol(char c) 
{
    char symbols[] = ",.;";
    for(int i = 0; symbols[i]; i++) 
    {
        if(c == symbols[i]) 
        return 1;
    }
    return 0;
}

// Multi-character operators
int isMultiOperator(char c1, char c2) 
{
    char *multiOps[] = {"++","--","==","<=",">=","!="};
    for(int i = 0; i < 6; i++) 
    {
        if(c1 == multiOps[i][0] && c2 == multiOps[i][1])
            return 1;
    }
    return 0;
}

// Single-character operators
int isOperator(char c) 
{
    char ops[] = "+-*/%<>=!&|";
    for(int i = 0; ops[i]; i++) 
    {
        if(c == ops[i]) 
        return 1;
    }
    return 0;
}

void tokenize(const char *src) 
{
    int i = 0;
    int round = 0, curly = 0, square = 0;
    while(src[i] != '\0') 
    {
        if(isspace(src[i]))//checks whether a character is a whitespace(' ',\t,\n).if(src[i] == ' ' || src[i] == '\n' || src[i] == '\t') 
        { 
            i++; //move to the next character
            continue; //go back to top of the loop without doing further checks
        }
        
        //Preprocessor Directives (#...)
        if (src[i] == '#') 
        {
            while (src[i] != '\n' && src[i] != '\0') 
            i++;  
            continue;   // skip entire line
        }

        //Single-line comments (// ...)
        if (src[i] == '/' && src[i+1] == '/') 
        {
            while (src[i] != '\n' && src[i] != '\0') 
            i++;
            continue;   // skip comment
        }

        // Multi-line comments (/* ... */)
        if (src[i] == '/' && src[i+1] == '*') 
        {
           i += 2;
           while (src[i] && !(src[i] == '*' && src[i+1] == '/')) 
           i++;
           if (src[i]) 
           i += 2;  // skip closing */
           continue;
        }

        // Identifiers / Keywords
        if(isalpha(src[i]) || src[i] == '_') 
        {
            char buf[100]; int j = 0;
            while(isalnum(src[i]) || src[i] == '_') 
            {
                buf[j++] = src[i++];
            }
            buf[j] = '\0';
            if(isKeyword(buf))
                printf("KEYWORD  : %s\n", buf);
            else if (isalpha(buf[0]) || buf[0]=='_')
                 printf("IDENTIFIER  : %s\n", buf);
             else
             {
                  printf("LEXICAL ERROR: Invalid identifier (%s)\n", buf);
                  exit(1);
             }
        }
        
        // Special case: plain zero
        else if (src[i] == '0' && !isalpha(src[i+1]) && !isdigit(src[i+1]) && src[i+1] != '.') 
        {
            printf("NUMERIC_CONSTANT : 0\n");
            i++;  // move past '0'
        }
        //Hex Check
        else if (src[i]=='0' && (src[i+1]=='x' || src[i+1]=='X')) 
        {
            i+=2;//skip 0x
            int count = 0;
            while (isxdigit(src[i])) 
            { 
               i++;
               count++;
            }
            if (count == 0) 
            {  
                // Nothing after 0x
                printf("LEXICAL ERROR: Invalid hex constant (missing digits)\n");
                exit(1);
            }
        }
        
        //Binary Check
        else if (src[i]=='0' && (src[i+1]=='b' || src[i+1]=='B')) 
        {
            i+=2;
            while (src[i]=='0' || src[i]=='1') 
            i++;
            if (isdigit(src[i])) 
            {
                printf("LEXICAL ERROR: Invalid binary digit %c\n", src[i]);
                exit(1);
            }
        }
        //Octal Check
        else if (src[i]=='0') 
        {
            i++;
            while (src[i]>='0' && src[i]<='7') 
            i++;
            if (isdigit(src[i]) && src[i]>'7') 
            {
                printf("LEXICAL ERROR: Invalid octal digit %c\n", src[i]);
                exit(1);
            }
        }

        // Numeric constants (int/float)
        else if (isdigit(src[i])) 
        {
            char buf[100]; 
            int j = 0, dot = 0;
            // Collect digits and at most one '.'
             while (isdigit(src[i]) || src[i] == '.') 
             {
                 if (src[i] == '.') 
                 {
                      dot++;
                      if (dot > 1) 
                      {
                         printf("LEXICAL ERROR: Invalid float constant (multiple dots)\n");
                         exit(1);
                      }
                 }
                 buf[j++] = src[i++];
             }
             buf[j] = '\0';  //terminate buffer before checking suffix
            // Check for suffix
            if (src[i] == 'f' || src[i] == 'F') 
            {
                buf[j++] = src[i++];
                buf[j] = '\0';
                printf("FLOAT_CONSTANT : %s\n", buf);
            }
            else if (isalpha(src[i])) 
            {
                buf[j++] = src[i++];
                 buf[j] = '\0';
                // Any other alphabet after number is invalid
                 printf("LEXICAL ERROR: Invalid suffix in numeric constant\n");
                 exit(1);
            }
            else 
            {
               // buf[j] = '\0';
                if (dot == 0) 
                    printf("NUMERIC_CONSTANT : %s\n", buf);
                else 
                     printf("FLOAT_CONSTANT : %s\n", buf);
            }
           continue; //avoid double increment from main loop
        }
        
        //paranteses ()
        else if (src[i] == '(') 
        { 
            round++; i++; 
            printf("SYMBOL : (\n");
        }
        else if (src[i] == ')') 
        { 
            round--; 
             printf("SYMBOL : )\n");
            if(round < 0)
            { 
                printf("LEXICAL ERROR: Extra ')'\n"); 
                exit(1);
            } 
            i++; 
        }
          //for flower braces {}
        else if (src[i] == '{') 
        { 
            curly++; i++; 
            printf("SYMBOL : {\n");
        }
        else if (src[i] == '}') 
        { 
            curly--; 
             printf("SYMBOL : }\n");
            if(curly < 0)
            { 
                printf("LEXICAL ERROR: Extra '}'\n"); 
                exit(1);
            } i++; 
        }
        //for square braces []
        else if (src[i] == '[') 
        { 
            square++; i++;
            printf("SYMBOL : [\n"); 
        }
        else if (src[i] == ']') 
        { 
            square--; 
             printf("SYMBOL : ]\n");
            if(square < 0)
            { 
                printf("LEXICAL ERROR: Extra ']'\n"); 
                exit(1); 
            } i++; 
        } 

        // Char constant -> 'A'
        else if(src[i] == '\'') //a single quote character
        {
            char buf[10]; 
            int j = 0;
            buf[j++] = src[i++]; // opening '
             if(src[i] == '\\')  // Escape sequence like '\n', '\t', '\\'
             {
                 buf[j++] = src[i++]; 
                 if(src[i] != '\0') 
                 buf[j++] = src[i++];
             }
            else if(src[i] != '\'' && src[i] != '\0')//Keep copying characters until you find the closing '. 
            {
                buf[j++] = src[i++];
            }
            if(src[i] == '\'')//If a closing ' is found,copy it too 
            buf[j++] = src[i++];
            buf[j] = '\0';
            printf("CHAR_CONSTANT  : %s\n", buf);
        }

        // String literal -> "Hello"
        else if(src[i] == '"') 
        {
            char buf[200]; 
            int j = 0;
            buf[j++] = src[i++];
            while(src[i] != '"' && src[i] != '\0') 
            {
                buf[j++] = src[i++];
            }
            if(src[i] == '"') 
            buf[j++] = src[i++];
            buf[j] = '\0';
            printf("STRING_LITERAL  : %s\n", buf);
        }

        // Multi-character operators first (e.g., ++, --, ==, etc.)
        else if(isMultiOperator(src[i], src[i+1]))//It checks if the current character and next one 
        {
            printf("OPERATOR  : %c%c\n", src[i], src[i+1]);
            i += 2;//already consumed two characters, we must skip them.Otherwise, in the next loop iteration it would wrongly process the second character again.
        }

        // Single-character operators
        else if(isOperator(src[i])) 
        {
            printf("OPERATOR  : %c\n", src[i]);
            i++;
        }

        // Symbols
        else if(isSymbol(src[i])) 
        {
            printf("SYMBOL  : %c\n", src[i]);
            i++;
        }
     
       /* else {
            printf("UNKNOWN(%c)\n", src[i]);
            i++;
        }*/
    }
    // After while loop finishes:
        if (round != 0 || curly != 0 || square != 0) 
        {
            printf("LEXICAL ERROR: Unmatched brackets\n");
            exit(1);
        }
}