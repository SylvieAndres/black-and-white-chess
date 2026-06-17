#include <stdio.h>
int main(){
	int a,b;
	printf("请输入两个整数:");

	while(scanf("%d %d",&a,&b)!=EOF){
		printf("整数和为：%d\n",a+b);
	}

	return 0;
} 
 
