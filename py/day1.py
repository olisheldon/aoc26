from collections import Counter, defaultdict
from functools import reduce
import operator

def create_freqs(nums: list[int]) -> dict[int, list[int]]:
    counter = Counter(nums)
    freqs: dict[int, list[int]] = defaultdict(list)
    for val, freq in counter.items():
        freqs[freq].append(val)
    return freqs

def k_most_frequent(freqs: dict[int, list[int]], k: int = 3) -> list[int]:
    most_frequent: list[int] = []
    num = len(freqs)
    while len(most_frequent) < k:
        while freqs[num]:
            most_frequent.append(freqs[num].pop())
            if len(most_frequent) > k:
                break
        num -= 1
    return most_frequent

def k_least_frequent(freqs: dict[int, list[int]], k: int = 3) -> list[int]:
    least_frequent: list[int] = []
    num = 0
    while len(least_frequent) < k:
        while freqs[num]:
            least_frequent.append(freqs[num].pop())
            if len(least_frequent) == k:
                break
        num += 1
    return least_frequent

def part1(freqs: dict[int, list[int]]) -> int:
    most_frequent = k_most_frequent(freqs, 3)
    return reduce(operator.mul, most_frequent)

def part2(freqs: dict[int, list[int]]) -> int:
    least_frequent = k_least_frequent(freqs, 3)
    return reduce(operator.mul, least_frequent)

if __name__ == '__main__':
    with open("../data/day1.txt") as f:
        data = f.read()
    nums = list(map(int, data.split("\n")))
    freqs = create_freqs(nums)
    
    print(f"part1: {part1(freqs)}")
    print(f"part1: {part2(freqs)}")
        
    