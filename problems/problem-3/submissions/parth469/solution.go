package main

import (
	"bufio"
	"fmt"
	"os"
)

const INF = 1 << 30

var reader = bufio.NewReader(os.Stdin)

func main() {
	var n int
	fmt.Fscan(reader, &n)

	dist := make([][]int, n)
	for i := range dist {
		dist[i] = make([]int, n)
		for j := range dist[i] {
			fmt.Fscan(reader, &dist[i][j])
		}
	}

	if n == 1 {
		fmt.Println(0)
		return
	}

	if n <= 20 {
		// Held-Karp bitmask DP: dp[mask][u] = min cost to reach u visiting cities in mask
		size := 1 << n
		dp := make([][]int, size)
		for i := range dp {
			dp[i] = make([]int, n)
			for j := range dp[i] {
				dp[i][j] = INF
			}
		}
		dp[1][0] = 0

		for mask := 1; mask < size; mask++ {
			if mask&1 == 0 {
				continue
			}
			for u := 0; u < n; u++ {
				if mask&(1<<u) == 0 || dp[mask][u] == INF {
					continue
				}
				for v := 0; v < n; v++ {
					if mask&(1<<v) != 0 {
						continue
					}
					newMask := mask | (1 << v)
					if cost := dp[mask][u] + dist[u][v]; cost < dp[newMask][v] {
						dp[newMask][v] = cost
					}
				}
			}
		}

		fullMask := size - 1
		ans := INF
		for u := 1; u < n; u++ {
			if dp[fullMask][u] != INF {
				if total := dp[fullMask][u] + dist[u][0]; total < ans {
					ans = total
				}
			}
		}
		fmt.Println(ans)
	} else {
		// Greedy nearest-neighbor for large N
		visited := make([]bool, n)
		visited[0] = true
		cur, total := 0, 0
		for step := 1; step < n; step++ {
			best, bestDist := -1, INF
			for v := 0; v < n; v++ {
				if !visited[v] && dist[cur][v] < bestDist {
					bestDist = dist[cur][v]
					best = v
				}
			}
			visited[best] = true
			total += bestDist
			cur = best
		}
		total += dist[cur][0]
		fmt.Println(total)
	}
}
