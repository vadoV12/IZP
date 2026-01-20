#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_ARG 3
#define MIN_ARG 2

struct Folder
{
    int rows;
    int columns;
    int **matrix;
    int error;
};

struct Point
{
    int x;
    int y;
};

void destructMatrix(int **matrix,int rows)
{
    //frees every pointer to every collumn and then frees the rows
    for(int index=0;index<rows;index++)
    {
        free(matrix[index]);
    }
    free(matrix);
}

void printingCoordinate(int startx,int starty,int endx,int endy,int cycle)
{
    if(cycle==0)
    {
        printf("Not found\n");
    }
    else
    {
        printf("%d %d %d %d\n",startx,starty,endx,endy);
    }
}

void changingCoordinate(int *cycle,int *mistake,int *tempXStart,int *tempYStart,int *tempXEnd,
int *tempYEnd,int *tempSize,int *rows,int *columns,int *size,struct Point start)
{
    /*It changes the coordinates if the object is bigger or if it is the same size 
    but more to the left*/
    if(*mistake==0)
    {
        if(*cycle==0)
        {
            *tempXStart=start.x;
            *tempYStart=start.y;
            *tempXEnd=*rows;
            *tempYEnd=*columns;
            *tempSize=*size;
            (*cycle)++;
        }
        if(*size>*tempSize || (*size==*tempSize && start.x<*tempXStart))
        {
            *tempXStart=start.x;
            *tempYStart=start.y;
            *tempXEnd=*rows;
            *tempYEnd=*columns;
            *tempSize=*size;
        }
    }
}

void findingSquare2(int *rows,struct Point start,int *columns,int *size,struct Folder max,
int *mistake)
{
    /* It is chceking every row and column if there are only ones if not the whole size
    of the square is decreased and the process starts over*/
    for(int index=1;index<*size;index++)
    {
        if(max.matrix[start.x+index][*columns]!=1)
        {
            if(*rows==start.x && *columns==start.y)
            {
                (*mistake)++;
                break;
            }
            (*rows)--;
            (*columns)--;
            (*size)--;
            index=1;  
        }
        if(max.matrix[*rows][start.y+index]!=1)                   
        {
            if(*rows==start.x && *columns==start.y)
            {
                (*mistake)++;
                break;
            }
            (*rows)--;
            (*columns)--;
            (*size)--;
            index=1;                       
        }
    }
}

void findingSquare(int *rows,struct Point start,int *columns,int *size,struct Folder max)
{
    /*It is comparing rows and columns if they are the same distance from original coordinates
    if not they are changed so they match,also it is chcecking if the right down corner is one*/
    if(*rows-start.x>=*columns-start.y)
    {
        *rows=*columns-start.y+start.x;
        *size=*columns-start.y;
    }
    else
    {
        *columns=*rows-start.x+start.y;
        *size=*rows-start.x;
    }
    while(max.matrix[*rows][*columns]!=1)
    {
        (*rows)--;
        (*columns)--;
        (*size)--;
    }
}

void findingVline(struct Folder max,int *rows,int *columns,int *size)
{
    /*It is trying to find the longest vertical line if it comes to zero it stops*/
    while(max.matrix[*rows][*columns]==1)
    {
        (*size)++;
        if(*rows==max.rows-1)
        {
            break;
        }
        (*rows)++;
    }
    if(max.matrix[*rows][*columns]!=1)
    {
        (*rows)--;
    }
}

void findingHline(struct Folder max,int *rows,int *columns,int *size)
{
    /*It is trying to find the longest horizontal line if it comes to zero it stops*/
    while(max.matrix[*rows][*columns]==1)
    {
        (*size)++;
        if(*columns==max.columns-1)
        {
            break;
        }
        (*columns)++;
    }
    if(max.matrix[*rows][*columns]!=1)
    {
        (*columns)--;
    }
}

