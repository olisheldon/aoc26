from collections import defaultdict
from collections import deque
from enum import Enum, auto

KNOWN_NODES = {
    1 : (47, 30),
    2 : (29, 59),
    3 : (56, 35),
}

def parse() -> dict[int, list[int]]:
    adj: dict[int, list[int]] = defaultdict(list)
    with open('../data/day6.txt', 'r') as dest:
        data: list[str] = dest.read().strip().split("\n")
    for line in data:
        k1, csvs = line.split("-")
        for k2 in map(int, csvs.split(",")):
            adj[int(k1)].append(k2)
            adj[k2].append(int(k1))
    return adj

def furthest_from_edges(adj: dict[int, list[int]], edge_nodes: list[int]) -> int:
    dist: dict[int, int] = {n: 0 for n in edge_nodes}
    q = deque(edge_nodes)
    while q:
        u = q.popleft()
        for v in adj[u]:
            if v not in dist:
                dist[v] = dist[u] + 1
                q.append(v)
    return max(dist, key=dist.get)

def part1() -> None:
    adj = parse()
    edge_nodes: list[int] = [k for (k, v) in adj.items() if len(v) <= 3]
    print(f"part1: {furthest_from_edges(adj, edge_nodes)}")

def bfs_distances(adj: dict[int, list[int]], source: int) -> dict[int, int]:
    dist = {source: 0}
    queue = deque([source])
    while queue:
        node = queue.popleft()
        for neighbour in adj[node]:
            if neighbour not in dist:
                dist[neighbour] = dist[node] + 1
                queue.append(neighbour)
    return dist


def get_coords(adj: dict[int, list[int]]) -> dict[int, tuple[int, int]]:
    # Lay the grid out in its own frame, we will transform later

    corners = [n for n, neis in adj.items() if len(set(neis)) == 2]

    origin = corners[0]
    d_origin = bfs_distances(adj, origin)

    # The furthest corner is diagonally opposite the origin, other corners should share sides
    opposite_dist = max(d_origin.values())
    side_corner = next(
        c for c in corners if c != origin and d_origin[c] != opposite_dist
    )
    d_side = bfs_distances(adj, side_corner)

    width = d_origin[side_corner] + 1

    coords: dict[int, tuple[int, int]] = {}
    for node in adj:
        col = (d_origin[node] - d_side[node] + width - 1) // 2
        row = d_origin[node] - col
        coords[node] = (row, col)
    return coords

class FlipType(Enum):
    HOR = auto()
    VER = auto()

    def transform(self, coord: tuple[int, int]) -> tuple[int, int]:
        r, c = coord
        match self:
            case FlipType.HOR:
                return (-r, c)
            case FlipType.VER:
                return (r, -c)
        raise RuntimeError()

class RotateType(Enum):
    ONE = auto()
    TWO = auto()
    THREE = auto()

    def transform(self, coord: tuple[int, int]) -> tuple[int, int]:
        r, c = coord
        match self:
            case RotateType.ONE:
                return (-c, r)
            case RotateType.TWO:
                return (-r, -c)
            case RotateType.THREE:
                return (c, -r)
        raise RuntimeError()

def get_correct_transform(known_nodes: dict[int, tuple[int, int]]) -> tuple[FlipType, RotateType]:
    def constant_difference(a: dict[int, tuple[int, int]], b: dict[int, tuple[int, int]]):
        diffs = [tuple(y - x for x, y in zip(a[k], b[k])) for k in a]
        return not diffs or all(d == diffs[0] for d in diffs)

    for flip in FlipType:
        for rot in RotateType:
            transformed_known_nodes: dict[int, tuple[int, int]] = {}
            for node, coord in known_nodes.items():
                transformed_known_nodes[node] = flip.transform(rot.transform(coord))
            if constant_difference(KNOWN_NODES, transformed_known_nodes):
                return flip, rot
    raise RuntimeError()

def transform_coords(coords: dict[int, tuple[int, int]], known_nodes: dict[int, tuple[int, int]]) -> dict[int, tuple[int, int]]:
    flip, rot = get_correct_transform(known_nodes)
    # transformed_known_coords = known_nodes.copy()
    transformed_coords = coords.copy()

    for node in transformed_coords.keys():
        transformed_coords[node] = flip.transform(rot.transform(transformed_coords[node]))
    KNOWN_DR, KNOWN_DC = (
        KNOWN_NODES[1][0] - transformed_coords[1][0],
        KNOWN_NODES[1][1] - transformed_coords[1][1],
    )        
    for node in transformed_coords.keys():
        transformed_coords[node] = (
            transformed_coords[node][0] + KNOWN_DR,
            transformed_coords[node][1] + KNOWN_DC,
        )
    return transformed_coords


def part2() -> None:
    adj = parse()
    coords = get_coords(adj)
    known_nodes: dict[int, tuple[int, int]] = {
        1 : coords[1],
        2 : coords[2],
        3 : coords[3],
    }
    transformed_coords = transform_coords(coords, known_nodes)
    assert(KNOWN_NODES == dict((k, transformed_coords[k]) for k in KNOWN_NODES if k in transformed_coords))
    assert(2026 in transformed_coords)
    print(f"part2: {",".join(map(str, transformed_coords[2026]))}")

if __name__ == '__main__':

    part1()
    part2()