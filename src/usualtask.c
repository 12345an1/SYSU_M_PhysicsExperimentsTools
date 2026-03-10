#include "usualtask.h"
#include <stdio.h>
#include "usualtool.h"

int IOCtrnt(ExpSPtr sptr){
    //TODO: 输出量可能是中间变量，要修改一下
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
    FmlFPtr fp = sptr->fmlp;
    RUctrntFPtr eucp = sptr->eucp;
    int inputnum = sptr->inum;
    int gpnum = sptr->gpnum;
    int gppnum = sptr->gppnum;
    double** i_arrs = _initial(inputnum,gppnum); // 输入量值 - dynamic
    _refresh(i_arrs,inputnum,gppnum);
    double y_avg = 0;
    double y_unc = 0;
    double x_unc_arr[inputnum]; // 输入量合成不确定度列表
    memset(x_unc_arr,0,inputnum*sizeof(double));
    double xa_unc_tmp = 0; // A类不确定度暂存处
    double xb_unc_tmp = 0; // B类不确定度暂存处
    double x_avg = 0; // 输入量平均值暂存处
    double i_avg_arr[inputnum]; // 输入量均值列表
    memset(i_avg_arr,0,inputnum*sizeof(double));
    double x_unc_tmp = 0;
    double tmp = 0;
    double xb_unc_arr[inputnum];
    memset(xb_unc_arr,0,inputnum*sizeof(double));
    int yunpk = 0;

    fprintf(stdout,"公式：%s\n",sptr->fmpstr);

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
            xb_unc_arr[j] = BUnctrnt(xb_unc_arr[j]);
        }
        fprintf(stdout,"输入包含概率对应的k值(95%%->2;99%%->3)：");
        fscanf(stdin,"%d",&yunpk);

        //output
            // 输入量
        for(int j=0;j<inputnum;j++){
            x_avg = Avrg1(i_arrs[j],gppnum);
            xa_unc_tmp = AUnctrnt(i_arrs[j],gppnum,x_avg);
            xb_unc_tmp = xb_unc_arr[j];
            x_unc_tmp = _CUntrnt2(xa_unc_tmp,xb_unc_tmp);
            fprintf(stdout,"第%d个变量的A类不确定度：%lf，B类不确定度：%lf，",j+1,xa_unc_tmp,xb_unc_tmp);
            fprintf(stdout,"扩展不确定度：%lf\n",x_unc_tmp);
            x_unc_arr[j] = x_unc_tmp;
            i_avg_arr[j] = x_avg;
            x_avg = 0; x_unc_tmp = 0; xa_unc_tmp = 0; xb_unc_tmp = 0;
        }
            // 输出量
        y_avg = Avrg(fp,inputnum,gppnum,i_arrs);
        fprintf(stdout,"本组实验输出量平均值：%lf\n",y_avg);
        y_unc = CUctrnt2(eucp,x_unc_arr,i_avg_arr,y_avg);
        fprintf(stdout,"输出量不确定度:%lf(%d%%)\n",y_unc,yunpk==2?95:99);
    }
    

    _freearrp2(i_arrs);
}