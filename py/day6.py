from collections import defaultdict
from collections import deque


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

def part1():
    adj = parse()
    edge_nodes: list[int] = [k for (k, v) in adj.items() if len(v) <= 3]
    print(furthest_from_edges(adj, edge_nodes))

if __name__ == '__main__':
    print(part1())