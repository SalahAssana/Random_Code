# Fibonacci Sequence Generator

def fibonacci(n):
    fib_sequence = [0, 1]
    while fib_sequence[-1] < n:
        fib_sequence.append(fib_sequence[-1] + fib_sequence[-2])
    return fib_sequence[:-1]

if __name__ == '__main__':
    num = int(input("Enter a number: "))
    print(f"Fibonacci sequence up to {num}: {fibonacci(num)}")