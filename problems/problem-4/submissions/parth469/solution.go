package main

import (
	"bufio"
	"container/heap"
	"fmt"
	"os"
)

type cell struct{ h, r, c int }
type minHeap []cell

func (h minHeap) Len() int            { return len(h) }
func (h minHeap) Less(i, j int) bool { return h[i].h < h[j].h }
func (h minHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *minHeap) Push(x interface{}) { *h = append(*h, x.(cell)) }
func (h *minHeap) Pop() interface{} {
	old := *h
	n := len(old)
	x := old[n-1]
	*h = old[:n-1]
	return x
}

var dirs = [][2]int{{0, 1}, {0, -1}, {1, 0}, {-1, 0}}

func main() {
	reader := bufio.NewReader(os.Stdin)

	var rows, cols int
	fmt.Fscan(reader, &rows, &cols)

	grid := make([][]int, rows)
	for i := range grid {
		grid[i] = make([]int, cols)
		for j := range grid[i] {
			fmt.Fscan(reader, &grid[i][j])
		}
	}

	visited := make([][]bool, rows)
	for i := range visited {
		visited[i] = make([]bool, cols)
	}

	h := &minHeap{}
	heap.Init(h)

	for r := 0; r < rows; r++ {
		for c := 0; c < cols; c++ {
			if r == 0 || r == rows-1 || c == 0 || c == cols-1 {
				heap.Push(h, cell{grid[r][c], r, c})
				visited[r][c] = true
			}
		}
	}

	total := 0
	for h.Len() > 0 {
		cur := heap.Pop(h).(cell)
		for _, d := range dirs {
			nr, nc := cur.r+d[0], cur.c+d[1]
			if nr < 0 || nr >= rows || nc < 0 || nc >= cols || visited[nr][nc] {
				continue
			}
			visited[nr][nc] = true
			if grid[nr][nc] < cur.h {
				total += cur.h - grid[nr][nc]
				heap.Push(h, cell{cur.h, nr, nc})
			} else {
				heap.Push(h, cell{grid[nr][nc], nr, nc})
			}
		}
	}

	fmt.Println(total)
}
