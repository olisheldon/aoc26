
TREE = '#'
GROUND = '.'

class Kernel:
    def __init__(self, n: int):
        self._n: int = n
    
    def get_coords(self, r: int, c: int) -> list[tuple[int, int]]:
        return [
            (r, c),
            (r + self.size, c),
            (r, c + self.size),
            (r + self.size, c + self.size),
        ]
    
    @property
    def size(self) -> int:
        return self._n
        
class Grid:
    def __init__(self, s: str):
        self._grid: list[str] = s.split("\n")
    
    @property
    def rows(self) -> int:
        return len(self._grid)
    
    @property
    def cols(self) -> int:
        return len(self._grid[0])
    
    def is_square(self, coords: list[tuple[int, int]]) -> bool:
        return all(self._grid[r][c] == TREE for (r, c) in coords)
    
    def in_range(self, coords: list[tuple[int, int]]) -> bool:
        return all(r in range(self.rows) and c in range(self.cols) for r, c in coords)
    
    def count_squares(self) -> int:
        res: int = 0
        for kernel_size in range(1, min(self.rows, self.cols)):
            kernel = Kernel(kernel_size)
            for r in range(self.rows):
                for c in range(self.cols):
                    coords = kernel.get_coords(r, c)
                    if not self.in_range(coords):
                        break
                    res += self.is_square(coords)
        return res
                

if __name__ == '__main__':
    with open('../data/day3.txt', 'r') as dest:
        data = dest.read()
    
    print(f"part1: {Grid(data).count_squares()}")
