
from itertools import cycle

if __name__ == '__main__':
    with open('../data/day2.txt', 'r') as f:
        data = f.read()
    waypoints = cycle('roygbv')
    program: list[str] = list(data)
    
    distance = -1
    for p in program:
        distance += 1
        while next(waypoints) != p:
            distance += 1
    print(f"part1: {distance}")
        
    
    
    