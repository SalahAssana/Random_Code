# Simple Calculator in Python

def add(x, y):
    """Add two numbers"""
    return x + y

def subtract(x, y):
    """Subtract one number from another"""
    return x - y

def multiply(x, y):
    """Multiply two numbers"""
    return x * y

def divide(x, y):
    """Divide one number by another"""
    if y == 0:
        return "Error: Division by zero is not allowed"
    else:
        return x / y

if __name__ == '__main__':
    while True:
        print("Simple Calculator")
        print("1. Addition")
        print("2. Subtraction")
        print("3. Multiplication")
        print("4. Division")
        print("5. Quit")
        
        choice = input("Choose an operation (1-5): ")
        
        if choice == '1':
            num1 = float(input("Enter first number: "))
            num2 = float(input("Enter second number: "))
            print(f"Result: {add(num1, num2)}")
        elif choice == '2':
            num1 = float(input("Enter first number: "))
            num2 = float(input("Enter second number: "))
            print(f"Result: {subtract(num1, num2)}")
        elif choice == '3':
            num1 = float(input("Enter first number: "))
            num2 = float(input("Enter second number: "))
            print(f"Result: {multiply(num1, num2)}")
        elif choice == '4':
            num1 = float(input("Enter dividend: "))
            num2 = float(input("Enter divisor: "))
            print(f"Result: {divide(num1, num2)}")
        elif choice == '5':
            break
        else:
            print("Invalid choice. Please choose again.")