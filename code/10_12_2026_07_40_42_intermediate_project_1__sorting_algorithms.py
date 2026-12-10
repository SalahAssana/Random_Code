import random
import time
from typing import List

def bubble_sort(arr: List[int]) -> None:
    n = len(arr)
    for i in range(n):
        for j in range(0, n - i - 1):
            if arr[j] > arr[j + 1]:
                arr[j], arr[j + 1] = arr[j + 1], arr[j]

def quicksort(arr: List[int]) -> None:
    if len(arr) <= 1:
        return
    pivot = arr[len(arr) // 2]
    left = [x for x in arr if x < pivot]
    middle = [x for x in arr if x == pivot]
    right = [x for x in arr if x > pivot]
    quicksort(left)
    quicksort(right)
    arr[:] = left + middle + right

def generate_random_array(size: int) -> List[int]:
    return [random.randint(0, 100) for _ in range(size)]

def main() -> None:
    size = 10000
    random_array = generate_random_array(size)

    start_time = time.time()
    bubble_sorted_array = bubble_sort(random_array[:])
    end_time = time.time()
    print(f"Bubble sort took {end_time - start_time} seconds")

    start_time = time.time()
    quicksorted_array = quicksort(random_array[:])
    end_time = time.time()
    print(f"Quicksort took {end_time - start_time} seconds")

if __name__ == '__main__':
    main()