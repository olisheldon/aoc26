from collections import deque
from enum import StrEnum

class TileType(StrEnum):
    PATH = '.'
    CRYSTAL= '#'
    ROBOT = '@'
    SHELTER = 'S'

            
def parse() -> list[list[list[TileType]]]:
    with open('../data/day10.txt', 'r') as f:
        data: str = f.read().strip()
    regions = data.split("\n\n")
    return [[[TileType(elem) for elem in row] for row in region.split("\n")] for region in regions]

class Region:
    
    def __init__(self, region: list[list[TileType]]):
        self._region: list[list[TileType]] = region
        self._rows: int = len(region)
        self._cols: int = len(region[0])
    
    def show(self) -> None:
        for row in self._region:
            print("".join(row))
        print()

    def move_to_shelters(self) -> list[int]:
        robots: list[tuple[int, int]] = [(r, c) for r in range(self._rows) for c in range(self._cols) if self._region[r][c] is TileType.ROBOT]
        q: deque[tuple[int, int]] = deque(robots)
        steps = 0
        visited: set[tuple[int, int]] = set()
        res: list[int] = []

        NEIGHBOURS = ((1, 0), (-1, 0), (0, 1), (0, -1))

        while q:
            for _ in range(len(q)):
                r, c = q.popleft()
                if (
                    r not in range(self._rows) or
                    c not in range(self._cols) or
                    (r, c) in visited or
                    self._region[r][c] is TileType.CRYSTAL
                ):
                    continue
                if self._region[r][c] is TileType.SHELTER:
                    res.append(steps)
                    continue
                visited.add((r, c))

                for dr, dc in NEIGHBOURS:
                    q.append((r + dr, c + dc))
            steps += 1
        return res

def mult(nums: list[int]) -> int:
    res = 1
    for num in nums:
        res *= num
    return res

def part1() -> None:
    regions: list[Region] = list(map(Region, parse()))
    print(f"part1: {mult([sum(region.move_to_shelters()) for region in regions])}")


if __name__ == '__main__':
    part1()
