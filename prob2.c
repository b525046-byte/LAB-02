#include <stdio.h>
#include <stdlib.h>
#include <time.h>
void Modified_merger(int strt,int mid1,int mid2,int end,int arr[])
{
    int i = strt;
    int j = mid1+1;
    int k = mid2+1;
    int c = 0;
    int merged_array[end - strt + 1];
    while(i<=mid1&&j<=mid2&&k<=end)
    {
        if(arr[i]<=arr[j]&&arr[i]<=arr[k]) merged_array[c++] = arr[i++];
        else if(arr[j]<=arr[i]&&arr[j]<=arr[k]) merged_array[c++] = arr[j++];
        else merged_array[c++] = arr[k++];
    }
    while(i<=mid1&&j<=mid2)
    {
        if(arr[i]<=arr[j]) merged_array[c++] = arr[i++];
        else merged_array[c++] = arr[j++];
    }
    while(j<=mid2&&k<=end)
    {
        if(arr[j]<=arr[k]) merged_array[c++] = arr[j++];
        else merged_array[c++] = arr[k++];
    }
    while(i<=mid1&&k<=end)
    {
        if(arr[i]<=arr[k]) merged_array[c++] = arr[i++];
        else merged_array[c++] = arr[k++];
    }
    while(i<=mid1)
    {
        merged_array[c++] = arr[i++];
    }
    while(j<=mid2)
    {
        merged_array[c++] = arr[j++];
    }
    while(k<=end)
    {
        merged_array[c++] = arr[k++];
    }
    for(int x = 0;x<(end - strt +1);x++)
    {
        arr[strt + x] = merged_array[x];
    }
}
void Modified_merge_helper(int strt, int end, int arr[])
{
    if(strt>=end)
    {
        return;
    }
    int ThirdDiv = (end - strt)/3;
    int mid1 = strt + ThirdDiv;
    int mid2 = strt + (ThirdDiv*2) + 1;
    Modified_merge_helper(strt,mid1,arr);
    Modified_merge_helper(mid1+1,mid2,arr);
    Modified_merge_helper(mid2+1,end,arr);
    Modified_merger(strt,mid1,mid2,end,arr);
}
void Merger(int strt, int mid, int end, int arr[])
{
    int i = strt;
    int j = mid + 1;
    int c = 0;
    int merged_array[end - strt + 1];
    while (i <= mid && j <= end)
    {
        if (arr[i] <= arr[j])
            merged_array[c++] = arr[i++];
        else
            merged_array[c++] = arr[j++];
    }
    while (i <= mid)
        merged_array[c++] = arr[i++];
    while (j <= end)
        merged_array[c++] = arr[j++];
    for (int k = 0; k < c; k++)
        arr[strt + k] = merged_array[k];
}
void Normal_merge_Sort_Helper(int strt, int end, int arr[])
{
    if (strt >= end)
        return;
    int mid = strt + (end - strt) / 2;
    Normal_merge_Sort_Helper(strt, mid, arr);
    Normal_merge_Sort_Helper(mid + 1, end, arr);
    Merger(strt, mid, end, arr);
}

int main()
{
    srand(time(NULL));
    FILE *fp = fopen("merge.dat","w");
    int n;
    int inputs[] = {1000, 2000, 5000, 10000,
                    20000, 50000, 75000, 100000};
    for(int h = 0;h<8;h++)
    {
        n = inputs[h];
        int arr[n],arr_3[n];
        clock_t strt,end;
        float normal_merged_sorting,thirdDiv_merged_sorting;
        for (int i = 0; i < n; i++)
        {
            arr[i] = rand() % 100;
            arr_3[i] = arr[i];
        }
        strt = clock();
        Normal_merge_Sort_Helper(0, n - 1, arr);
        end = clock();
        normal_merged_sorting = (float)(end - strt)/CLOCKS_PER_SEC;
        strt = clock();
        Modified_merge_helper(0,n-1,arr_3);
        end = clock();
        thirdDiv_merged_sorting = (float)(end - strt)/CLOCKS_PER_SEC;
        printf("%d\t%f\t\t%f\n",
               n, normal_merged_sorting, thirdDiv_merged_sorting);
        fprintf(fp, "%d %f %f\n",
                n, normal_merged_sorting, thirdDiv_merged_sorting);
    }
    fclose(fp);
    return 0;
}