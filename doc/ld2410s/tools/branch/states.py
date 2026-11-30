import sys, json
seen = {}
ev = None
for line in sys.stdin:
    line = line.rstrip("\r\n")
    if line.startswith("event: "):
        ev = line[7:]
    elif line.startswith("data: ") and ev == "state":
        try:
            d = json.loads(line[6:])
        except ValueError:
            continue
        key = d.get("name_id", d.get("id"))
        if key:
            seen[key] = d.get("state", d.get("value"))
gates = {}
for k, v in seen.items():
    if "/Gate " in k:
        rest = k.split("/Gate ", 1)[1]
        g, kind = rest.split(" ", 1)
        gates.setdefault(int(g), {})[kind] = v
    else:
        print(f"{k:55} {v}")
print()
print("gate  trigger   hold")
for g in sorted(gates):
    print(f"{g:4}  {gates[g].get('Trigger', '?'):8}  {gates[g].get('Hold', '?')}")
