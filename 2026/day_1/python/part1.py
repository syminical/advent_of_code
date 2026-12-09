# Advent of Code 2026 Day 1 Part 1 by syminical

import sys


DEBUG = False


def main():
    args = sys.argv[1:]
    if not args:
        print("please provide an input file")
        exit(1)

    id_counts = {}
    with open(args[0], "r") as INF:
        for line in INF:
            linef = line.strip()
            if linef in id_counts:
                id_counts[linef] = id_counts[linef] + 1
            else:
                id_counts[linef] = 1

    if len(id_counts.keys()) < 3:
        print("not enough container types")
        exit(1)

    if DEBUG:
        for k,v in id_counts.items():
            print(f'{k}: {v}')
        print(f'\nn keys: {len(id_counts.keys())}\n')

    sorted_id_counts = sorted(id_counts.items(),
                              key=lambda x: x[1],
                              reverse=True)

    if DEBUG:
        print("most common types:")
        print(f' 1st: {sorted_id_counts[0][0]}')
        print(f' 2nd: {sorted_id_counts[1][0]}')
        print(f' 3rd: {sorted_id_counts[2][0]}')
        print("")

    ret = (int(sorted_id_counts[0][0])
           * int(sorted_id_counts[1][0])
           * int(sorted_id_counts[2][0]))
    print(ret)


if __name__ == "__main__":
    main()
