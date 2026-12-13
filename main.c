#include "lexer.h"

int main(int argc, char *argv[]){
    if(argc!=2){
        printf("Error Input: Usage \"./a.out filename.c\"\n");
        return 1;
    }
    if(strncmp(argv[1]+strlen(argv[1])-2,".c",3)!=0)
    {
        printf("The File Passed should have .c extension\n");
        return 1;
    }

    FILE *fp=fopen(argv[1],"r");
    
    int paranthesis_status=0;
    int curly_brace_status=0;
    int square_brace_status=0;

    if(fp==NULL){
        perror("");
        return -1;
    }
    int ch;
    int ind=0;
    char str[100];

    while((ch=fgetc(fp))!=EOF){
        if(ch=='\n' && (square_brace_status>0)){
            printf(RED "Error: Unclosed square bracket '['\n" RESET);
            square_brace_status=0;
        }
        if((isspace(ch) || ch =='\n') && ind==0)
            continue;
        if(ch==';' && ind==0){
            printf(CYAN"; "RESET);
            printf(": Delimitter\n");
            continue;
        }
        if(ch=='#' && ind==0){
            printf(BLUE"# "RESET);
            printf(": Preprocessor Directive\n");
            continue;
        }
        if(isupper(ch) || islower(ch) || isdigit(ch) || (ch=='_')){
            str[ind]=ch;
            ind++;
            continue;
        }
        else if(ind>0){
            str[ind]='\0';
            ind=0;
            int ret;
            ret=check_cmd_type(str);
            if(ret==RES_KEY){
                printf(BLUE"%s "RESET,str);
                printf(": Reserved Keyword\n");
            }
            else if(ret==NON_RES_KEY){
                printf(BLUE"%s "RESET,str);
                printf(": Non Reserved Keyword\n");
            }
            else if(ret==IDENTIFIER){
                if(isdigit(str[0]) && (!(isdigit(str[1])))){
                    printf(RED"%s :"RESET,str);
                    printf(RED "Error : Identifier Names Should not Start with Digits\n" RESET);
                    continue;
                }
                else if(isdigit(str[1])){
                    printf(RED"%s :"RESET,str);
                    printf(RED "Error : Decimal number should not contain alphabets\n" RESET);
                    continue;
                }

                else{
                printf("%s :",str);
                printf("Identifier\n");
                }
            }
            else if(ret==CONSTANT){
                int cons;
                cons=check_constant_err(str);
                if(cons==SUCCESS)
                {
                    printf(MAGENTA"%s "RESET,str);
                    printf(":Constant\n");
                }
                else{
                    continue;
                }
            }
        }
        if(ind==0 && ch!=' ' && ch!='\n'){
            int val;
            if(ch==';'){
                printf(CYAN";"RESET);
                printf(": Delimitter\n");
                continue;
            }
            else if(ch=='#'){
                printf(BLUE"# "RESET);
                printf(": Preprocessor Directive\n");
                continue;
            }
            else if(ch=='{'){
                printf(CYAN"%c "RESET,ch);
                printf(": Open Braces\n");
                curly_brace_status++;
            }
            else if(ch=='}'){
                curly_brace_status--;
                if(curly_brace_status<0)
                    printf(RED"Error: Unmatched closing bracket '%c'\n"RESET, ch);
                else{
                    printf(CYAN"%c "RESET,ch);
                    printf(": Close Braces\n");
                }
            }
            else if(ch=='('){
                printf(CYAN"%c "RESET,ch);
                printf(": Paranthesis\n");
                paranthesis_status++;
            }
            else if(ch==')'){
                paranthesis_status--;
                if(paranthesis_status<0)
                    printf(RED"Error: Unmatched closing Paranthesis '%c'\n"RESET, ch);
                else{
                    printf(CYAN"%c "RESET,ch);
                    printf(": Paranthesis\n");
                }
            }
            else if(ch=='['){
                square_brace_status++;
                printf(CYAN"%c "RESET,ch);
                printf(": Open Braces\n");
            }
            else if(ch==']'){
                square_brace_status--;
                if(square_brace_status<0)
                    printf(RED "Error: Unmatched closing bracket '%c'\n" RESET, ch);
                else
                {
                    printf(CYAN"%c "RESET,ch);
                    printf(": Close Braces\n");
                }
                continue;
            }
            else{
            val=check_operators(ch);
            if(val==OPERATOR){
                printf(YELLOW"%c "RESET,ch);
                printf(": Operator\n");
            }
            else{
                printf("%c :",ch);
                printf(" Identifier\n");
            }}
        }
        
    }
    if(curly_brace_status!=0){
        printf(RED "Error : Unclosed Curly Braces\n" RESET);
    }
    if(paranthesis_status!=0){
        printf(RED "Error : Unclosed Paranthesis\n" RESET);
    }
    if(square_brace_status!=0){
        printf(RED "Error : Unclosed Square Brackets\n" RESET);
    }
}