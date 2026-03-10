#ifndef USUALTOOL_H
#define USUALTOOL_H

/*
(偏)差：Dvtn
平均值：Avrg
不确定度：Unctrnt
*/

//TODO:该const 的const一下

#include <math.h>
#include <string.h>
#include <stdlib.h>
#include "exptype.h"

static inline void _refresh(double** arrs, int a1, int a2){
    if(arrs && arrs[0]) memset(arrs[0],0,a1*a2*sizeof(double));
}

static inline double** _initial(int a1, int a2){
    double** arrs = malloc(a1*sizeof(double*));
    if(arrs == NULL) return NULL; // not enough memory
    // for(int init_i=0;init_i<a2;init_i++){
    //     arrs[init_i] = malloc(a2*sizeof(double));
    //     if(arrs[init_i] == NULL){
    //         for(int init_j=0;init_j<init_i;init_j++) free(arrs[init_j]);
    //     }
    //     free(arrs);
    //     return NULL;
    // }
    double* tmparr = malloc(a1*a2*sizeof(double)); // 一次性分配所有数据:higher efficiency
    if(tmparr == NULL){
        free(arrs);
        return NULL;
    }
    // 设置每行的指针
    for(int init_i=0;init_i<a1;init_i++){
        arrs[init_i] = tmparr + init_i*a2;
    }
    return arrs;
}

static inline void _freearrp2(double** p){
    if(p == NULL) return;
    free(p[0]);
    free(p);
}

double Avrg1(double arr[], int len);

double Avrg(FmlFPtr fp,int inum, int onum, double** iarrs);

static inline double StdDvtn(double arr[],int len, double Avrg){
    /*计算输入值的实验标准(偏)差，无特别条件，也是 sigma(标准误差) */
    double tmp = 0;
    for(int stddvtn_i=0; stddvtn_i < len; stddvtn_i++) tmp += (arr[stddvtn_i] - Avrg)*(arr[stddvtn_i] - Avrg);
    return sqrt(tmp/(len-1));
}

static inline double Avrg1StdDvtn(double arr[],int len, double avrg){
    /*计算输入值的平均值的实验标准(偏)差，无特别条件，也是 平均值的sigma(标准误差) */
    if(arr == NULL) return 0;
    double tmp = 0;
    for(int stddvtn_i=0; stddvtn_i < len; stddvtn_i++) tmp += (arr[stddvtn_i] - avrg)*(arr[stddvtn_i] - avrg);
    return sqrt(tmp/((len-1)*len));
}

#define AUnctrnt(arr, len, avrg) Avrg1StdDvtn(arr, len, avrg)
/*求A类不确定度*/

static inline double BUnctrnt(double deta) {return deta/sqrt(3);}
/*求B类不确定度*/

static inline double RUctrnt(RUctrntFPtr fp,double icuarr[], double iavgarr[]){
    return fp(icuarr,iavgarr);
}

static inline double CUnctrnt1(double Aarr[], double Barr[], int Alen, int Blen){
    /*当各个变量之间无关系时求合成不确定度*/
    double tmp = 0;
    int cuct1_i = 0;
    for(cuct1_i=0; cuct1_i<Alen; cuct1_i++) tmp += Aarr[cuct1_i] * Aarr[cuct1_i];
    for(cuct1_i=0; cuct1_i<Blen; cuct1_i++) tmp += Barr[cuct1_i] * Barr[cuct1_i];
    return sqrt(tmp);
}

// static inline double CUnctrnt2(double runctrnt, double avg){
// /*
// 主要针对输出量的合成不确定度
// 合成不确定度 = 相对不确定度 * 平均值
// */
//     return runctrnt * avg;
// }

static inline double CUctrnt2(RUctrntFPtr fp,double icuarr[],double iavgarr[], double avg){
    return fp(icuarr,iavgarr)*avg;
}

static inline double _CUntrnt1(double arr[],int len, double avrg, double deta){
    /*输入量合成不确定度*/
    double autmp = (arr==NULL) ? 0 : (AUnctrnt(arr,len,avrg));
    double butmp = BUnctrnt(deta);
    return sqrt(autmp*autmp + butmp*butmp);
}

static inline double _CUntrnt2(double aunc, double bunc){
    /*输入量合成不确定度*/
    return sqrt(aunc*aunc + bunc*bunc);
}

// static inline double EUnctrnt(double Aarr[], double Barr[], int Alen, int Blen, int k){
// /*求扩展不确定度*/
// // 感觉这个方法不太靠谱
// double tmp = 0;
//     int cuct1_i = 0;
//     for(cuct1_i=0; cuct1_i<Alen; cuct1_i++) tmp += Aarr[cuct1_i] * Aarr[cuct1_i];
//     for(cuct1_i=0; cuct1_i<Blen; cuct1_i++) tmp += Barr[cuct1_i] * Barr[cuct1_i];
//     return sqrt(tmp)*k;
// }

static inline double _EUnctrnt(double cunc, int k){
/*求扩展不确定度*/
    return cunc*k;
}

#endif