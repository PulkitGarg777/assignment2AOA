# Algorithm Design

## Problem 1: Weighted Approximate Common Substring

### 1. Design

**Objective / Optimization Function:**
Given strings $S_1$ (length $N$) and $S_2$ (length $M$) over alphabet $\Sigma = \{A,\dots,Z\}$, define a scoring function on aligned substrings of equal length (no gaps). For an aligned pair of substrings ending at positions $(i,j)$ with length $\ell$, its score is the sum of per-position match/mismatch scores:
$$Score(i,j,\ell) = \sum_{t=0}^{\ell-1} \text{score}(S_1[i-\ell+1+t], S_2[j-\ell+1+t])$$
We seek:
$$\max_{0\le i < N,\;0\le j < M} DP[i][j]$$
where $DP[i][j]$ stores the best (maximum) score over all aligned substrings ending at $(i,j)$.

**State Definition:**
Let $DP[i][j]$ (0-based indices) be the maximum score of any aligned common-length substring ending at $S_1[i]$ and $S_2[j]$.

**Transition:** 
$$
DP[i][j] = \max\big(0,\; DP[i-1][j-1] + \text{score}(S_1[i], S_2[j])\big)
$$
with boundary $DP[i][j]=0$ if $i<0$ or $j<0$ (conceptually). Implementation initializes first row/column with the formula using implicit $DP[-1][-1]=0$.

**Per-cell Score Function:**
$$
	ext{score}(a,b) = \begin{cases}
W(a) & a=b\\
-P & a\ne b
\end{cases}
$$
Weights $W(a) > 0$; penalty $P>0$.

**Justification / Correctness:**

1. Any optimal aligned substring ending at $(i,j)$ either extends an optimal aligned substring ending at $(i-1,j-1)$ by one character or starts fresh at length 1. Because gaps are disallowed, only the diagonal predecessor matters.
2. If extending yields a negative total (i.e., $DP[i-1][j-1] + \text{score}<0$) a new substring starting at $(i,j)$ has score at least 0; thus restart with 0 is optimal (local alignment restart argument).
3. The recurrence explores all possible contiguous aligned substrings ending at each pair $(i,j)$; taking the global maximum over $DP$ cells yields the best scoring substring.
4. Termination and optimal substructure: Each cell depends only on strictly smaller indices; overlapping subproblems arise in shared prefixes; hence dynamic programming applies.

**Optimal Solution Extraction:**
Let $(i^*,j^*) = \arg\max_{i,j} DP[i][j]$ with value $V^*$. Trace diagonally while $DP[i][j] > 0$ collecting characters from $S_1$ (or $S_2$; they share length). Stop when reaching a cell with value 0 or bounds. Reverse collected characters for the optimal substring. Start indices: $start_1 = i_{end} - (len-1)$, $start_2 = j_{end} - (len-1)$.

### 2. Complexity Analysis

Let $N=|S_1|$, $M=|S_2|$, $|\Sigma|=26$.
**Time:** Each of the $N\times M$ cells computed in $O(1)$ (array weight lookup $O(1)$). Total $O(NM)$.
**Space:** Full table $O(NM)$. Can be reduced to $O(\min(N,M))$ keeping only previous diagonal value if only score is required; traceback needs either storing all DP or storing path lengths—here we keep full $O(NM)$.
**Score Range:** Worst-case positive chain bounded by $\min(N,M)\cdot \max_a W(a)$.
**Alphabet Impact:** Fixed-size weight array yields constant factor; not altering asymptotic complexity.

### 3. Core Implementation

```cpp
// Problem 1 
vector<vector<int>> dp(N+1, vector<int>(M+1, 0));
int best = 0, endI = 0, endJ = 0;
for (int i = 1; i <= N; ++i) {
	for (int j = 1; j <= M; ++j) {
		int w = weights[S1[i-1] - 'A'];
		int add = (S1[i-1] == S2[j-1]) ? w : -penalty;
		int v = dp[i-1][j-1] + add;
		dp[i][j] = (v > 0) ? v : 0; // restart if negative
		if (dp[i][j] > best) { best = dp[i][j]; endI = i; endJ = j; }
	}
}
// Traceback: walk diagonally while dp[i][j] > 0 to recover substring.
```

### 4. Proof of Correctness

We prove the recurrence yields the optimal weighted approximate common substring score and permits correct reconstruction.

**Lemma 1 (Recurrence Validity).** For any cell $(i,j)$ the best scoring aligned substring ending at $(i,j)$ either (a) extends an optimal substring ending at $(i-1,j-1)$ by adding the aligned pair $(S_1[i],S_2[j])$ or (b) starts anew at length 1. Because no gaps are permitted, any aligned substring ending at $(i,j)$ must have previous pair $(i-1,j-1)$; hence no other predecessor matters.

**Lemma 2 (Restart Optimality).** If $DP[i-1][j-1]+\text{score}(S_1[i],S_2[j]) < 0$, any extension is inferior to abandoning and starting fresh. Assigning 0 enables future positive chains to grow without burden of negative prefix. Therefore $\max(0, DP[i-1][j-1]+\text{score})$ is optimal for the cell.

