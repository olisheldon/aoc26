

def parse() -> tuple[str, int, int]:
    with open('../data/day8.txt', 'r') as dest:
        data: list[str] = dest.read().strip().split("\n")
    seed, start, length = data
    return seed.split()[-1], int(start.split()[-1]), int(length.split()[-1])

def get_password(seed: str, start: int, length: int) -> str:
    gen: list[str] = list(seed)
    l = 0
    step = 0
    while len(gen) < start + length:
        step += 1
        gen += reversed(gen[l:l + step])
        l += 1
    res = "".join(gen)[start - 1 : start - 1 + length]
    return res


def part1() -> None:
    print(f"part1: {get_password(*parse())}")


if __name__ == '__main__':
    part1()
