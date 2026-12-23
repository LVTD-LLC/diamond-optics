"""Repeat the oval shortlist with a much deeper trace and the same rays."""

from study import read, run, key

data = read("oval", "rank")
run(
    "oval",
    "search",
    [key(r) for r in data],
    [131072, 2502, 1, 700, 1e-10, 9, 2, 12, 1],
    "oval-deep.csv",
)
deep = read("oval", "deep")
for a, b in zip(data, deep, strict=True):
    assert key(a) == key(b)
    assert a["B"] - 1e-10 <= b["B"] <= a["B"] + a["residual"] + 1e-10
top = max(deep, key=lambda r: r["B"])
print(key(top), top["B"], max(r["B"] + r["residual"] for r in deep if r != top))
