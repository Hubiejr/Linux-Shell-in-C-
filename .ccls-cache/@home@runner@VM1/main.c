// Logan Brooks
// 11/16/23
// VM1
// Got help from Adrian Spaulding
// and Jared Grubb

#include <stdio.h>
#include <stdlib.h>
#include <stdlib.h>
#include <string.h>

void fileProcess(char*inputFileName,char* outputFileName); // file process
char* push(char* memSeg,int value, char* inputFileName); // push function
char* pop(char* memSeg, int value, char* inputFileName); // pop function
char* breakBefore(char string[], char breakChar); // breakBefore 
char* breakAfter(char string[], char breakChar); // breakAfter
char* translateSegment(char* name); // translates the commands
char* CheckSegment(char* memSeg); //  checks if the command is vaild
char* add();
char* sub();
char* neg();
char* and();
char* or();
char* eq();
char* gt();
char* lt();
char* not();

int main() {
    char inputFileName[256]; // max file name length
    printf("Enter the input filename: ");
    fgets(inputFileName, sizeof(inputFileName), stdin);
    inputFileName[strcspn(inputFileName, "\r\n")] = 0; // remove newline
    // fileProcess(inputFileName,"output.txt");

    char stripFileName[256]; // creates a character array to store stripped file name
    strcpy(stripFileName, inputFileName); // copy the filename into the stripFileName
    char* dot = strrchr(stripFileName, '.'); // find the dot in stripFileName
    if(dot != NULL){ // if dot is found 
        *dot = '\0'; // replace the dot with a null character
    }
    // open the output file with the stripped filename
    char outputFileName[256];  // creates a character array for the newoutput file
    sprintf(outputFileName, "%s.asm", stripFileName); // puts .asm on the end of the file
    fileProcess(inputFileName,outputFileName); // process the file
    printf("Output written to %s\n", outputFileName);
    
    char* resultEq = eq(); // frees memory from the equals labels
    free(resultEq);
    return 0;
    
    char* resultGt = gt();
    free(resultGt);
    return 0;
    
    char* resultLt = lt();
    free(resultLt);
    return 0;
}
char* translateSegment(char* name){ // translates names 
     if (strcmp(name, "local") == 0) {
            return "LCL";
        } else if (strcmp(name, "argument") == 0) {
            return "ARG";
        } else if (strcmp(name, "this") == 0) {
            return "THIS";
        } else if (strcmp(name, "that") == 0) {
            return "THAT";
        } else if(strcmp(name, "constant") == 0) {
            return "constant";
        }else if(strcmp(name, "pointer") == 0) {
             return "pointer";
        }else if(strcmp(name, "temp") == 0) {
              return "temp";
        }else if(strcmp(name, "static") == 0) {
               return "static";
        }else{
            return "InvalidSegment";
        }
    }
char* CheckSegment(char* memSeg){ // checks if the names are valid or not 
    char* translatedSegment = translateSegment(memSeg);
    if(strcmp(translatedSegment, "InvalidSegment") == 0){
        printf("Invalid Segment error\n");
        //free(translatedSegment);
    }
    return translatedSegment;
}

