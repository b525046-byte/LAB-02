#include <stdio.h>
#include <stdlib.h>
#include <time.h>
typedef struct SNode{int data;struct SNode *next;}SNode;
typedef struct DNode{int data;struct DNode *prev,*next;}DNode;
/* ---------------- UNSORTED ARRAY ---------------- */
int UA_Search(int arr[],int n,int key)
{
    for(int i=0;i<n;i++) if(arr[i]==key) return i;
    return -1;
}
void UA_Insert(int arr[],int *n,int value)
{
    arr[*n]=value;(*n)++;
}
void UA_Delete(int arr[],int *n,int key)
{
    int pos=UA_Search(arr,*n,key);
    if(pos==-1) return;
    for(int i=pos;i<*n-1;i++) arr[i]=arr[i+1];
    (*n)--;
}
int UA_Max(int arr[],int n)
{
    int max=arr[0];
    for(int i=1;i<n;i++) if(arr[i]>max) max=arr[i];
    return max;
}
int UA_Min(int arr[],int n)
{
    int min=arr[0];
    for(int i=1;i<n;i++) if(arr[i]<min) min=arr[i];
    return min;
}
int UA_Predecessor(int arr[],int n,int key)
{
    int pred=-1;
    for(int i=0;i<n;i++) if(arr[i]<key&&(pred==-1||arr[i]>pred)) pred=arr[i];
    return pred;
}
int UA_Successor(int arr[],int n,int key)
{
    int succ=-1;
    for(int i=0;i<n;i++) if(arr[i]>key&&(succ==-1||arr[i]<succ)) succ=arr[i];
    return succ;
}
/* ---------------- SORTED ARRAY ---------------- */
int SA_Search(int arr[],int n,int key)
{
    int low=0,high=n-1;
    while(low<=high)
    {
        int mid=(low+high)/2;
        if(arr[mid]==key) return mid;
        if(arr[mid]<key) low=mid+1;
        else high=mid-1;
    }
    return -1;
}
void SA_Insert(int arr[],int *n,int value)
{
    int i=*n-1;
    while(i>=0&&arr[i]>value){arr[i+1]=arr[i];i--;}
    arr[i+1]=value;(*n)++;
}
void SA_Delete(int arr[],int *n,int key)
{
    int pos=SA_Search(arr,*n,key);
    if(pos==-1) return;
    for(int i=pos;i<*n-1;i++) arr[i]=arr[i+1];
    (*n)--;
}
int SA_Max(int arr[],int n){return arr[n-1];}
int SA_Min(int arr[],int n){return arr[0];}
int SA_Predecessor(int arr[],int n,int key)
{
    int pos=SA_Search(arr,n,key);
    if(pos<=0) return -1;
    return arr[pos-1];
}
int SA_Successor(int arr[],int n,int key)
{
    int pos=SA_Search(arr,n,key);
    if(pos==-1||pos==n-1) return -1;
    return arr[pos+1];
}
/* ---------------- UNSORTED SINGLY LINKED LIST ---------------- */
SNode* USL_Insert(SNode *head,int value)
{
    SNode *newNode=(SNode*)malloc(sizeof(SNode));
    newNode->data=value;newNode->next=head;
    return newNode;
}
SNode* USL_Search(SNode *head,int key)
{
    SNode *temp=head;
    while(temp!=NULL)
    {
        if(temp->data==key) return temp;
        temp=temp->next;
    }
    return NULL;
}
void USL_Delete(SNode **head,int key)
{
    SNode *temp=*head,*prev=NULL;
    while(temp!=NULL&&temp->data!=key){prev=temp;temp=temp->next;}
    if(temp==NULL) return;
    if(prev==NULL) *head=temp->next;
    else prev->next=temp->next;
    free(temp);
}
int USL_Max(SNode *head)
{
    int max=head->data;SNode *temp=head->next;
    while(temp!=NULL){if(temp->data>max) max=temp->data;temp=temp->next;}
    return max;
}
int USL_Min(SNode *head)
{
    int min=head->data;SNode *temp=head->next;
    while(temp!=NULL){if(temp->data<min) min=temp->data;temp=temp->next;}
    return min;
}
int USL_Predecessor(SNode *head,int key)
{
    int pred=-1;SNode *temp=head;
    while(temp!=NULL){if(temp->data<key&&(pred==-1||temp->data>pred)) pred=temp->data;temp=temp->next;}
    return pred;
}
int USL_Successor(SNode *head,int key)
{
    int succ=-1;SNode *temp=head;
    while(temp!=NULL){if(temp->data>key&&(succ==-1||temp->data<succ)) succ=temp->data;temp=temp->next;}
    return succ;
}
/* ---------------- SORTED SINGLY LINKED LIST ---------------- */
SNode* SSL_Insert(SNode *head,int value)
{
    SNode *newNode=(SNode*)malloc(sizeof(SNode));
    newNode->data=value;newNode->next=NULL;
    if(head==NULL||value<head->data){newNode->next=head;return newNode;}
    SNode *temp=head;
    while(temp->next!=NULL&&temp->next->data<value) temp=temp->next;
    newNode->next=temp->next;temp->next=newNode;
    return head;
}
SNode* SSL_Search(SNode *head,int key)
{
    SNode *temp=head;
    while(temp!=NULL&&temp->data<=key)
    {
        if(temp->data==key) return temp;
        temp=temp->next;
    }
    return NULL;
}
void SSL_Delete(SNode **head,int key)
{
    SNode *temp=*head,*prev=NULL;
    while(temp!=NULL&&temp->data!=key){prev=temp;temp=temp->next;}
    if(temp==NULL) return;
    if(prev==NULL) *head=temp->next;
    else prev->next=temp->next;
    free(temp);
}
int SSL_Max(SNode *head)
{
    SNode *temp=head;
    while(temp->next!=NULL) temp=temp->next;
    return temp->data;
}
int SSL_Min(SNode *head){return head->data;}
int SSL_Predecessor(SNode *head,int key)
{
    SNode *temp=head;int pred=-1;
    while(temp!=NULL&&temp->data<key){pred=temp->data;temp=temp->next;}
    return pred;
}
int SSL_Successor(SNode *head,int key)
{
    SNode *temp=head;
    while(temp!=NULL&&temp->data<=key) temp=temp->next;
    if(temp==NULL) return -1;
    return temp->data;
}
/* ---------------- UNSORTED DOUBLY LINKED LIST ---------------- */
DNode* UDL_Insert(DNode *head,int value)
{
    DNode *newNode=(DNode*)malloc(sizeof(DNode));
    newNode->data=value;newNode->prev=NULL;newNode->next=head;
    if(head!=NULL) head->prev=newNode;
    return newNode;
}
DNode* UDL_Search(DNode *head,int key)
{
    DNode *temp=head;
    while(temp!=NULL)
    {
        if(temp->data==key) return temp;
        temp=temp->next;
    }
    return NULL;
}
DNode* UDL_Delete(DNode *head,int key)
{
    DNode *temp=UDL_Search(head,key);
    if(temp==NULL) return head;
    if(temp->prev!=NULL) temp->prev->next=temp->next;
    else head=temp->next;
    if(temp->next!=NULL) temp->next->prev=temp->prev;
    free(temp);
    return head;
}
int UDL_Max(DNode *head)
{
    int max=head->data;DNode *temp=head->next;
    while(temp!=NULL){if(temp->data>max) max=temp->data;temp=temp->next;}
    return max;
}
int UDL_Min(DNode *head)
{
    int min=head->data;DNode *temp=head->next;
    while(temp!=NULL){if(temp->data<min) min=temp->data;temp=temp->next;}
    return min;
}
int UDL_Predecessor(DNode *head,int key)
{
    int pred=-1;DNode *temp=head;
    while(temp!=NULL){if(temp->data<key&&(pred==-1||temp->data>pred)) pred=temp->data;temp=temp->next;}
    return pred;
}
int UDL_Successor(DNode *head,int key)
{
    int succ=-1;DNode *temp=head;
    while(temp!=NULL){if(temp->data>key&&(succ==-1||temp->data<succ)) succ=temp->data;temp=temp->next;}
    return succ;
}
/* ---------------- SORTED DOUBLY LINKED LIST ---------------- */
DNode* SDL_Insert(DNode *head,int value)
{
    DNode *newNode=(DNode*)malloc(sizeof(DNode));
    newNode->data=value;newNode->prev=NULL;newNode->next=NULL;
    if(head==NULL) return newNode;
    if(value<head->data){newNode->next=head;head->prev=newNode;return newNode;}
    DNode *temp=head;
    while(temp->next!=NULL&&temp->next->data<value) temp=temp->next;
    newNode->next=temp->next;newNode->prev=temp;
    if(temp->next!=NULL) temp->next->prev=newNode;
    temp->next=newNode;
    return head;
}
DNode* SDL_Search(DNode *head,int key)
{
    DNode *temp=head;
    while(temp!=NULL&&temp->data<=key)
    {
        if(temp->data==key) return temp;
        temp=temp->next;
    }
    return NULL;
}
DNode* SDL_Delete(DNode *head,int key)
{
    DNode *temp=SDL_Search(head,key);
    if(temp==NULL) return head;
    if(temp->prev!=NULL) temp->prev->next=temp->next;
    else head=temp->next;
    if(temp->next!=NULL) temp->next->prev=temp->prev;
    free(temp);
    return head;
}
int SDL_Max(DNode *head)
{
    DNode *temp=head;
    while(temp->next!=NULL) temp=temp->next;
    return temp->data;
}
int SDL_Min(DNode *head){return head->data;}
int SDL_Predecessor(DNode *head,int key)
{
    DNode *temp=head;int pred=-1;
    while(temp!=NULL&&temp->data<key){pred=temp->data;temp=temp->next;}
    return pred;
}
int SDL_Successor(DNode *head,int key)
{
    DNode *temp=head;
    while(temp!=NULL&&temp->data<=key) temp=temp->next;
    if(temp==NULL) return -1;
    return temp->data;
}
int main()
{
    srand(time(NULL));
    FILE *fp=fopen("dictionary.dat","w");
    if(fp==NULL){printf("Error opening file.\n");return 1;}
    int inputs[]={100,500,1000,2000,5000,10000,20000};
    int input_count=7;
    printf("n\tUnsorted Array\tSorted Array\tUnsorted SLL\tSorted SLL\tUnsorted DLL\tSorted DLL\n");
    for(int h=0;h<input_count;h++)
    {
        int n=inputs[h];
        int arr[n],sorted_arr[n];
        SNode *usl=NULL,*ssl=NULL;
        DNode *udl=NULL,*sdl=NULL;
        for(int i=0;i<n;i++)
        {
            arr[i]=rand()%100000;sorted_arr[i]=arr[i];
            usl=USL_Insert(usl,arr[i]);ssl=SSL_Insert(ssl,arr[i]);
            udl=UDL_Insert(udl,arr[i]);sdl=SDL_Insert(sdl,arr[i]);
        }
        for(int i=1;i<n;i++)
        {
            int value=sorted_arr[i],j=i-1;
            while(j>=0&&sorted_arr[j]>value){sorted_arr[j+1]=sorted_arr[j];j--;}
            sorted_arr[j+1]=value;
        }
        int key=sorted_arr[n/2];
        clock_t strt,end;
        float ua_time,sa_time,usl_time,ssl_time,udl_time,sdl_time;
        strt=clock();
        UA_Search(arr,n,key);
        end=clock();ua_time=(float)(end-strt)/CLOCKS_PER_SEC;
        strt=clock();
        SA_Search(sorted_arr,n,key);
        end=clock();sa_time=(float)(end-strt)/CLOCKS_PER_SEC;
        strt=clock();
        USL_Search(usl,key);
        end=clock();usl_time=(float)(end-strt)/CLOCKS_PER_SEC;
        strt=clock();
        SSL_Search(ssl,key);
        end=clock();ssl_time=(float)(end-strt)/CLOCKS_PER_SEC;
        strt=clock();
        UDL_Search(udl,key);
        end=clock();udl_time=(float)(end-strt)/CLOCKS_PER_SEC;
        strt=clock();
        SDL_Search(sdl,key);
        end=clock();sdl_time=(float)(end-strt)/CLOCKS_PER_SEC;
        printf("%d\t%f\t%f\t%f\t%f\t%f\t%f\n",n,ua_time,sa_time,usl_time,ssl_time,udl_time,sdl_time);
        fprintf(fp,"%d %f %f %f %f %f %f\n",n,ua_time,sa_time,usl_time,ssl_time,udl_time,sdl_time);
        while(usl!=NULL){SNode *temp=usl;usl=usl->next;free(temp);}
        while(ssl!=NULL){SNode *temp=ssl;ssl=ssl->next;free(temp);}
        while(udl!=NULL){DNode *temp=udl;udl=udl->next;free(temp);}
        while(sdl!=NULL){DNode *temp=sdl;sdl=sdl->next;free(temp);}
    }
    fclose(fp);
    return 0;
}