#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <string>
#include <fstream>

using namespace std;
using namespace std::chrono;

struct ZeroSquareResult { int size; int topI; int topJ; int bottomI; int bottomJ; };

class LargestZeroSubmatrix {
public:
    ZeroSquareResult solve(const vector<vector<bool>>& matrix, long long& memoryUsed) {
        int m = matrix.size(); if (m == 0) return {0,0,0,0,0};
        int n = matrix[0].size();
        vector<vector<unsigned short>> dp(m, vector<unsigned short>(n, 0));
        memoryUsed = (long long)m * n * sizeof(unsigned short);
        int maxSize = 0, brI = 0, brJ = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (!matrix[i][j]) {
                    if (i == 0 || j == 0) dp[i][j] = 1; else dp[i][j] = min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]}) + 1;
                    if (dp[i][j] > maxSize) { maxSize = dp[i][j]; brI = i; brJ = j; }
                } else dp[i][j] = 0;
            }
        }
        int topI = brI - maxSize + 1;
        int topJ = brJ - maxSize + 1;
        return {maxSize, topI, topJ, brI, brJ};
    }
};

void runExperiment(int m, int n, ofstream& csv) {
    // Generate random boolean matrix
    // Using vector<bool> is space efficient (1 bit per bool), but accessing is slower.
    // The prompt says "boolean matrix B".
    // Random generation: 50% chance of 0 or 1? Or sparse?
    // "points selected at random" - usually implies uniform distribution.
    vector<vector<bool>> matrix(m, vector<bool>(n));
    for(int i=0; i<m; ++i) {
        for(int j=0; j<n; ++j) {
            matrix[i][j] = (rand() % 2) == 0;
        }
    }

    LargestZeroSubmatrix solver;
    long long memoryUsed = 0;

    auto start = high_resolution_clock::now();
    ZeroSquareResult result = solver.solve(matrix, memoryUsed);
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);

    cout << left << setw(15) << (to_string(m) + "x" + to_string(n))
         << setw(15) << result.size
         << setw(15) << duration.count()
         << setw(15) << memoryUsed << endl;
    csv << m << 'x' << n << ',' << result.size << ',' << result.topI << ',' << result.topJ
        << ',' << result.bottomI << ',' << result.bottomJ << ',' << duration.count() << ',' << memoryUsed << '\n';
}

int main() {
    srand(time(0));
    cout << "Problem 2: Largest Zero Sub-matrix Experiments" << endl;
    cout << "==============================================" << endl;
    cout << left << setw(15) << "Dataset" << setw(15) << "Max Size" << setw(15) << "Time (us)" << setw(15) << "Memory (B)" << endl;
    ofstream csv("results_problem2.csv");
    csv << "dataset,max_size,top_i,top_j,bottom_i,bottom_j,time_us,memory_bytes" << '\n';
    runExperiment(10, 10, csv);
    runExperiment(10, 100, csv);
    runExperiment(10, 1000, csv);
    runExperiment(100, 1000, csv);
    runExperiment(1000, 1000, csv);
    csv.close();
    cout << "CSV written: results_problem2.csv" << endl;
    return 0;
}
