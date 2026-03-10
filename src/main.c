#include "usualtool.h"
#include <stdio.h>
#include "experiment.h"
#include "exptype.h"
#include "usualtask.h"

int main(){
    int choice = 0;
    int n_choice = 0;
    fprintf(stdout,"----------\n");
    
    while(1){
        fprintf(stdout,"选择模式：1,自由工具；2,既定实验；3,结束\n$");
        fscanf(stdin,"%d",&choice);
        if(choice == 2){
            fprintf(stdout,"1,绪论Q1+Q2\n2,绪论Q3-4\n$");
            fscanf(stdin,"%d",&n_choice);
            if(n_choice == 1){
                ExpSPtr expr_p;
                expr_p = expr0_1();
                IOCtrnt(expr_p);
                freeexp(expr_p);
            }else if(n_choice == 2){
                Task2();
            }
        }else if(choice == 3) break;
        
    }
    return 0;
}