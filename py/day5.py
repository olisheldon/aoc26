
import abc
from dataclasses import dataclass
from enum import Enum, auto
from typing import override

@dataclass
class ButtonBase(abc.ABC):
    
    @abc.abstractmethod
    def call(self, val: int) -> int:
        pass

class ButtonAppend(ButtonBase):
    def __init__(self, mod: int):
        self.mod = mod
    @override
    def call(self, val: int) -> int:
        return int(str(val) + str(self.mod))
    def __repr__(self) -> str:
        return f"[{self.mod}]"
        
class ButtonMult(ButtonBase):
    def __init__(self, mod: int):
        self.mod = mod
    @override
    def call(self, val: int) -> int:
        return val * self.mod
    def __repr__(self) -> str:
        return f"[*{self.mod}]"
        
class ButtonDiv(ButtonBase):
    def __init__(self, mod: int):
        self.mod = mod
    @override
    def call(self, val: int) -> int:
        return val // self.mod
    def __repr__(self) -> str:
        return f"[/{self.mod}]"
        
class ButtonReplace(ButtonBase):
    def __init__(self, mod1: int, mod2: int):
        self.mod1 = mod1
        self.mod2 = mod2
    @override
    def call(self, val: int) -> int:
        return int(str(val).replace(str(self.mod1), str(self.mod2)))
    def __repr__(self) -> str:
        return f"[{self.mod1}->{self.mod2}]"
        
class ButtonOct(ButtonBase):
    @override
    def call(self, val: int) -> int:
        return int(oct(val)[2:])
    def __repr__(self) -> str:
        return "[oct]"
        
class ButtonBksp(ButtonBase):
    @override
    def call(self, val: int) -> int:
        if len(str(val)) == 1:
            return 0
        return int(str(val)[:-1])
    def __repr__(self) -> str:
        return "[bksp]"

def strip_to_int(s: str) -> int:
    return int("".join(filter(str.isnumeric, s)))

class ButtonType(Enum):
    def __init__(self, mod: int):
        self.mod = mod
    APPEND = auto()
    MULT = auto()
    DIV = auto()
    REPLACE = auto()
    OCT = auto()
    BKSP = auto()
    
    @staticmethod
    def parse(s: str) -> 'ButtonBase':
        # s = s[1:-1]
        print(s)
        if "*" in s:
            return ButtonMult(strip_to_int(s))
        elif '/' in s:
            return ButtonDiv(strip_to_int(s))
        elif '->' in s:
            a, b = s.split('->')
            print(a, b)
            return ButtonReplace(strip_to_int(a), strip_to_int(b))
        elif "oct" in s:
            return ButtonOct()
        elif "bksp" in s:
            return ButtonBksp()
        else:
            return ButtonAppend(strip_to_int(s))
        

def part1() -> int:
    data = parse()
    buttons: list[ButtonBase] = list(map(ButtonType.parse, data))
    res: set[int] = set()
    
    def dfs(button_count: int = 0, val: int = 0) -> int:
        if button_count == 3:
            res.add(val)
            return val
        
        for button in buttons:
            dfs(button_count + 1, button.call(val))
        return val

    dfs()
    return sum(res)
        

def parse() -> list[str]:
    with open('../data/day5.txt', 'r') as dest:
        data: list[str] = dest.read().strip().split()
    return data

if __name__ == '__main__':

    print(f"part1: {part1()}")
    # val = 0
    # val = ButtonAppend(9).call(val)
