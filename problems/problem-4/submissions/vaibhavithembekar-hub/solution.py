import sys
import heapq

def main():
    data = sys.stdin.read().split()
    idx = 0
    rows = int(data[idx]); idx += 1
    cols = int(data[idx]); idx += 1

    grid = []
    for r in range(rows):
        row = [int(data[idx + c]) for c in range(cols)]
        idx += cols
        grid.append(row)

    # No interior cells possible if grid is 1 or 2 cells wide/tall
    if rows < 3 or cols < 3:
        print(0)
        return

    visited = [[False] * cols for _ in range(rows)]
    heap = []

    # Seed the heap with all border cells — they can never trap water
    for r in range(rows):
        for c in range(cols):
            if r == 0 or r == rows - 1 or c == 0 or c == cols - 1:
                heapq.heappush(heap, (grid[r][c], r, c))
                visited[r][c] = True

    water = 0
    dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)]

    while heap:
        h, r, c = heapq.heappop(heap)
        for dr, dc in dirs:
            nr, nc = r + dr, c + dc
            if 0 <= nr < rows and 0 <= nc < cols and not visited[nr][nc]:
                visited[nr][nc] = True
                # Water this cell holds is bounded by the lowest surrounding wall
                water += max(0, h - grid[nr][nc])
                # The new "wall" this cell presents to cells deeper inside
                heapq.heappush(heap, (max(h, grid[nr][nc]), nr, nc))

    print(water)

main()