void functionSquare(struct Folder max)
{
    struct Point start;
    start.x=0;start.y=0;int mistake=0;int cycle=0;
    int size=0;int tempXStart=0;int tempYStart=0;int tempXEnd=0;int tempYEnd=0;int tempSize=0;
    for(int rows=0;rows<max.rows;rows++)
    {
        for(int columns=0;columns<max.columns;columns++)
        {
            if(max.matrix[rows][columns]==1)
            {
                start.x=rows;
                start.y=columns;
                findingHline(max,&start.x,&columns,&size);
                findingVline(max,&rows,&start.y,&size);
                findingSquare(&rows,start,&columns,&size,max);
                findingSquare2(&rows,start,&columns,&size,max,&mistake);
                if(mistake!=0)
                {
                    //if there is something wrong we start over
                    rows=start.x;
                    columns=start.y;
                    mistake=0;
                    continue;
                }
                changingCoordinate(&cycle,&mistake,&tempXStart,&tempYStart,&tempXEnd,&tempYEnd,
                &tempSize,&rows,&columns,&size,start);
                if(mistake==0)
                {
                    //If everything went just fine we start over here
                    rows=start.x;
                    columns=start.y;
                }
                mistake=0;
            }   
        }   
    }
    printingCoordinate(tempXStart,tempYStart,tempXEnd,tempYEnd,cycle);
}

void functionVline(struct Folder max)
{
    struct Point start;
    start.x=0;start.y=0;int mistake=0;int cycle=0;
    int size=0;int tempXStart=0;int tempYStart=0;int tempXEnd=0;int tempYEnd=0;int tempSize=0;
    for(int columns=0;columns<max.columns;columns++)
    {
        for(int rows=0;rows<max.rows;rows++)
        {
            if(max.matrix[rows][columns]==1)
            {
                start.x=rows;
                start.y=columns;
                findingVline(max,&rows,&columns,&size);
                changingCoordinate(&cycle,&mistake,&tempXStart,&tempYStart,&tempXEnd,&tempYEnd,
                &tempSize,&rows,&columns,&size,start);
                size=0;
            }
        }
    }
    printingCoordinate(tempXStart,tempYStart,tempXEnd,tempYEnd,cycle);
}

void functionHline(struct Folder max)
{
    struct Point start;
    start.x=0;start.y=0;int mistake=0;int cycle=0;
    int size=0;int tempXStart=0;int tempYStart=0;int tempXEnd=0;int tempYEnd=0;int tempSize=0;
    for(int rows=0;rows<max.rows;rows++)
    {
        for(int columns=0;columns<max.columns;columns++)
        {
            if(max.matrix[rows][columns]==1)
            {
                start.x=rows;
                start.y=columns;
                findingHline(max,&rows,&columns,&size);
                changingCoordinate(&cycle,&mistake,&tempXStart,&tempYStart,&tempXEnd,&tempYEnd,
                &tempSize,&rows,&columns,&size,start);
                size=0;
            }   
        }
    }
    printingCoordinate(tempXStart,tempYStart,tempXEnd,tempYEnd,cycle);
}

int checkingErrors(struct Folder max)
{
    //It checks if there are only ones and zeroes
    for(int index1=0;index1<max.rows;index1++)
    {
        for(int index2=0;index2<max.columns;index2++)
        {
            if(max.matrix[index1][index2]!=1 && max.matrix[index1][index2]!=0)
            {
                fprintf(stderr,"%s","Invalid\n");
                return 1;
            } 
        }
    }
    return 0;
}

int functionTest(struct Folder max)
{
    //It prints valid if everything went just okay
    if(checkingErrors(max)==1)
    {
        destructMatrix(max.matrix,max.rows);
        return 1;
    }
    printf("Valid\n");
    return 0;
}

int checkingErrorsInReading(int cycle,int index1,int index2,struct Folder max,int *columns,
int *rows,int **matrix)
{
    //It checks if the parameters truly show the size of matrix
    if(cycle==2)
    {
        fprintf(stderr,"%s","Invalid\n");
        return 1;
    }
    if(index1!=max.rows || index2!=0)
    {
        destructMatrix(matrix,max.rows);
        fprintf(stderr,"%s","Invalid\n");
        return 1;
    }
    *columns=max.columns;
    *rows=max.rows;
    return 0;
}

int **initMatrix(int item,struct Folder *max,int **matrix,int index1,int index2)
{
    //It fills matrix with numbers and checks if it isnt over limit
    if(index1==max->rows)
    {
        fprintf(stderr,"%s","Invalid\n");
        return NULL;
    }
    matrix[index1][index2]=item;
    return matrix;
}

