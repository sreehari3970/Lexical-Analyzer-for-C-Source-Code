#include "lexer.h"

int check_constant_err(char *str){
    if(str[0]!='0'){
        return SUCCESS;
    }
    else{
        if(str[1]=='b'){
            int i=2;

            while(str[i]!='\0'){
                if(str[i]!='0' && str[i]!='1'){
                    printf(RED "%s Error: Binary Number Shouldnt Contain digits other than 0 and 1\n" RESET,str);
                    return FAILURE;
                }
                i++;
            }
            return SUCCESS;
        }
        else if(str[1]=='x' || str[1]=='X'){
            int i=2;
            while(str[i]!='\0'){
                if((!(isdigit(str[i]))) && str[i]!='a' && str[i]!='A' && str[i]!='b' && str[i]!='B' && str[i]!='c' && str[i]!='C' && str[i]!='d' && str[i]!='D' && str[i]!='e' && str[i]!='E' && str[i]!='f' && str[i]!='F'){
                    printf(RED "%s Error : Hex Nums Should Contain Digits or A-F Letters Only\n" RESET,str);
                    return FAILURE;
                }
                i++;
            }
            return SUCCESS;
        }
        else{
            int k=1;
            while(str[k]!='\0'){
                if(str[k]=='8' || str[k]=='9'){
                    printf(RED "%s Error : Octal Should Contain Digits From 0-7 Only\n" RESET,str);
                    return FAILURE;
                }
                k++;
            }
            return SUCCESS;
        }
    }
}