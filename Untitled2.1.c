#include <stdio.h>
#include <stdlib.h>
 
int main(){
    int n;//砝码总数 
	int weight;//已知的砝码重量 
	int weights[100];//已知砝码重量的数组 
	int known_count;//已知砝码的个数 
	int free_count;//自定的额外砝码数
	int max_weight=0;//能称出的最大砝码重量 
	int i,j;
    
    while(scanf("%d",&n)!=EOF){ //输入砝码总数 
    
        for(known_count=0;scanf("%d",&weight),weight!=0;weights[known_count++]=weight);
        
        int cmpare(const void*a, const void*b){
		return*(int*)a-*(int*)b;
		}//比较大小
        qsort(weights,known_count,4,cmpare);//排序 
        
        free_count = n - known_count;

        for (i = 0, j =0; i < known_count; ) {
		if (weights[i] <= max_weight + 1){
            max_weight += weights[i];
            i++;
        } 
        else if(j < free_count){ // 设计额外砝码 
		    max_weight +=  max_weight + 1;
			j++;
		}
		else 
            break;
    }
         printf("%d\n", max_weight);
    }
    return 0;
}
