#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"

int main(int argc, char *argv[]) 
{
    // Check if source file name is passed as command-line argument
    if(argc < 2) 
    {
        printf("Usage: %s <source_file>\n", argv[0]);
        return 1;
    }

    // Open the source file in read mode
    FILE *fp = fopen(argv[1], "r");
    if(!fp) 
    {
        perror("Error opening file");
        return 1;
    }

    // Move file pointer to end to determine file size
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp); // Reset file pointer to beginning

    // Allocate memory to store entire file content
    char *code = malloc(size + 1); // +1 for null terminator
    if(!code) 
    {
        perror("Memory allocation failed");
        fclose(fp);
        return 1;
    }

    // Read file content into buffer
    fread(code, 1, size, fp);
    code[size] = '\0'; // Null-terminate the string
    fclose(fp);

    // Perform lexical analysis on the source code
    tokenize(code);

    // Free allocated memory
    free(code);
    return 0;
}

