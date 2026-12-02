
from dataclasses import dataclass, fields
from itertools import cycle

WAYPOINTS = 'roygbv'

# for each waypoint, every waypoint as (distance, name), furthest first
FURTHEST = {
    start: [(len(WAYPOINTS) - j, WAYPOINTS[(i - j) % len(WAYPOINTS)]) for j in range(len(WAYPOINTS))]
    for i, start in enumerate(WAYPOINTS)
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
        
        def attempt(self, s: str, program_selection: 'Selection') -> 'Selection | None':
            params: dict[str, int] = {
                'r': self.r,
                'o': self.o,
                'y': self.y,
                'g': self.g,
                'b': self.b,
                'v': self.v,
            }
            params[s] += 1
            new_selection = Selection(**params)
            return new_selection if new_selection.valid(program_selection) else None


        def valid(self, other: 'Selection') -> bool:
            return all(
                getattr(self, dest.name) <= getattr(other, dest.name)
                for dest in fields(self)
            )
            
    program_selection = Selection.parse(program)
    selection = Selection()
    distance: int = 0
    waypoint: str = WAYPOINTS[0]
    
    while True:
        best_moves = FURTHEST[waypoint]
        for (possible_disp, possible_waypoint) in best_moves:
            new_selection = selection.attempt(possible_waypoint, program_selection)
            if new_selection:
                selection = new_selection
                waypoint = possible_waypoint
                distance += possible_disp
                break
        else:
            raise RuntimeError()
        if selection == program_selection:
            break
    return distance

if __name__ == '__main__':
    with open('../data/day2.txt', 'r') as dest:
        data = dest.read()
        
    print(f"part1: {part1(list(data))}")
    print(f"part2: {part2(list(data))}")
    