int **creatingMatrix(struct Folder *max)
{
    int **matrix = (int **)malloc(max->rows * sizeof(int *));
    if(matrix==NULL)    
    {
        fprintf(stderr,"%s","Invalid\n");
        return NULL;
    }
    for(int index=0;index<max->rows;index++)
    {
        matrix[index]=(int*)malloc(max->columns*sizeof(int));
        if(matrix[index]==NULL)    
        {
            fprintf(stderr,"%s","Invalid\n");
            destructMatrix(matrix,index);
            return NULL;
        }
    }
    return matrix;
}

int **readingFile(char *argv[],int *columns,int *rows)
{
    FILE *file;int index1=0;int index2=0;int cycle=0;struct Folder max;int item=0;int**matrix=NULL;
    file=fopen(argv[2],"r");
    if(file==NULL)
    {
        fprintf(stderr,"%s","Invalid\n");
        return NULL;
    }
    while(fscanf(file, "%d", &item) == 1)
    {
        if(cycle==0)
        {
            //It gives us the size of rows
            if(item<0)
            {
                fclose(file);
                fprintf(stderr,"%s","Invalid\n");
                return NULL;    
            }
            max.rows=item;
        }
        if(cycle==1)
        {
            //It gives us the size of columns
            if(item<0)
            {
                fclose(file);
                fprintf(stderr,"%s","Invalid\n");
                return NULL;    
            }
            max.columns=item;
        }
        if(cycle==2)
        {
            matrix=creatingMatrix(&max);
            if(matrix==NULL)
            {
                fclose(file);
                return NULL;
            }
        }
        if(cycle>=2)
        {
            //Indexes shows us where are we currently at filling the matrix
            if(initMatrix(item,&max,matrix,index1,index2)==NULL)
            {
                destructMatrix(matrix,max.rows);
                fclose(file);
                return NULL;
            }
            index2++;
            if(index2==max.columns)
            {
                index2=0;
                index1++;
            }
        }
        cycle++;
    }
    fclose(file);
    if(checkingErrorsInReading(cycle,index1,index2,max,columns,rows,matrix)==1)
    {
        return NULL;
    }
    return matrix;
}

struct Folder beforeCreating(char *argv[])
{
    //Here we just create data type for matrix and check for errors
    int **matrix;
    int columns=0;
    int rows=0;
    matrix=readingFile(argv,&columns,&rows);
    struct Folder max;
    max.columns=columns;
    max.rows=rows;
    max.matrix=matrix;
    max.error=0;
    if(matrix==NULL)
    {
        max.error=1;
    }
    return max;
}

void functionHelp()
{
    printf("You can check your bitmap, if you use argument test\n");
    printf("You can find longest horizontal line, if you use argument hline\n");
    printf("You can find longest vertical line, if you use argument vline\n");
    printf("You can find biggest square, if you use argument square\n");
}

int checkingArgs(int argc,char *argv[])
{
    struct Folder max;
    if(argc<MIN_ARG || argc>MAX_ARG)                                         
    {
        //It checks if we are over or under limit with args
        fprintf(stderr,"%s","Invalid\n");
        return 1;
    }
    if(argc==MAX_ARG)
    {
        //Creates and checks matrix before using
        max=beforeCreating(argv);
        if(max.error==1)
        {
            return 1;
        }
        if(checkingErrors(max)==1)
        {
            destructMatrix(max.matrix,max.rows);
            return 1;
        }
    }
    if(!strcmp(argv[1],"--help"))
    {
        functionHelp();
    }
    else if(!strcmp(argv[1],"test")&& argc==MAX_ARG)
    {
        if(functionTest(max)==1)
        {
            return 1;
        }
    }
    else if(!strcmp(argv[1],"hline")&& argc==MAX_ARG)
    {
        functionHline(max);
    }
    else if(!strcmp(argv[1],"vline")&& argc==MAX_ARG)
    {
        functionVline(max);
    }
    else if(!strcmp(argv[1],"square")&& argc==MAX_ARG)
    {
        functionSquare(max);
    }
    else
    {
        if(argc==MAX_ARG)
        {
            destructMatrix(max.matrix,max.rows);
        }
        fprintf(stderr,"%s","Invalid\n");
        return 1;
    }
    if(argc==MAX_ARG)
    {
        destructMatrix(max.matrix,max.rows);
    }
    return 0;
}

int main(int argc,char *argv[])
{
    if(checkingArgs(argc,argv)==1)
    {
        return 1;
    }
}