
import abc
from dataclasses import dataclass
from typing import override


@dataclass
class LocationBase(abc.ABC):
    name: str

    @property
    @abc.abstractmethod
    def dependencies(self) -> list[str]:
        pass

    @abc.abstractmethod
    def resolve(self, locations: 'dict[str, LocationBase]') -> tuple[int, int]:
        pass

@dataclass
class LocationIsAt(LocationBase):
    r: int
    c: int

    @property
    @override
    def dependencies(self) -> list[str]:
        return []

    @override
    def resolve(self, locations: dict[str, LocationBase]) -> tuple[int, int]:
        return (self.r, self.c)

@dataclass
class LocationIs(LocationBase):
    ref: str
    dr: int
    dc: int

    @property
    @override
    def dependencies(self) -> list[str]:
        return [self.ref]

    @override
    def resolve(self, locations: dict[str, LocationBase]) -> tuple[int, int]:
        r, c = locations[self.ref].resolve(locations)
        return r + self.dr, c + self.dc

@dataclass
class LocationIsBetween(LocationBase):
    b1: str
    b2: str

    @property
    @override
    def dependencies(self) -> list[str]:
        return [self.b1, self.b2]

    @override
    def resolve(self, locations: dict[str, LocationBase]) -> tuple[int, int]:
        r1, c1 = locations[self.b1].resolve(locations)
        r2, c2 = locations[self.b2].resolve(locations)
        return ((r1 + r2) // 2, (c1 + c2) // 2)

def create_locations(data: list[str]) -> list[LocationBase]:
    locations: list[LocationBase] = []
    for s in data:
        name = s.split()[0]
        if 'is at' in s:
            r, c = list(map(int, s.split('is at ')[1].split(",")))
            locations.append(LocationIsAt(name, r, c))
        elif 'is between' in s:
            b1, b2 = s.split('is between ')[1].split(' and ')
            locations.append(LocationIsBetween(name, b1, b2))
        else:
            ref = s.split()[-1]
            dr, dc = list(map(int, s.split('is ')[1].split(' from')[0].split(",")))
            locations.append(LocationIs(name, ref, dr, dc))
    return locations

def parse() -> list[LocationBase]:
    with open('../data/day7.txt', 'r') as dest:
        data: list[str] = dest.read().strip().split("\n")
    return create_locations(data)

def part1() -> None:
    ls = parse()
    locations: dict[str, LocationBase] = {}
    for location in ls:
        locations[location.name] = location
    print(f"part1: {",".join(map(str, locations['SHOVEL'].resolve(locations)))}")

if __name__ == '__main__':
    part1()
