#!/usr/bin/env python3
from argparse import ArgumentParser
from pathlib import Path
from collections import Counter
import operator
from functools import reduce

parser = ArgumentParser()
parser.add_argument("input", type=Path)

if __name__ == "__main__":
    args = parser.parse_args()

    with args.input.open('r') as fp:
        lines = Counter(int(line) for line in fp)

        most_common = lines.most_common()

        print("Top 3: ", reduce(operator.mul, map(operator.itemgetter(0), most_common[:3])))
        print("Bottom 3: ", reduce(operator.mul, map(operator.itemgetter(0), most_common[-3:])))

