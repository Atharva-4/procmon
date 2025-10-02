#include <stdio.h>
#include <string.h>  

char *strtokX(char *str, const char *delim)
 {
    static char *input = NULL;
    if (str != NULL)
     {
        input = str;
    }

    if (input == NULL)
     {
        return NULL;
    }
    while (*input && strchr(delim, *input))
     {
        input++;
    }

    if (*input == '\0')
     {
        return NULL;
    }


    char *start = input;

    while (*input && !strchr(delim, *input))
     {
        input++;
    }

    if (*input)
     {
        *input = '\0';
        input++;  
    }
    return start;
}

void strncpyX(char *arr,char *Str,int size)
{
    // arr[size];
    int i=0;
    while(*Str!='\0'&& i<size)
    {
        arr[i]=*Str;
        //
        Str=Str+1;
        i++;
    }
    
 arr[i]='\0';
}


int strncmpX(char *arr,char *Str,int size)
{
    int i=0;
      while(i<size)
    {
        if(arr[i]!=Str[i] || arr[i]=='\0'|| Str[i]=='\0')
        {
         return 1;
        }
       
        i++;
    }

    return 0;
    
}

int strlenX(char *arr)
{ int i=0;
    while(*arr!='\0')
    {
        i++;
        arr++;
    }
    return i;
    
}
void strncatX(char *arr,char *Str,int size)
{
    // arr[size];
    int i=0;
    int j=0;


    while(arr[i]!='\0')
    {
        i++;
    }
        // i++;
    while(Str[j]!='\0'&& i<size-1)
    {
        arr[i]=Str[j];
        //
        j++;
        i++;
    }
 arr[i]='\0';

}

// int main()
// {
//     return 0;
// }