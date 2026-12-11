# knapsack.py

def knapsack(weights, values, capacity):
    n = len(values)
    dp = [[0 for _ in range(capacity + 1)] for _ in range(n + 1)]
    
    for i in range(n + 1):
        for w in range(capacity + 1):
            if i == 0 or w == 0:
                dp[i][w] = 0
            elif weights[i - 1] <= w:
                dp[i][w] = max(values[i - 1] + dp[i - 1][w - weights[i - 1]], dp[i - 1][w])
            else:
                dp[i][w] = dp[i - 1][w]
    
    return dp[n][capacity]

def solve_knapsack(weights, values, capacity):
    max_value = knapsack(len(weights), values, capacity)
    print(f"Maximum value: {max_value}")

if __name__ == '__main__':
    weights = [2, 3, 4, 5]
    values = [10, 20, 30, 40]
    capacity = 10
    solve_knapsack(weights, values, capacity)