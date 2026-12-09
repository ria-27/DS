//Divide the array into two halves....... Find Middle, sort left half, sort right half
//Recursively sort each half.
//Merge the sorted halves.
#include <stdio.h>

void merge(int arr[], int low, int mid, int high)
{
    // i points to starting of fist subarray, j points to starting of second subarray, k is temp pointer used during merging
    int i = low, j = mid + 1, k = low; //j is start of right subarray; since left is from low to mid, right starts from mid+1
    int temp[100];

    while (i <= mid && j <= high)
    {
        if (arr[i] <= arr[j])  //if left ele smaller, store it and increment to next
        {
            temp[k] = arr[i];
            i++;
        }
        else
        {
            temp[k] = arr[j];
            j++;
        }
        k++;
    }

    while (i <= mid) //copy remaining left elements
    {
        temp[k] = arr[i];
        i++;
        k++;
    }

    while (j <= high)
    {
        temp[k] = arr[j];
        j++;
        k++;
    }

    for (i = low; i <= high; i++)
    {
        arr[i] = temp[i]; //copy sorted values from temp to original array.
    }
}

void mergeSort(int arr[], int low, int high)
{
    if (low < high) 
    {
        int mid = (low + high) / 2;

        mergeSort(arr, low, mid);
        mergeSort(arr, mid + 1, high);

        merge(arr, low, mid, high);
    }
}

int main()
{
    int n, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter elements:\n");
    for (i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    mergeSort(arr, 0, n - 1);

    printf("Sorted array:\n");
    for (i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    return 0;
}