void fileProcess(char *inputFileName, char *outputFileName) { // processes the reading and writing of the input and output files
    FILE *inputFile = fopen(inputFileName, "r"); // read
    FILE *outputFile = fopen(outputFileName, "w"); // write

    if (inputFile == NULL || outputFile == NULL) { // check if it failed to open
        printf("Error opening files.\n"); 
        return;
    }

    char line[256];
    puts("fileProcess before while loop");
    int lineNumber = 0; // keeps track of line number

    while (fgets(line, sizeof(line), inputFile) != NULL) {
        line[strcspn(line, "\r\n")] = 0; // removes newline
        // fputs("\n", outputFile);
        printf("Process line: %s\n", line);
        if (line[0] == 'p') { // if the first character is p and determine if its push or pop
            lineNumber++;

            // confusing but got rid of more and changed value to rest and it works
            char* command = breakBefore(line, ' '); // break the line into command and rest 
            char* rest = breakAfter(line, ' ');

            char* memSeg = breakBefore(rest, ' '); // breaks the line for memSeg and value
            char* value = breakAfter(rest, ' ');
            

            char* result = NULL;
        
            if (strcmp(command, "push") == 0) { // call push
                char* translatedSegment = CheckSegment(memSeg); // translates the memory and calls push 
                if(translatedSegment != NULL){
                result = push(translatedSegment,atoi(value), inputFileName); // from push function in static look for inputFileName 
                printf("Converting value %s\n", value);// convert string to integer
                printf("Pushing %s to %s\n", value, translatedSegment);
                }
            } else if  (strcmp(command, "pop") == 0) { // call pop
                char* translatedSegment = CheckSegment(memSeg);
                if (translatedSegment != NULL) {
                    result = pop(translatedSegment, atoi(value), inputFileName);
                    //free(translatedSegment);
		}
            }
            if (result != NULL) { // if the result is not null write to the output file and free the memory
                fputs(result, outputFile);
                free(result);
            }
        
        
            // it's either push or pop
            // break apart the line
            // if the first part is push
            // char* result = push(etc)
            // if the first part is pop
            // char* result = pop(etc)

            // checks if line contains the certain command and write the result to the output file

            } else if (strcmp(line, "add") == 0) { // checks if line contains add and write the result to the output file
                // call the add function
                char* result = add();
            if(result != NULL){
                fputs(result, outputFile);
            }
        }else if (strcmp(line, "sub") == 0){// checks if line contains subtract and write the result to the output file
                char* result = sub();
            
        if(result != NULL){
        fputs(result, outputFile);
        }  
            }else if (strcmp(line, "neg") == 0){
                char* result = neg();
            
            if(result != NULL){
            fputs(result, outputFile);
            } 
            }else if (strcmp(line, "and") == 0){
                char* result = and();
            
            if(result != NULL){
            fputs(result, outputFile);
            }
            }else if (strcmp(line, "or") == 0){
                char* result = or();
            
            if(result != NULL){
            fputs(result, outputFile);
            }
            }else if (strcmp(line, "not") == 0){
                char* result = not();
            
            if(result != NULL){
            fputs(result, outputFile);
            }
            }
            else if (strcmp(line, "eq")== 0){
                char* result = eq();
                if(result != NULL){
                fputs(result, outputFile);
            }
            }
            else if (strcmp(line, "gt")== 0){
                char* result = gt();
                if(result != NULL){
                fputs(result, outputFile);
            }
            }
                else if (strcmp(line, "lt")== 0){
                    char* result = lt();
                    if(result != NULL){
                    fputs(result, outputFile);      
    }
}
    }

    // Write the infinite loop outside the while loop
    fputs("(END)\n@END\n0;JMP\n",outputFile);

    // Close the files after processing all lines
    fclose(inputFile);
    fclose(outputFile);

    puts("made it through the infinite loop");
    printf("Program done yay, Output written to %s\n", outputFileName);
}
char* push(char* memSeg,int value, char* inputFileName){ // humble push function
    char* assemblyResult = malloc(sizeof(char)*500); // malloc memory for assemblyResult
    char stringVal[10];
    
    sprintf(stringVal, "%d", value); 

    if(strcmp(memSeg, "constant") == 0){
        // return "@SP\nM=M+1\n@"+itoa(value)+"\nD=A\n@SP\nA=M-1\nM=D";
        strcpy(assemblyResult,"@SP\nM=M+1\n@");
        strcat(assemblyResult,stringVal);
        strcat(assemblyResult,"\nD=A\n@SP\nA=M-1\nM=D\n");
        // strcat(assemblyResult,itoa(value));
        return assemblyResult;
        
    }else if(strcmp(memSeg, "LCL") == 0){  // local assembly code 
        strcpy(assemblyResult,"@"); 
        strcat(assemblyResult,stringVal); // whatever value that is here put in @ 
strcat(assemblyResult,"\nD=A\n@LCL\nA=D+M\nA=M\nD=A\n@SP\nA=M\nM=D\n@SP\nM=M+1\n");
        return assemblyResult;
        
        
    }else if(strcmp(memSeg, "ARG") == 0){
        strcpy(assemblyResult,"@");
        strcat(assemblyResult,stringVal);
        strcat(assemblyResult,"\nD=A\n@ARG\nA=D+M\nA=M\nD=A\n@SP\nA=M\nM=D\n@SP\nM=M+1\n");
        return assemblyResult;
        
        }else if(strcmp(memSeg,"THIS")== 0){
        strcpy(assemblyResult,"@");
        strcat(assemblyResult,stringVal);
        strcat(assemblyResult,"\nD=A\n@THIS\nA=D+M\nA=M\nD=A\n@SP\nA=M\nM=D\n@SP\nM=M+1\n");
        return assemblyResult;
        
        }else if(strcmp(memSeg,"THAT")== 0){
        strcpy(assemblyResult,"@");
        strcat(assemblyResult,stringVal);
        strcat(assemblyResult,"\nD=A\n@THAT\nA=D+M\nA=M\nD=A\n@SP\nA=M\nM=D\n@SP\nM=M+1\n");
        return assemblyResult;
    }
        else if (strcmp(memSeg,"pointer")== 0){
            strcpy(assemblyResult,"@");
            strcat(assemblyResult,stringVal);
            strcat(assemblyResult,"\nD=A\n@3\nA=D+A\nA=M\nD=A\n@SP\nA=M\nM=D\n@SP\nM=M+1\n");
            return assemblyResult;
        }
            else if (strcmp(memSeg,"temp")== 0){
                strcpy(assemblyResult,"@");
                strcat(assemblyResult,stringVal);
                strcat(assemblyResult,"\nD=A\n@5\nA=D+A\nA=M\nD=A\n@SP\nA=M\nM=D\n@SP\nM=M+1\n");
                return assemblyResult;
            }
                    // strips extension for static so it grabs the file i.txt strips .txt and puts i.5 or whatever number
               else if (strcmp(memSeg, "static")== 0){
                   char stripFileName[256]; // strips extension
                   strcpy(stripFileName, inputFileName);
                   char* dot = strrchr(stripFileName, '.');
                   if(dot != NULL){
                       *dot = '\0';
                   }
                   char staticLabel[256];
                       sprintf(staticLabel, "@%s.%s\n", stripFileName, stringVal); // will strip and output i.whatever value you set
                        strcpy(assemblyResult, staticLabel);
                        strcat(assemblyResult, "A=M\n");
                        strcat(assemblyResult, "D=A\n@SP\nA=M\nM=D\n@SP\nM=M+1\n");
                       return assemblyResult;
               } 
        
    else{
         free(assemblyResult);
        return "error with push";
    }
    
}
char* pop(char* memSeg, int value, char * inputFileName){
    char* assemblyResult = malloc(sizeof(char)*500);
    char stringVal[10];

    sprintf(stringVal, "%d", value);
    
 if(strcmp(memSeg, "LCL") == 0){
            strcpy(assemblyResult,"@");
            strcat(assemblyResult,stringVal);
            strcat(assemblyResult,"\nD=A\n@LCL\nD=D+M\n@popDest\nM=D\n@SP\nAM=M-1\nD=M\n@popDest\nA=M\nM=D\n");
            return assemblyResult;


        }else if(strcmp(memSeg, "ARG") == 0){
            strcpy(assemblyResult,"@");
            strcat(assemblyResult,stringVal);
            strcat(assemblyResult,"\nD=A\n@ARG\nD=D+M\n@popDest\nM=D\n@SP\nAM=M-1\nD=M\n@popDest\nA=M\nM=D\n");
            return assemblyResult;

            }else if(strcmp(memSeg,"THIS")== 0){
            strcpy(assemblyResult,"@");
            strcat(assemblyResult,stringVal);
            strcat(assemblyResult,"\nD=A\n@THIS\nD=D+M\n@popDest\nM=D\n@SP\nAM=M-1\nD=M\n@popDest\nA=M\nM=D\n");
            return assemblyResult;

            }else if(strcmp(memSeg,"THAT")== 0){
            strcpy(assemblyResult,"@");
            strcat(assemblyResult,stringVal);
            strcat(assemblyResult,"\nD=A\n@THAT\nD=D+M\n@popDest\nM=D\n@SP\nAM=M-1\nD=M\n@popDest\nA=M\nM=D\n");
            return assemblyResult;
        }
            else if (strcmp(memSeg,"pointer")== 0){
                strcpy(assemblyResult,"@");
                strcat(assemblyResult,stringVal);          strcat(assemblyResult,"\nD=A\n@3\nD=D+A\n@popDest\nM=D\n@SP\nAM=M-1\nD=M\n@popDest\nA=M\nM=D\n");
                return assemblyResult;
            }
                else if (strcmp(memSeg,"temp")== 0){
                    strcpy(assemblyResult,"@");
                    strcat(assemblyResult,stringVal);
                    strcat(assemblyResult,"\nD=A\n@5\nD=D+A\n@popDest\nM=D\n@SP\nAM=M-1\nD=M\n@popDest\nA=M\nM=D\n");
                    return assemblyResult;
                }
                   else if (strcmp(memSeg, "static")== 0){
                       char stripFileName[256]; // strips extension
                              strcpy(stripFileName, inputFileName);
                              char* dot = strrchr(stripFileName, '.');
                              if(dot != NULL){
                                  *dot = '\0';
                              }
                              char staticLabel[256];
                                  sprintf(staticLabel, "@%s.%s\n", stripFileName, stringVal); // will strip and output i.whatever value you set
                                strcpy(assemblyResult, staticLabel);
                       strcat(assemblyResult, "D=A\n@SP\nM=M-1\nA=M\nD=D+M\nA=D-M\nM=D-A\n");
                            
                                  return assemblyResult;
                          } 

        else{
             free(assemblyResult);
            return "error with pop";
        }

    }
