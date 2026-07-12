/*
    ===============================================
    SORTING VISUALIZER (CONSOLE VERSION)
    ===============================================
    Features:
    - Enter Array Elements
    - Display Original Array
    - Bubble Sort   (Pass by Pass output)
    - Selection Sort (Pass by Pass output)
    - Insertion Sort (Pass by Pass output)
    - Choice of Ascending / Descending order
    - Shows Number of Comparisons and Swaps
    - Simple Menu Driven Program

    Compile:  gcc sorting_visualizer.c -o sorting_visualizer
    Run:      ./sorting_visualizer
*/

#include <stdio.h>

#define MAX 100   // Maximum size of array

int arr[MAX];        // Global array to store elements
int originalArr[MAX]; // Copy of original array (so we can reset before every sort)
int n = 0;            // Number of elements currently entered

/* -----------------------------------------------------
   FUNCTION: displayArray
   PURPOSE : Prints all elements of the given array in a row
   ----------------------------------------------------- */
void displayArray(int a[], int size)
{
    for (int i = 0; i < size; i++)
        printf("%d ", a[i]);
    printf("\n");
}

/* -----------------------------------------------------
   FUNCTION: inputArray
   PURPOSE : Takes array size and elements from the user
   ----------------------------------------------------- */
void inputArray()
{
    printf("\nEnter number of elements: ");
    scanf("%d", &n);

    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
        originalArr[i] = arr[i]; // keep a backup copy of original array
    }

    printf("\nArray entered successfully!\n");
}

/* -----------------------------------------------------
   FUNCTION: resetArray
   PURPOSE : Restores 'arr' back to the original entered values
             (so every sort works fresh on the same input)
   ----------------------------------------------------- */
void resetArray()
{
    for (int i = 0; i < n; i++)
        arr[i] = originalArr[i];
}

/* -----------------------------------------------------
   FUNCTION: askOrder
   PURPOSE : Asks user whether they want Ascending or
             Descending order. Returns 1 for Ascending,
             2 for Descending.
   ----------------------------------------------------- */
