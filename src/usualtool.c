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

int IOCtrnt(FmlFPtr fp, int inputnum, int gpnum, int gppnum){
    // 初始化
    // int inputnum = 0, gpnum = 0, gppnum = 0; 
    // inputnum: 变量个数；gpnum：组数；gppnum：每组记录次数
    // fprintf(stdout,"输入变量数量： ");
    // fscanf(stdin,"%d",&inputnum);
    // if(inputnum <= 0){
    //     fprintf(stderr, "Error %d: %s - 必须大于0\n",EINVAL,strerror(EINVAL));
    //     return 1;
    // }
    // fprintf(stdout, "输入组数： ");
    // fscanf(stdin,"%d",&gpnum);
    // if(gpnum <= 0){
    //     fprintf(stderr, "Error %d: %s - 必须大于0\n",EINVAL,strerror(EINVAL));
    //     return 1;
    // }
    // fprintf(stdout, "输入每组记录次数： ");
    // fscanf(stdin,"%d",&gppnum);
    // if(gppnum <= 0){
    //     fprintf(stderr, "Error %d: %s - 必须大于0\n",EINVAL,strerror(EINVAL));
    //     return 1;
    // }

    // double i_arrs[inputnum][gppnum];
    double** i_arrs = _initial(inputnum,gppnum);
    _refresh((double**)(i_arrs),inputnum,gppnum);
    double y_avg = 0;
    double y_unc = 0;
    double xa_unc_arr[inputnum];
    memset(xa_unc_arr,0,inputnum*sizeof(double));
    double x_avg = 0;
    double x_unc_tmp = 0;
    double tmp = 0;
    double xb_unc_arr[inputnum];
    memset(xb_unc_arr,0,inputnum*sizeof(double));
    int yunpk = 0;

    for(int i=0;i<gpnum;i++){
        fprintf(stdout,"---第%d组---\n$",i+1);
        // input
        for(int j=0;j<gppnum;j++){
            fprintf(stdout,"Point%d\n",j+1);
            for(int m=0;m<inputnum;m++){
                fprintf(stdout,"第%d个变量：$",m+1);
                fscanf(stdin,"%lf",&tmp);
                i_arrs[m][j] = tmp;
                // fscanf(stdin,"%c",NULL);
            }
        }
        for(int j=0;j<inputnum;j++){
            fprintf(stdout,"输入第%d个变量的仪器的最小分度：",j+1);
            fscanf(stdin,"%lf",xb_unc_arr+j);
        }
        fprintf(stdout,"输入包含概率对应的k值(95%%-2;99%%-3)：");
        fscanf(stdin,"%d",&yunpk);

        //output
        y_avg = Avrg(fp,inputnum,gppnum,i_arrs);
        fprintf(stdout,"本组实验输出量平均值：%lf\n",y_avg);
        for(int j=0;j<inputnum;j++){
            x_avg = Avrg1(i_arrs[j],gppnum);
            x_unc_tmp = AUnctrnt(i_arrs[j],gppnum,x_avg);
            fprintf(stdout,"第%d个变量的A类不确定度：%lf\n",j+1,x_unc_tmp);
            xa_unc_arr[j] = x_unc_tmp;
            x_avg = 0; x_unc_tmp = 0;
        }
        y_unc = EUnctrnt(xa_unc_arr,xb_unc_arr,inputnum,inputnum,2);
        fprintf(stdout,"输出量不确定度:%lf(%d%%)\n",y_unc,yunpk==2?95:99);
    }
    

    _freearrp2(i_arrs);
}