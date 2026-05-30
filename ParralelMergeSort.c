#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 100

int arr[MAX];

/* Structure to pass boundaries */
typedef struct
{
int left;
int right;
} ThreadData;

/* Merge two sorted subarrays */
void merge(int left, int mid, int right)
{
int i, j, k;

int n1 = mid - left + 1;
int n2 = right - mid;

int L[n1], R[n2];

for(i = 0; i < n1; i++)
L[i] = arr[left + i];

for(j = 0; j < n2; j++)
R[j] = arr[mid + 1 + j];

i = 0;
j = 0;
k = left;

while(i < n1 && j < n2)
{
if(L[i] <= R[j])
arr[k++] = L[i++];
else
arr[k++] = R[j++];
}

while(i < n1)
arr[k++] = L[i++];

while(j < n2)
arr[k++] = R[j++];
}

/* Sequential Merge Sort */
void mergeSort(int left, int right)
{
if(left < right)
{
int mid = (left + right) / 2;

mergeSort(left, mid);
mergeSort(mid + 1, right);

merge(left, mid, right);
}
}

/* Thread function */
void *parallelMergeSort(void *arg)
{
ThreadData *data = (ThreadData *)arg;

mergeSort(data->left, data->right);

pthread_exit(NULL);
}

int main()
{
int n, i;

printf("Enter number of elements: ");
scanf("%d", &n);

printf("Enter elements:\n");

for(i = 0; i < n; i++)
scanf("%d", &arr[i]);

int mid = (n - 1) / 2;

pthread_t t1, t2;

ThreadData leftPart = {0, mid};
ThreadData rightPart = {mid + 1, n - 1};

/* Sort left and right halves in parallel */
pthread_create(&t1, NULL, parallelMergeSort, &leftPart);
pthread_create(&t2, NULL, parallelMergeSort, &rightPart);

pthread_join(t1, NULL);
pthread_join(t2, NULL);

/* Final merge */
merge(0, mid, n - 1);

printf("\nSorted Array:\n");

for(i = 0; i < n; i++)
printf("%d ", arr[i]);

printf("\n");

return 0;
}
