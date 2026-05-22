package main

import (
	"bufio"
	"fmt"
	"math/bits"
	"os"
)

var (
	board   [9][9]int
	rowUsed [9]int
	colUsed [9]int
	boxUsed [9]int
)

func boxIdx(r, c int) int { return (r/3)*3 + c/3 }

func avail(r, c int) int {
	return ^(rowUsed[r] | colUsed[c] | boxUsed[boxIdx(r, c)]) & 0x1FF
}

func place(r, c, num int) {
	bit := 1 << (num - 1)
	board[r][c] = num
	rowUsed[r] |= bit
	colUsed[c] |= bit
	boxUsed[boxIdx(r, c)] |= bit
}

func unplace(r, c, num int) {
	bit := 1 << (num - 1)
	board[r][c] = 0
	rowUsed[r] &^= bit
	colUsed[c] &^= bit
	boxUsed[boxIdx(r, c)] &^= bit
}

func solve() bool {
	// MRV: pick empty cell with fewest candidates
	minCount := 10
	mr, mc := -1, -1
	for r := 0; r < 9; r++ {
		for c := 0; c < 9; c++ {
			if board[r][c] == 0 {
				a := avail(r, c)
				cnt := bits.OnesCount(uint(a))
				if cnt == 0 {
					return false
				}
				if cnt < minCount {
					minCount = cnt
					mr, mc = r, c
					if cnt == 1 {
						goto found
					}
				}
			}
		}
	}
	if mr == -1 {
		return true
	}
found:
	for a := avail(mr, mc); a != 0; a &= a - 1 {
		num := bits.TrailingZeros(uint(a&-a)) + 1
		place(mr, mc, num)
		if solve() {
			return true
		}
		unplace(mr, mc, num)
	}
	return false
}

func main() {
	reader := bufio.NewReader(os.Stdin)

	var k int
	fmt.Fscan(reader, &k)

	total := 0
	for p := 0; p < k; p++ {
		for i := 0; i < 9; i++ {
			rowUsed[i] = 0
			colUsed[i] = 0
			boxUsed[i] = 0
		}
		var line string
		for r := 0; r < 9; r++ {
			fmt.Fscan(reader, &line)
			for c := 0; c < 9; c++ {
				d := int(line[c] - '0')
				board[r][c] = d
				if d != 0 {
					bit := 1 << (d - 1)
					rowUsed[r] |= bit
					colUsed[c] |= bit
					boxUsed[boxIdx(r, c)] |= bit
				}
			}
		}
		solve()
		total += board[0][0]*100 + board[0][1]*10 + board[0][2]
	}

	fmt.Println(total)
}
