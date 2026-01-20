//xvadova00
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int print(int index,int cycle,char *PrintingString,int *WhichToPrint,int *PointerToControl)
{
    int FirstStringValid;       //Saves the first part of the string
    char PrintingString1[102];
    char PrintingString2[102];
    int LenghtOfString;
    if(cycle%2==0)           //Saves the first part of the string and its suitability
    {
        FirstStringValid=WhichToPrint[index];;
        LenghtOfString=strlen(PrintingString);
        for(int SavingString=0;SavingString<LenghtOfString;SavingString++)
        {
            PrintingString1[SavingString]=PrintingString[SavingString];
            PrintingString1[SavingString+1]='\0';
        }
    }
    if(cycle%2!=0)          //Prints the strings if they are suitable
    {
        LenghtOfString=strlen(PrintingString);
        for(int SavingString=0;SavingString<LenghtOfString;SavingString++)
        {
            PrintingString2[SavingString]=PrintingString[SavingString];
            PrintingString2[SavingString+1]='\0';
        }
        if(FirstStringValid+WhichToPrint[index]!=0) 
        {                        
            /*If there is at least one,both of those strings 
            will be printed*/
            printf("%s, %s\n",PrintingString1,PrintingString2);
            *PointerToControl=1;        //Chcecks if there was atleast one match
        }
    }
    return 0;
}

int filter(char *argv[],char *string,char *PrintingString,int cycle,int *PointerControl)
{
    char *LookingForSubstring;
    char *substring=argv[1];
    int WhichToPrint[101];
    int index=0;
    LookingForSubstring=strstr(string,substring);       //Chcecks if there is a match
    if(LookingForSubstring==NULL)
    {
        WhichToPrint[index]=0;                          //If there is no match it saves a zero
    }
    else
    {
        WhichToPrint[index]=1;                          //If there is match it saves a one
    }
    print(index,cycle,PrintingString,WhichToPrint,PointerControl);
    index++;
    return 0;
}

int PrintingWholeDocument(int cycle2,char *PrintingString,int *PointerToControl)
{
    if(cycle2%2==0)
    {
        printf("%s",PrintingString);
        printf(",");
    }
    if(cycle2%2!=0)
    {
        printf(" %s\n",PrintingString);
    }   
    *PointerToControl=1;

    return 0;
}

int CheckingForLength(char *PrintingString)
{
        if(strlen(PrintingString)>101)             //Checks if row has more than 100 chars
        {
            fprintf(stderr,"%s","Text exceeds maximum allowed chars\n");
            return 1;
        }
        return 0;
}

int AddingToString(int argc,char *argv[])
{
    char item;                          //Char in the the stdin
    char string[102]="1";                   //String that is compared to args
    char PrintingString[102]="1";           //String that is printed
    int columns=0;
    int cycle=0;
    int control=0;
    int *PointerToControl;              //Changes control to one if something is printed                  
    PointerToControl=&control;
    do
    {
        item=fgetc(stdin);
        PrintingString[columns]=item;
        if(CheckingForLength(PrintingString)==1)    //Checks if row has more than 100 chars
        {
            return 1;
        }

        switch(item)                    //Converts whole text into int
        {
            case 'A':
            case 'B':
            case 'C':
            case 'a':
            case 'b': 
            case 'c': 
            case '2':
            {
                string[columns]='2';
                break;
            }
            case 'D':
            case 'E':
            case 'F':
            case 'd':
            case 'e': 
            case 'f': 
            case '3':
            {
                string[columns]='3';
                break;
            }
            case 'G':
            case 'H':
            case 'I':
            case 'g':
            case 'h': 
            case 'i': 
            case '4':
            {
                string[columns]='4';
                break;
            }
            case 'J':
            case 'K':
            case 'L':
            case 'j':
            case 'k': 
            case 'l': 
            case '5':
            {
                string[columns]='5';
                break;
            }
            case 'M':
            case 'N':
            case 'O':
            case 'm':
            case 'n': 
            case 'o': 
            case '6':
            {
                string[columns]='6';
                break;
            }
            case 'P':
            case 'Q':
            case 'R':
            case 'S':
            case 'p': 
            case 'q': 
            case 'r':
            case 's':
            case '7':
            {
                string[columns]='7';
                break;
            }
            case 'T':
            case 'U':
            case 'V':
            case 't':
            case 'u': 
            case 'v': 
            case '8':
            {
                string[columns]='8';
                break;
            }
            case 'W':
            case 'X':
            case 'Y':
            case 'Z':
            case 'w': 
            case 'x':
            case 'y':
            case 'z': 
            case '9':
            {
                string[columns]='9';
                break;
            }
            case '1':
            {
                string[columns]='1';
                break;
            }
            case '+':
            case '0':
            {
                string[columns]='0';
                break;
            }
            case '\n':
            {
                string[columns]='\0';           //Gives proper ending to a string
                PrintingString[columns]='\0';

                if(string[0]=='\0') //If there is a empty line in the file
                {                  
                    fprintf(stderr,"%s","Wrong text file\n");
                    return 1;
                }

                columns=-1;                     //It is needed because we want to start at zero
                
                if(argc!=1)                     //If we are not printing the whole document
                {
                    filter(argv,string,PrintingString,cycle,PointerToControl);
                }

                if(argc==1)         //Prints whole documents because there is only one arg
                {
                    PrintingWholeDocument(cycle,PrintingString,PointerToControl);
                }

                cycle++;
                break;
            }
            default:  
            {
                string[columns]=' ';
                break;
            }
        }
        columns++;
    }while(item!=EOF);              //It gets chars from the document till the end of it

    columns--;                      //We have to decrease it to keep the actual ending number

    if(argc!=1)                     //for the last row
    {
        string[columns]='\0';     
        PrintingString[columns]='\0';
        filter(argv,string,PrintingString,cycle,PointerToControl);

    }
    if(argc==1)
    {
        PrintingString[columns]='\0';
        printf(" %s\n",PrintingString);

    }
    if(control==0)          //If there was nothing printed
    {
        printf("Not found\n");
    }

    return 0;
}

int CheckingArgs(int argc,char *argv[])
{
    if(argc>2)                                          //chcecks if user used good format
    {
        fprintf(stderr,"%s","Wrong input\n");
        return 1;
    }

    int LengthOfArgv=strlen(argv[1]);
    for(int i=0;i<LengthOfArgv;i++)
    {
        if(isdigit(argv[1][i])==0)                  //checks if argv is integer
        {
            fprintf(stderr,"%s","Wrong input\n");
            return 1;
        }
    }       
    
    return 0;
}

int main(int argc,char *argv[])
{
    if(argc>1)                                         
    {
        if(CheckingArgs(argc,argv)==1)
        {
            return 1;
        }
    }   
    if(AddingToString(argc,argv)==1)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}