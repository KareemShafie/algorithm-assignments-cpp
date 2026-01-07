#include <iostream>
using namespace std;
int main() {
    int n, C;

    cout << "enter number of items ";
    cin >> n;

    cout << "enter knapsack capacity (C) ";
    cin >> C;

    int w[100], p[100];

    cout << "enter each item (weight and profit):\n";
    for (int i = 1; i <= n; i++) {
        cout << "item " << i << ": ";
        cin >> w[i] >> p[i];
    }

    int dp[100][100];

    for (int i = 0; i <= n; i++) {
        for (int c = 0; c <= C; c++) {
            if (i == 0 || c == 0)
                dp[i][c] = 0;
            else if (w[i] <= c)
                dp[i][c] = max(dp[i - 1][c],
                    p[i] + dp[i - 1][c - w[i]]);
            else
                dp[i][c] = dp[i - 1][c];
        }
    }

    cout << "\nDP Table:\n    ";
    for (int c = 0; c <= C; c++)
        cout << c << " ";
    cout << "\n";

    for (int i = 0; i <= n; i++) {
        cout << "i=" << i << " ";
        for (int c = 0; c <= C; c++)
            cout << dp[i][c] << " ";
        cout << "\n";
    }

    cout << "maximum profit = " << dp[n][C] << endl;

    cout << "selected items: ";
    int c = C;
    for (int i = n; i > 0; i--) {
        if (dp[i][c] != dp[i - 1][c]) {
            cout << i << " ";
            c -= w[i];
        }
    }
}