**Lemma 3 (Local to Global).** Every feasible aligned substring corresponds to a diagonal walk ending at some $(i,j)$ with cumulative positive scores captured in $DP[i][j]$. Thus taking $\max_{i,j} DP[i][j]$ returns the optimal score.

**Lemma 4 (Traceback Correctness).** During DP fill we record the terminal cell of the maximum. Walking backward diagonally while value > 0 collects exactly the characters contributing to the non‑negative chain defined by Lemma 2; termination at 0 marks the start. Reversing yields the optimal substring.

**Theorem.** The algorithm computes the optimal weighted approximate common substring and retrieves one optimal witness. Follows by combining Lemmas 1–4 (optimal substructure + exhaustive coverage + valid extraction). Complexity claims stand since each lemma relies only on constant‑time predecessor inspection.

---

---

## Problem 2: Largest Zero Sub-matrix

### 1. Design

**Objective / Optimization Function:**
Given boolean matrix $B$ of size $m\times n$, find largest $k$ and top-left coordinates $(r,c)$ of a $k\times k$ all-zero square. Define $DP[i][j] =$ side length of largest all-zero square with bottom-right corner $(i,j)$.

**Transition:**
$$
DP[i][j] = \begin{cases}
0 & B[i][j]=1\\
1 & B[i][j]=0 \text{ and } (i=0\text{ or }j=0)\\
\min\big(DP[i-1][j],DP[i][j-1],DP[i-1][j-1]\big)+1 & B[i][j]=0 \text{ otherwise}
\end{cases}
$$

**Justification / Correctness:**
The largest square ending at $(i,j)$ must have all three adjacent squares extendable by one; its size is limited by the smallest predecessor. If any predecessor lacks sufficient square size, growth stops. This invariant maintains maximality for every bottom-right corner, and global maximum over $DP$ cells yields the optimal square.

**Optimal Solution Extraction:**
Scan to find $k_{max}$ and its $(i_{max},j_{max})$. Then top-left is $(i_{max}-k_{max}+1,\; j_{max}-k_{max}+1)$. Coordinates plus $k_{max}$ fully describe solution.

### 2. Complexity Analysis

Let $m$ rows, $n$ columns.
**Time:** Single pass: $O(mn)$.
**Space:** $O(mn)$ for full DP. Can optimize to $O(n)$ (maintain current and previous row). Boolean input storage can be bit-packed ($mn/8$ bytes). If constraint “at most a byte per value” applies to DP, storing $DP$ in one byte suffices unless $\min(m,n)>255$ and all zeros; fallback to 2 bytes for safety.
**Value Range:** $DP[i][j] \le \min(m,n)$.

### 3. Core Implementation Snippet (C++)

```cpp
// Problem 2
vector<vector<unsigned short>> dp(m, vector<unsigned short>(n, 0));
int maxSize = 0, brI = 0, brJ = 0;
for (int i = 0; i < m; ++i) {
	for (int j = 0; j < n; ++j) {
		if (!B[i][j]) {
			if (i == 0 || j == 0) dp[i][j] = 1; else
				dp[i][j] = min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]}) + 1;
			if (dp[i][j] > maxSize) { maxSize = dp[i][j]; brI = i; brJ = j; }
		} else {
			dp[i][j] = 0;
		}
	}
}
// Coordinates: bottom-right (brI, brJ); top-left (brI - maxSize + 1, brJ - maxSize + 1)
```
### 4. Proof of Correctness

**Lemma 1 (Recurrence Soundness).** If $B[i][j]=1$ no zero square can end at $(i,j)$ so $DP[i][j]=0$. If $B[i][j]=0$ and on the top row/left column the largest square is the singleton cell, so $DP[i][j]=1$. Otherwise any all‑zero square with bottom‑right $(i,j)$ of side $k>1$ decomposes into three overlapping $(k-1)\times(k-1)$ zero squares ending at $(i-1,j)$, $(i,j-1)$, and $(i-1,j-1)$. Hence its side length is bounded above by $\min(DP[i-1][j],DP[i][j-1],DP[i-1][j-1])+1$; choosing that minimum achieves the maximal feasible extension.

**Lemma 2 (Optimal Substructure).** Each $DP[i][j]$ depends only on strictly smaller indices. The optimal square ending at $(i,j)$ is constructed by extending optimal smaller squares characterized in Lemma 1, establishing overlapping subproblems suitable for DP.

**Lemma 3 (Global Optimality).** Any zero square in the matrix has a unique bottom‑right cell $(i,j)$ and its side length equals $DP[i][j]$ by Lemma 1. Thus scanning for maximum $DP[i][j]$ enumerates and selects the largest square.

**Theorem.** Combining Lemmas 1–3 the algorithm computes the side length and coordinates of the largest all‑zero square. The top‑left reconstruction formula follows from geometry of the square. Complexity remains $O(mn)$ time and $O(mn)$ space.


### 4. Experimental Results

![Problem 2 Runtime and Memory Usage](problem2_runtime_memory.png)

