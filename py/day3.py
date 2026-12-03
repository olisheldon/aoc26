
import abc

TREE = '#'
GROUND = '.'

class KernelBase(abc.ABC):
    def __init__(self, n: int):
        self._n: int = n
    
    def _get_coords(self, r: int, c: int) -> list[tuple[int, int]]:
        return [
            (r, c),
            (r + self.size, c),
            (r, c + self.size),
            (r + self.size, c + self.size),
        ]

    @abc.abstractmethod    
    def get_coords(self, r: int, c: int) -> list[list[tuple[int, int]]]:
        pass
    
    @property
    def size(self) -> int:
        return self._n

class Kernel(KernelBase):
    def __init__(self, n: int):
        super().__init__(n)
    
    def get_coords(self, r: int, c: int) -> list[list[tuple[int, int]]]:
        return [self._get_coords(r, c)]

class RotatingKernel(KernelBase):
    def __init__(self, n: int):
        super().__init__(n)
    
    def get_coords(self, r: int, c: int) -> list[list[tuple[int, int]]]:
        '''
        Rotate the square within the edges
        '''
        
        n = self.size
        return [
            [
                (r, c + k),
                (r + k, c + n),
                (r + n - k, c),
                (r + n, c + n - k),
            ]
            for k in range(n)
        ]
    
        
class Grid:
    def __init__(self, s: str):
        self._grid: list[str] = s.strip().split("\n")
    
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
    
    def count_squares(self, KernelType: type[KernelBase] = Kernel) -> int:
        res: int = 0
        for kernel_size in range(1, min(self.rows, self.cols)):
            # print(f"{kernel_size=} / {min(self.rows, self.cols) - 1}")
            kernel = KernelType(kernel_size)
            for r in range(self.rows):
                for c in range(self.cols):
                    for coords in kernel.get_coords(r, c):
                        if self.in_range(coords):
                            res += self.is_square(coords)
        return res

def debug_coords(all_coords: list[list[tuple[int, int]]]) -> None:
    ROWS = max(coord[0] + 3 for coords in all_coords for coord in coords)
    COLS = max(coord[1] + 3 for coords in all_coords for coord in coords)
    grid = [["." for _ in range(COLS)] for _ in range(ROWS)]
    print(grid)
    print(all_coords)
    for i, coords in enumerate(all_coords):
        for r, c in coords:
            grid[r][c] = str(i)
    for row in grid:
        print("".join(row))
            

if __name__ == '__main__':
    with open('../data/day3.txt', 'r') as dest:
        data = dest.read()
    
    # debug_coords(RotatingKernel(3).get_coords(0, 0))
    print(f"part1: {Grid(data).count_squares()}")
    print(f"part2: {Grid(data).count_squares(RotatingKernel)}")
    
