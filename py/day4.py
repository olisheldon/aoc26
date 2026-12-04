
def is_contradiction(instruction_len: int, barcode: str) -> bool:
    res = ['X'] * instruction_len
    for i, b in enumerate(barcode):
        if b == '?':
            continue
        if res[i % instruction_len] not in ('X', b):
            return True
        res[i % instruction_len] = b
    return False

def optimize(barcodes: list[str]) -> int:
    res = 0
    for barcode in barcodes:
        for instruction_len in range(1, len(barcode) + 1):
            if not is_contradiction(instruction_len, barcode):
                res += instruction_len
                break
    return res

def parse() -> list[str]:
    with open('../data/day4.txt', 'r') as dest:
        data: list[str] = dest.read().strip().split("\n")
    return data

if __name__ == '__main__':

    print(f"part1: {optimize(parse())}")
    print(f"part2: {optimize(["".join(parse())])}")
    
