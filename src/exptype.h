#ifndef EXPTYPE_H
#define EXPTYPE_H

#define STRMAXL 100

typedef double (*FmlFPtr)(double *, int);
typedef double (*RUctrntFPtr)(double*,double*);
typedef double (*PartialUPtr)(double,double*);
typedef double (*arcPartialUFptr)(double,double*);
typedef struct{
    FmlFPtr fmlp; //求输出量公式
    char fmpstr[STRMAXL]; // 输出公式，表示哪个变量对应哪个物理量
    RUctrntFPtr eucp;  // 输出量合成不确定度公式
    int inum; // 输入量个数
    int gpnum; // 实验组数
    int gppnum; // 每组实验重估操作次数
    PartialUPtr* parufparr; // 每个输入量在最终输出量相对不确定度公式的项(不带平方的)的列表-dynamic
    arcPartialUFptr* arcparufparr; //dyamic
} ExpS;
    /*
    eucp: u_r = \sqrt{ \sum_{i=1}^{n} (\frac{\partial\ln{y}}{\partial x_i}u_c_i)^2 }
    */
typedef ExpS* ExpSPtr;

#endif