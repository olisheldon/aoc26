
from dataclasses import dataclass, asdict, fields
from itertools import combinations, cycle

WAYPOINTS = 'roygbv'
def get_distance(w1: str, w2: str) -> int:
    d1 = WAYPOINTS.index(w1)
    d2 = WAYPOINTS.index(w2)
    return d2 - d1 if (d2 - d1) >= 0 else d1 - d2
DISTANCES: dict[tuple[str, str], int] = {
    (w1, w2): get_distance(w1, w2) for (w1, w2) in combinations(WAYPOINTS * 2, 2)
}

def part1(program: list[str]) -> int:
    waypoints = cycle(WAYPOINTS)
    distance = -1
    for p in program:
        distance += 1
        while next(waypoints) != p:
            distance += 1
    return distance

def part2(program: list[str]) -> int:
    
    @dataclass(frozen=True)
    class Selection:
        r: int = 0
        o: int = 0
        y: int = 0
        g: int = 0
        b: int = 0
        v: int = 0
        
        @staticmethod
        def parse(program: list[str]) -> 'Selection':
            return Selection(
                r = program.count('r'),
                o = program.count('o'),
                y = program.count('y'),
                g = program.count('g'),
                b = program.count('b'),
                v = program.count('v'),
            )
        
        def select(self, s: str) -> 'Selection':
            params: dict[str, int] = {
                'r': self.r,
                'o': self.o,
                'y': self.y,
                'g': self.g,
                'b': self.b,
                'v': self.v,
            }
            params[s] += 1
            return Selection(**params)


        def valid(self, other: 'Selection') -> bool:
            return all(
                getattr(self, f.name) <= getattr(other, f.name)
                for f in fields(self)
            )
        

    def dfs(distance: int, selection: Selection) -> int:
        nonlocal program_selection
        original_waypoint = WAYPOINTS[distance % len(WAYPOINTS)]
        print(selection)
        if selection == program_selection:
            return distance
        
        new_distance = 0
        for waypoint in WAYPOINTS:
            new_selection = selection.select(waypoint)
            # print(f"{new_selection=} {new_selection.valid(program_selection)=}")
            if not new_selection.valid(program_selection):
                continue
            new_distance = DISTANCES[(original_waypoint, waypoint)]
            print(new_distance)
            new_distance = max(new_distance, dfs(new_distance + distance, new_selection))
        
        return distance + new_distance
    program_selection = Selection().parse(program)
    return dfs(0, Selection())

if __name__ == '__main__':
    with open('../data/day2.txt', 'r') as f:
        data = f.read()
        
    print(WAYPOINTS)
    for d in DISTANCES:
        print(d, DISTANCES[d])
    
    print(f"part1: {part1(list(data))}")
    print(f"part2: {part2(list(data))}")
        
    
    
    