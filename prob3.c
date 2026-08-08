#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void Merger(int arr1[],int n1,int arr2[],int n2,int merged[])
{
    int i=0,j=0,c=0;
    while(i<n1&&j<n2)
    {
        if(arr1[i]<=arr2[j]) merged[c++]=arr1[i++];
        else merged[c++]=arr2[j++];
    }
    while(i<n1) merged[c++]=arr1[i++];
    while(j<n2) merged[c++]=arr2[j++];
}

/* ---------------- METHOD 1 ---------------- */
float Method1(int k,int n)
{
    int *merged;
    int current_size=n;
    int first[n];
    int second[n];

    for(int i=0;i<n;i++)
    {
        first[i]=i*2;
        second[i]=i*2+1;
    }

    merged=(int*)malloc(2*n*sizeof(int));
    Merger(first,n,second,n,merged);
    current_size=2*n;

    for(int x=2;x<k;x++)
    {
        int arr[n];
        for(int i=0;i<n;i++) arr[i]=x*n+i;

        int *temp=(int*)malloc((current_size+n)*sizeof(int));
        Merger(merged,current_size,arr,n,temp);
        free(merged);
        merged=temp;
        current_size+=n;
    }

    free(merged);
    return 0;
}

/* ---------------- METHOD 2 ---------------- */
float Method2(int k,int n)
{
    int **arrays=(int**)malloc(k*sizeof(int*));
    int *sizes=(int*)malloc(k*sizeof(int));

    for(int i=0;i<k;i++)
    {
        arrays[i]=(int*)malloc(n*sizeof(int));
        sizes[i]=n;
        for(int j=0;j<n;j++) arrays[i][j]=i*n+j;
    }

    int current_k=k;

    while(current_k>1)
    {
        int new_k=0;

        for(int i=0;i<current_k;i+=2)
        {
            if(i+1<current_k)
            {
                int new_size=sizes[i]+sizes[i+1];
                int *temp=(int*)malloc(new_size*sizeof(int));

                Merger(arrays[i],sizes[i],arrays[i+1],sizes[i+1],temp);

                free(arrays[i]);
                free(arrays[i+1]);

                arrays[new_k]=temp;
                sizes[new_k]=new_size;
                new_k++;
            }
            else
            {
                arrays[new_k]=arrays[i];
                sizes[new_k]=sizes[i];
                new_k++;
            }
        }

        current_k=new_k;
    }

    free(arrays[0]);
    free(arrays);
    free(sizes);
    return 0;
}

int main()
{
    srand(time(NULL));
    FILE *fp=fopen("kmerge.dat","w");

    if(fp==NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }

    int n=1000;
    int inputs[]={2,4,8,16,32,64};

    for(int h=0;h<6;h++)
    {
        int k=inputs[h];
        clock_t strt,end;
        float method1_time;
        float method2_time;

        strt=clock();
        Method1(k,n);
        end=clock();
        method1_time=(float)(end-strt)/CLOCKS_PER_SEC;

        strt=clock();
        Method2(k,n);
        end=clock();
        method2_time=(float)(end-strt)/CLOCKS_PER_SEC;

        printf("%d\t%f\t\t%f\n",k,method1_time,method2_time);
        fprintf(fp,"%d %f %f\n",k,method1_time,method2_time);
    }

    fclose(fp);
    return 0;
}