#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

// Structure to hold the result
struct Result {
    int maxScore;
    string substring;
    int endI; // 0-based index in s1
    int endJ; // 0-based index in s2
};

class WeightedCommonSubstring {
public:
    int weights[26];
    int penalty;

    WeightedCommonSubstring(const int w[26], int p) : penalty(p) {
        for (int i = 0; i < 26; ++i) weights[i] = w[i];
    }

    Result solve(const string& s1, const string& s2) {
        int n = s1.length();
        int m = s2.length();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        int maxScore = 0, endI = 0, endJ = 0;
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) {
                int charWeight = weights[s1[i - 1] - 'A'];
                int score = (s1[i - 1] == s2[j - 1]) ? charWeight : -penalty;
                int v = dp[i - 1][j - 1] + score;
                dp[i][j] = v > 0 ? v : 0;
                if (dp[i][j] > maxScore) { maxScore = dp[i][j]; endI = i; endJ = j; }
            }
        }
        string bestSub;
        if (maxScore > 0) {
            int ci = endI, cj = endJ;
            while (ci > 0 && cj > 0 && dp[ci][cj] > 0) { bestSub.push_back(s1[ci - 1]); ci--; cj--; }
            reverse(bestSub.begin(), bestSub.end());
        }
        return {maxScore, bestSub, endI - 1, endJ - 1};
    }
};

// Helper to generate random string
string generateRandomString(int length) {
    string s = "";
    for (int i = 0; i < length; ++i) {
        s += (char)('A' + rand() % 26);
    }
    return s;
}

// Helper to get English frequencies (approximate relative weights 1-10)
void getEnglishWeights(int w[26]) {
    int tmp[26] = { /*A*/8,/*B*/1,/*C*/3,/*D*/4,/*E*/12,/*F*/2,/*G*/2,/*H*/6,/*I*/7,/*J*/1,/*K*/1,/*L*/4,/*M*/3,/*N*/7,/*O*/8,/*P*/2,/*Q*/1,/*R*/6,/*S*/6,/*T*/9,/*U*/3,/*V*/1,/*W*/2,/*X*/1,/*Y*/2,/*Z*/1};
    for(int i=0;i<26;++i) w[i]=tmp[i];
}
void getUniformWeights(int w[26]) { for(int i=0;i<26;++i) w[i]=1; }

int main() {
    srand(time(0));
    cout << "Problem 1: Weighted Approximate Common Substring Experiments" << endl;
    cout << "============================================================" << endl;

    // Deterministic example from prompt
    string ex1 = "ABCAABCAA";
    string ex2 = "ABBCAACCBBBBBB";
    int uw[26]; getUniformWeights(uw); // W=1
    int penalty = 1; // Assume mismatch penalty=1 for example interpretation
    WeightedCommonSubstring exampleSolver(uw, penalty);
    Result exRes = exampleSolver.solve(ex1, ex2);
    cout << "Example substring: " << exRes.substring << " score=" << exRes.maxScore
         << " ends S1=" << exRes.endI << " S2=" << exRes.endJ << endl;

    ofstream csv("results_problem1.csv");
    csv << "scenario,penalty,max_score,substring,end_i,end_j" << '\n';

    // Scenario 1: Uniform weights, single chosen penalty P=2 over multiple random trials
    int uniformWeights[26]; getUniformWeights(uniformWeights);
    int P1 = 2;
    cout << "Scenario 1: Uniform weights W=1 penalty P=" << P1 << endl;
    WeightedCommonSubstring solverUniform(uniformWeights, P1);
    for (int trial=0; trial<5; ++trial) {
        string s1 = generateRandomString(100);
        string s2 = generateRandomString(100);
        Result r = solverUniform.solve(s1, s2);
        csv << "uniform," << P1 << ',' << r.maxScore << ',' << r.substring << ',' << r.endI << ',' << r.endJ << '\n';
    }

    // Scenario 2: English frequency weights, penalties across range
    int eng[26]; getEnglishWeights(eng);
    int minW = 100, maxW = 0; for(int i=0;i<26;++i){ if(eng[i]<minW) minW=eng[i]; if(eng[i]>maxW) maxW=eng[i]; }
    cout << "Scenario 2: English frequency weights penalty sweep" << endl;
    double step = (maxW - minW) / 9.0;
    for (int idx=0; idx<10; ++idx) {
        int p = minW + (int)(idx * step);
        WeightedCommonSubstring solverEng(eng, p);
        string s1 = generateRandomString(100);
        string s2 = generateRandomString(100);
        Result r = solverEng.solve(s1, s2);
        csv << "english," << p << ',' << r.maxScore << ',' << r.substring << ',' << r.endI << ',' << r.endJ << '\n';
    }
    csv.close();
    cout << "CSV written: results_problem1.csv" << endl;
    return 0;
}
