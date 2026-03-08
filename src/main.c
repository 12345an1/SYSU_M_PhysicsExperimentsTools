#include "usualtool.h"
#include <stdio.h>
#include "experiment.h"

int main(){
    int choice = 0;
    int n_choice = 0;
    fprintf(stdout,"----------\n");
    while(1){
        fprintf(stdout,"选择模式：1,自由工具；2,既定实验；3,结束\n$");
        fscanf(stdin,"%d",&choice);
        if(choice == 2){
            fprintf(stdout,"1,绪论Q1\n$");
            fscanf(stdin,"%d",&n_choice);
            if(n_choice == 1){
                IOCtrnt(expr0,2,1,5);
            }
        }
    }
    return 0;
}