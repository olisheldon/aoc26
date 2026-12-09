from enum import Enum, StrEnum

# NEIGHBOURS = ((1, 0), (-1, 0), (0, 1), (0, -1))

####  # is an obstruction; no traces can pass through this tile.
####  . is a damaged trace. A trace clearly was supposed to be here, but you can't tell what shape it needs to be.
####  | is a vertical trace. It connects to the tiles above and below it.
####  - is a horizontal trace. It connects to its left and right.
####  The last four types of tiles are all corner-shaped traces:
####      F connects to the tile below it and the tile to the right.
####      7 connects to the tile below it and the tile to the left.
####      L connects to the tile above it and the tile to the right.
####      J connects to the tile above it and the tile to the left.

class Direction(Enum):
    N = (-1, 0)
    E = (0, 1)
    S = (1, 0)
    W = (0, -1)
    
    @property
    def disp(self) -> tuple[int, int]:
        return self.value[0], self.value[1]
    
    @property
    def opposite(self) -> "Direction":
        match self:
            case Direction.N:
                return Direction.S
            case Direction.S:
                return Direction.N
            case Direction.E:
                return Direction.W
            case Direction.W:
                return Direction.E
    

class TileType(StrEnum):
    OBSTRUCTION = '#'
    DAMAGED_TRACE = '.'
    VERTICAL_TRACE = '|'
    HORIZONTAL_TRACE = '-'
    SE = 'F'
    SW = '7'
    NE = 'L'
    NW = 'J'
    
    @property
    def connections(self) -> set[Direction]:
        match self:
            case TileType.OBSTRUCTION | TileType.DAMAGED_TRACE:
                return set()
            case TileType.VERTICAL_TRACE:
                return set([Direction.N, Direction.S])
            case TileType.HORIZONTAL_TRACE:
                return set([Direction.W, Direction.E])
            case TileType.SE:
                return set([Direction.S, Direction.E])
            case TileType.SW:
                return set([Direction.S, Direction.W])
            case TileType.NE:
                return set([Direction.N, Direction.E])
            case TileType.NW:
                return set([Direction.N, Direction.W])
    
    @property
    def non_connections(self) -> set[Direction]:
        return set([d for d in Direction]).difference(self.connections)
    
    @property
    def print_ms(self) -> int:
        match self:
            case TileType.OBSTRUCTION | TileType.DAMAGED_TRACE:
                return 0
            case TileType.VERTICAL_TRACE:
                return 2
            case TileType.HORIZONTAL_TRACE:
                return 3
            case TileType.SE:
                return 5
            case TileType.SW:
                return 7
            case TileType.NE:
                return 11
            case TileType.NW:
                return 13

            
def parse() -> list[list[TileType]]:
    with open('../data/day9.txt', 'r') as dest:
        data: list[list[str]] = list(map(list, dest.read().strip().split("\n")))
    return [[TileType(elem) for elem in row] for row in data]

class Grid:
    
    def __init__(self, grid: list[list[TileType]]):
        self._grid: list[list[TileType]] = grid
        self._rows: int = len(grid)
        self._cols: int = len(grid[0])
    
    def show(self) -> None:
        for row in self._grid:
            print("".join(row))
        print()
    
    def fill(self) -> None:
        candidates: list[TileType] = [
            t for t in TileType
            if t not in (TileType.OBSTRUCTION, TileType.DAMAGED_TRACE)
        ]
        updated = True
        while updated:
            updated = False
            for r, row in enumerate(self._grid):
                for c, tile in enumerate(row):
                    if tile is not TileType.DAMAGED_TRACE:
                        continue
                    # we are on damaged trace: track each tile that agrees with the neighbours
                    valid: list[TileType] = []
                    for cand in candidates:
                        consistent = True
                        for d in Direction:
                            dr, dc = d.disp
                            in_bounds = (r + dr in range(self._rows) and
                                         c + dc in range(self._cols))
                            if not in_bounds:
                                # out of bounds, we can't connect
                                if d in cand.connections:
                                    consistent = False
                                    break
                                continue
                            nei_tile = self._grid[r + dr][c + dc]
                            if nei_tile is TileType.DAMAGED_TRACE:
                                continue

                            # the neighbour connects to us if it points back the opposite way
                            nei_connects_to_us = d.opposite in nei_tile.connections
                            we_connect_to_nei = d in cand.connections
                            if nei_connects_to_us != we_connect_to_nei:
                                consistent = False
                                break
                        if consistent:
                            valid.append(cand)
                    
                    if len(valid) == 1:
                        self._grid[r][c] = valid.pop()
                        updated = True
    
    def score(self):
        COLUMN_FACTOR = 1000
        ROW_FACTOR = 1
        res = 0
        for r, row in enumerate(self._grid):
            for c, elem in enumerate(row):
                res += elem.print_ms * (1 + r * ROW_FACTOR + c * COLUMN_FACTOR)
        return res
    

def part1() -> None:
    grid = Grid(parse())
    # grid.show()
    grid.fill()
    # grid.show()
    
    print(f"part1: {grid.score()}")


if __name__ == '__main__':
    part1()