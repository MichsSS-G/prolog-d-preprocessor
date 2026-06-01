from math import comb
from itertools import combinations

def max_meetings(N, M):
    pairs = set()
    meetings = 0
    for meeting in combinations(range(N), M):
        if all(pair not in pairs for pair in combinations(meeting, 2)):
            meetings += 1
            pairs.update(combinations(meeting, 2))
            if len(pairs) == comb(N, 2):
                break
    return meetings

print(max_meetings(15, 3))
