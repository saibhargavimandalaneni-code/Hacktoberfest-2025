#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 10000

// Structure for hash node
typedef struct {
    int key;
    int value;
} HashNode;

// Hash function
int hash(int key) {
    if (key < 0) key = -key;
    return key % TABLE_SIZE;
}

// Insert into hash table
void insert(HashNode *table, int key, int value) {
    int idx = hash(key);
    while (table[idx].key != 0 || table[idx].value != 0) {  // handle collision
        idx = (idx + 1) % TABLE_SIZE;
    }
    table[idx].key = key + 1;   // store key+1 to handle zero key case
    table[idx].value = value;
}

// Search in hash table
int search(HashNode *table, int key) {
    int idx = hash(key);
    while (table[idx].key != 0) {
        if (table[idx].key - 1 == key)
            return table[idx].value;
        idx = (idx + 1) % TABLE_SIZE;
    }
    return -1;
}

// Function to find two sum indices
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    *returnSize = 2;
    int *result = (int*)malloc(2 * sizeof(int));
    HashNode *table = (HashNode*)calloc(TABLE_SIZE, sizeof(HashNode));

    for (int i = 0; i < numsSize; i++) {
        int complement = target - nums[i];
        int found = search(table, complement);
        if (found != -1) {
            result[0] = found;
            result[1] = i;
            free(table);
            return result;
        }
        insert(table, nums[i], i);
    }
    free(table);
    return NULL; // Should not reach here (guaranteed one solution)
}

// Main function for testing
int main() {
    int nums[] = {2, 7, 11, 15};
    int target = 9;
    int returnSize;
    int *result = twoSum(nums, 4, target, &returnSize);
    printf("[%d, %d]\n", result[0], result[1]);
    free(result);
    return 0;
}
