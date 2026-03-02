#include <stdio.h>

int sum_array(const int *arr, int len) {
    int sum = 0;
    for (int i = 0; i < len; ++i) {
        sum += arr[i];
    }
    return sum;
}

int max_array(const int *arr, int len) {
    int max = arr[0];
    for (int i = 1; i < len; ++i) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int factorial(int n) {
    if (n < 0) {
        return -1;
    }

    int result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}

int main(void) {
    int nums[] = {3, 5, 8, 13, 21};
    int len = (int)(sizeof(nums) / sizeof(nums[0]));

    int sum = sum_array(nums, len);
    int max = max_array(nums, len);
    double avg = (double)sum / len;

    printf("=== C Language Demo ===\n");
    printf("Array: ");
    for (int i = 0; i < len; ++i) {
        printf("%d ", nums[i]);
    }
    printf("\n");

    printf("Sum: %d\n", sum);
    printf("Max: %d\n", max);
    printf("Average: %.2f\n", avg);

    int n = 5;
    printf("Factorial(%d): %d\n", n, factorial(n));

    return 0;
}