char * breakAfter(char string[], char breakChar) {
    //set position to -1
    int position = -1;

    // Length of the new string

    /*
    find the position of the breakChar -> use a loop
    there might not be a breakChar, but there will be no more than 1
    */

    for (int i = 0; string[i] != '\0'; i++) { // when string is not equal to the null keep on incrementing
        if (string[i] == breakChar) { // checks if equal to breakChar
            position = i; // stores position of breakChar
            break; // exit if we found it
        }

    }

    //if the position is greater than -1
    if (position > -1) {
        int originalLength = strlen(string);
        int lengthAfterBreak = originalLength - position - 1;

        if (lengthAfterBreak > 0) {
            // Allocate memory for the new string
            char * newString = (char * ) malloc(lengthAfterBreak + 1);

            if (newString != NULL) {
                int j;
                for (j = 0; j < lengthAfterBreak; j++) {
                    newString[j] = string[position + 1 + j];
                }
                newString[j] = '\0'; // Null-terminate the new string
                return newString; // Return the new string
            }
        }
    }

    return NULL;
}
char * breakBefore(char string[], char breakChar) {
    int position = -1;

    // Find the position of the breakChar using a loop
    for (int i = 0; string[i] != '\0'; i++) { // when string[i] is not equal to the null character keep on incrementing
        if (string[i] == breakChar) { // checks if string is equal to breakChar
            position = i; // stores position of breakChar
            break; // exit if we found it
        }
    }
    // Check if the position is greater than -1
    if (position > -1) {
        int newLength = position + 1; // Length of the new string you want to include breakChar
        // malloc room for the result and the '\0': hint: position + 1
        char * newString = (char * ) malloc(sizeof(char) * (newLength + 1)); // give me memory
        if (newString != NULL) { // checks if the memory allocation was sucessful
            // Use a loop to copy from the original string into the new memory up to the break char
            for (int i = 0; i < position; i++) { // copies characters from the original string to the new memory yay
                newString[i] = string[i];
            }
            // Set the last position of the new memory to '\0'
            newString[position] = '\0';
            // Return the new string
            return newString;
        } else {
            // If Memory allocation failed, return nothing
            return NULL;
        }
    } else {
        // If no breakChar found, return nothing
        return NULL;
    }
}
// all the assembly that we did from VM assembly 
 char* add(){
        return "@SP\nM=M-1\nA=M\nD=M\nA=A-1\nM=D+M\n";
    }
        char* sub(){
            return "@SP\nM=M-1\nA=M\nD=M\nA=A-1\nM=M-D\n"; // fixed Subtract changed M=D-M to M=M-D and got rid of M=-M 
        }
        char* neg(){
            return "@SP\nM=M-1\nA=M\nD=M\nM=-M\n@0\nM=M+1\n";
        }
        char* and(){
            return "@SP\nM=M-1\nA=M\nD=M\nA=A-1\nM=D&M\n";
        }
        char* or(){
            return "@SP\nM=M-1\nA=M\nD=M\nA=A-1\nM=D|M\n";
        }
        char* not(){
            return "@SP\nA=M-1\nM=!M\n";
        }

        char* eq(){
            // needs to be staic int becuase there is multiple instances when labels come up
            static int equalsAtCounter = 0;
             static int equalsLabelCounter = 0;
             static int endAtCounter = 0;
             static int endLabelCounter = 0;
            char* assemblyResult = malloc(sizeof(char) *500); // mallocs assemblyResult 

            char equalsAt[250];
            sprintf(equalsAt, "@EQUALS%d", equalsAtCounter); // creates @EQUALS as a label 
            equalsAtCounter++; // sees if equals already exists if it does count it by 1 
            
            char equalsLabel[250];
            sprintf(equalsLabel, "(EQUALS%d)", equalsLabelCounter); // also creates (EQUALS) as a label    
            equalsLabelCounter++;
            
            char endAt[250];
            sprintf(endAt, "@ENDEQ%d", endAtCounter);
            endAtCounter++;
            
            char endLabel[250];
            sprintf(endLabel, "(ENDEQ%d)", endLabelCounter); 
            endLabelCounter++;
            
            sprintf(assemblyResult, "@SP\nM=M-1\nA=M\nD=M\nA=A-1\nD=M-D\n%s\nD;JEQ\nM=0\n%s\n0;JMP\n%s\n@SP\nA=M-1\nM=-1\n%s\n", equalsAt, endAt, equalsLabel, endLabel); // easier to put %s and go through it 
            
            return assemblyResult;
            
        }

    char* gt(){
        static int greaterAtCounter = 0;
         static int greaterLabelCounter = 0;
         static int endAtCounter = 0;
         static int endLabelCounter = 0;
        char* assemblyResult = malloc(sizeof(char) *500);

        char greaterAt[250];
        sprintf(greaterAt, "@GREATER%d", greaterAtCounter); // creates @EQUALS as a label 
        greaterAtCounter++;

        char greaterLabel[250];
        sprintf(greaterLabel, "(GREATER%d)", greaterLabelCounter); // also creates (EQUALS) as a label    
        greaterLabelCounter++;

        char endAt[250];
        sprintf(endAt, "@ENDGT%d", endAtCounter);
        endAtCounter++;

        char endLabel[250];
        sprintf(endLabel, "(ENDGT%d)", endLabelCounter); 
        endLabelCounter++;

        sprintf(assemblyResult, "@SP\n M=M-1\nA=M\nD=M\nA=A-1\nD=M-D\n%s\nD;JGT\nM=-1\n%s\n0;JMP\n%s\n@SP\nA=M-1\nM=0\n%s\n", greaterAt, endAt, greaterLabel, endLabel);

        return assemblyResult;

        
    } // @Greater\nD;JGT; push 0 on stack @ENDGT D;JMP (GREATER) push -1 on stack (ENDGT)
    char* lt(){
        static int lessAtCounter = 0;
         static int lessLabelCounter = 0;
         static int endAtCounter = 0;
         static int endLabelCounter = 0;
        char* assemblyResult = malloc(sizeof(char) *500);

        char lessAt[250];
        sprintf(lessAt, "@LESS%d", lessAtCounter); // creates @EQUALS as a label 
        lessAtCounter++;

        char lessLabel[250];
        sprintf(lessLabel, "(LESS%d)", lessLabelCounter); // also creates (EQUALS) as a label    
        lessLabelCounter++;

        char endAt[250];
        sprintf(endAt, "@ENDLT%d", endAtCounter);
        endAtCounter++;

        char endLabel[250];
        sprintf(endLabel, "(ENDLT%d)", endLabelCounter); 
        endLabelCounter++;

        sprintf(assemblyResult, "@SP\nM=M-1\nA=M\nD=M\nA=A-1\nD=M-D\n%s\nD;JLT\nM=-1\n%s\n0;JMP\n%s\n@SP\nA=M-1\nM=0\n%s\n", lessAt, endAt, lessLabel, endLabel);

        return assemblyResult;
    }

