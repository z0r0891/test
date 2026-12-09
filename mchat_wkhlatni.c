#include <stdio.h>
 void insertion(int arr[],  int n)
 {
		int i;
		int key;
		int j;
		i = 1;
		int tmp;
		while (i < n)
		{
			key = arr[i];
			j = i - 1;
			while (j >= 0 && arr[j] > key)
			{
				tmp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = tmp;
				j--;
			}
			i++;
		}
 }
 int main()
 {
	int arr[5] = {4,2,5,1,6};
	insertion(arr, 5);
	int i = 0;
	while (i < 5)
	{
		printf("%d", arr[i]);
		i++;
	}
 }