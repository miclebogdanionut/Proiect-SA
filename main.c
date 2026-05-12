#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printv(int n,int v[],FILE *g)
{
    int i;
    for(i=0;i<n;i++)
        fprintf(g,"%d ",v[i]);
    fprintf(g,"\n\n");
}

void printvv(int n,int v[])
{
    int i;
    for(i=0;i<n;i++)
        printf("%d ",v[i]);
    printf("\n\n");
}

void random(int n,int v[])
{
    int i;
    for(i=0;i<n;i++)
        v[i]=0+rand()%(9999-0+1);
}

void ordonate(int n,int v[])
{
    int i;
    for(i=0;i<n;i++)
        v[i]=i;
}

void inverse(int n,int v[])
{
    int i;
    for(i=0;i<n;i++)
        v[i]=n-i;
}

void selection(int n,int v[])
{
    int i,j,minim,aux;
    for(i=0;i<n-1;i++)
    {
        minim=i;
        for(j=i+1;j<n;j++)
            if(v[j]<v[minim])
                minim=j;
        if(minim!=i)
        {
            aux=v[i];
            v[i]=v[minim];
            v[minim]=aux;
        }
    }
}

void insertion(int n,int v[])
{
    int i,j,k;
    for(i=1;i<n;i++)
    {
        k=v[i];
        j=i-1;
        while(j>=0&&v[j]>k)
        {
            v[j+1]=v[j];
            j--;
        }
        v[j+1]=k;
    }
}

void bubble(int n,int v[])
{
    int i,j,aux;
    for(i=0;i<n-1;i++)
        for(j=0;j<n-i-1;j++)
            if(v[j]>v[j+1])
            {
                aux=v[j];
                v[j]=v[j+1];
                v[j+1]=aux;
            }
}

void merge(int v[],int left,int mid,int right)
{
    int i,j,k;
    int n1=mid-left+1;
    int n2=right-mid;
    int *l=(int*)malloc(n1*sizeof(int));
    int *r=(int*)malloc(n2*sizeof(int));

    for(i=0;i<n1;i++)
        l[i]=v[left+i];
    for(j=0;j<n2;j++)
        r[j]=v[mid+j+1];
    i=0;
    j=0;
    k=left;
    while(i<n1&&j<n2)
    {
        if(l[i]<=r[j])
        {
            v[k]=l[i];
            i++;
        }
        else
        {
            v[k]=r[j];
            j++;
        }
        k++;
    }
    while(i<n1)
    {
        v[k]=l[i];
        i++;
        k++;
    }
    while(j<n2)
    {
        v[k]=r[j];
        j++;
        k++;
    }
    free(l);
    free(r);
}

void mergesort(int v[],int left, int right)
{
    int mid;
    if(left<right)
    {
        mid=(left+right)/2;
        mergesort(v,left,mid);
        mergesort(v,mid+1,right);
        merge(v,left,mid,right);
    }
}

void ms(int n,int v[])
{
    mergesort(v,0,n-1);
}

int partition(int v[],int low,int high)
{
    int pivot=v[high];
    int i=low-1;
    int j,aux;
    for(j=low;j<high;j++)
    {
        if(v[j]<pivot)
        {
            i++;
            aux=v[i];
            v[i]=v[j];
            v[j]=aux;
        }
    }
    aux=v[i+1];
    v[i+1]=v[high];
    v[high]=aux;
    return i+1;
}

void quicksort(int v[],int low,int high)
{
    if(low<high)
    {
        int pi=partition(v,low,high);
        quicksort(v,low,pi-1);
        quicksort(v,pi+1,high);
    }
}

void qs(int n,int v[])
{
    quicksort(v,0,n-1);
}

void timer(void (*func)(int,int*),int n,int v[],FILE *f,FILE *g)
{
    int *copy=(int*)malloc(n*sizeof(int));
    int i;
    for(i=0;i<n;i++)
        copy[i]=v[i];
    clock_t start=clock();
    func(n,copy);
    clock_t end=clock();
    double dur;
    dur=(double)(end-start)/CLOCKS_PER_SEC;
    fprintf(f,"durata: %.3f secunde\n",dur);
    printv(n,copy,g);
    free(copy);
}

int main()
{
    FILE *f=fopen("rezultate.txt","a");
    FILE *g=fopen("input.txt","a");

    int n;
    scanf("%d",&n);
    fprintf(f,"\nDimensiunea vectorului: %d\n\n",n);
    fprintf(g,"\nDimensiunea vectorului: %d\n\n",n);


    int *v;
    v=(int*)malloc(n*sizeof(int));

    random(n,v);

    //printvv(n,v);
    printv(n,v,g);

    fprintf(f,"Elemente aleatorii:\n");
    fprintf(f,"Selection Sort, ");
    timer(selection,n,v,f,g);
    fprintf(f,"Inserion Sort, ");
    timer(insertion,n,v,f,g);
    fprintf(f,"Bubble Sort, ");
    timer(bubble,n,v,f,g);
    fprintf(f,"Merge Sort, ");
    timer(ms,n,v,f,g);
    if(n<=40000)
    {
        fprintf(f,"Quick Sort, ");
        timer(qs,n,v,f,g);
        fprintf(f,"\n");
    }
    fprintf(f,"\n");
    //printv(n,v,g);


    int *v1;
    v1=(int*)malloc(n*sizeof(int));

    ordonate(n,v1);

    //printvv(n,v1);
    printv(n,v1,g);

    fprintf(f,"Elemente ordonate crescator:\n");
    fprintf(f,"Selection Sort, ");
    timer(selection,n,v1,f,g);
    fprintf(f,"Inserion Sort, ");
    timer(insertion,n,v1,f,g);
    fprintf(f,"Bubble Sort, ");
    timer(bubble,n,v1,f,g);
    fprintf(f,"Merge Sort, ");
    timer(ms,n,v1,f,g);
    if(n<=40000)
    {
        fprintf(f,"Quick Sort, ");
        timer(qs,n,v1,f,g);
        fprintf(f,"\n");
    }
    fprintf(f,"\n");
    //printv(n,v1,g);


    int *v2;
    v2=(int*)malloc(n*sizeof(int));

    inverse(n,v2);

    //printvv(n,v1);
    printv(n,v2,g);

    fprintf(f,"Elemente ordonate descrescator:\n");
    fprintf(f,"Selection Sort, ");
    timer(selection,n,v2,f,g);
    fprintf(f,"Inserion Sort, ");
    timer(insertion,n,v2,f,g);
    fprintf(f,"Bubble Sort, ");
    timer(bubble,n,v2,f,g);
    fprintf(f,"Merge Sort, ");
    timer(ms,n,v2,f,g);
    if(n<=40000)
    {
        fprintf(f,"Quick Sort, ");
        timer(qs,n,v2,f,g);
        fprintf(f,"\n");
    }
    //printv(n,v2,g);

    fprintf(f,"\n-----------------------------------------------\n\n");
    fprintf(g,"\n-----------------------------------------------\n\n");

    fclose(f);
    fclose(g);
    free(v);
    free(v1);
    free(v2);
    return 0;
}
