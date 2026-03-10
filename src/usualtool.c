#include "usualtool.h"
#include <stdio.h>
#include <errno.h>
// #include <stdarg.h>

//TODO:二维数组要初始化，refresh函数不行

double Avrg1(double arr[], int len){
    /*计算算术平均数*/
    double tmp = 0;
    for(int Avrg1_i=0; Avrg1_i<len; Avrg1_i++) tmp += arr[Avrg1_i];
    return tmp/len;
}

double Avrg(FmlFPtr fp,int inum, int onum,double** iarrs){
    double tmp = 0;
    double iarr[inum];
    memset(iarr,0,inum*sizeof(double));
    for(int i=0;i<onum;i++){
        for(int j=0;j<inum;j++) iarr[j] = iarrs[j][i];
        tmp += fp(iarr, inum);
    }
    return tmp/onum;
}