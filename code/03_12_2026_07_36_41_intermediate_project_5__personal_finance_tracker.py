# Project 5: Personal Finance Tracker

class Transaction:
    def __init__(self, date, amount, category):
        self.date = date
        self.amount = float(amount)
        self.category = category

class BudgetTracker:
    def __init__(self):
        self.income = 0.0
        self.expenses = {}
        self.categories = []

    def add_income(self, amount):
        if isinstance(amount, (int, float)):
            self.income += amount
        else:
            raise ValueError("Invalid income amount")

    def add_expense(self, date, amount, category):
        if isinstance(date, str) and isinstance(amount, (int, float)) and isinstance(category, str):
            transaction = Transaction(date, amount, category)
            if category in self.expenses:
                self.expenses[category] += transaction.amount
            else:
                self.expenses[category] = transaction.amount
        else:
            raise ValueError("Invalid expense information")

    def get_income(self):
        return self.income

    def get_expense(self, category):
        if category in self.expenses:
            return self.expenses[category]
        else:
            return 0.0

    def get_categories(self):
        return self.categories

def print_transactions(transactions):
    for transaction in transactions:
        print(f"Date: {transaction.date}, Amount: {transaction.amount}, Category: {transaction.category}")

def main():
    tracker = BudgetTracker()
    income = float(input("Enter your total income: "))
    tracker.add_income(income)

    num_expenses = int(input("How many expenses do you have? "))
    for _ in range(num_expenses):
        date = input("Enter expense date (YYYY-MM-DD): ")
        amount = float(input("Enter expense amount: "))
        category = input("Enter expense category: ")
        tracker.add_expense(date, amount, category)

    print("\nIncome:", tracker.get_income())
    for category in tracker.get_categories():
        print(f"Category: {category}, Expense: {tracker.get_expense(category)}")

    transactions = []
    for category, amount in tracker.expenses.items():
        for _ in range(int(amount)):
            transactions.append(Transaction("2022-01-01", 1.0, category))
    print_transactions(transactions)

if __name__ == '__main__':
    main()