int askOrder()
{
    int choice;
    printf("\nChoose Order:\n");
    printf("1. Ascending\n");
    printf("2. Descending\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    return choice;
}

/* -----------------------------------------------------
   FUNCTION: compare
   PURPOSE : Decides whether a swap is needed based on
             chosen order (ascending/descending)
   ----------------------------------------------------- */
int compare(int a, int b, int order)
{
    if (order == 1)      // Ascending -> swap if a > b
        return a > b;
    else                 // Descending -> swap if a < b
        return a < b;
}

/* -----------------------------------------------------
   FUNCTION: bubbleSort
   PURPOSE : Performs Bubble Sort, showing every pass,
             and counts comparisons & swaps
   ----------------------------------------------------- */
void bubbleSort()
{
    if (n == 0) { printf("\nArray is empty! Please enter array first.\n"); return; }

    resetArray(); // start fresh from original array
    int order = askOrder();
    int comparisons = 0, swaps = 0;

    printf("\nOriginal Array\n");
    displayArray(arr, n);

    printf("\nBubble Sort\n");

    // Outer loop controls number of passes
    for (int i = 0; i < n - 1; i++)
    {
        int swappedInThisPass = 0;

        // Inner loop compares adjacent elements
        for (int j = 0; j < n - i - 1; j++)
        {
            comparisons++;
            if (compare(arr[j], arr[j + 1], order))
            {
                // Swap elements
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
                swappedInThisPass = 1;
            }
        }

        // Show array after every pass
        printf("\nPass %d\n", i + 1);
        displayArray(arr, n);

        // If no swap happened, array is already sorted -> stop early
        if (swappedInThisPass == 0)
            break;
    }

    printf("\nSorted Array\n");
    displayArray(arr, n);

    printf("\nTotal Comparisons: %d\n", comparisons);
    printf("Total Swaps: %d\n", swaps);
}

/* -----------------------------------------------------
   FUNCTION: selectionSort
   PURPOSE : Performs Selection Sort, showing every pass,
             and counts comparisons & swaps
   ----------------------------------------------------- */
void selectionSort()
{
    if (n == 0) { printf("\nArray is empty! Please enter array first.\n"); return; }

    resetArray();
    int order = askOrder();
    int comparisons = 0, swaps = 0;

    printf("\nOriginal Array\n");
    displayArray(arr, n);

    printf("\nSelection Sort\n");

    // Outer loop: place correct element at position i
    for (int i = 0; i < n - 1; i++)
    {
        int selectedIndex = i; // assume current position holds the target value

        // Inner loop: find the smallest (or largest) remaining element
        for (int j = i + 1; j < n; j++)
        {
            comparisons++;
            if (compare(arr[selectedIndex], arr[j], order))
                selectedIndex = j;
        }

        // Swap only if a better element was found
        if (selectedIndex != i)
        {
            int temp = arr[i];
            arr[i] = arr[selectedIndex];
            arr[selectedIndex] = temp;
            swaps++;
        }

        // Show array after every pass
        printf("\nPass %d\n", i + 1);
        displayArray(arr, n);
    }

    printf("\nSorted Array\n");
    displayArray(arr, n);

    printf("\nTotal Comparisons: %d\n", comparisons);
    printf("Total Swaps: %d\n", swaps);
}

/* -----------------------------------------------------
   FUNCTION: insertionSort
   PURPOSE : Performs Insertion Sort, showing every pass,
             and counts comparisons & swaps (shifts counted
             as swaps here for simplicity)
   ----------------------------------------------------- */
void insertionSort()
{
    if (n == 0) { printf("\nArray is empty! Please enter array first.\n"); return; }

    resetArray();
    int order = askOrder();
    int comparisons = 0, swaps = 0;

    printf("\nOriginal Array\n");
    displayArray(arr, n);

    printf("\nInsertion Sort\n");

    // Start from second element, insert it into the sorted part on its left
    for (int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;

        // Shift elements that are greater (or smaller) than key
        while (j >= 0 && compare(arr[j], key, order))
        {
            comparisons++;
            arr[j + 1] = arr[j];
            j--;
            swaps++; // counting each shift as a swap/move
        }

        // one final comparison that made the while loop stop (if j >= 0)
        if (j >= 0) comparisons++;

        arr[j + 1] = key; // place key at its correct position

        // Show array after every pass
        printf("\nPass %d\n", i);
        displayArray(arr, n);
    }

    printf("\nSorted Array\n");
    displayArray(arr, n);

    printf("\nTotal Comparisons: %d\n", comparisons);
    printf("Total Swaps/Shifts: %d\n", swaps);
}

/* -----------------------------------------------------
   FUNCTION: main
   PURPOSE : Displays menu and handles user choice in a loop
   ----------------------------------------------------- */
int main()
{
    int choice;

    do
    {
        // ---------- MENU ----------
        printf("\n====== Sorting Menu ======\n");
        printf("1. Enter Array\n");
        printf("2. Display Array\n");
        printf("3. Bubble Sort\n");
        printf("4. Selection Sort\n");
        printf("5. Insertion Sort\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                inputArray();
                break;

            case 2:
                if (n == 0)
                    printf("\nArray is empty! Please enter array first.\n");
                else
                {
                    printf("\nOriginal Array\n");
                    displayArray(originalArr, n);
                }
                break;

            case 3:
                bubbleSort();
                break;

            case 4:
                selectionSort();
                break;

            case 5:
                insertionSort();
                break;

            case 6:
                printf("\nExiting program. Goodbye!\n");
                break;

            default:
                printf("\nInvalid choice! Please enter a number between 1 and 6.\n");
        }

    } while (choice != 6);

    return 0;
}
