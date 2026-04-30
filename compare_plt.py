import re

def parse_plt(filename):
    with open(filename, 'r') as f:
        content = f.read()
    coords = re.findall(r'[UD]\s*(-?\d+)\s*,?\s*(-?\d+)\s*;', content)
    return [(int(x), int(y)) for x, y in coords]

o = parse_plt(r'E:\bit\bit20220217\clion\qt_demo\helloToCutter-dev\origin.plt')
v = parse_plt(r'E:\bit\bit20220217\clion\qt_demo\helloToCutter-dev\teneth_v2.plt')

print(f"origin.plt: {len(o)} points")
print(f"teneth_v2.plt: {len(v)} points")

matches = sum(1 for a, b in zip(o, v) if a == b)
print(f"Exact matches: {matches}")
print(f"Differences: {len(o) - matches if len(o) == len(v) else 'count mismatch'}")

if len(o) == len(v):
    diffs = [(i, o[i], v[i], o[i][0]-v[i][0], o[i][1]-v[i][1]) for i in range(len(o)) if o[i] != v[i]]
    print(f"Number of differing points: {len(diffs)}")
    for d in diffs[:10]:
        print(f"  Index {d[0]}: origin{d[1]} v2{d[2]} dX={d[3]} dY={d[4]}")
else:
    min_len = min(len(o), len(v))
    diffs = [(i, o[i], v[i], o[i][0]-v[i][0], o[i][1]-v[i][1]) for i in range(min_len) if o[i] != v[i]]
    print(f"Differing points (first {min_len}): {len(diffs)}")
    for d in diffs[:10]:
        print(f"  Index {d[0]}: origin{d[1]} v2{d[2]} dX={d[3]} dY={d[4]}")
    if len(o) > len(v):
        print(f"Extra points in origin.plt: {len(o) - len(v)}")
    else:
        print(f"Extra points in teneth_v2.plt: {len(v) - len(o)}")
