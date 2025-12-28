#include <bits/stdc++.h>
using namespace std;
using namespace chrono;

// Algoritma Recursive Approach
int countRecur(vector<int>& coins, int n, int sum) {
    if (sum == 0) return 1;
    if (sum < 0 || n == 0) return 0;

    return countRecur(coins, n, sum - coins[n - 1]) +
           countRecur(coins, n - 1, sum);
}

int countRecursive(vector<int>& coins, int sum) {
    return countRecur(coins, coins.size(), sum);
}

// Algoritma Expected Approach
int countIterative(vector<int>& coins, int sum) {
    vector<long long> dp(sum + 1, 0);
    dp[0] = 1;

    for (int coin : coins) {
        for (int j = coin; j <= sum; j++) {
            dp[j] += dp[j - coin];
        }
    }
    return dp[sum];
}

// Main Program
int main() {
    int n, sum;

    cout << "Masukkan jumlah jenis koin: ";
    cin >> n;

    vector<int> coins(n);
    cout << "Masukkan nilai koin:\n";
    for (int i = 0; i < n; i++) {
        cin >> coins[i];
    }

    cout << "Masukkan nilai target (sum): ";
    cin >> sum;

    cout << "\nHasil Perbandingan:\n";

    // Rekursif
    auto start = high_resolution_clock::now();
    for (int i = 0; i < 1000; i++)
        countRecursive(coins, sum);
    auto stop = high_resolution_clock::now();
    auto timeRec = duration_cast<microseconds>(stop - start).count();

    // Iteratif
    start = high_resolution_clock::now();
    for (int i = 0; i < 1000; i++)
        countIterative(coins, sum);
    stop = high_resolution_clock::now();
    auto timeIter = duration_cast<microseconds>(stop - start).count();

    cout << "Jumlah cara (Rekursif) : "
         << countRecursive(coins, sum) << endl;
    cout << "Jumlah cara (Iteratif) : "
         << countIterative(coins, sum) << endl;

    cout << "\nRunning Time (microseconds):\n";
    cout << "Rekursif : " << timeRec << " us\n";
    cout << "Iteratif : " << timeIter << " us\n";

    return 0;
}