//Choose Pivot
//Partition array
  //Smaller elements → left
  //Larger elements → right
//Place pivot in its correct position
//Recursively sort the left subarray
//Recursively sort the right subarray

/*Choose Pivot
↓
Partition
↓
Choose new pivots in left and right parts
↓
Partition again
↓
Repeat until subarrays have 0 or 1 element
*/
#include <stdio.h>
void quickSort(int arr[], int low, int high);
int partition(int arr[], int low, int high);
int main() {
    int arr[] = {7, 2, 1, 6, 8, 5, 3, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    quickSort(arr, 0, n - 1);

    printf("Sorted array: ");
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}
void quickSort(int arr[], int low, int high) {
    if(low < high) {  //check if sorting needed
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1); 
        quickSort(arr, pi + 1, high); //
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1; //lowest position=-1

    for(int j = low; j < high; j++) {
        if(arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    //placing pivot in correct position
    int temp = arr[i + 1]; 
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}
