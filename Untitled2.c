#include <stdio.h>
#include <stdlib.h>
//#include <stdbool.h>
 
int main() {
    int n;
    int known_count=0;//已知砝码
    int known_weights[100];//已知砝码的数组 
    int i,j;
    
    while(scanf("%d", &n)!=EOF){//输入砝码总数 
    
    // 读取已知砝码
    int weight;
    while (1) {
        scanf("%d", &weight);
        if (weight == 0) break;
        known_weights[known_count++] = weight;//将已知砝码存入数组 
    }
    
    // 对已知砝码排序(?)
   int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}
    qsort(known_weights, known_count, sizeof(int), compare);
    
    int free_count = n - known_count;//自定的额外砝码数 
    // 计算已知砝码能称出的最大连续重量
    int max_weighable = 0;
    int next_weight;
    for (i = 0, j =0; i < known_count; ) {
//    	printf("max_weighable %d i %d \n",max_weighable,i);
        if (known_weights[i] <= max_weighable + 1) {
            max_weighable += known_weights[i];
            i++;
        } 
        else if(j < free_count){ // 设计额外砝码 
		    next_weight = max_weighable + 1;
//		    printf("next_weight %d j %d \n",next_weight,j);
			max_weighable += next_weight;
			j++;
		}
		else 
            break;
        
    }
    //  8 1 3 5 100 100 100 0
    
    
    printf("%d\n", max_weighable);
}
    return 0;
}

