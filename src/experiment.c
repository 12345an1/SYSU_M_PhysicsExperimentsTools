#include "experiment.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>

void freeexp(ExpSPtr sp){
    if(sp->parufparr != NULL) free(sp->parufparr);
    if(sp->arcparufparr != NULL) free(sp->arcparufparr);
    free(sp);
}

double expr0_1_fmlp(double* arr,int len){
    if(len == 2) return arr[0] * arr[1];
    else return 0;
}

double expr0_1_eucp(double* iuncarr, double* avg_arr){
    double e01eu_tmp1 = 0;
    double e01eu_tmp2 = 0;
    e01eu_tmp1 = iuncarr[0] / avg_arr[0];
    e01eu_tmp2 = iuncarr[1] / avg_arr[1];
    return sqrt(e01eu_tmp1*e01eu_tmp1 + e01eu_tmp2*e01eu_tmp2);
}

ExpSPtr expr0_1(void){
    ExpSPtr expsp = malloc(sizeof(ExpS));
    memset(expsp,0,sizeof(ExpS));
    expsp->fmlp = expr0_1_fmlp;
    expsp->eucp = expr0_1_eucp;
    strcpy(expsp->fmpstr,"S = L * W");
    expsp->inum = 2;
    expsp->gpnum = 1;
    expsp->gppnum = 5;
    return expsp;
}



ExpSPtr expr0_3(void){

}